#include "../stdafx.h"
#include "World.h"
#include "../Game.h"

World::World(CGame &game) : m_game(game)
{
	Reset(false);
}


World::~World(void)
{

}
void World::Reset(bool changingarea)
{
	m_requestCooldown = false;
	m_scenarioCompletedState.clear();
	m_scenarioComplete = false;
	m_suspendToken = -1;
	m_ScenarioID = -1;
	m_bStartInitilaRequest = false;
	m_creatingWorld = true;
	m_engageUnits.clear();
	if (!changingarea)
	{
		//m_bAccountCriteria = false;
	}
	//m_firstResumeToken = true;
	//m_newToken = true;
}

void World::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_NEW_WORLD, this, static_cast<MessageFunc>(&World::OnNewWorld));
	game.RegisterMessageHandler(SMSG_LOGIN_VERIFY_WORLD, this, static_cast<MessageFunc>(&World::OnLoginVerifyWorld));
	game.RegisterMessageHandler(SMSG_STAND_STATE_UPDATE, this, static_cast<MessageFunc>(&World::OnStandState));
	game.RegisterMessageHandler(SMSG_LOGOUT_RESPONSE, this, static_cast<MessageFunc>(&World::OnLogout));
	game.RegisterMessageHandler(SMSG_LOGOUT_COMPLETE, this, static_cast<MessageFunc>(&World::OnLogout));
	game.RegisterMessageHandler(SMSG_LOGOUT_CANCEL_ACK, this, static_cast<MessageFunc>(&World::OnLogoutCancel));
	game.RegisterMessageHandler(SMSG_TIME_ADJUSTMENT, this, static_cast<MessageFunc>(&World::OnTimeAdjustment));
	game.RegisterMessageHandler(SMSG_TIME_SYNC_REQUEST, this, static_cast<MessageFunc>(&World::OnTimeSyncReq));
	game.RegisterMessageHandler(SMSG_ALL_ACCOUNT_CRITERIA, this, static_cast<MessageFunc>(&World::OnAllAccountCritieria));
	game.RegisterMessageHandler(SMSG_UPDATE_ACCOUNT_DATA, this, static_cast<MessageFunc>(&World::OnUpdateAccountData));

	game.RegisterMessageHandler(SMSG_TRANSFER_PENDING, this, static_cast<MessageFunc>(&World::OnTranferPending));
	game.RegisterMessageHandler(SMSG_TRANSFER_ABORTED, this, static_cast<MessageFunc>(&World::OnTranferAborted));
	game.RegisterMessageHandler(SMSG_AREA_TRIGGER_DENIED, this, static_cast<MessageFunc>(&World::OnAreaTriggerDenied));

	game.RegisterMessageHandler(SMSG_SUSPEND_TOKEN, this, static_cast<MessageFunc>(&World::OnSuspendToken));
	game.RegisterMessageHandler(SMSG_RESUME_TOKEN, this, static_cast<MessageFunc>(&World::OnResumeToken));
	game.RegisterMessageHandler(SMSG_PLAYED_TIME, this, static_cast<MessageFunc>(&World::OnPlayedTime));
	game.RegisterMessageHandler(SMSG_QUERY_TIME_RESPONSE, this, static_cast<MessageFunc>(&World::OnQueryTime));
	game.RegisterMessageHandler(SMSG_MAIL_QUERY_NEXT_TIME_RESULT, this, static_cast<MessageFunc>(&World::OnQueryNextMailTime));
	game.RegisterMessageHandler(SMSG_INSTANCE_INFO, this, static_cast<MessageFunc>(&World::OnInstanceInfo));
	game.RegisterMessageHandler(SMSG_SPELL_CATEGORY_COOLDOWN, this, static_cast<MessageFunc>(&World::OnSpellCatalogCooldown));
	game.RegisterMessageHandler(SMSG_REQUEST_PVP_REWARDS_RESPONSE, this, static_cast<MessageFunc>(&World::OnPvpRewards));//3.4.2 CMSG_REQUEST_CATEGORY_COOLDOWNS not working ,use this to replace it

	game.RegisterMessageHandler(SMSG_INSTANCE_RESET, this, static_cast<MessageFunc>(&World::OnResetInstance));
	game.RegisterMessageHandler(SMSG_INSTANCE_RESET_FAILED, this, static_cast<MessageFunc>(&World::OnResetInstance));
	//about hearth stone
	game.RegisterMessageHandler(SMSG_BIND_POINT_UPDATE, this, static_cast<MessageFunc>(&World::OnBindPointUpdate));
	//game.RegisterMessageHandler(SMSG_BINDER_CONFIRM, this, static_cast<MessageFunc>(&World::OnBindConfirm));
	//scenario
	game.RegisterMessageHandler(SMSG_SCENARIO_STATE, this, static_cast<MessageFunc>(&World::OnScenarioState));
	game.RegisterMessageHandler(SMSG_SCENARIO_PROGRESS_UPDATE, this, static_cast<MessageFunc>(&World::OnScenarioUpdate));
	game.RegisterMessageHandler(SMSG_SCENARIO_COMPLETED, this, static_cast<MessageFunc>(&World::OnScenarioComplete));

	game.RegisterMessageHandler(SMSG_INSTANCE_ENCOUNTER_ENGAGE_UNIT, this, static_cast<MessageFunc>(&World::OnInstanceEncounterEngageUnit));
	game.RegisterMessageHandler(SMSG_INSTANCE_ENCOUNTER_DISENGAGE_UNIT, this, static_cast<MessageFunc>(&World::OnInstanceEncounterDisengageUnit));
}


void World::CancelLogout()
{
	ByteBuffer packet;
	m_game.SendPacket(CMSG_LOGOUT_CANCEL, packet);
}

uint32 World::Logout()
{
	uint32 response = -3;
	int count = 0;
	while (count ++ < 3)
	{
		ByteBuffer packet;
		packet.WriteBit(0);//IdleLogout
		packet.FlushBits();
		m_game.m_action.Reset(CActionState::_LOGOUT);
		m_game.SendPacket(CMSG_LOGOUT_REQUEST, packet);
		BOOL result = m_game.m_action.Lock();
		if (!result)
			return -1;
		response = m_game.m_action.m_nMagic;
		if (response == 0)
		{
			m_game.m_action.Reset(CActionState::_LOGOUT);
			if (m_game.m_action.Lock(25000))
			{
				if (m_game.m_action.m_nMagic == SMSG_LOGOUT_COMPLETE)
					return 0;
				else
				{
					WoWGUID attackingme;
					const WorldPosition &pos = m_game.m_player.GetPosition();
					if (m_game.m_object.GetClosestMonster(NULL, NULL, pos, 10000, -1, -1, &m_game.GetID(), 1, true, &attackingme, NULL))
					{
						m_game.Log(2, _T("While we logout, we found there're some monsters attacking us..."));
						m_game.Attack(attackingme, NULL, TRUE);
						continue;
					}
					m_game.Log(2, _T("Logout canceled, unknown reason!"));
					return -3;
				}
			}
			else
			{
				//prevent ban
				m_game.m_action.m_nState |= CActionState::STATE_END;
				m_game.Log(2, _T("Logout timeout, this account will be banned?"));
				return -1;
			}
		}
		else if (response == 1)//in combat
		{
			if (!m_game.IsInCombat())
				m_game.Log(2, _T("cant logout but we also not in combat, are there some other problems?"));
			WoWGUID attackingme;
			const WorldPosition &pos = m_game.m_player.GetPosition();
			bool other = false;
			while (m_game.m_object.GetClosestMonster(NULL, NULL, pos, 10000, -1, -1, &m_game.GetID(), 1, true, &attackingme, NULL))
			{
				other = true;
				if (m_game.IsGameEnd())
					return response;
				m_game.Log(3, _T("Logout:found other monsters attacking me, clear them..."));
				m_game.m_player.RunTo(attackingme, false, 3.f, true, false, !m_game.m_player.m_protectOther, false, false);
				m_game.m_player.Attack(attackingme, true, 3.f);
			}
			if (!other)
			{
				uint32 start = GetWoWTickCount();
				while (m_game.IsInCombat() && !m_game.IsGameEnd())
				{
					m_game.Log(2, _T("Waiting for out of combat!"));
					Sleep(2000);
					if ((GetWoWTickCount() - start) > 30000)
						break;
				}
			}
		}
		else if (response == 3)//jumping
		{
			m_game.Log(2, _T("we are in jumping state while we wanna logout?"));
			m_game.m_player.FallLand();
		}
		else
			break;
		Sleep(2000);
	}
	return response;
}
int World::ResetInstances()
{
	ByteBuffer packet;
	m_game.m_action.Reset(CActionState::_RESETINSTANCES);
	m_game.SendPacket(CMSG_RESET_INSTANCES, packet, FALSE);
	if (m_game.m_action.Lock() && m_game.m_action.m_nMagic == SMSG_INSTANCE_RESET)
		return 0;
	return 2;
}
void World::AreaTrigger(uint32 area, bool enter)
{
	ByteBuffer packet;
	packet << area;
	packet.WriteBit(enter);//enter
	packet.WriteBit(1);//from client
	packet.FlushBits();
	m_game.SendPacket(CMSG_AREA_TRIGGER, packet);
}

int World::ChangeArea(uint32 area, bool corpse)
{
	ByteBuffer packet;
	packet << area;
	packet.WriteBit(1);//enter
	packet.WriteBit(1);//from client
	packet.FlushBits();
	m_game.m_action.Reset(corpse ? CActionState::_CORPSE_CHANGEAREA : CActionState::_CHANGEAREA, area);
	m_game.SendPacket(CMSG_AREA_TRIGGER, packet);
	//let server switch work fine
	return (m_game.m_action.Lock(20000) && m_game.m_action.m_nMagic == 0) ? 0 : 2;
}
void World::SetHome(WoWGUID &npc)
{
	ByteBuffer packet;
	packet << npc;
	m_game.m_action.Reset(CActionState::_SETHOME);
	m_game.SendPacket(CMSG_BINDER_ACTIVATE, packet);
}
bool World::IsInEngageUnit()
{
	m_game.Lock();
	bool result = m_engageUnits.size() > 0;
	m_game.Unlock();
	return result;
}
void World::OnNewWorld(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 mapid, reason;
	float x, y, z, o;
	float MovementOffsetX, MovementOffsetY, MovementOffsetZ;
	packet >> mapid >> x >> y >> z >> o >> reason;
	packet >> MovementOffsetX >> MovementOffsetY >> MovementOffsetZ;
	//m_player.SetPosition(x, y, z, o);
	m_mapid = mapid;
	m_game.m_map.Update(x, y, mapid);

	ByteBuffer result;
	if (m_game.m_nMinTimeSeq != -1)
	{
		//result << m_game.m_nMinTimeSeq;
		//m_game.SendPacket(CMSG_DISCARDED_TIME_SYNC_ACKS, result, true);
	}
	result.clear();
	//m_game.SendPacket(CMSG_CANCEL_TRADE, result, true);
	//m_game.SendPacket(CMSG_CANCEL_TRADE, result, true);
	if (!m_game.m_player.m_groupMgr.GetLFGroup().id.IsEmpty())
	{
		Group &group = m_game.m_player.m_groupMgr.GetLFGroup();
		/*m_game.Lock();
		for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
		{
			if (i->guid == m_game.GetID())
				continue;
			result.clear();
			result << (uint8)0x7F;
			result << i->guid;
			//if (m_game.m_action.m_type == CActionState::_CHANGEAREA)
			//	m_game.m_action.m_type = CActionState::_CHANGEAREA_REQUEST_LFG_MEMBERSTATE;
			m_game.SendPacket(CMSG_REQUEST_PARTY_MEMBER_STATS, result, false);
		}
		m_game.Unlock();
		//if (group.members.size() > 1)
		//	return;*/
	}
	_OnNewWorld();
}
void World::_OnNewWorld()
{
	/*
	* classic 1.13 add
	*/
	if (m_game.m_action.m_type == CActionState::_CHANGEAREA
		//|| m_game.m_action.m_type == CActionState::_PICKUPCORPSE
		|| m_game.m_action.m_type == CActionState::_RELEASESPIRIT
		|| m_game.m_action.m_type == CActionState::_RELEASESPIRIT2
		|| m_game.m_action.m_type == CActionState::_CORPSE_CHANGEAREA
		|| m_game.m_action.m_type == CActionState::_USE_HOMESTONE)
	{
		m_game.Reset(true, false);
		ByteBuffer result;
		m_game.SendPacket(CMSG_WORLD_PORT_RESPONSE, result, FALSE);
		m_bStartInitilaRequest = false;
		m_game.m_player.m_movement.OnNewWorld(m_bStartInitilaRequest);
	}
	m_game.m_action.Unlock(CActionState::_LOGOUT, SMSG_NEW_WORLD);


	m_game.Log(3, _T("OnNewWorld, ActionType is %x"), m_game.m_action.m_type);
	
	//sometimes if we in one dungeon but not in the group, we will be teleported the closest graveyard,so...
	//m_game.m_action.m_nState |= CActionState::STATE_PENDING;
	//stop running and preventing it
	m_game.m_player.m_movement.OnNewWorld(m_bStartInitilaRequest);
	m_game.m_action.Unlock(CActionState::_RUN, SMSG_NEW_WORLD);
	m_game.m_action.Unlock(CActionState::_CORPSERUN, SMSG_NEW_WORLD);

	if (m_game.m_action.m_type == CActionState::_RELEASESPIRIT && m_game.GetHealth() == 1)
	{
		m_game.m_action.Unlock(CActionState::_RELEASESPIRIT, 0, CActionState::_RELEASESPIRIT2);
	}
	//reset all data now
	/*m_game.Reset(true,
		m_game.m_action.m_type != CActionState::_CHANGEAREA
		&& m_game.m_action.m_type != CActionState::_PICKUPCORPSE
		&& m_game.m_action.m_type != CActionState::_RELEASESPIRIT
		&& m_game.m_action.m_type != CActionState::_RELEASESPIRIT2
		&& m_game.m_action.m_type != CActionState::_CORPSE_CHANGEAREA);*///_PICKUPCORPSE was changed in CMovement::OnAckMessage before this.

	//if (m_game.GetLFGroup().leader == m_game.GetID())
	//	m_game.m_player.m_groupMgr.RefreshGroupInformation();
}


void World::OnLoginVerifyWorld(OpcodeServer cmd, ByteBuffer &packet)
{
    uint32 mapid, reason;
    float x,y,z,o;
    //packet >> mapid >> x >> y >> z >> o;
	packet >> mapid >> x >> y >> z >> o >> reason;
	//m_player.SetPosition(x, y, z, o);
	m_mapid = mapid;
	//m_game.m_action.m_nState = CActionState::STATE_NORMAL;
	m_game.Lock();
	m_game.m_map.Update(x, y, mapid);
	m_game.Unlock();
	_OnNewWorld();
	/*
	ByteBuffer bb;
	bb << m_game.GetID() << (uint8)0x0;
	m_game.SendPacket(CMSG_REQUEST_ACCOUNT_DATA, bb, false);
	bb.clear();
	bb << m_game.GetID() << (uint8)0x20;
	m_game.SendPacket(CMSG_REQUEST_ACCOUNT_DATA, bb, false);
	bb.clear();
	bb << m_game.GetID() << (uint8)0x40;
	m_game.SendPacket(CMSG_REQUEST_ACCOUNT_DATA, bb, false);
	bb.clear();
	bb << m_game.GetID() << (uint8)0x80;
	m_game.SendPacket(CMSG_REQUEST_ACCOUNT_DATA, bb, false);
	bb.clear();
	bb << m_game.GetID() << (uint8)0xE0;
	m_game.SendPacket(CMSG_REQUEST_ACCOUNT_DATA, bb, false);*/
}

void World::OnTranferPending(OpcodeServer cmd, ByteBuffer& packet)
{
	m_game.m_action.m_nState |= CActionState::STATE_PENDING;

	uint32 mapid;
	packet >> mapid;
	WorldPosition OldMapPosition;
	packet >> OldMapPosition.x >> OldMapPosition.y >> OldMapPosition.z;

	bool hasShipTransferPending = packet.ReadBit();
	bool hasTransferSpell = packet.ReadBit();
	packet.ResetBits();
	if (hasShipTransferPending)
	{
		uint32 entry, OriginMapID;
		packet >> entry >> OriginMapID;
	}
	if (hasTransferSpell)
	{
		uint32 TransferSpellID;
		packet >> TransferSpellID;
	}

	/*
	ByteBuffer result;
	result << (uint8)0x01;
	m_game.SendPacket(CMSG_REQUEST_PARTY_JOIN_UPDATES, result, false);
	result.clear();
	result << mapid;
	result.WriteBit(1);
	result.FlushBits();
	m_game.SendPacket(CMSG_LOADING_SCREEN_NOTIFY, result, false);

	if (m_game.m_nMinTimeSeq != -1 && m_game.m_action.IsPending())
	{
		result.clear();
		result << m_game.m_nMinTimeSeq;
		m_game.SendPacket(CMSG_DISCARDED_TIME_SYNC_ACKS, result, true);
	}


	if (m_suspendToken != -1)
	{
		ByteBuffer result;
		result << m_suspendToken;
		m_suspendToken = -1;
		m_game.SendPacket(CMSG_SUSPEND_TOKEN_RESPONSE, result);//
	}
	*/
}
void World::OnTranferAborted(OpcodeServer cmd, ByteBuffer& packet)
{
	m_game.m_action.m_nState &= ~CActionState::STATE_PENDING;
	uint32 mapid, MapDifficultyXConditionID;
	packet >> mapid;
	uint8 Arg, reason;
	packet >> Arg >> MapDifficultyXConditionID;
	reason = packet.ReadBits(5);
	//maybe one more byte
	if (m_game.m_action.m_type == CActionState::_CORPSE_CHANGEAREA)
		m_game.m_action.m_type = CActionState::_PICKUPCORPSE;
	else
		m_game.m_action.Unlock(CActionState::_CHANGEAREA, reason);
}

void World::OnAreaTriggerDenied(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 id;
	packet >> id;
	bool enter = packet.ReadBit();
	packet.ResetBits();

	if ((m_game.m_action.m_type == CActionState::_PICKUPCORPSE || m_game.m_action.m_type ==  CActionState::_CHANGEAREA) && m_game.m_action.m_nMagic == id)
		m_game.m_action.Unlock(m_game.m_action.m_type, SMSG_AREA_TRIGGER_DENIED);
}

void World::OnResetInstance(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 reason, mapid;
	packet >> mapid;
	if (cmd == SMSG_INSTANCE_RESET_FAILED)
		reason = packet.ReadBits(2);
	m_game.m_action.Unlock(CActionState::_RESETINSTANCES, cmd);
}

void World::OnTimeAdjustment(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 seq;
	float scale;
	packet >> seq >> scale;
	m_game.Log(2, _T("time adjustment scale:%f"), scale);
	//result << m_game.m_nMinTimeSeq << 
	m_game.Lock();
	m_game.m_nMinTimeSeq = seq;
	m_game.m_player.m_movement.OnAckMessage(cmd, seq, 0.f, *(uint32 *)&scale);
	m_game.Unlock();
}

void World::OnTimeSyncReq(OpcodeServer cmd, ByteBuffer& packet)
{
 	uint32 nTimeSyncIndex;
	packet >> nTimeSyncIndex;
	m_game.Lock();
	if (m_game.m_nMinTimeSeq != -1)//not the first time_seq
	{
		if (m_game.m_nMinTimeSeq + 1 != nTimeSyncIndex)
		{
			//ByteBuffer packet;
			//packet << m_game.m_nMinTimeSeq;//from index
			//m_game.SendPacket(CMSG_DISCARDED_TIME_SYNC_ACKS, packet);
		}
	}
	/*
	Fixed: when player is moving ,the movement tick  may be less than sync time, but the movement packet sent out after the sync packet.
	if player is moving,just after one movement packet out, and then do sync packet.
	*/
	//if (m_bAccountCriteria)
		m_game.m_player.m_movement.OnAckMessage(cmd, nTimeSyncIndex, 0.f);
	//else
	//	m_game.m_player.m_movement.m_ackMessages.push_back(AckMessage(cmd, nTimeSyncIndex, 0.f));

	m_game.Unlock();
}
void World::OnAllAccountCritieria(OpcodeServer cmd, ByteBuffer& packet)
{
	/*m_game.Lock();
	if (!m_bAccountCriteria)
	{
		m_bAccountCriteria = true;
		m_game.m_player.m_movement.m_mi.time = GetWoWTickCount();
		m_game.m_player.m_movement.SendPendingAckMessages();
	}
	m_game.Unlock();*/
}
void World::OnUpdateAccountData(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID guid;
	uint32 time, decompCount;
	uint8 type;
	packet >> guid >> time >> decompCount;
	type = packet.ReadBits(3);
	uint32 CompressedSize;
	packet >> CompressedSize;
	//compressed data

}
void World::OnInitialUpdate()
{
	m_creatingWorld = true;
	if (!m_bStartInitilaRequest)
	{
		//if (m_suspendToken != -1 || m_firstResumeToken || !m_newToken)//otherwise we will send queryplayedtime msg after receive suspend token
		{
			if (!m_bStartInitilaRequest)
			{
				m_bStartInitilaRequest = true;
				QueryPlayedTime();
				/*if (m_ScenarioID != -1)
				{
						ByteBuffer result;
					result << (uint32)0xFFFFFE72;
					result << (uint16)0;
					m_game.SendPacket(CMSG_QUERY_QUEST_INFO, result);
				}*/
			}
		}
	}
	else 
	{
		//m_game.m_action.m_nState &= ~CActionState::STATE_PENDING;
		//m_game.m_player.m_movement.AllowMove(1);
		if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE && m_game.m_action.IsPending())
			m_game.m_world.OnTaxiPendigUpdated();

	}
}
void World::OnAreaChanged()
{
	m_game.m_action.m_nState &= ~CActionState::STATE_PENDING;
	m_game.m_player.m_movement.AllowMove(1);
	m_game.m_action.Unlock(CActionState::_CHANGEAREA_BY_RUN);
	m_game.m_action.Unlock(CActionState::_USE_HOMESTONE);
}
void World::OnTaxiPendigUpdated()
{
	m_game.m_action.m_nState &= ~CActionState::STATE_PENDING;
	m_game.m_player.m_movement.OnTaxiPendigUpdated();
	if (m_game.m_taxi.taxiNpc.IsCreature())
	{
		//keep game alive???
		//ByteBuffer packet;
		//m_game.SendPacket(CMSG_REQUEST_RAID_INFO, packet, false);
		//packet << m_game.m_taxi.taxiNpc;
		//m_game.SendPacket(CMSG_TAXI_NODE_STATUS_QUERY, packet);
	}
}

void World::OnSuspendToken(OpcodeServer cmd, ByteBuffer& packet)
{
	packet >> m_suspendToken;
	bool bit1 = packet.ReadBit();
	bool bit2 = packet.ReadBit();
	//SuspendThread(m_game.m_hClientThread);
	/*if (m_game.m_action.IsPending() && bit1 && bit2)
	{
		if (m_suspendToken != -1)
		{
			ByteBuffer result;
			result << m_suspendToken;
			m_game.SendPacket(CMSG_SUSPEND_TOKEN_RESPONSE, result);//
		}
		m_suspendToken = sequence;
		if (!m_bStartInitilaRequest && m_game.m_object.Find(m_game.GetID()))
		{
			m_bStartInitilaRequest = true;
			QueryPlayedTime();
		}
	}
	else*/
	{
		//waiting for transe pending message
		//if (m_game.m_lfg.GetState() == LFG_UPDATETYPE_GROUP_FOUND && !(m_game.m_action.m_nState & CActionState::STATE_PENDING))
		//	return;
		ByteBuffer result;
		result << m_suspendToken;
		m_suspendToken = -1;
		m_game.SendPacket(CMSG_SUSPEND_TOKEN_RESPONSE, result);//
	}
}
void World::OnResumeToken(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 sequence;
	packet >> sequence;
	bool bit1 = packet.ReadBit();
	bool bit2 = packet.ReadBit();
	/*if (m_firstResumeToken)
	{
		m_firstResumeToken = false;
		m_newToken = bit1;
		if (!m_newToken && m_game.m_object.Find(m_game.GetID()) && !m_bStartInitilaRequest)
		{
			m_bStartInitilaRequest = true;
			QueryPlayedTime();
		}
	}*/
	//ResumeThread(m_game.m_hClientThread);
}
void World::QueryPlayedTime()
{
	ByteBuffer result;
	result.WriteBit(0);//TriggerScriptEvent
	result.FlushBits();
	m_game.SendPacket(CMSG_REQUEST_PLAYED_TIME, result);
}
void World::OnPlayedTime(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 total, level;
	bool trigger;
	packet >> total >> level;
	trigger = packet.ReadBit();
	if (!trigger)
	{
		//lots of queries here, we only apply some
		m_game.m_player.m_movement.ActiveMover();
		if (m_game.m_player.m_bJustCreated)
		{
			//ByteBuffer result;
			//m_game.SendPacket(CMSG_COMPLETE_CINEMATIC, result);
			//m_game.SendPacket(CMSG_CONVERSATION_LINE_STARTED, result);
		}

		ByteBuffer result;
		m_game.SendPacket(CMSG_QUERY_TIME, result);//
	
		//voice session enable is promoted to here from (0x80 code),wanna forsee the party_update message
		result.clear();
		result << (uint8)0;
		//m_game.SendPacket(CMSG_VOICE_SESSION_ENABLE, result, false);


		//ByteBuffer result;
		//client need SMSG_LFG_UPDATE_STATUS to check the dungeon state(finish or not)
		result.clear();
		//m_game.SendPacket(CMSG_DF_GET_JOIN_STATUS, result, false);//SMSG_LFG_UPDATE_STATUS
		m_game.SendPacket(CMSG_LFG_LIST_GET_STATUS, result, false);

	}
	else
	{
		ByteBuffer result;
		m_requestCooldown = true;
		//m_game.SendPacket(CMSG_REQUEST_CATEGORY_COOLDOWNS, result);//3.4.2 not know the real opcode
		m_requestCooldown = false;
		m_game.SendPacket(CMSG_REQUEST_PVP_REWARDS, result);

		//result.clear();
		//result << (uint32)0;
		//m_game.SendPacket(CMSG_GUILD_SET_ACHIEVEMENT_TRACKING, result, false);
	}
}
void World::OnQueryTime(OpcodeServer cmd, ByteBuffer& packet)
{
	uint64 currentTime;// , timeoutRequest;
	packet >> currentTime;// >> timeoutRequest;
	ByteBuffer result;
	m_game.SendPacket(CMSG_QUERY_NEXT_MAIL_TIME, result);
}
void World::OnQueryNextMailTime(OpcodeServer cmd, ByteBuffer& packet)
{	
	ByteBuffer result;
	m_game.SendPacket(CMSG_REQUEST_RAID_INFO, result, false);
	//result << (uint32)0x08B02 << (uint16)0;
	//m_game.SendPacket(CMSG_QUERY_QUEST_INFO, result);

	//m_game.m_player.m_groupMgr.SendGroupInfoRequests();
}
void World::OnInstanceInfo(OpcodeServer cmd, ByteBuffer& packet)
{	
	//when we on the taxi, we use this packet to try keep alive
	//if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE)
	//	return;
	ByteBuffer result;
	result.WriteBit(1);//TriggerScriptEvent
	result.FlushBits();
	m_game.SendPacket(CMSG_REQUEST_PLAYED_TIME, result);
}

void World::OnSpellCatalogCooldown(OpcodeServer cmd, ByteBuffer& packet)
{
	if (m_requestCooldown)
	{
		m_requestCooldown = false;
		/*if (m_suspendToken != -1)
		{
			ByteBuffer result;
			result << m_suspendToken;
			m_game.SendPacket(CMSG_SUSPEND_TOKEN_RESPONSE, result);//
			m_suspendToken = -1;
		}*/
		/*ByteBuffer result;
		result << m_game.GetMapID();
		result.WriteBit(0);
		result.FlushBits();
		m_game.SendPacket(CMSG_LOADING_SCREEN_NOTIFY, result, false);
		result.clear();
		result << (uint8)0x00;
		m_game.SendPacket(CMSG_REQUEST_PARTY_JOIN_UPDATES, result, false);
		*/

		m_game.StartClient();
	}
	m_game.m_player.m_spellMgr.OnSpellCatalogCooldown(cmd, packet);
}
void World::OnPvpRewards(OpcodeServer cmd, ByteBuffer& packet)
{
	if (m_game.m_player.m_movement.m_mi.transport.guid.IsEmpty())
	{
		m_creatingWorld = false;
		m_game.StartClient();
	}
	else
		m_game.m_action.Unlock(CActionState::_CHANGEAREA);

	//if on transport, let client do this
}
void World::OnLogout(OpcodeServer cmd, ByteBuffer& packet)
{
	if (cmd == SMSG_LOGOUT_COMPLETE)
	{
		//WoWGUID guid = ReadPackedGuid(packet);
		//data is not necessary
		m_game.m_action.Unlock(CActionState::_LOGOUT, SMSG_LOGOUT_COMPLETE);
	}
	else if (cmd == SMSG_LOGOUT_RESPONSE)
	{
		uint32 reason;
		bool instantLogout;
		packet >> reason;
		instantLogout = packet.ReadBit();
		m_game.m_action.Unlock(CActionState::_LOGOUT, reason);
		if (reason != 0)
			m_game.Log(1, _T("Logout failed!"));
	}
}
void World::OnLogoutCancel(OpcodeServer cmd, ByteBuffer& packet)
{
	m_game.m_action.Unlock(CActionState::_LOGOUT, SMSG_LOGOUT_CANCEL_ACK);
}

void World::OnStandState(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 AnimKitID;
	packet >> AnimKitID >> m_standState;
	if (m_standState == UNIT_STAND_STATE_STAND && m_game.m_action.m_type == CActionState::_LOGOUT && m_game.m_player.IsDead() != 1)
	{
		WoWGUID attackingme;
		const WorldPosition &pos = m_game.m_player.GetPosition();
		if (m_game.m_object.GetClosestMonster(NULL, NULL, pos, 10000, -1, -1, &m_game.GetID(), 1, true, &attackingme, NULL))
		{
			ByteBuffer pp;
			m_game.SendPacket(CMSG_LOGOUT_CANCEL, pp);
		}
	}
	else if (m_standState == UNIT_STAND_STATE_STAND)
		m_game.m_action.Unlock(CActionState::_WAITING_STAND);
}

void World::OnBindPointUpdate(OpcodeServer cmd, ByteBuffer& packet)
{
	packet >> m_home.x >> m_home.y >> m_home.z >> m_home.map >> m_home.area;
	m_game.m_action.Unlock(CActionState::_SETHOME);
}
void World::OnBindConfirm(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID guid;
	packet >> guid;
	SetHome(guid);
}

void World::OnScenarioState(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 CurrentStep, DifficultyID, WaveCurrent, WaveMax, TimerDuration, CriteriaProgressCount, BonusObjectiveDataCount, PickedStepsCount, SpellsCount;
	packet >> m_ScenarioID >> CurrentStep >> DifficultyID >> WaveCurrent >> WaveMax >> TimerDuration >> CriteriaProgressCount >> BonusObjectiveDataCount >> PickedStepsCount >> SpellsCount;
	for (uint32 i = 0; i < PickedStepsCount; ++i)
	{
		uint32 pickedSteps;
		packet >> pickedSteps;
	}
	m_scenarioComplete = packet.ReadBit();
	packet.ResetBits();

	for (uint32 i = 0; i < CriteriaProgressCount; i ++)
	{
		OnScenarioUpdate(cmd, packet);
	}
	for (uint32 i = 0; i < BonusObjectiveDataCount; i ++)
	{
		uint32 BonusObjectiveID;
		packet >> BonusObjectiveID;
		bool ObjectiveComplete = packet.ReadBit();
		packet.ResetBits();
	}
	for (uint32 i = 0; i < SpellsCount; ++i)
	{
		uint32 SpellID;
		packet >> SpellID;
		bool Usable = packet.ReadBit();
		packet.ResetBits();
	}
	/*if (CurrentStep == 0 && WaveCurrent == 0)
	{
		list<uint32> MissingScenarioPOITreeIDs;
		MissingScenarioPOITreeIDs.push_back(0x09049);
		MissingScenarioPOITreeIDs.push_back(0x0904A);
		MissingScenarioPOITreeIDs.push_back(0x0904B);
		MissingScenarioPOITreeIDs.push_back(0x0904C);
		MissingScenarioPOITreeIDs.push_back(0x0904D);
		ByteBuffer result;
		result << (uint32)MissingScenarioPOITreeIDs.size();
		for (list<uint32>::iterator i = MissingScenarioPOITreeIDs.begin(); i != MissingScenarioPOITreeIDs.end(); i++)
			result << (*i);
		m_game.SendPacket(CMSG_QUERY_SCENARIO_POI, result, false);
	}*/
}
void World::OnScenarioUpdate(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 Id, packedDate, TimeFromStart, TimeFromCreate;
	uint64 Quantity;
	packet >> Id >> Quantity;
	WoWGUID player;
	packet >> player;
	packet >> packedDate >> TimeFromStart >> TimeFromCreate;
	uint32 Flags = packet.ReadBits(4);
	bool hasRafAcceptanceID = packet.ReadBit();
	packet.ResetBits();
	m_scenarioCompletedState[Id] = Id;
	uint64 RafAcceptanceID;
	if (hasRafAcceptanceID)
		packet >> RafAcceptanceID;
}
void World::OnScenarioComplete(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 ScenarioId;
	packet >> ScenarioId;
	m_scenarioComplete = true;
}

void World::OnInstanceEncounterEngageUnit(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID unit;
	uint8 TargetFramePriority;
	packet >> unit >> TargetFramePriority;
	m_game.Lock();
	m_engageUnits[unit] = 0;
	m_game.Unlock();
}
void World::OnInstanceEncounterDisengageUnit(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID unit;
	packet >> unit;
	m_game.Lock();
	m_engageUnits.erase(unit);
	m_game.Unlock();
}
