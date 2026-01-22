#include "../stdafx.h"
#include "LfgMgr.h"
#include "../Game.h"
#include "../DataStores/DBStore.h"


LfgMgr::LfgMgr(CGame &game) : m_game(game), m_state(-1)
{
	Reset();
}


LfgMgr::~LfgMgr(void)
{

}
void LfgMgr::Reset()
{
	m_nLastRoleCheckTick = 0;
	m_nLastProposalCheckTick = 0;
	m_state = -1;
	/*m_lastPartyInfoTick = 0;
	m_lastPlayerInfoTick = 0;
	m_lastPartyInfoRequestTick = 0;
	m_lastPlayerInfoRequestTick = 0;
	m_proposal.ProposalID = -1;*/
}

void LfgMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_ROLE_CHOSEN, this, static_cast<MessageFunc>(&LfgMgr::OnRoleChosen));
	game.RegisterMessageHandler(SMSG_LFG_JOIN_RESULT, this, static_cast<MessageFunc>(&LfgMgr::OnJoinResult));
	game.RegisterMessageHandler(SMSG_LFG_UPDATE_STATUS, this, static_cast<MessageFunc>(&LfgMgr::OnUpdateStatus));
	game.RegisterMessageHandler(SMSG_LFG_QUEUE_STATUS, this, static_cast<MessageFunc>(&LfgMgr::OnQueueStatus));
	game.RegisterMessageHandler(SMSG_LFG_PROPOSAL_UPDATE, this, static_cast<MessageFunc>(&LfgMgr::OnProposalUpdate));
	game.RegisterMessageHandler(SMSG_LFG_PLAYER_REWARD, this, static_cast<MessageFunc>(&LfgMgr::OnPlayerReward));
	game.RegisterMessageHandler(SMSG_LFG_ROLE_CHECK_UPDATE, this, static_cast<MessageFunc>(&LfgMgr::OnRoleCheckUpdate));
	game.RegisterMessageHandler(SMSG_LFG_TELEPORT_DENIED, this, static_cast<MessageFunc>(&LfgMgr::OnTeleportDenied));
	//SMSG_LFG_PLAYER_INFO are eaten in world.cpp
	//game.RegisterMessageHandler(SMSG_LFG_PLAYER_INFO, this, static_cast<MessageFunc>(&LfgMgr::OnPlayerInfo));
	//game.RegisterMessageHandler(SMSG_LFG_PARTY_INFO, this, static_cast<MessageFunc>(&LfgMgr::OnPartyInfo));
}

void LfgMgr::SetRole()
{
	ByteBuffer packet;
	packet << m_role << (uint8)0x7F;
	m_game.SendPacket(CMSG_DF_SET_ROLES, packet, false);   
}
ByteBuffer& operator >> (ByteBuffer& packet, RideTicket& rt)
{
	packet >> rt.playerId >> rt.id >> rt.type >> rt.time;
	bool Unknown925 = packet.ReadBit();
	packet.ResetBits();
	return packet;
}
ByteBuffer& operator >> (ByteBuffer& packet, ProposalInfo& rt)
{
	packet >> rt.playerId >> rt.id >> rt.type >> rt.time >> rt.InstanceID >> rt.ProposalID;
	return packet;
}
ByteBuffer& operator << (ByteBuffer& packet, RideTicket& rt)
{
	packet << rt.playerId << rt.id << rt.type << rt.time;
	return packet;
}
ByteBuffer& operator << (ByteBuffer& packet, ProposalInfo& rt)
{
	packet << rt.playerId << rt.id << rt.type << rt.time << rt.InstanceID << rt.ProposalID;
	return packet;
}
uint32 LfgMgr::GetMapId()
{
	LFGDungeonsEntry const*entry = DBStore::g_instance.GetLFGDungeon(m_game.m_player.m_groupMgr.GetLFGroup().LfgSlot);
	return entry ? entry->MapID : -1;
}
uint32 LfgMgr::Teleport(bool out)
{
	ByteBuffer packet;
	packet.WriteBit(out);
	packet.FlushBits();
	m_game.m_action.Reset(CActionState::_CHANGEAREA);
	m_game.SendPacket(CMSG_DF_TELEPORT, packet, false);
	return m_game.m_action.Lock(30000) ? 0 : m_game.m_action.m_nMagic;
}
uint32 LfgMgr::Start(bool justwaittransfer, list<LPCTSTR> &slots, uint32 difficulty)
{
	m_rt.playerId = WoWGUID(0);
	uint32 wait_ticks = 5000;
	if (!justwaittransfer)
	{
/*for (uint32 i = 0; i < DBStore::g_instance.m_LFGDungeonStore.GetNumRows(); ++i)
    {
        LFGDungeonEntry const* dungeon =  DBStore::g_instance.m_LFGDungeonStore.LookupEntry(i);
       if (!dungeon || dungeon->MapID == -1)
            continue;
		if (dungeon->DifficultyID != DIFFICULTY_HC_SCENARIO)
			continue;
*/
		ByteBuffer packet;
		packet.WriteBit(1);//QueueAsGroup
		packet.WriteBit(0);//unk
		packet.FlushBits();
		packet << (uint8)0x7F;//PartyIndex
		packet << m_role;
		packet << (uint32)slots.size();
		for (list<LPCTSTR>::iterator i = slots.begin(); i != slots.end(); i ++)
		{
			LFGDungeonsEntry const*entry = DBStore::g_instance.GetLFGDungeon(*i, (Difficulty)difficulty);
			packet << (uint32)((entry->TypeID << 24) | entry->ID);
		}

		m_game.m_action.Reset(CActionState::_LFG);
		wait_ticks = 25000;//role check first time
		m_state = LFG_UPDATETYPE_DEFAULT;
		m_game.SendPacket(CMSG_DF_JOIN, packet, false);
		if (!m_game.m_action.Lock(wait_ticks))
		{
			m_game.Log(2, _T("join lfg queue failed"));
			return 2;
		}
	}
	else
	{
		m_game.Log(2, _T("looking for group  member: starting to check status"));
		if (m_state == LFG_UPDATETYPE_UPDATE_STATUS && m_game.IsInDungeon() && !m_game.IsScenarioComplete())
			return 0;
		while (m_state != LFG_UPDATETYPE_ADDED_TO_QUEUE && m_state != LFG_UPDATETYPE_PROPOSAL_BEGIN && m_state != LFG_UPDATETYPE_GROUP_FOUND)
		{
			m_game.m_action.Reset(CActionState::_LFG);
			//if (!m_game.m_player.m_groupMgr.GetLFGroup().id.IsEmpty())//we are already in lfg group
			//	return 0;
			m_game.Log(2, _T("not at the state of LFG:Queued, try in some ticks"));
			if (!m_game.m_action.Lock() || m_game.IsGameEnd())
				return 1;
		}
		wait_ticks = 60000;
		m_game.m_action.Reset(m_state == LFG_UPDATETYPE_GROUP_FOUND ? CActionState::_CHANGEAREA : CActionState::_LFG);
	}
	while (m_state != LFG_UPDATETYPE_GROUP_FOUND)
	{
		if (m_state == LFG_UPDATETYPE_ADDED_TO_QUEUE)
			wait_ticks = 60000;
		else if (m_state == LFG_UPDATETYPE_PROPOSAL_BEGIN)
			wait_ticks = 45000;
		else
		{
			m_game.Log(2, _T("LFG state:%d not we like!"), m_state);
			break;
		}
		m_game.m_action.Reset(CActionState::_LFG);
		m_game.m_action.Lock(wait_ticks);
/*if (m_state == LfgState::LFG_STATE_QUEUED)
{
	m_game.Log(2, "Looks ok %s %d %d %d - %d", dungeon->Name_lang, dungeon->DifficultyID, dungeon->Type, dungeon->MinLevel, dungeon->MaxLevel);
	Leave();
	break;
}*/
	}
	if (m_state == LFG_UPDATETYPE_GROUP_FOUND)
	{
		if (m_teleportDenied == 0)
		{
			m_game.Log(2, _T("waiting for transfer to new dungeon:%x"), m_game.m_action.m_type);
			return m_game.m_action.Lock(30000) ? (m_teleportDenied == 0 ? 0 : 3) : 1;
		}
		else
			return 3;//teleport_denied
	}
	else
	{
		m_game.Log(2, _T("LFG state:%d error!"), m_state);
		return 2;
	}
//if (!result)
//	m_game.Log(2, "Looks timeout %s %d", dungeon->Name_lang, dungeon->DifficultyID);
//}
}
void LfgMgr::Leave()
{
	if (m_rt.playerId.IsEmpty())
		return;
	ByteBuffer packet;
	packet << m_rt;
	m_rt.playerId = WoWGUID(0);
	m_game.m_action.Reset(CActionState::_LFG);
	m_game.SendPacket(CMSG_DF_LEAVE, packet, false);   
	m_game.m_action.Lock();
}
void LfgMgr::OnRoleChosen(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	uint32 flag;
	packet >> guid >> flag;
	bool accepted = packet.ReadBit();
	//m_game.m_action.Unlock(CActionState::_LFG);
}
ByteBuffer& operator >> (ByteBuffer& packet, BlackReason& br)
{
	packet >> br.slot >> br.reason >> br.subreason1 >> br.subreason2;
	return packet;
}
ByteBuffer& operator >> (ByteBuffer& packet, BlackList& bl)
{
	bool HasPlayerGuid = packet.ReadBit();
	packet.ResetBits();
	uint32 listCount;
	packet >> listCount;
	if (HasPlayerGuid)
		packet >> bl.playerId;
	for (uint32 j = 0; j < listCount; ++j)
	{
		BlackReason br;
		packet >> br;
		bl.reasons.push_back(br);
	}
	return packet;
}

void LfgMgr::OnJoinResult(OpcodeServer cmd, ByteBuffer &packet)
{
	RideTicket ticket;
	packet >> ticket;
	if (ticket.playerId == m_game.GetID())
		m_rt = ticket;
	uint8 result, detail;
	packet >> result >> detail;
	uint32 BlackListCount, BlackListNameCount;
	packet >> BlackListCount >> BlackListNameCount;
	for (uint32 i = 0; i < BlackListCount; i ++)
	{
		WoWGUID guid;
		uint32 SlotsCount;
		packet >> guid >> SlotsCount;
		for (uint32 j = 0; j < SlotsCount; j ++)
		{
			uint32 slot, reason, subreason, subreason2;
			packet >> slot >> reason >> subreason >> subreason2;
		}
	}
	if (BlackListNameCount)
	{
		uint32* nameLength = new uint32[BlackListNameCount];
		for (int i = 0; i < BlackListNameCount; i++)
			nameLength[i] = packet.ReadBits(24);
		packet.ResetBits();
		for (int i = 0; i < BlackListNameCount; i++)
		{
			string name;
			packet.read_string(name, nameLength[i]);
		}
	}
	if (result == 5)//role check
		return;
	//m_state = LfgState::LFG_STATE_QUEUED;
	if (result != LFG_JOIN_OK && result != 0x34)//already in the queue
	{
		m_game.Log(2, _T("Join LFG failed:%x"),  result);
		m_game.m_action.Unlock(CActionState::_LFG, result);
	}
}
void LfgMgr::OnUpdateStatus(OpcodeServer cmd, ByteBuffer &packet)
{
	RideTicket ticket;
	packet >> ticket;
	if (ticket.playerId == m_game.GetID())
		m_rt = ticket;
	uint8 SubType;
	packet >> SubType >> m_state;

	uint8 RequestedRoles;
	uint32 SlotsCount, SuspendedPlayersCount, QueueMapID;
	packet >> SlotsCount >> RequestedRoles >> SuspendedPlayersCount >> QueueMapID;
	for (uint32 i = 0; i < SlotsCount; i ++)
	{
		uint32 slots;
		packet >> slots;
	}
	for (uint32 i = 0; i < SuspendedPlayersCount; i ++)
	{
		WoWGUID player;
		packet >> player;
	}
	bool IsParty = packet.ReadBit();
	bool NotifyUI = packet.ReadBit();
	bool Joined = packet.ReadBit();
	bool LfgJoined = packet.ReadBit();
	bool Queued = packet.ReadBit();
	bool Unused = packet.ReadBit();
	packet.ResetBits();

	if (m_state == LFG_UPDATETYPE_REMOVED_FROM_QUEUE)//we are leaving
		m_game.m_action.Unlock(CActionState::_LFG);
	else if (m_state == LFG_UPDATETYPE_JOIN_QUEUE || m_state == LFG_UPDATETYPE_ADDED_TO_QUEUE || m_state == LFG_UPDATETYPE_PROPOSAL_BEGIN)
	{
		m_teleportDenied = 0;
		m_game.m_action.Unlock(CActionState::_LFG, 0, CActionState::_LFG);
	}
	else if (m_state == LFG_UPDATETYPE_GROUP_FOUND)
	{
		m_game.m_action.Unlock(CActionState::_LFG);
		if (m_teleportDenied == 0)
			m_game.m_action.Reset(CActionState::_CHANGEAREA);
	}
	else if (m_state == LFG_UPDATETYPE_DUNGEON_FINISHED)
	{
		//m_game.m_action.Unlock(CActionState::_LFG);
	}
}
void LfgMgr::OnQueueStatus(OpcodeServer cmd, ByteBuffer &packet)
{
	RideTicket ticket;
	packet >> ticket;
	uint32 slot, AvgWaitTime, QueuedTime, AvgWaitTimeMe;
	packet >> slot >> AvgWaitTimeMe >> AvgWaitTime;
	for (uint32 i = 0 ; i < 3; i ++)
	{
		uint32 AvgWaitTimeByRole;
		uint8 LastNeeded;
		packet >> AvgWaitTimeByRole >> LastNeeded;
	}
	packet >> QueuedTime;
	m_game.m_action.Unlock(CActionState::_LFG);
}
void LfgMgr::OnProposalUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	ProposalInfo info;
	packet >> info;
	uint64 InstanceID;
	uint32 ProposalID;
	packet >> InstanceID >> ProposalID;
	uint32 slot, CompletedMask, EncounterMask, PlayersCount;
	uint8 state, Unused;
	packet >> slot >> state >> CompletedMask >> EncounterMask >> PlayersCount >> Unused;
	bool ValidCompletedMask = packet.ReadBit();
	bool ProposalSilent = packet.ReadBit();
	bool IsRequeue = packet.ReadBit();
	packet.ResetBits();

	uint32 acceptedCount = 0;
	for (uint32 i = 0; i < PlayersCount; i ++)
	{
		uint32 role;
		packet >> role;
		bool me = packet.ReadBit();
		bool SameParty = packet.ReadBit();
		bool MyParty = packet.ReadBit();
		bool Responded = packet.ReadBit();
		bool Accepted = packet.ReadBit();
		packet.ResetBits();
		if (me && !Responded && GetWoWTickCount() > (m_nLastProposalCheckTick + 5000))
		{
			/*ByteBuffer result;
			if (GetWoWTickCount() > (m_lastPlayerInfoRequestTick + 5000))
			{
				m_lastPlayerInfoRequestTick = GetWoWTickCount();
				result << (uint8)(0x80);
				result << (uint8)(0x7F);
				m_game.SendPacket(CMSG_DF_GET_SYSTEM_INFO, result, false);
				result.clear();
			}
			if (GetWoWTickCount() > (m_lastPartyInfoRequestTick + 5000))
			{
				m_lastPartyInfoRequestTick = GetWoWTickCount();
				result << (uint8)(0x00);
				result << (uint8)(0x7F);
				m_game.SendPacket(CMSG_DF_GET_SYSTEM_INFO, result, false);
			}*/
			//send CMSG_DF_PROPOSAL_RESPONSE
			SendProposal(info);
		}
		if (Responded)
		{
			if (!Accepted)
				m_game.Log(2, _T("someone diclined the lfg"));
			else
				acceptedCount ++;
		}
	}
	/*m_state = LfgState::LFG_STATE_PROPOSAL;
	if (state == LFG_PROPOSAL_SUCCESS)
		m_state = LfgState::LFG_STATE_DUNGEON;
	else //LFG_PROPOSAL_INITIATING || LFG_PROPOSAL_FAILED
		m_state = LfgState::LFG_STATE_QUEUED;
	m_game.m_action.Unlock(CActionState::_LFG);*/
}
void LfgMgr::SendProposal(ProposalInfo &info)
{
	if (info.ProposalID == -1 || GetWoWTickCount() < (m_nLastProposalCheckTick + 5000))
		return;
	m_nLastProposalCheckTick = GetWoWTickCount();
	ByteBuffer bb;
	bb << info;
	bb.WriteBit(1);//accept
	bb.FlushBits();
	info.ProposalID = -1;
	m_game.SendPacket(CMSG_DF_PROPOSAL_RESPONSE, bb, false);
}
void LfgMgr::OnPlayerReward(OpcodeServer cmd, ByteBuffer &packet)
{
 /*
			packet.ReadUInt32("QueuedSlot"); // unconfirmed order4
			packet.ReadUInt32("ActualSlot"); // unconfirmed order
            packet.ReadInt32("RewardMoney");
            packet.ReadInt32("AddedXP");

            var count = packet.ReadInt32("RewardsCount");
            for (var i = 0; i < count; ++i)
                ReadLFGPlayerRewards(packet, i);*/
}
void LfgMgr::OnRoleCheckUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	uint8 RoleCheckStatus;
	packet >> m_partyIndex >> RoleCheckStatus;
	uint32 JoinSlotsCount, BgQueueIDsCount, ActivityID, MembersCount;
	packet >> JoinSlotsCount >> BgQueueIDsCount >> ActivityID >> MembersCount;
	for (uint32 i = 0; i < JoinSlotsCount; i ++)
	{
		uint32 JoinSlot;
		packet >> JoinSlot;
	}
	uint64 BgQueueID;
	for (uint32 i = 0; i < BgQueueIDsCount; i++)
	{
		packet >> BgQueueID;
	}
	bool IsBeginning = packet.ReadBit();
	bool IsRequeue = packet.ReadBit();
	packet.ResetBits();
	for (uint32 i = 0; i < MembersCount; i ++)
	{
		WoWGUID guid;
		uint32 RolesDesired;
		uint8 Level;
		packet >> guid >> RolesDesired >> Level;
		bool RoleCheckComplete = packet.ReadBit();
		packet.ResetBits();
		if (guid == m_game.GetID() && !RoleCheckComplete && GetWoWTickCount() >(m_nLastRoleCheckTick + 5000))
		{
			m_nLastRoleCheckTick = GetWoWTickCount();
			SetRole();
		}
	}
	//m_game.m_action.Unlock(CActionState::_LFG);
}
void LfgMgr::OnTeleportDenied(OpcodeServer cmd, ByteBuffer &packet)
{
	m_teleportDenied = packet.ReadBits(4);
	packet.ResetBits();
	m_game.m_action.Unlock(CActionState::_CHANGEAREA);
}

/*void LfgMgr::OnPlayerInfo(unsigned short cmd, ByteBuffer &packet)
{
	uint32 current = GetWoWTickCount();
	m_lastPlayerInfoTick = current;
	if (current < (m_lastPartyInfoTick + 2000))
		SendProposal();
}
void LfgMgr::OnPartyInfo(unsigned short cmd, ByteBuffer &packet)
{
	uint32 count;
	packet >> count;
	for (uint32 i = 0; i < count; i++)
	{
		BlackList bl;
		packet >> bl;
	}
	uint32 current = GetWoWTickCount();
	m_lastPartyInfoTick = current;
	if (current < (m_lastPlayerInfoTick + 2000))
		SendProposal();
}*/
