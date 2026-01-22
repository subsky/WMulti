/*
 * Copyright (C) 2008-2019 TrinityCore <https://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "AuthenticationListener.h"
#include "AccountService.h"
#include "Session.h"


Battlenet::Services::AuthenticationListenerSvc::AuthenticationListenerSvc(Session* session) : AuthenticationListener(session)
{
}

uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnModuleLoad(::bgs::protocol::authentication::v1::ModuleLoadRequest const* request)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnModuleMessage(::bgs::protocol::authentication::v1::ModuleMessageRequest const* request, ::bgs::protocol::NoData* response, std::function<void(ServiceBase*, uint32, ::google::protobuf::Message const*)>& continuation)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnServerStateChange(::bgs::protocol::authentication::v1::ServerStateChangeRequest const* request)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnLogonComplete(::bgs::protocol::authentication::v1::LogonResult const* request)
{
    if (request->error_code() == 0)
    {
        //Battlenet::Session* session = _session;
        _session->BnetAccount() = request->account_id();
        for (int i = 0; i < request->game_account_id().size(); i++)
            _session->GameAccounts().push_back(GameAccount(request->game_account_id().Get(i)));
        _session->ClientId() = request->client_id();
        _session->BattleTag() = request->battle_tag();
        assert(_session->SessionKey().size() == request->session_key().size());
        memcpy(_session->SessionKey().data(), request->session_key().c_str(), _session->SessionKey().size());
        _session->ConnectedRegion() = request->connected_region();
        //update account/game info
        Battlenet::Services::Account account(_session);
        ::bgs::protocol::account::v1::GetAccountStateRequest ar;
        *ar.mutable_entity_id() = _session->BnetAccount();
        ar.set_program(5730135);//WoW
        ar.mutable_options()->set_field_privacy_info(true);
        account.GetAccountState(&ar, [session = _session](::bgs::protocol::account::v1::GetAccountStateResponse const* response)
            {
            });

        for (int i = 0; i < request->game_account_id().size(); i++)
        {
            ::bgs::protocol::account::v1::GetGameAccountStateRequest gr;
            *gr.mutable_game_account_id() = request->game_account_id().Get(i);
            gr.mutable_options()->set_field_game_level_info(true);
            gr.mutable_options()->set_field_game_status(true);
            gr.mutable_options()->set_field_raf_info(true);
            account.GetGameAccountState(&gr, [session = _session, low = gr.game_account_id().low()](::bgs::protocol::account::v1::GetGameAccountStateResponse const* response)
            {
                int updated = true;
                for (int i = 0; i < session->GameAccounts().size(); i++)
                {
                    if (session->GameAccounts()[i].accountId.low() == low)
                        session->GameAccounts()[i].name = response->state().game_level_info().name();
                    if (session->GameAccounts()[i].name.length() == 0)
                        updated = false;
                }
                //all game count updated, tell the client do the next action
                if (updated)
                    session->Unlock();
            });
        }
    }
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnMemModuleLoad(::bgs::protocol::authentication::v1::MemModuleLoadRequest const* request, ::bgs::protocol::authentication::v1::MemModuleLoadResponse* response, std::function<void(ServiceBase*, uint32, ::google::protobuf::Message const*)>& continuation)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnLogonUpdate(::bgs::protocol::authentication::v1::LogonUpdateRequest const* request)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnVersionInfoUpdated(::bgs::protocol::authentication::v1::VersionInfoNotification const* request)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnLogonQueueUpdate(::bgs::protocol::authentication::v1::LogonQueueUpdateRequest const* request)
{
    if (request->has_position())
        _session->UnlockQueue();
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnLogonQueueEnd(::bgs::protocol::NoData const* request)
{
    return 0;
}
uint32 Battlenet::Services::AuthenticationListenerSvc::HandleOnGameAccountSelected(::bgs::protocol::authentication::v1::GameAccountSelectedRequest const* request)
{
    return 0;
}

