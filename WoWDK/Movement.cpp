#include "Movement.h"
#include "Game.h"
#include "Player.h"
#include "Path/PathGenerator.h"
#include "Path/StepPathGenerator.h"
#include "Path/FleePathGenerator.h"
#include "Path/SafePathGenerator.h"
#include "Path/Detour/DetourCommon.h"
#include "Path/VMap/IVMapManager.h"
#include "Path/VMap/VMapFactory.h"
#include "Fight.h"
#include <G3D/Ray.h>
#include <G3D/Vector3.h>

//move piece should be 500 1000 or any number less than 500
#define MOVE_TIME_PIECE 500
#define MAX_MOVE_TIME_PIECE 500 
#define SWIM_TIME_PIECE 200

#define MOVE_SPLIT_TICKS 700
#define MOVE_COMPLEX_TIME_PIECE 100
#define HEIGHT_TO_HIGH 2.5f
#define HEIGHT_START_FALLING 1.8f
#define HEIGHT_NEED_JUMP 0.8f
#define HEIGHT_CANT_PASS 1.7f
#define TERRAIN_ACCURACY 2

#define MIN_KITE_HEALTH 35

/*
MapBuilder.cpp configuration
        config.walkableSlopeAngle = m_maxWalkableAngle 50,this parameter from main function
        config.walkableRadius = m_bigBaseUnit ? 3 : 6;
        config.borderSize = config.walkableRadius + 3;
        config.walkableHeight = m_bigBaseUnit ? 6 : 3;
        // a value >= 3|6 allows npcs to walk over some fences
        // a value >= 4|8 allows npcs to walk over all fences
        config.walkableClimb = m_bigBaseUnit ? 6 : 3;

DetourNavMeshQuery.cpp
			// If the node is visited the first time, calculate node position.
	comment this line	==>	//if (neighbourNode->flags == 0) @line 1027
			//every time update the real pos


*/

MovementInfo::MovementInfo(CGame &game, WorldPosition *pp) : m_game(game), flags(0), flags2(0), time(0), pitch(0.0f), splineId(0), splineElevation(0.0f), pos(pp)//, force_write_jump_info(0)
{
	//pos.Reset();
	transport.Reset();
	jump.Reset();
}

CMovement::CMovement(CGame &game) : m_game(game), m_mi(m_game, 0), m_lastActiveRequest(0)
{
}


CMovement::~CMovement(void)
{
}

void CMovement::Reset()
{
	m_startFallTime = 0;
	m_lastActiveRequest = 0;
	m_allowmove = 0xFF;
	m_lostcontrolOnStart = false;
	m_stepMode = false;
	m_backward = false;
	m_heightStatus = HEIGHT_STATUS_UNKNONW;
	m_mi.Reset();
	m_ackMessages.clear();
	m_enterAreaTriggers.clear();
}

inline bool HasMessage(list<AckMessage> &msgs, uint16 msg)
{
	for (list<AckMessage>::iterator i = msgs.begin(); i != msgs.end(); i ++)
	{
		if (i->message == msg)
			return true;
	}
	return false;
}
inline uint16 CMovement::HasBreakMessage()
{
	for (list<AckMessage>::iterator i = m_ackMessages.begin(); i != m_ackMessages.end(); i++)
	{
		if (IsBreakMessage(i->message))
			return i->message;
	}
	return 0;
}
bool CMovement::IsBreakMessage(uint16 message)
{
	return (message == SMSG_MOVE_ROOT || message == SMSG_MOVE_TELEPORT || message == SMSG_MOVE_KNOCK_BACK/* || message == SMSG_MOVE_SET_RUN_SPEED */ || message == SMSG_ON_MONSTER_MOVE);
}
void CMovement::OnDismount()
{
	if (!m_game.m_action.IsPending() && !(m_mi.flags & MOVEMENTFLAG_FORWARD) && !(m_mi.flags & MOVEMENTFLAG_BACKWARD))
		SendPendingAckMessages();
}

void CMovement::OnAckMessage(uint16 message, uint32 index, float speed, uint32 value1, uint32 value2, uint32 value3, uint32 value4)
{
	uint32 before = m_mi.time;
	m_game.Lock();
	if (m_game.m_action.IsPending())
	{
		m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
		if (message == SMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT
			&& !m_game.m_world.m_creatingWorld)
		{
			m_mi.time = GetWoWTickCount();
			SendPendingAckMessages();
		}
	}
	else if ((m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD))
	{
		if (message == SMSG_TIME_SYNC_REQUEST && m_mi.time > before)
		{
			SendPendingAckMessages();
			SendAckMessage(message, index, speed, value1, value2, value3, value4);
			m_game.Unlock();
			return;
		}
		m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
		if (IsBreakMessage(message))
		{
			m_game.Log(5, _T("break current run!"));
			m_game.m_action.Unlock(CActionState::_RUN, message);
		}
	}
	else if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE && message != SMSG_TIME_SYNC_REQUEST && message != SMSG_TIME_ADJUSTMENT)
	{
		if (message == SMSG_CONTROL_UPDATE && index == 1)
		{
			//add to head
			m_ackMessages.push_front(AckMessage(message, index, speed, value1, value2, value3, value4));
		}
		else if (message == SMSG_MOVE_TELEPORT)
		{
			m_lastActiveRequest = 0;
			m_mi.time = GetWoWTickCount();
			SendPendingAckMessages();//for dismount
			SendAckMessage(message, index, speed, value1, value2, value3, value4);
		}
		else
			m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
	}
	else if (m_game.m_action.m_type == CActionState::_RELEASESPIRIT
		/*|| m_game.m_action.m_type == CActionState::_PICKUPCORPSE*/)
	{
		if (message == SMSG_MOVE_TELEPORT)
		{
			m_mi.time = GetWoWTickCount();
			SendPendingAckMessages();//for dismount
			SendAckMessage(message, index, speed, value1, value2, value3, value4);
			//the pending message are send out while @OnDeathStateUpdate
			if (m_game.GetHealth() == 1)
			{
				m_game.m_action.Unlock(CActionState::_RELEASESPIRIT);
			}
		}
		else
			m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
	}
	else if (HasMessage(m_ackMessages, SMSG_MOVE_SET_COLLISION_HEIGHT))
	{
		if (HasMessage(m_ackMessages, SMSG_MOVE_SET_CAN_FLY))
		{
			if (message == SMSG_MOVE_SET_FLIGHT_SPEED && HasMessage(m_ackMessages, SMSG_MOVE_SET_FLIGHT_SPEED))
			{
				m_mi.time = GetWoWTickCount();
				SendPendingAckMessages();
				SendAckMessage(message, index, speed, value1, value2, value3, value4);
			}
			else
				m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
		}
		else if (message == SMSG_MOVE_SET_RUN_SPEED && HasMessage(m_ackMessages, SMSG_MOVE_SET_RUN_SPEED))
		{
			m_mi.time = GetWoWTickCount();
			SendPendingAckMessages();
			SendAckMessage(message, index, speed, value1, value2, value3, value4);
		}
		else if (message == SMSG_MOVE_UNROOT)
		{
			m_mi.time = GetWoWTickCount();
			SendPendingAckMessages();
			SendAckMessage(message, index, speed, value1, value2, value3, value4);
		}
		else
			m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
	}
	else if (message == SMSG_MOVE_ENABLE_TRANSITION_BETWEEN_SWIM_AND_FLY || message == SMSG_MOVE_SET_VEHICLE_REC_ID || message == SMSG_MOVE_SET_COLLISION_HEIGHT) 
	{
		if ((message == SMSG_MOVE_SET_COLLISION_HEIGHT && value2 == 0) || message == SMSG_MOVE_ENABLE_TRANSITION_BETWEEN_SWIM_AND_FLY)
		{
			m_mi.time = GetWoWTickCount();
			SendPendingAckMessages();//for dismount
			SendAckMessage(message, index, speed, value1, value2, value3, value4);
		}
		else
			m_ackMessages.push_back(AckMessage(message, index, speed, value1, value2, value3, value4));
	}
	else
	{
		m_mi.time = GetWoWTickCount();
		if (m_ackMessages.size() > 0)
			m_game.Log(5, _T("pending ack message size is %d"), m_ackMessages.size());
		//if (message == SMSG_TIME_SYNC_REQUEST)
		//only SMSG_CONTROL_UPDATE is not ack with time
			SendPendingAckMessages();
		SendAckMessage(message, index, speed, value1, value2, value3, value4);
	}
	m_game.Unlock();
}
void CMovement::OnSetCollisionHeight(uint16 message, uint32 index, float scale, float height, uint32 mountId, uint32 reason)
{
	//height is not use
	OnAckMessage(message, index, scale, mountId, reason);
}
inline bool CMovement::CanFall()
{
	return !(m_mi.flags & MOVEMENTFLAG_DISABLE_GRAVITY) && !(m_mi.flags & MOVEMENTFLAG_SWIMMING);
}
inline void CMovement::StartFall(uint32 startfall)
{
	if (CanFall() && (!(m_mi.flags & MOVEMENTFLAG_FALLING) || !m_startFallTime))
	{
		m_mi.flags |= MOVEMENTFLAG_FALLING;
		m_startFallTime = startfall;
	}
}

//this function should be called in Locked section.
void CMovement::SendAckMessage(uint16 message, uint32 index, float speed, uint32 value1, uint32 value2, uint32 value3, uint32 value4)
{
	if (message == SMSG_TIME_SYNC_REQUEST || message == SMSG_TIME_ADJUSTMENT)
	{
		//must send out those ack messages, otherwise we will get D/C
   		ByteBuffer result;
		result << index;
		if (message == SMSG_TIME_SYNC_REQUEST)
		{
			//TimeSkipped(20);
			result << m_mi.time;
		}
		else
			result << m_mi.time;
		m_game.m_nLastTimeSeqTick = m_mi.time;
		m_game.m_nMinTimeSeq = index;
		//m_lastActiveRequest = m_mi.time;
		//the CMSG_TIME_ADJUSTMENT_RESPONSE response is same as CMSG_TIME_SYNC_RESPONSE
		m_game.SendPacket(message == SMSG_TIME_SYNC_REQUEST ? CMSG_TIME_SYNC_RESPONSE : CMSG_TIME_ADJUSTMENT_RESPONSE, result);//
		return;
	}
	if (message == SMSG_CONTROL_UPDATE)
	{
		if (index == 0)
		{
   			ByteBuffer result;
			result << WoWGUID();
			m_game.SendPacket(CMSG_SET_ACTIVE_MOVER, result);//now it's not ative
			SendPendingAckMessages();
		}
		else if (index == 1)//allow move
		{
			SendActiveMover(false);
			if (m_game.m_action.m_type != CActionState::_TAXI_ACTIVATE)
				m_game.m_player.MarkPlayerReady(false);//after this, maybe we will still receive SMSG_MONSTER_MOVE/spline msg, and if so, how to handle?
		}
		return;
	}
	if (message == SMSG_MOVE_TELEPORT)
	{
		if (m_game.m_action.m_type != CActionState::_TAXI_ACTIVATE)
			m_mi.time = m_lastActiveRequest = GetWoWTickCount();
		//this section will fall land with new time, check if we are fall state
		if ((m_mi.flags & MOVEMENTFLAG_FALLING || m_mi.flags & MOVEMENTFLAG_FALLING_FAR) && m_startFallTime && m_mi.time > m_startFallTime)
			SendMoveTimeSkipped(m_mi.time - m_startFallTime);

		m_mi.pos->x = *(float *)&value1;
		m_mi.pos->y = *(float *)&value2;
		m_mi.pos->z = *(float *)&value3;
		m_mi.pos->o = *(float *)&value4;

		ByteBuffer result;
		WritePackedGuid(result, m_game.m_player.m_id);
		result << index;
		result << m_mi.time;
		m_mi.transport.guid.Clear();//see deadmines boss 2
		m_game.SendPacket(CMSG_MOVE_TELEPORT_ACK, result);
		//check if we are in water
		LiquidData data;
		float collisionHeight = m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE;
		ZLiquidStatus inwater = m_game.m_map.getLiquidStatus(m_mi.pos->x, m_mi.pos->y, m_mi.pos->z, m_mi.pos->z, MAP_ALL_LIQUIDS, collisionHeight, &data);
		//player can't below the ground
		if ((inwater & LIQUID_MAP_UNDER_WATER) && (data.level > (data.depth_level + collisionHeight)) && data.level > (m_mi.pos->z + collisionHeight - 0.01f))//z = -99999.00000 always low enough
			m_mi.flags |= MOVEMENTFLAG_SWIMMING;
		else
			m_mi.flags &= (~MOVEMENTFLAG_SWIMMING);

		//m_mi.flags = 0;//reset all flags
		//m_mi.jump.fallTime = 0;
		StartFall(m_mi.time);
		//force reset to current
		m_startFallTime = m_mi.time;
		MarkPlayerReady(false, 0, m_mi.time);

		if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE)
			m_game.m_action.Unlock(CActionState::_TAXI_ACTIVATE);
		else if (m_game.m_action.m_type == CActionState::_USE_HOMESTONE)
			m_game.m_action.Unlock(CActionState::_USE_HOMESTONE);
		return;
	}
	if (message == SMSG_MOVE_KNOCK_BACK)
	{
		m_game.m_player.m_spellMgr.InterruptCurrentCasting();

		bool forward = (m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD);
		StartFall(m_mi.time);
		if (!forward)
			m_mi.flags |= MOVEMENTFLAG_FORWARD;
		if (m_mi.flags & MOVEMENTFLAG_ROOT)
		{
			m_mi.flags &= (~MOVEMENTFLAG_ROOT);
			m_mi.flags |= MOVEMENTFLAG_PENDING_ROOT;
		}
		ByteBuffer result(50);
		m_mi.jump.fallTime = 0;
		float oldxy = m_mi.jump.xyspeed;
		float oldz = m_mi.jump.zspeed;
		float oldcos = m_mi.jump.cosAngle;
		float oldsin = m_mi.jump.sinAngle;
		m_mi.jump.cosAngle = *(float *)&value1;
		m_mi.jump.sinAngle = *(float *)&value2;
		m_mi.jump.xyspeed = *(float *)&value3;
		m_mi.jump.zspeed = *(float *)&value4;

		//result << m_mi;
		m_mi.Append(CMSG_MOVE_KNOCK_BACK_ACK, result);
		result << index;
		result.WriteBit(0);//HasSpeeds
		result.FlushBits();
		m_game.SendPacket(CMSG_MOVE_KNOCK_BACK_ACK, result);
		if (m_mi.flags & MOVEMENTFLAG_PENDING_ROOT)
		{
			//flags2 = 0;
			//CMSG_MOVE_FALL_RESET
		}
		//m_mi.flags &= (~MOVEMENTFLAG_PENDING_STOP);
		if (!forward)
			m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
		m_mi.jump.xyspeed = oldxy;
		m_mi.jump.cosAngle = oldcos;
		m_mi.jump.sinAngle = oldsin;
		m_mi.jump.zspeed = oldz;
		m_mi.jump.fallTime = 0;
		FallLand(m_mi.time);
		if (forward)
		{
			m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
			ByteBuffer bb;
			m_mi.Append(CMSG_MOVE_STOP, bb);
			m_game.SendPacket(CMSG_MOVE_STOP, bb);
		}
		m_lastActiveRequest = m_mi.time;
		return;
	}
	if (message == SMSG_MOVE_UNROOT)// || ((m_mi.flags & MOVEFLAG_ROOT) == 0 && m_game.m_player.IsDead() == 2))
	{
		if (CActionState::_LOGOUT == m_game.m_action.m_type)
		{
			ByteBuffer packet2(4);
			packet2 << (uint32)0;
			packet2.WriteBit(0);//Animate
			packet2.FlushBits();
			m_game.SendPacket(CMSG_SET_SHEATHED, packet2);
		}
		m_mi.flags &= ~MOVEMENTFLAG_ROOT;
		m_mi.flags &= ~MOVEMENTFLAG_PENDING_ROOT;
		StartFall(m_mi.time);
		m_mi.jump.fallTime = 0;
		m_mi.jump.cosAngle = cos(m_mi.pos->o);
		m_mi.jump.sinAngle = sin(m_mi.pos->o);
		m_mi.jump.xyspeed = m_mi.jump.zspeed = 0;
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_FORCE_UNROOT_ACK, result);
		result << (uint32)(0x7FFFFFFF & index);
		m_game.SendPacket(CMSG_MOVE_FORCE_UNROOT_ACK, result);
		if (!(0x80000000 & index) && m_mi.transport.guid.IsEmpty())//this is not from death update and not leave from transport
																   //if we at transport, we will fall_land after message spline_done
			FallLand(m_mi.time);//release spirit send fall_land after teleport_ack
		m_lastActiveRequest = m_mi.time;
		return;
	}
	if (message == SMSG_MOVE_ROOT)//(cmd == SMSG_FORCE_MOVE_ROOT)
	{
		//m_mi.flags = MOVEFLAG_ROOT;
		m_mi.flags |= MOVEMENTFLAG_ROOT;
		m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);

		//here not update the position because we cant get the right x,y,z, and will get d/c
		//use the last position info with the last transport time to cheat the server
		//m_mi.UpdatePositionByTransport(m_mi.time);

		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_FORCE_ROOT_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_FORCE_ROOT_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	if (message == SMSG_MOVE_SET_WATER_WALK)// && m_game.m_player.IsDead() == 2)
	{
		m_mi.flags |= MOVEMENTFLAG_WATERWALKING;
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_WATER_WALK_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_WATER_WALK_ACK, result);
		return;
	}
	else if (message == SMSG_MOVE_SET_LAND_WALK)
	{
		m_mi.flags &= ~MOVEMENTFLAG_WATERWALKING;
		StartFall(m_mi.time);
		ByteBuffer result(50);
		m_mi.jump.fallTime = 0;
		m_mi.jump.cosAngle = cos(m_mi.pos->o);
		m_mi.jump.sinAngle = sin(m_mi.pos->o);
		m_mi.jump.xyspeed = 0.f;//m_game.m_player.m_player->GetSpeed(MOVE_RUN);
		m_mi.jump.zspeed = 0.f;
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_WATER_WALK_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_WATER_WALK_ACK, result);
		if (m_game.m_action.m_type >= CActionState::_CORPSE && m_game.m_action.m_type < CActionState::_CORPSE_END)
		{
			//let alive do this
		}
		else
		{
			FallLand(m_mi.time);
			m_lastActiveRequest = m_mi.time;
		}
		return;
	}
	else if (message == SMSG_MOVE_DISABLE_GRAVITY)
	{
		m_mi.flags |= MOVEMENTFLAG_DISABLE_GRAVITY;
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_GRAVITY_DISABLE_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_GRAVITY_DISABLE_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_ENABLE_GRAVITY)
	{
		m_mi.flags &= ~MOVEMENTFLAG_DISABLE_GRAVITY;
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_GRAVITY_ENABLE_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_GRAVITY_ENABLE_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_SET_CAN_FLY)
	{
		ByteBuffer result(50);
		m_mi.flags |= MOVEMENTFLAG_CAN_FLY;
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_SET_CAN_FLY_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_SET_CAN_FLY_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_UNSET_CAN_FLY)
	{
		ByteBuffer result(50);
		m_mi.flags &= ~MOVEMENTFLAG_CAN_FLY;
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_SET_CAN_FLY_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_SET_CAN_FLY_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_ENABLE_TRANSITION_BETWEEN_SWIM_AND_FLY)
	{
		ByteBuffer result(50);
		m_mi.flags2 |= MOVEMENTFLAG2_CAN_SWIM_TO_FLY_TRANS;
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_ENABLE_SWIM_TO_FLY_TRANS_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_ENABLE_SWIM_TO_FLY_TRANS_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_DISABLE_TRANSITION_BETWEEN_SWIM_AND_FLY)
	{
		ByteBuffer result(50);
		m_mi.flags2 &= ~MOVEMENTFLAG2_CAN_SWIM_TO_FLY_TRANS;
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_ENABLE_SWIM_TO_FLY_TRANS_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_ENABLE_SWIM_TO_FLY_TRANS_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT)
	{
		m_mi.UpdatePositionByTransport(m_mi.time);
		//m_mi.UpdateTransportTime();
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT_ACK, result);
		result << index;
		m_game.SendPacket(CMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT_ACK, result);
		m_lastActiveRequest = m_mi.time;
		if (!m_game.m_world.m_creatingWorld)
			m_game.m_world.OnAreaChanged();
	
		return;
	}
	else if (message == SMSG_ON_MONSTER_MOVE)
	{
		if (m_allowmove == 1)
		{
			if (value1 != 0 || value2 != 0 || value3 != 0)
			{
				m_mi.pos->x = *(float*)&value1;
				m_mi.pos->y = *(float*)&value2;
				m_mi.pos->z = *(float*)&value3;
				if (value4 != 0)
					m_mi.pos->o = *(float*)&value4;
			}
			if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE)
				MonsterSplineAck(index, m_mi.time);
			else
			{
				MarkPlayerReady(false, index, 0);
				//if (!m_allowmove)
				//	m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
				m_lastActiveRequest = m_mi.time;
			}
		}
		return;
	}
	else if (message == SMSG_MOVE_SET_COLLISION_HEIGHT)
	{
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_SET_COLLISION_HEIGHT_ACK, result);
		result << index;
		result << speed;
		result << value1;
		result << (uint8)value2;
		m_game.SendPacket(CMSG_MOVE_SET_COLLISION_HEIGHT_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	else if (message == SMSG_MOVE_SET_VEHICLE_REC_ID)
	{
		ByteBuffer result(50);
		//result << m_mi;
		m_mi.Append(CMSG_MOVE_SET_VEHICLE_REC_ID_ACK, result);
		result << index;
		result << value1;
		m_game.SendPacket(CMSG_MOVE_SET_VEHICLE_REC_ID_ACK, result);
		m_lastActiveRequest = m_mi.time;
		return;
	}
	bool xyspeed = false;
	OpcodeClient response = CMSG_NULL;
    uint8 movetype;
	switch(message)
	{
	case SMSG_MOVE_SET_RUN_SPEED:
		response = CMSG_MOVE_FORCE_RUN_SPEED_CHANGE_ACK;
        movetype = MOVE_RUN;
		xyspeed = (!(m_mi.flags & MOVEMENTFLAG_FALLING)) && (m_mi.flags & MOVEMENTFLAG_FORWARD) && (!(m_mi.flags & MOVEMENTFLAG_SWIMMING)) && (!(m_mi.flags & MOVEMENTFLAG_FLYING)) && (!(m_mi.flags & MOVEMENTFLAG_WALKING));
		break;
	case SMSG_MOVE_SET_RUN_BACK_SPEED:
		response = CMSG_MOVE_FORCE_RUN_BACK_SPEED_CHANGE_ACK;
        movetype = MOVE_RUN_BACK;
		xyspeed = (!(m_mi.flags & MOVEMENTFLAG_FALLING)) && (m_mi.flags & MOVEMENTFLAG_BACKWARD) && (!(m_mi.flags & MOVEMENTFLAG_SWIMMING)) && (!(m_mi.flags & MOVEMENTFLAG_FLYING)) && (!(m_mi.flags & MOVEMENTFLAG_WALKING));
		break;
	case SMSG_MOVE_SET_SWIM_SPEED:
		response = CMSG_MOVE_FORCE_SWIM_SPEED_CHANGE_ACK;
		movetype = MOVE_SWIM;
		xyspeed = (!(m_mi.flags & MOVEMENTFLAG_FALLING)) && (m_mi.flags & MOVEMENTFLAG_FORWARD) && (m_mi.flags & MOVEMENTFLAG_SWIMMING);
		break;
	case SMSG_MOVE_SET_FLIGHT_SPEED:
		response = CMSG_MOVE_FORCE_FLIGHT_SPEED_CHANGE_ACK;
		movetype = MOVE_FLIGHT;
		xyspeed = (!(m_mi.flags & MOVEMENTFLAG_FALLING)) && (m_mi.flags & MOVEMENTFLAG_FORWARD) && (m_mi.flags & MOVEMENTFLAG_FLYING);
		break;
	case SMSG_MOVE_SET_WALK_SPEED:
		response = CMSG_MOVE_FORCE_WALK_SPEED_CHANGE_ACK;
        movetype = MOVE_WALK;
		xyspeed = (!(m_mi.flags & MOVEMENTFLAG_FALLING)) && (m_mi.flags & MOVEMENTFLAG_FORWARD) && (m_mi.flags & MOVEMENTFLAG_WALKING);
		break;
	default:
		movetype = MOVE_NONE;
		break;
	}
	m_game.m_player.m_player->SetSpeed(movetype, speed);
	if (xyspeed)
	{
		m_mi.UpdateSpeed(speed);
	}
	if (response)
	{
		ByteBuffer packet(50);
		//packet << m_mi;
		m_mi.Append(response, packet);
		packet << index;
		packet << speed;
		m_game.SendPacket(response, packet);
		m_lastActiveRequest = m_mi.time;
	}
}

void CMovement::SendPendingAckMessages()
{
	m_game.Log(5, _T("sending pending ack messages"));
	while (m_ackMessages.size() > 0)
	{
		AckMessage message = *m_ackMessages.begin();
		m_ackMessages.pop_front();
		SendAckMessage(message.message, message.index, message.speed, message.value1, message.value2, message.value3, message.value4);
	}
}
void CMovement::SendPendingTimeSyncMessages()
{
	if (m_ackMessages.size() > 0)
	{
		AckMessage message = *m_ackMessages.begin();
		if (message.message == SMSG_TIME_SYNC_REQUEST)
		{
			m_ackMessages.pop_front();
			SendAckMessage(message.message, message.index, message.speed, message.value1, message.value2, message.value3, message.value4);
		}
	}

}


void CMovement::OnDeathStateUpdate(int health)
{
	if (health == 0) //just dead
	{
	}
	else
	{
		m_game.Lock();
		if (m_ackMessages.size() > 0)
			m_mi.time = GetWoWTickCount();
		while (m_ackMessages.size() > 0)
		{
			AckMessage message = *m_ackMessages.begin();
			m_ackMessages.pop_front();
			if (message.message == SMSG_MOVE_UNROOT)
				SendAckMessage(message.message, 0x80000000 | message.index, message.speed, message.value1, message.value2, message.value3, message.value4);
			else
				SendAckMessage(message.message, message.index, message.speed, message.value1, message.value2, message.value3, message.value4);
		}
		m_game.Unlock();
		if (health == 1)//just release spirit
		{
		}
		else if (health > 1) // revive
		{
			//if (m_mi.flags & MOVEMENTFLAG_FALLING)
			FallLand(GetWoWTickCount());
		}
	}
}
/*
void CMovement::OnServerSwitching()
{
	m_game.m_action.Unlock(CActionState::_RUN);
	m_game.m_action.Unlock(CActionState::_CORPSERUN);
}*/
void CMovement::OnClientControlUpdate(uint8 allowmove)
{
	m_game.Lock();
	if (m_game.m_action.IsPending() && !allowmove)
		m_lostcontrolOnStart = true;
	if (m_allowmove != allowmove)//sometimes server sends this packet repeatedly
	{
		m_allowmove = allowmove;
		if (((m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD)) && allowmove == 0 && !m_game.m_action.IsPending())//on my game loading, send me MOVEMENTFLAG_FORWARD? strange
		{
			m_ackMessages.push_back(AckMessage(SMSG_CONTROL_UPDATE, allowmove, 0));
			//m_mi.flags |= MOVEFLAG_ROOT;
			m_game.m_action.Unlock(CActionState::_RUN);
		}
		/*else if (!allowmove && m_lostcontrolOnStart && m_game.m_player.GetUint32Value(PLAYER_FIELD_TAXI_MOUNT_ANIM_KIT_ID))//m_game.m_player.m_player->m_unitData.Flags & UNIT_FLAG_TAXI_FLIGHT
		{
			m_game.m_action.Reset(CActionState::_TAXI_ACTIVATE);
			m_mi.time = GetWoWTickCount();
			SendAckMessage(SMSG_CONTROL_UPDATE, allowmove, 0, 0, 0, 0, 0);
		}*/
		else if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE && allowmove)
		{
			OnAckMessage(SMSG_CONTROL_UPDATE, allowmove, 0, 0, 0, 0, 0);
		}
		else
		{
			m_mi.time = GetWoWTickCount();
			m_lastActiveRequest = 0;
			SendAckMessage(SMSG_CONTROL_UPDATE, allowmove, 0, 0, 0, 0, 0);
		}
	}
	m_game.Unlock();
}
void CMovement::OnNewWorld(bool initial)
{
	if (!initial)
		m_allowmove = 0xFF;
}
void CMovement::OnTaxiPendigUpdated()
{
	m_lastActiveRequest = m_mi.time = GetWoWTickCount();
	SendPendingAckMessages();

}

void CMovement::ActiveMover()
{
	if (m_allowmove == 0xFF)
	{
		m_allowmove = 1; 
		//m_lastActiveRequest = GetWoWTickCount();
		//added @3.4.3
		m_lastActiveRequest = m_mi.time = GetWoWTickCount();
		SendPendingTimeSyncMessages();
		SendActiveMover(true);
		if (m_mi.transport.guid.IsEmpty())
			SendPendingAckMessages();
	}
}
void CMovement::AllowMove(uint8 allow)
{
	if (m_allowmove != allow)
	{
		m_allowmove = allow;
		m_game.Log(5, _T("allow move now %x"), m_allowmove);
	}
	else
	{
		m_game.Log(5, _T("allow move already"));
	}
}

void CMovement::SendActiveMover(bool newstart)
{
	ByteBuffer result;
	WritePackedGuid(result, m_game.GetID());
	m_game.SendPacket(CMSG_SET_ACTIVE_MOVER, result);//
	if (newstart)
		StartTick();
	if (m_mi.splineId)//code below only tested after new char created @classic server
	{
		m_mi.time = newstart ? m_lastActiveRequest : GetWoWTickCount();
		m_mi.jump.zspeed = m_mi.jump.xyspeed = 0;
		m_mi.jump.sinAngle = sin(m_mi.pos->o);
		m_mi.jump.cosAngle = cos(m_mi.pos->o);	
		m_mi.UpdatePitch(0.f, m_mi.jump.xyspeed);

		StartFall(0);
		if (m_mi.flags & MOVEMENTFLAG_FALLING)//if we are falling, we will send fall_land msg just after this spline_done, make root and others as pending
		{
			if (m_mi.flags & MOVEMENTFLAG_ROOT)
			{
				m_mi.flags &= (~MOVEMENTFLAG_ROOT);
				m_mi.flags |= MOVEMENTFLAG_PENDING_ROOT;
			}
		}
		ByteBuffer bb;
		m_mi.Append(CMSG_MOVE_SPLINE_DONE, bb);
		bb << m_mi.splineId;
		m_game.SendPacket(CMSG_MOVE_SPLINE_DONE, bb);//
		m_mi.splineId = 0;
	}
}
void CMovement::StartTick()
{
	//m_lastActiveRequest = GetWoWTickCount();
	ByteBuffer bb;
	bb << m_lastActiveRequest;
	m_game.SendPacket(CMSG_MOVE_INIT_ACTIVE_MOVER_COMPLETE, bb);
}

void CMovement::SendMoveTimeSkipped(uint32 time)
{
   	ByteBuffer packet(20);
	WoWGUID guid = m_game.m_player.m_id;
	WritePackedGuid(packet, guid);
	packet << time;
	m_game.SendPacket(CMSG_MOVE_TIME_SKIPPED, packet);
}
void CMovement::TimeSkipped(uint32 diff)
{
	uint32 time = GetWoWTickCount();
	if (time > m_mi.time + diff)
	{
		SendMoveTimeSkipped(time - m_mi.time);
		m_mi.time = time;
	}
}

#include "Transport.h"
void CMovement::UpdateTransport()
{
	if (m_mi.transport.guid.IsEmpty())
		return;
	WorldPosition transportPos;
	uint32 time = m_mi.time;
	if (!m_game.m_object.GetTransportPosition(m_mi.transport.guid, transportPos, time, NULL))
		return;
	m_mi.transport.pos = *m_mi.pos;
	TransportBase::CalculatePassengerOffset(m_mi.transport.pos, transportPos);
	m_mi.transport.time = time;
}
void CMovement::ChangeTransportManual(const WoWGUID& transport, uint8 seat, WorldPosition& pos, uint32 mtime, uint32 transTime)
{
	m_game.Lock();
	m_mi.time = mtime;// GetWoWTickCount();
	/*if (!forward)
	{
		m_mi.flags |= MOVEMENTFLAG_FORWARD;
		ByteBuffer packet(120);
		m_mi.Append(CMSG_MOVE_START_FORWARD, packet, false);
		m_game.SendPacket(CMSG_MOVE_START_FORWARD, packet);
	}*/
	m_mi.transport.guid = transport;
	m_mi.transport.seat = seat;
	m_mi.transport.pos = pos;
	m_mi.transport.time = transTime;
	//m_mi.transport.sentTime = m_mi.time;
	ByteBuffer packet(120);
	m_mi.Append(CMSG_MOVE_CHANGE_TRANSPORT, packet, true);
	m_game.SendPacket(CMSG_MOVE_CHANGE_TRANSPORT, packet);
	/*if (!forward)
	{
		m_mi.flags &= ~MOVEMENTFLAG_FORWARD;
		ByteBuffer packet(120);
		m_mi.Append(CMSG_MOVE_STOP, packet, false);
		m_game.SendPacket(CMSG_MOVE_STOP, packet);
	}*/
	m_game.Unlock();
}
void CMovement::ChangeTransport(const WoWGUID& transport, bool enter, uint8 seat, const WorldPosition& pos)
{
	m_mi.transport.guid = transport;
	m_mi.transport.seat = seat;
	m_mi.transport.pos = pos;
	m_mi.transport.time = GetWoWTickCount();
	ByteBuffer packet(120);
	m_mi.Append(CMSG_MOVE_CHANGE_TRANSPORT, packet, true);
	m_game.SendPacket(CMSG_MOVE_CHANGE_TRANSPORT, packet);
	m_lastActiveRequest = m_mi.time;
}

/*
	if spline id is not empty, clear forward flag
 */
void CMovement::CheckTimeSkip()
{
	if (m_lastActiveRequest)
	{
		if (m_mi.time > m_lastActiveRequest)
			SendMoveTimeSkipped((uint32)(m_mi.time - m_lastActiveRequest));
		m_lastActiveRequest = 0;
	}
}
void CMovement::MonsterSplineAck(uint32 splineId, uint32 time)
{
	m_mi.time = time;
	bool forward = m_mi.flags & (MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
	m_mi.flags &= (~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD));
	m_mi.UpdatePitch(0.f, 0.f);
	StartFall(m_mi.time);
	if (m_mi.flags & MOVEMENTFLAG_FALLING)//if we are falling, we will send fall_land msg just after this spline_done, make root and others as pending
	{
		if (m_mi.flags & MOVEMENTFLAG_ROOT)
		{
			m_mi.flags &= (~MOVEMENTFLAG_ROOT);
			m_mi.flags |= MOVEMENTFLAG_PENDING_ROOT;
		}
	}
	ByteBuffer bb;
	m_mi.Append(CMSG_MOVE_SPLINE_DONE, bb);
	bb << splineId;
	m_game.SendPacket(CMSG_MOVE_SPLINE_DONE, bb);
	if (m_mi.flags & MOVEMENTFLAG_PENDING_ROOT)
	{
		//CMSG_MOVE_STOP;
	}
	if (forward)
	{
		m_mi.flags &= (~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD));;
		ByteBuffer bb;
		m_mi.Append(CMSG_MOVE_STOP, bb);
		m_game.SendPacket(CMSG_MOVE_STOP, bb);
	}
}
void CMovement::MarkPlayerReady(bool initial, uint32 splineId, uint32 time)
{
	//if (m_mi.time != 0)
	//	return;
	//changed @1.15.2 when repop to somewhere with message SMSG_NEW_WORLD,make sure after teleport_ack sent, player allow move
	// have changed code to World::OnAreaChanged(), make sure this event will happen
	//if (m_allowmove != 1)
	//	return;
	if (m_allowmove != 1)
	{
		m_game.Log(1, _T("player not allowmove"));
		return;
	}
	m_game.Lock();
	if (time == 0)
		time = m_mi.time = GetWoWTickCount();
	if ((m_mi.flags2 & 0x0200) == 0)//800 means not under water?
	{
		m_mi.flags2 |= 0x0200;//not sure why the initial value 0x00800
	}
	else
		m_game.Log(5, _T("flag2 already has flag 0x0200"));
	m_mi.jump.sinAngle = sin(m_mi.pos->o);
	m_mi.jump.cosAngle = cos(m_mi.pos->o);

	if (splineId)
	{
		CheckTimeSkip();
		MonsterSplineAck(splineId, time);
	}
	/*LiquidData data;
	ZLiquidStatus inwater = LIQUID_MAP_NO_WATER;
	if (!(m_mi.flags & MOVEMENTFLAG_WATERWALKING))
		inwater = m_game.m_map.getLiquidStatus(m_mi.pos->x, m_mi.pos->y, m_mi.pos->z, m_mi.pos->z, MAP_ALL_LIQUIDS, m_game.GetHoverHeight(), &data);
	if (inwater && data.level > (data.depth_level + 2.f) && ((inwater & LIQUID_MAP_UNDER_WATER) || !((m_mi.flags & MOVEMENTFLAG_WATERWALKING) && ((inwater & LIQUID_MAP_WATER_WALK) || (inwater & LIQUID_MAP_ABOVE_WATER)))))
	{
		if ((m_mi.flags & MOVEMENTFLAG_ROOT) || (m_mi.flags & MOVEMENTFLAG_PENDING_ROOT) || ((inwater & LIQUID_MAP_UNDER_WATER) && data.level > (m_mi.pos->z + 2.f)))
		{
		}
		else
		{
			//CheckTimeSkip();
			StartFall(m_mi.time);
			/*ByteBuffer bb;
			m_mi.jump.fallTime = 0;
			m_mi.Append(CMSG_MOVE_HEARTBEAT, bb);
			m_game.SendPacket(CMSG_MOVE_HEARTBEAT, bb);*/
	//	}
	//}
	//else 
	
	else if (!(m_mi.flags & MOVEMENTFLAG_ROOT))
		//not tested while player revive from out of control
	{
		CheckTimeSkip();
		if (!(m_mi.flags & MOVEMENTFLAG_FALLING))
		{
			StartFall(m_mi.time);
			if (m_mi.flags & MOVEMENTFLAG_FALLING)
			{
				if (!initial)//changed @3.4.2
				{
					ByteBuffer bb;
					m_mi.jump.fallTime = 0;
					//when we just login to the game, sometime we read the zspeed, but if we return this to server, we got D/C
					float xyspeed = m_mi.jump.xyspeed;
					float zspeed = m_mi.jump.zspeed;
					m_mi.jump.zspeed = 0.f;
					m_mi.jump.xyspeed = 0.f;
					m_mi.Append(CMSG_MOVE_HEARTBEAT, bb);
					m_game.SendPacket(CMSG_MOVE_HEARTBEAT, bb);
					m_mi.jump.xyspeed = xyspeed;
					m_mi.jump.zspeed = zspeed;
				}
			}
		}
		/*SendMoveTimeSkipped(250);
		Sleep(500);
		SendMoveTimeSkipped(250);
		m_mi.time += 500;*/
	}
	/*if (timeseq != 0 && m_game.m_player.IsDead() == 2)
	{
		m_falllanded = false;
   		ByteBuffer packet(0x40);
		StartFall(m_mi.time);
		Append(CMSG_MOVE_HEARTBEAT, packet);
		m_game.SendPacket(CMSG_MOVE_HEARTBEAT, packet);
	}*/
	//if (timeseq == 0 || (m_mi.flags & MOVEFLAG_FALLING))
		//FallLand(current);
	//m_mi.flags |= MOVEMENTFLAG_FALLING;
	if (m_mi.jump.fallTime)
	{
		//m_game.Log(1, _T("falltime is not 0, reset!"));
		//m_mi.jump.fallTime = 0;
		m_game.Log(1, _T("falltime is %x!"), m_mi.jump.fallTime);
		if (!m_startFallTime)
		{
			if (m_mi.time == 0)
				m_mi.time = GetWoWTickCount();
			m_startFallTime = m_mi.time - m_mi.jump.fallTime;
		}
	}

	m_mi.UpdatePositionByTransport(m_mi.time);
	//m_mi.UpdateTransportTime();
	FallLand(m_mi.time);
	if (m_ackMessages.size() > 0)
	{
		//m_mi.flags |= MOVEMENTFLAG_FALLING;
		SendPendingAckMessages();
	}
	m_lastActiveRequest = m_mi.time;
	if (initial)
		CheckAreaTriggers(*m_mi.pos, false);
	m_game.m_action.m_nState &= (~CActionState::STATE_PENDING);
	m_game.Unlock();
}
void CMovement::LostControlWhenStart()
{
	if (m_lostcontrolOnStart)//let server send smsg_control_update
	{
		m_game.m_action.Lock(10 * 60000);//10mins
		return;
	}
}

void CMovement::FallLand(uint32 current)
{
	if (current == 0)
		current = GetWoWTickCount();
	if (m_mi.transport.guid.IsEmpty())
	{
		float collisionHeight = m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE;
		float swimHeight = collisionHeight;// *SWIM_SCALE;
		LiquidData data;
		ZLiquidStatus inwater = m_game.m_map.getLiquidStatus(m_mi.pos->x, m_mi.pos->y, m_mi.pos->z, m_mi.pos->z, MAP_ALL_LIQUIDS, collisionHeight, &data);
		if (inwater && data.level > (data.depth_level + collisionHeight) && (((inwater & LIQUID_MAP_UNDER_WATER) && (!(inwater & LIQUID_MAP_WATER_WALK) || m_mi.pos->z < data.level)) || !((m_mi.flags & MOVEMENTFLAG_WATERWALKING) && ((inwater & LIQUID_MAP_WATER_WALK) || (inwater & LIQUID_MAP_ABOVE_WATER)))))
		{
			float oldc = m_mi.jump.cosAngle;
			float olds = m_mi.jump.sinAngle;
			m_mi.jump.cosAngle = 0.f;
			m_mi.jump.sinAngle = 0.f;
			//uint32 current = GetWoWTickCount();
			//SendMoveTimeSkipped((uint32)(current - m_mi.time));
			if ((m_mi.flags & MOVEMENTFLAG_SWIMMING) || (m_mi.flags & MOVEMENTFLAG_ROOT) || (m_mi.flags & MOVEMENTFLAG_PENDING_ROOT) || ((inwater & LIQUID_MAP_UNDER_WATER) && data.level > (m_mi.pos->z + swimHeight)))
			{
				m_mi.jump.fallTime = 0;
			}
			else
			{
				if (m_startFallTime == 0)
					m_startFallTime = current;
				uint32 falltime = m_mi.jump.fallTime;// current - m_startFallTime;
				float falled = falltime ? CalculateFallingHeight(falltime) : 0.f;
				float depth = m_mi.pos->z - data.level + swimHeight + falled;
				m_mi.jump.fallTime = depth < 0.f ? 0 : CalculateFallingTime(depth);
				if (falltime < m_mi.jump.fallTime)
				{
					//Sleep(m_mi.jump.fallTime - falltime);
					m_mi.time = m_startFallTime + m_mi.jump.fallTime;
					uint32 now = GetWoWTickCount();
					if (m_mi.time > now)
						Sleep(m_mi.time - now);
				}
				else
				{
					if (falltime > m_mi.jump.fallTime)
						SendMoveTimeSkipped((uint32)(falltime - m_mi.jump.fallTime));
					m_mi.time = current;
				}
				m_mi.pos->z = m_mi.pos->z + falled - CalculateFallingHeight(m_mi.jump.fallTime);
				if (m_mi.pos->z < data.depth_level)
					m_mi.pos->z = data.depth_level;
			}
			//m_mi.pitch = M_PI / 4;
			m_mi.UpdatePitch(0.f, m_mi.jump.xyspeed);
			m_mi.flags |= MOVEMENTFLAG_SWIMMING;
			m_mi.flags &= (~MOVEMENTFLAG_FALLING);
			m_mi.flags &= ~MOVEMENTFLAG_FALLING_FAR;
			m_mi.flags2 &= ~(0x0200);
			ByteBuffer bb;
			m_mi.Append(CMSG_MOVE_START_SWIM, bb);
			m_game.SendPacket(CMSG_MOVE_START_SWIM, bb);
			m_mi.jump.cosAngle = oldc;
			m_mi.jump.sinAngle = olds;
			m_mi.jump.fallTime = 0;
			m_mi.jump.zspeed = 0.f;
			//m_mi.force_write_jump_info = false;
			return;
		}
	}
	if (m_mi.flags & MOVEMENTFLAG_FALLING || m_mi.flags & MOVEMENTFLAG_FALLING_FAR)
	{
		if (m_startFallTime && current > m_startFallTime)
			SendMoveTimeSkipped((uint32)(current - m_startFallTime));
	 	m_game.Lock();
		m_mi.time = current;
		m_mi.flags &= ~MOVEMENTFLAG_SWIMMING;
		m_mi.flags &= ~MOVEMENTFLAG_FALLING;
		m_mi.flags &= ~MOVEMENTFLAG_FALLING_FAR;
		if (m_mi.flags & MOVEMENTFLAG_PENDING_ROOT)
		{
			m_mi.flags &= ~MOVEMENTFLAG_PENDING_ROOT;
			m_mi.flags |= MOVEMENTFLAG_ROOT;
		}

		m_mi.flags2 = 0x0200;// i can control the char now

		float sino = m_mi.jump.sinAngle;
		float coso = m_mi.jump.cosAngle;
		//float xyspeed = m_mi.jump.xyspeed;

		//m_mi.flags &= (~MOVEMENTFLAG_FALLING);
		m_mi.jump.sinAngle = m_mi.jump.cosAngle = 0.f;
		m_mi.UpdatePitch(0.f, m_mi.jump.xyspeed);

		SendMovementPacket(CMSG_MOVE_FALL_LAND, false);
		m_mi.jump.fallTime = 0;
		m_startFallTime = 0;
		m_mi.jump.zspeed = 0.f;
		m_mi.jump.sinAngle = sino;
		m_mi.jump.cosAngle = coso;
		//m_mi.jump.xyspeed = xyspeed;

		m_game.Unlock();
	}
}
void CMovement::MoveStop(uint32 current)
{
}

void CMovement::SetFace(float x, float y, float o)
{
	if (IsRooted() || !AllowMove() || m_game.m_player.IsStunned())
		return;
	const WorldPosition &pos = m_game.m_player.GetPosition();
	if (o == 0.0f)
		o = CalculateOrientation(pos.x, pos.y, x, y, m_mi.flags & MOVEMENTFLAG_BACKWARD);
	if (pos.o == o)
	{
		m_game.Log(5, _T("orientation is same, nothing to do, return"));
		return;
	}
	else
		m_game.m_player.m_player->SetOrient(o);
	m_mi.jump.sinAngle = sin(o);
	m_mi.jump.cosAngle = cos(o);
	m_mi.time = GetWoWTickCount();
	
	//dontnt change flags
	SendMovementPacket(CMSG_MOVE_SET_FACING, false);
}

float CMovement::CalculateOrientation(float fromX, float fromY, float toX, float toY, bool backward)
{
	float o = atan2f(toY - fromY, toX - fromX);
	if (backward)
		o += M_PI;

	if(o < 0)
		o += float(2 * M_PI);
	else if(o > 2 * M_PI)
		o -= float(2 * M_PI);
    return o;
}

float constexpr gravity = static_cast<float>(19.29110527038574);
float constexpr terminalVelocity = 60.148003f;
float constexpr terminalSafefallVelocity = 7.0f;

float constexpr terminal_length = float(terminalVelocity * terminalVelocity) / (2.0f * gravity);
float constexpr terminal_safeFall_length = (terminalSafefallVelocity * terminalSafefallVelocity) / (2.0f * gravity);
float constexpr terminal_fallTime = float(terminalVelocity / gravity); // the time that needed to reach terminalVelocity
float constexpr terminal_safeFall_fallTime = float(terminalSafefallVelocity / gravity); // the time that needed to reach terminalVelocity with safefall

uint32 CMovement::CalculateFallingTime(float height)
{
	/*float speed = m_mi.jump.zspeed;
	if (speed == 0.f)
		speed = -9.09674835;
	return sqrtf(height * 1000000 / speed);*/
	if (height < 0.0f)
		return 0;

	float time;

	if (height >= terminal_length)
		time = (height - terminal_length) / terminalVelocity + terminal_fallTime;
	else
		time = std::sqrt(2.0f * height / gravity);

	return time * 1000;


}
float CMovement::CalculateFallingHeight(uint32 time)
{
	/*float speed = m_mi.jump.zspeed;
	if (speed == 0.f)
		speed = -9.09674835;
	return speed * time * time / 1000000;*/
	;
	float result;
	float termVel = terminalVelocity;
	float start_velocity = 0.f;

	if (start_velocity > termVel)
		start_velocity = termVel;

	float t = time / 1000.f;

	float terminal_time = terminal_fallTime - start_velocity / gravity; // the time that needed to reach terminalVelocity
	if (t > terminal_time)
	{
		result = termVel * (t - terminal_time) +
			start_velocity * terminal_time +
			gravity * terminal_time * terminal_time * 0.5f;
	}
	else
		result = t * (start_velocity + t * gravity * 0.5f);

	return result;
}
uint32 CMovement::Jump(float height)
{
	const static float jumpspeed = -9.09674835;
	const static float maxtime = -jumpspeed / gravity;
	const static float maxheight = jumpspeed * jumpspeed / gravity * 0.5f;
	if (height >= maxheight) //toooo high
		return 0;
	m_mi.jump.zspeed = jumpspeed;
	return  (-jumpspeed - std::sqrt(jumpspeed * jumpspeed - 2.f * gravity * height)) / gravity;
}
void CMovement::FallTo(float x, float y, float z)
{
	const uint32 runticks = MOVE_TIME_PIECE;
	const float runlength = ((float)runticks) / 1000.f;
	const float TOLERANCE_TO_END = 0.2666666f;

	bool laststep = false;
	bool startFall = false;
	float fallingFromHeight = 0.f;

	GroundState groundState = GroundState::ON_GROUND;

	uint32 lastSentTicks = GetWoWTickCount();
	const WorldPosition &pos = *m_mi.pos;
	bool mainx = (fabs(x - pos.x) < fabs(y - pos.y)) ? false : true;
	while (!laststep)
	{
		if (m_game.m_action.IsActionEnd(CActionState::_RUN))
		{
			m_game.Log(2, _T("run action ended"));
			return;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("pending state, break running"));
			return;
		}
		bool interrupted = false;
		unsigned short expectedCmd = CMSG_MOVE_HEARTBEAT;
		uint32 normalticks = runticks;
		uint32 ticks = normalticks;
		float normal_len = runlength * m_mi.xyspeed;
		float hearbeat_len = normal_len + TOLERANCE_TO_END;
		uint32 lastFallTime = m_mi.jump.fallTime;
		uint32 Jerking = 0;

		if ((m_mi.flags & (MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD)))
		{
			if (ticks > normalticks)
				ticks = normalticks;
			uint32 current = GetWoWTickCount();
			//while (current < ticks)
			if (current > m_mi.time + 500) // means windows os jerk?
			{
				m_game.Log(5, _T("Windows OS Jerking, reset move time to current:%x, old move time:%x"), current, m_mi.time);
				//SendMoveTimeSkipped(current - m_mi.time);
				Jerking = current - m_mi.time;
				m_mi.time = current;
			}
			if (current < (ticks + m_mi.time))
				//int32 sleepTicks = ticks;
				//while (sleepTicks > 0)
			{
				//uint32 current = GetWoWTickCount();
				uint32 sleepticks = ticks + m_mi.time - current;
				m_game.Log(5, _T("ticks=%d, sleep %d, current is:%x"), ticks, sleepticks, current);
				m_game.m_action.Reset(CActionState::_RUN);
				interrupted = m_game.m_action.Lock(sleepticks);
				//current = GetWoWTickCount();
				if (interrupted)
				{
					m_game.Log(5, _T("fallto interrupted:%x"), m_game.m_action.m_nMagic);
				}
				else if (!startFall)
				{
					current = ticks + m_mi.time;
					startFall = true;
					fallingFromHeight = pos.z;
					uint32 falltimepassed = ((current % 150) % ticks);
					if (falltimepassed < 10)
						falltimepassed = 10;
					m_startFallTime = m_mi.time + falltimepassed;
					m_mi.flags |= MOVEMENTFLAG_FALLING;
				}
			}
		}
		m_game.Lock();
		if (!(m_mi.flags & (MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD)))
		{
			uint32 current = GetWoWTickCount();
			while (m_mi.time > current)
			{
				m_game.Log(2, _T("last end time is bigger than start time"));
				//current = m_mi.time;
				Sleep(m_mi.time - current);
				current = GetWoWTickCount();
			}
			m_mi.time = current;//just start moving...
		}
		else
		{
			if (!interrupted && HasBreakMessage())
			{
				interrupted = true;
				m_game.m_action.m_nMagic = HasBreakMessage();
			}
			if (!interrupted || (m_game.m_action.m_nMagic != CMSG_MOVE_TELEPORT_ACK && m_game.m_action.m_nMagic != SMSG_ON_MONSTER_MOVE))
			{
				WorldPosition oldpos = pos;
				uint32 oldtime = m_mi.time;
				groundState = Update(interrupted ? m_game.m_action.m_nMagic : expectedCmd, 1.f, (!interrupted && (expectedCmd == CMSG_MOVE_HEARTBEAT)) ? ticks + m_mi.time : 0, fallingFromHeight, m_startFallTime, NULL);
				ticks = m_mi.time - oldtime;
				m_game.Log(2, _T("i got move time is %d from %x to %x"), ticks, oldtime, m_mi.time);

				if (!laststep && !(m_mi.flags & MOVEMENTFLAG_FALLING))
				{
					//if (mainx ? (pos.x >= end.x) != (oldpos.x >= end.x) : (pos.y >= end.y) != (oldpos.y >= end.y))
					//	laststep = true;
				}
				if (interrupted && m_game.m_action.m_nMagic != SMSG_MOVE_SET_RUN_SPEED)
					laststep = true;
			}
			else
			{
				m_mi.time = GetWoWTickCount();
				if (m_game.m_action.m_nMagic == SMSG_ON_MONSTER_MOVE)
					laststep = true;
			}
		}
		

		//update the orientation etc...
		if (startFall && !(m_mi.flags & MOVEMENTFLAG_FALLING) && (!interrupted || m_game.m_action.m_nMagic == SMSG_MOVE_SET_RUN_SPEED))
		{
			laststep = true;
		}


		if (!(m_mi.flags & MOVEMENTFLAG_FORWARD) && !(m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			if (laststep)
			{
				m_game.Log(2, _T("No need to start moving"));
				m_game.Unlock();
				return;
			}
		}
		m_game.Log(3, _T("Fall to x:%.02f y:%.02f z:%.02f, o:%.02f."), pos.x, pos.y, pos.z, pos.o);
		uint32 sentTicks = GetWoWTickCount();
		if (m_mi.time > (sentTicks + 5))
			Sleep(m_mi.time - sentTicks);
		if (m_ackMessages.size() > 0)
		{
			//if (laststep || interrupted)
			if (laststep || (interrupted && m_game.m_action.m_nMagic != CMSG_MOVE_TELEPORT_ACK))
			{
				//ByteBuffer packet(0x40);
				//m_mi.Append(state != RUNSTATE_LAST_STEP ? CMSG_MOVE_HEARTBEAT : CMSG_MOVE_STOP, packet);
				//m_game.SendPacket(state != RUNSTATE_LAST_STEP ? CMSG_MOVE_HEARTBEAT : CMSG_MOVE_STOP, packet);
			}
			SendPendingAckMessages();
		}
		bool juststart = false;
		if (!(m_mi.flags & (MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD)))
		{
			if (m_mi.flags & MOVEMENTFLAG_ROOT || interrupted)//this function is not start...prevent it...
			{
				m_game.Unlock();
				return;
			}
			if (!m_backward)
			{
				m_mi.flags |= MOVEMENTFLAG_FORWARD;
				OnStart(CalculateOrientation(pos.x, pos.y, x, y, m_mi.flags & MOVEMENTFLAG_BACKWARD), 0.f, z - pos.z);
			}
			else
			{
				m_mi.flags |= MOVEMENTFLAG_BACKWARD;
				OnStart(CalculateOrientation(pos.x, pos.y, x, y, m_mi.flags & MOVEMENTFLAG_BACKWARD), 0.f, z - pos.z);
			}
			juststart = true;
		}

		if (interrupted && (m_game.m_action.m_nMagic == SMSG_MOVE_SET_RUN_SPEED || m_game.m_action.m_nMagic == SMSG_MOVE_KNOCK_BACK) && !laststep)
		{
			interrupted = false;
			m_mi.UpdateSpeed(m_game.m_player.m_player->GetSpeed(m_mi.flags & MOVEMENTFLAG_BACKWARD ? ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM_BACK : MOVE_RUN_BACK) : ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN)));//for next calculation		
		}
		else
		{
			lastSentTicks = sentTicks;

			ByteBuffer packet(0x100);
			OpcodeClient cmd = CMSG_MOVE_STOP;
			if (juststart)
			{
				if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
					cmd = CMSG_MOVE_START_BACKWARD;
				else
					cmd = CMSG_MOVE_START_FORWARD;
			}
			else if (laststep)
			{
				if (m_mi.flags & MOVEMENTFLAG_SWIMMING)
					cmd = CMSG_MOVE_START_SWIM;
				else
					cmd = CMSG_MOVE_FALL_LAND;
			}
			else
				cmd = CMSG_MOVE_HEARTBEAT;
			bool sent = false;
			if (m_mi.flags & MOVEMENTFLAG_FALLING)
			{
			//	m_mi.jump.fallTime = m_mi.time - m_startFallTime;
			}			
			if (!sent || cmd == CMSG_MOVE_STOP)
				SendMovementPacket(cmd, false);
			if (laststep)
			{
				m_mi.UpdateSpeed(m_game.m_player.m_player->GetSpeed(m_mi.flags& MOVEMENTFLAG_BACKWARD ? ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM_BACK : MOVE_RUN_BACK) : ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN)));//for next calculation		
				groundState = Update(CMSG_MOVE_STOP, 1.f, 0, fallingFromHeight, m_startFallTime, NULL);
				m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
				SendMovementPacket(CMSG_MOVE_STOP, false);
			}
		}
		m_game.Unlock();
	}
}


void CMovement::DisableAreaTrigger(uint32 id)
{
	m_disableAreaTrigger[id] = id;
}

/*
result:true use groud height
false: use calucaulationg height like falling etc.
*/
void CMovement::CheckAreaTriggers(const WorldPosition &pos, bool check_z)
{
	//if we are not in dungeon, dont start this function
	if (!m_game.IsInDungeon())
		return;
	m_game.Lock();
	list<AreaTriggerEntry *> &entries = m_game.m_map.GetPrefetchAreaTriggers();
	for (list<AreaTriggerEntry *>::iterator i = entries.begin(); i != entries.end(); i++)
	{
		//if (entrance && (*i)->Radius > 0.f)//not those ground triggers
		//	continue;
		if (m_disableAreaTrigger.find((*i)->ID) != m_disableAreaTrigger.end())
			continue;
		if ((*i)->Radius == 0.f)
		{
			WorldPosition center((*i)->Pos.X, (*i)->Pos.Y, (*i)->Pos.Z, (*i)->BoxYaw);
			if (!pos.IsWithinBox(center, (*i)->BoxLength / 2.f, (*i)->BoxWidth / 2.f, (*i)->BoxHeight / 2.f))
				continue;
		}
		else
		{
			if (fabs(pos.x - (*i)->Pos.X) > (*i)->Radius || fabs(pos.y - (*i)->Pos.Y) > (*i)->Radius)
				continue;
			if (check_z && fabs(pos.z - (*i)->Pos.Z) > (*i)->Radius)
				continue;
		}
		list<AreaTriggerEntry *>::iterator j = m_enterAreaTriggers.begin();
		for (; j != m_enterAreaTriggers.end(); j++)
		{
			if ((*j) == (*i))
				break;
		}
		if (j != m_enterAreaTriggers.end())
			continue;
		m_game.m_world.AreaTrigger((*i)->ID, true);
		m_enterAreaTriggers.push_back(*i);
	}
	for (list<AreaTriggerEntry *>::iterator i = m_enterAreaTriggers.begin(); i != m_enterAreaTriggers.end(); )
	{
		if ((*i)->Radius == 0.f)
		{
			WorldPosition center((*i)->Pos.X, (*i)->Pos.Y, (*i)->Pos.Z, (*i)->BoxYaw);
			if (pos.IsWithinBox(center, (*i)->BoxLength / 2.f, (*i)->BoxWidth / 2.f, (*i)->BoxHeight / 2.f))
			{
				i++;
				continue;
			}
		}
		else if (fabs(pos.x - (*i)->Pos.X) <= (*i)->Radius && fabs(pos.y - (*i)->Pos.Y) <= (*i)->Radius && fabs(pos.z - (*i)->Pos.Z) <= (*i)->Radius)
		{
			i++;
			continue;
		}
		m_game.m_world.AreaTrigger((*i)->ID, false);
		list<AreaTriggerEntry *>::iterator del = i;
		i++;
		m_enterAreaTriggers.erase(del);
	}
	m_game.Unlock();
}

//////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
void CMovement::OnKnockBack(OpcodeServer cmd, ByteBuffer &packet)
{
	m_game.Log(2, _T("Get Knocbacked"));
	uint32 index;
	float cosAngle, sinAngle, xyspeed, zspeed;
	//packet >> index >> m_mi.jump.cosAngle >> m_mi.jump.sinAngle >> m_knockback_xyspeed >> m_knockback_zspeed;
	packet >> index >> cosAngle >> sinAngle >> xyspeed >> zspeed;
	OnAckMessage(SMSG_MOVE_KNOCK_BACK, index, 0, *(uint32 *)&cosAngle, *(uint32 *)&sinAngle, *(uint32 *)&xyspeed, *(uint32 *)&zspeed);
}

ByteBuffer& operator>>(ByteBuffer& data, MovementInfo::TransportInfo& transportInfo)
{
	data >> transportInfo.guid;                 // Transport Guid
	data >> transportInfo.pos;
	data >> transportInfo.seat;                 // VehicleSeatIndex
	data >> transportInfo.time;					// MoveTime

	bool hasPrevTime = data.ReadBit();
	bool hasVehicleId = data.ReadBit();
	data.ResetBits();

	if (hasPrevTime)
		data >> transportInfo.prevTime;         // PrevMoveTime

	if (hasVehicleId)
		data >> transportInfo.vehicleId;        // VehicleRecID

	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, MovementInfo::TransportInfo const& transportInfo)
{
	bool hasPrevTime = transportInfo.prevTime != 0;
	bool hasVehicleId = transportInfo.vehicleId != 0;

	data << transportInfo.guid;                 // Transport Guid
	data << transportInfo.pos;
	data << transportInfo.seat;                 // VehicleSeatIndex
	data << transportInfo.time;                 // MoveTime

	data.WriteBit(hasPrevTime);
	data.WriteBit(hasVehicleId);

	data.FlushBits();

	if (hasPrevTime)
		data << transportInfo.prevTime;         // PrevMoveTime

	if (hasVehicleId)
		data << transportInfo.vehicleId;        // VehicleRecID

	return data;
}
void MovementInfo::ReadMovementInfo(OpcodeServer opcode, ByteBuffer &packet)
{
	guid = ReadPackedGuid(packet);
	//wotlk
	packet >> flags >> flags2 >> flags3;
	uint32 Int168;
	packet >> time;
	//use local time
	time = GetWoWTickCount();
	packet >> *pos;

	packet >> pitch >> splineElevation >> count >> Int168;
	for (uint32 i = 0; i < count; i++)
	{
		WoWGUID RemoveForcesID = ReadPackedGuid(packet);
		RemoveForcesIDs.push_back(RemoveForcesID);
	}
	//wotlk
	//flags = packet.ReadBits(30);
	//flags2 = packet.ReadBits(18);
	bool hasStandingOnGameObjectGUID = packet.ReadBit();
    bool hasTransport = packet.ReadBit();
    bool hasFall = packet.ReadBit();
    bool HasSpline = packet.ReadBit();
    bool HeightChangeFailed = packet.ReadBit();
    bool RemoteTimeValid = packet.ReadBit();
	//new in wotlk
	bool hasInertia = packet.ReadBit();
	bool hasAdvFlying = packet.ReadBit();
    packet.ResetBits();

	if (hasTransport)
	{
		packet >> transport;
		//transport.sentTime = time;//use the server time
	}
	if (hasStandingOnGameObjectGUID)
	{
		WoWGUID guid = ReadPackedGuid(packet);

	}

	//new here
	if (hasInertia)
	{
		//WoWGUID InertiaGuid;
		Position InertiaPos;
		uint32 ID, Lifetime;
		packet >> /*InertiaGuid 10.0 changes to uint32*/ID >> InertiaPos.m_positionX >> InertiaPos.m_positionY >> InertiaPos.m_positionZ >> Lifetime;
	}
	if (hasAdvFlying)
	{
		float ForwardVelocity, UpVelocity;
		packet >> ForwardVelocity >> UpVelocity;
	}

    if (hasFall)
    {
		packet >> jump.fallTime >> jump.zspeed;
        bool HasFallDirection = packet.ReadBit();
        packet.ResetBits();
        if (HasFallDirection)            
			packet >> jump.sinAngle >> jump.cosAngle  >> jump.xyspeed;
    }

	if (HasSpline)
	{
	}
}
#include "Transport.h"
void MovementInfo::UpdatePositionByTransport(uint32 time)
{
	if (!transport.guid.IsEmpty())
	{
		WorldPosition transportPos;
		if (!m_game.m_object.GetTransportPosition(transport.guid, transportPos, time, NULL))
		{
			m_game.Log(1, _T("Not get the transport position"));
			return;
		}
		transport.time = time;
		*pos = transport.pos;
		TransportBase::CalculatePassengerPosition(*pos, transportPos);
	}

}
void MovementInfo::UpdateTransportTime()
{
	if (!transport.guid.IsEmpty() && transport.time == 0)
	{
		transport.time = m_game.m_object.GetTransportCreateCycleTime(transport.guid);
			//m_game.m_object.GetTransportServerTime(transport.guid);
	}
}

void MovementInfo::Append(OpcodeClient cmd, ByteBuffer& packet, bool bTrans)
{
	if (cmd == CMSG_MOVE_START_SWIM)
	{
		flags |= MOVEMENTFLAG_SWIMMING;
		//flags2 &= (~0x0200);
	}
	if (cmd == CMSG_MOVE_STOP_SWIM)
	{
		flags &= (~MOVEMENTFLAG_SWIMMING);
	}

	if (cmd == CMSG_MOVE_FALL_LAND || cmd == CMSG_MOVE_START_SWIM)
	{
		flags &= (~(MOVEMENTFLAG_FALLING | MOVEMENTFLAG_FALLING_FAR));
	}

	if (cmd == CMSG_MOVE_FALL_LAND || cmd == CMSG_MOVE_STOP_SWIM)
	{
		flags2 |= 0x0200;
	}

	WritePackedGuid(packet, guid);

	packet << flags << flags2 << flags3;

	packet << time;
	packet << *pos;
	packet << pitch << splineElevation;
	packet << (uint32)0 << (uint32)0;

	//if (!transport.guid.IsEmpty())
	//	HasStandingOnGameObject = true;
	//if (transport.guid.IsEmpty())
	//	HasStandingOnGameObject = false;
	packet.WriteBit(0);//HasStandingOnGameObjectGUID
	packet.WriteBit(bTrans || !transport.guid.IsEmpty());
	packet.WriteBit(/*force_write_jump_info || */(flags & MOVEMENTFLAG_FALLING) || jump.fallTime);
	packet.WriteBit(0);//HasSpline
	packet.WriteBit(0);//HeightChangeFailed
	packet.WriteBit(0);//RemoteTimeValid
	packet.WriteBit(0);//HasInertia
	packet.WriteBit(0);//HasAdvFlying
	packet.FlushBits();

	if (bTrans || !transport.guid.IsEmpty())
		packet << transport;
	//if (!transport.guid.IsEmpty())
	//	packet << transport.guid;

	if (/*force_write_jump_info || */(flags & MOVEMENTFLAG_FALLING) || jump.fallTime)
    {
		packet << jump.fallTime;
		packet << jump.zspeed;
		packet.WriteBit(cmd != CMSG_MOVE_START_SWIM && (jump.sinAngle != 0.0f || jump.cosAngle != 0.0f));
		packet.FlushBits();
		if (cmd != CMSG_MOVE_START_SWIM && (jump.sinAngle != 0.0f || jump.cosAngle != 0.0f))
        {
			packet << jump.cosAngle << jump.sinAngle << jump.xyspeed;
        }
    }

	TCHAR log[512];
	ToString(log, bTrans);
	m_game.Log(5, log);

	if (cmd == CMSG_MOVE_FALL_LAND || cmd == CMSG_MOVE_START_SWIM)
	{
		jump.fallTime = 0;
	}

}

void CMovement::SendMovementPacket(OpcodeClient cmd, bool bTrans)
{
	ByteBuffer packet(0x100);
	m_game.Lock();
	if (m_game.GetLastTimeSyncTick() > m_mi.time)//this will result to D/C
	{
		m_game.Log(2, _T("last sync tick is greater than movement time, update it to same"));
		m_mi.time = m_game.GetLastTimeSyncTick();
	}
	m_mi.Append(cmd, packet, bTrans);
	m_lastActiveRequest = m_mi.time;
	m_game.SendPacket(cmd, packet, true);
	m_game.Unlock();
	if (cmd == CMSG_MOVE_STOP)
	{
		uint32 tick = GetWoWTickCount();
		while (m_mi.time > tick)
		{
			//sometime the sleep is not worked so far
			Sleep(m_mi.time - tick);
			tick = GetWoWTickCount();
		}
	}
}

/////////////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////////////

void smallerFloat(float* value, float direction)
{
	int* i = (int*)value;
	if (direction > 0)
	{
		if (*i > 0)
			(*i) -= 1;
		else
			(*i) += 1;
	}
	else if (direction < 0)
	{
		if (*i > 0)
			(*i) += 1;
		else
			(*i) -= 1;
	}
}
WorldPosition CMovement::Forward(float d)
{
	WorldPosition result;
	result.x = m_mi.pos->x + d * ((double)m_mi.jump.cosAngle);
	result.y = m_mi.pos->y + d * ((double)m_mi.jump.sinAngle);
	smallerFloat(&result.x, m_mi.jump.cosAngle);
	smallerFloat(&result.y, m_mi.jump.sinAngle);
	//HeightStatus status = HEIGHT_STATUS_MAP;
	//result.z = m_game.m_map.GetMyHeight(result.x, result.y, m_mi.pos->z, m_mi.pos->z + 1, m_mi.pos->z - 1, m_game.m_map.GetGroundHeight(result.x, result.y), m_mi.pos->z, status);
	//if (fabs(result.z - m_mi.pos->z) > 1.f)
		//result.z = m_mi.pos->z;//changed to much
	result.z = m_mi.pos->z;
	return result;
}

CMovement::GroundState CMovement::Update(unsigned short expectedCmd, float speed, uint32 when, float fallingFromHeight, uint32 fallTime, PathGenerator* pg)
{
	GroundState result = ON_GROUND;
	const static float max_z_up_scale = tan(50.f / 90.f * M_PI / 2);
	const static float max_z_down_scale = tan(50.f / 90.f * M_PI / 2);

	bool isSwimming = (m_mi.flags & MOVEMENTFLAG_SWIMMING);
	const uint32 piece = isSwimming ? SWIM_TIME_PIECE : MAX_MOVE_TIME_PIECE;

	if (when == 0)
	{
		when = GetWoWTickCount();
		if (expectedCmd == CMSG_MOVE_STOP)
		{
			while (m_mi.time > when)
			{
				Sleep(m_mi.time - when);
				when = GetWoWTickCount();
			}
		}
	}
	if (when < m_mi.time)
		when = m_mi.time;
	uint32 ticks = when - m_mi.time;
	if (ticks > piece)
	{
		ticks = piece;
		when = m_mi.time + piece;
	}
	/*if (expectedCmd == CMSG_MOVE_HEARTBEAT)
	{
		if (ticks >= MOVE_TIME_PIECE - 50)
			ticks = MOVE_TIME_PIECE;
		else
			ticks = MOVE_COMPLEX_TIME_PIECE;
		when = m_mi.time + ticks;
	}*/
	//m_mi.jump.xyspeed = m_game.m_player.m_player->GetSpeed(isSwimming ? MOVE_SWIM : MOVE_RUN);�ھ�������ٶȵĵط��޸�
	//ticks = 500;
	double step = ((double)m_mi.xyspeed) * ticks * (speed == 0 ? 1 : speed) / 1000.0;
	//float step = m_mi.xyspeed * ticks * (speed == 0 ? 1 : speed) / 1000.0;
	float stepz = max_z_up_scale * step;
	float max_z = stepz + 1.f;
	//if (max_z < 1.f) 
	//	max_z = 1.f;
	float pitchz = 0.f;
	if (m_mi.zspeed != 0.f)
		pitchz = m_mi.zspeed * ticks / 1000 * ((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? -1.f : 1.f);

	float top = m_mi.pos->z + max_z;
	float bottom = m_mi.pos->z - max_z;
	float realBottom = m_mi.pos->z - max_z_down_scale * step;
	if (m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING))
	{
		float nextz = m_mi.pos->z + pitchz;
		top = max(nextz, m_mi.pos->z + stepz);
		bottom = min(nextz, m_mi.pos->z - stepz);
		realBottom = bottom;
	}
	float oldx = m_mi.pos->x;
	float oldy = m_mi.pos->y;
	float oldz = m_mi.pos->z;
	HeightStatus oldheightStatus = m_heightStatus;
	float hoverHeight = m_game.GetHoverHeight();
	float collisionHeight = hoverHeight * m_game.m_player.GetCollisionHeight();
	float swimheight = collisionHeight * SWIM_SCALE;
	if (m_heightStatus == HEIGHT_STATUS_UNKNONW)
	{
		LiquidData data;
		ZLiquidStatus inwater = m_game.m_map.getLiquidStatus(m_mi.pos->x, m_mi.pos->y, m_mi.pos->z, m_mi.pos->z, MAP_ALL_LIQUIDS, swimheight, &data);
		if (inwater & LIQUID_MAP_UNDER_WATER)
			m_heightStatus = HEIGHT_STATUS_WATER;
		else
		{
			if (inwater == LIQUID_MAP_NO_WATER)
				data.depth_level = m_game.m_map.GetGroundHeight(m_mi.pos->x, m_mi.pos->y);
			if (data.depth_level == m_mi.pos->z)
				m_heightStatus = HEIGHT_STATUS_MAP;
			else
				m_heightStatus = HEIGHT_STATUS_VMAP;
		}
	}

	if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
	{
		m_mi.pos->x -= step * ((double)m_mi.jump.cosAngle);
		m_mi.pos->y -= step * ((double)m_mi.jump.sinAngle);
		smallerFloat(&m_mi.pos->x, m_mi.jump.cosAngle);
		smallerFloat(&m_mi.pos->y, m_mi.jump.sinAngle);
	}
	else if (m_mi.flags & MOVEMENTFLAG_FORWARD)
	{
		m_mi.pos->x += step * ((double)m_mi.jump.cosAngle);
		m_mi.pos->y += step * ((double)m_mi.jump.sinAngle);
		smallerFloat(&m_mi.pos->x, m_mi.jump.cosAngle);
		smallerFloat(&m_mi.pos->y, m_mi.jump.sinAngle);
	}
	m_game.MapUpdate(m_mi.pos->x, m_mi.pos->y);
	float pgz = INVALID_HEIGHT;
	bool hitmodel = false;
	if (speed == 1.0f)
	{
		float z = m_mi.pos->z;
		if (pg && pg->GetHeight(m_mi.pos->x, m_mi.pos->y, pgz))
			z = pgz;
		else
			m_game.Log(5, _T("No PG height found: %f %f %f"), m_mi.pos->x, m_mi.pos->y, z);
		float vmap_z = INVALID_HEIGHT;
		LiquidData data;
		//human height 2.03126550, seems swimming 1.8 ~
		//if swimming, the swimming height is little bit higher than collision height
		float testz = (m_mi.flags & MOVEMENTFLAG_SWIMMING) ? m_mi.pos->z/* - swimheight as we already in the water, dont do this*/ - 0.001f : realBottom;
		if (m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING) && m_mi.zspeed != 0.f)
			testz = m_mi.pos->z + pitchz;
		ZLiquidStatus inwater = m_game.m_map.getLiquidStatus(m_mi.pos->x, m_mi.pos->y, testz, z + 0.26666f, MAP_ALL_LIQUIDS, swimheight, &data);
		if (inwater == LIQUID_MAP_NO_WATER)
		{
			data.depth_level = m_game.m_map.GetGroundHeight(m_mi.pos->x, m_mi.pos->y);
		}
		if (inwater)
			m_game.Log(5, _T("water, liquid:%f ground height:%f, swimming height:%f"), data.level, data.depth_level, swimheight);
		//player can't below the ground
		if (inwater && (data.depth_level + 0.01f) > m_mi.pos->z)
		{
			//z = data.depth_level + 0.01f;
			//inwater = m_game.m_map.getLiquidStatus(m_mi.pos->x, m_mi.pos->y, z, z, MAP_ALL_LIQUIDS, m_game.GetHoverHeight(), &data);
		}
		if (!(m_mi.flags & MOVEMENTFLAG_FALLING))
		{
			//check vheight if we over bridges
			HeightStatus heightStatus = HEIGHT_STATUS_UNKNONW;
			float zz = m_game.m_map.GetMyHeight(m_mi.pos->x, m_mi.pos->y, z, top, bottom, data.depth_level, oldz, heightStatus);
			m_game.Log(5, _T("PGZ:%f calculated Z:%f"), pgz, zz);
			if (!inwater)
			{
				z = data.depth_level = zz;
				m_heightStatus = heightStatus;
			}
			if (heightStatus == HEIGHT_STATUS_VMAP || heightStatus == HEIGHT_STATUS_MAP)
			{
				if (inwater && zz > data.level - swimheight)
				{
					m_heightStatus = heightStatus;
					z = zz;
					data.depth_level = z;
					inwater = LIQUID_MAP_ABOVE_WATER;
					if (data.depth_level > bottom)
						bottom = data.depth_level;
				}
			}
		}
		if ((m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING)) && (inwater & LIQUID_MAP_UNDER_WATER))
		{
			if (pitchz > 0.f)
			{
				top = m_mi.pos->z + pitchz + 0.01f;
				realBottom = bottom = m_mi.pos->z;
			}
			else if (pitchz < 0.f)
			{
				top = m_mi.pos->z;
				realBottom = bottom = m_mi.pos->z + pitchz - 0.01f;
			}
			else
			{
				top = m_mi.pos->z + 0.1f;
				realBottom = bottom = m_mi.pos->z - 0.1f;
			}
		}
		if (inwater)
		{
			//water map is not ready
			/*if (m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING))
			{
				//try hit modle
				VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
				float fromx = oldx;
				float fromy = oldy;
				float fromz = oldz + collisionHeight;
				float tox = m_mi.pos->x;
				float toy = m_mi.pos->y;
				float toz = m_mi.pos->z + pitchz + collisionHeight;
				float hitx1, hity1, hitz1, dist1 = FLT_MAX, hitx2, hity2, hitz2, dist2 = FLT_MAX;

				vmgr->getObjectHitPos(m_game.GetMapID(), fromx, fromy, fromz, tox, toy, toz, hitx1, hity1, hitz1, dist1);
				fromz = oldz;
				toz = m_mi.pos->z + pitchz;
				vmgr->getObjectHitPos(m_game.GetMapID(), fromx, fromy, fromz, tox, toy, toz, hitx2, hity2, hitz2, dist2);
				if (dist1 < dist2)
				{
					m_game.Log(5, _T("fly/swim hit object:%f, %f, %f, %f"), hitx1, hity1, hitz1, dist1);
					m_mi.pos->x = hitx1;
					m_mi.pos->y = hity1;
					//m_mi.pos->z = hitz1 - collisionHeight;
					pitchz = hitz1 - collisionHeight - m_mi.pos->z;
					hitmodel = true;
				}
				else if (dist2 < dist1)
				{
					m_game.Log(5, _T("fly/swim hit object:%f, %f, %f, %f"), hitx2, hity2, hitz2, dist2);
					m_mi.pos->x = hitx2;
					m_mi.pos->y = hity2;
					//m_mi.pos->z = hitz2;
					pitchz = hitz2 - m_mi.pos->z;
					hitmodel = true;
				}
				if (hitmodel)
				{
					float nextz = m_mi.pos->z + pitchz;
					top = max(nextz, m_mi.pos->z + stepz);
					bottom = min(nextz, m_mi.pos->z - stepz);
					realBottom = bottom;

				}
			}*/

			//update water status
			float startSwim = data.level - swimheight;
			if (startSwim > data.depth_level)
			{
				if (m_mi.flags & MOVEMENTFLAG_SWIMMING)//its for sure
					inwater = LIQUID_MAP_UNDER_WATER;
				else if (!(m_mi.flags & MOVEMENTFLAG_WATERWALKING))//no matter how much pitchz it is
					inwater = LIQUID_MAP_UNDER_WATER;
			}

		}
		if ((inwater & (LIQUID_MAP_UNDER_WATER | LIQUID_MAP_IN_WATER | LIQUID_MAP_ABOVE_WATER)) && (m_mi.flags & MOVEMENTFLAG_WATERWALKING) && m_mi.pitch == 0.f && !(m_mi.flags & MOVEMENTFLAG_SWIMMING))// && ((inwater & LIQUID_MAP_ABOVE_WATER) || (inwater & LIQUID_MAP_WATER_WALK) || (inwater & LIQUID_MAP_IN_WATER)))
		{
			if (inwater & LIQUID_MAP_ABOVE_WATER && z > data.level)
			{
				//keep it
			}
			else
			{
				z = data.level;
				if (inwater & LIQUID_MAP_UNDER_WATER)
					result = CAN_PITCHING_DOWN;
			}
		}
		else if ((inwater & LIQUID_MAP_UNDER_WATER))// && (data.level > (data.depth_level + 2.f)) && data.level > (m_mi.pos->z + 2.f))//z = -99999.00000 always low enough
		{
			//if (z == -99999.000000)
			//before we send the message CMSG_MOVE_START_SWIM, ensure we are really under the water
			z = data.level - swimheight;
			if (!(m_mi.flags & MOVEMENTFLAG_SWIMMING))
			{
				result = START_SWIMMING;
			}
			else
			{
				if (m_mi.pitch != 0.f)//swim up
				{
					float toz = m_mi.pos->z + pitchz;
					if (toz < z)
					{
						result = CAN_PITCHING_UP;
						z = toz;
					}
					else
						result = END_PITCHING;
				}
				else
				{
					if (m_mi.pos->z < z)//keep same
						z = m_mi.pos->z;
					if (z >= data.level - swimheight - 0.01f)
						result = CANT_PITCHING_UP;
				}

			}
			if (z > top)
			{
				z = top;
				result = END_PITCHING;
			}
			if (z <= data.depth_level + 0.001f)
			{
				z = data.depth_level + 0.001f;
				if (m_mi.pitch != 0.f && pitchz < 0.f)
				{
					result = END_PITCHING;
				}
			}
			if (hitmodel)
				result = END_PITCHING;

			m_heightStatus = HEIGHT_STATUS_WATER;
		}
		else
		{
			if (m_mi.flags & MOVEMENTFLAG_SWIMMING)
			{
				z = data.depth_level;
				//if ((z + 0.01f) < m_mi.pos->z)//ensure the height is higher than the ground 
				//	z = m_mi.pos->z;
				//else
				{
					z += 0.001f;
					if (z < m_mi.pos->z)
					{
						m_game.Log(5, _T("as we end swim, new height is below to the last height, use the last one instead"));
						z = m_mi.pos->z;//keep the last
					}
					result = END_SWIMMING;
					//m_mi.pitch = 0.f;
					m_heightStatus = HEIGHT_STATUS_MAP;
				}
			}
			else //if (pg && pg->GetHeight(m_mi.pos->x, m_mi.pos->y, pgz) && pgz >= bottom && pgz <= top)//rough height
			{
				if (m_mi.pitch != 0.f)
					result = END_PITCHING;
				else if (m_heightStatus == HEIGHT_STATUS_UNKNONW)
					result = STOP_AT_BARRIER;
			}
			//else
			//{
			//	uint32 flag = 0;
			//	vmap_z = m_game.m_map.GetVmapHeight(m_mi.pos->x, m_mi.pos->y, m_mi.pos->z, max_z, DEFAULT_HEIGHT_SEARCH/*max_z + stepz*//*max_z*/, &flag);
			//	z = m_game.m_map.CalculateHeight(z, data.depth_level, vmap_z, flag, max_z + stepz/*max_z*/);
			//	if (pg)
			//	{
			//		if (pgz != INVALID_HEIGHT)
			//			m_game.Log(2, _T("PG height overlapped:Map Height:%f, vmapz:%f, pgz:%f z:%f"), data.depth_level, vmap_z, pgz, z);
			//		else
			//			m_game.Log(2, _T("not get the valid height from PG, Map Height:%f, vmapz:%f z:%f"), data.depth_level, vmap_z, z);
			//	}
			//}
		}
		if (z != INVALID_HEIGHT)
		{
			if (m_mi.flags & MOVEMENTFLAG_FALLING)
			{
				uint32 falltime = when - fallTime;// m_mi.jump.fallTime + ticks;

				float newz = fallingFromHeight - CalculateFallingHeight(falltime);
				float hitz = inwater && (data.level - swimheight) > data.depth_level ? data.level - swimheight : data.depth_level;
				HeightStatus heightStatus;
				float vz = m_game.m_map.GetMyHeight(m_mi.pos->x, m_mi.pos->y, z, z, newz, hitz, oldz, heightStatus);
				if (heightStatus == HEIGHT_STATUS_VMAP && vz > hitz)
					hitz = vz;
				if (hitz < newz)
				{
					m_mi.pos->z = newz;
					m_mi.jump.fallTime = falltime;
				}
				else
				{
					//m_mi.jump.fallTime = CalculateFallingTime(hitz - fallingFromHeight);
					// ticks = m_mi.jump.fallTime;
					// calculate new x and y
					//m_mi.pos.x and
					uint32 totolFallTime = CalculateFallingTime(fallingFromHeight - hitz);
					ASSERT(falltime >= totolFallTime);
					uint32 minusTicks = falltime - totolFallTime;
					ASSERT(ticks > minusTicks);
					ticks -= minusTicks;
					double step = ((double)m_mi.xyspeed) * ticks * (speed == 0 ? 1 : speed) / 1000.0;
					if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
					{
						m_mi.pos->x = oldx - step * ((double)m_mi.jump.cosAngle);
						m_mi.pos->y = oldy - step * ((double)m_mi.jump.sinAngle);
					}
					else if (m_mi.flags & MOVEMENTFLAG_FORWARD)
					{
						m_mi.pos->x = oldx + step * ((double)m_mi.jump.cosAngle);
						m_mi.pos->y = oldy + step * ((double)m_mi.jump.sinAngle);
					}
					when = m_mi.time + ticks;
					ASSERT(ticks == totolFallTime - m_mi.jump.fallTime);
					m_mi.jump.fallTime = totolFallTime;
					m_mi.pos->z = fallingFromHeight - CalculateFallingHeight(totolFallTime);// hitz;
					m_mi.flags &= (~MOVEMENTFLAG_FALLING);
					if (inwater && hitz <= data.level - swimheight)//here use hitz because the real z has changed, and may little higher than hitz
						m_mi.flags |= MOVEMENTFLAG_SWIMMING;

					if (m_mi.flags & MOVEMENTFLAG_SWIMMING)
						m_heightStatus = HEIGHT_STATUS_WATER;
					else if (m_mi.pos->z == vz)
						m_heightStatus = HEIGHT_STATUS_VMAP;
					else
						m_heightStatus = HEIGHT_STATUS_MAP;
				}

				//float newz = fallingFromHeight -  9.8 * (when - fallTime) * (when - fallTime) / 1000000;
				//if ((newz < z + 0.1 && newz > z - 0.1) || ticks < MOVE_COMPLEX_TIME_PIECE)
				/*if (newz < z + 0.1f)
				{
					result = END_JUMPING;
					m_mi.pos->z = z;
				}
				else
					m_mi.pos->z = newz;*/
			}
			else
			{
				//if (m_mi.pitch == 0.f)
				{
					if (z >= realBottom && z <= top)
						m_mi.pos->z = z;
					else
					{
						m_game.Log(5, _T("z:%f is not at the height range:%f  <<<>>>>   %f!!!"), z, top, realBottom);
						if (result == END_SWIMMING)
						{
							m_game.Log(5, _T("as end swiming we use the depth heigh, and will enlarge the move time later"));
							m_mi.pos->z = z;
						}
						else if (pgz != INVALID_HEIGHT && pgz > realBottom && pgz < top && data.depth_level != INVALID_HEIGHT && pgz > data.depth_level)
						{
							m_game.Log(5, _T("use pgz instead!!!"));
							m_mi.pos->z = pgz;
						}
						else
						{
							if (z > top)
								m_mi.pos->z = top;
							else
								m_mi.pos->z = realBottom;
						}
						//we dont check the waterwalk status because its already at swimming status
						if ((m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING)) && (inwater & LIQUID_MAP_UNDER_WATER))
						{
							//update pitch value and try again
							m_game.Log(5, _T("change pitch value and try again"));
							m_mi.pos->x = oldx;
							m_mi.pos->y = oldy;
							m_mi.pos->z = oldz;
							result = DONT_UPDATE_PITCH;
							float p = atan((z - m_mi.pos->z) / step);
							if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
								p = p * -1.f;
							m_mi.UpdatePitch(p, m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_SWIM_BACK : MOVE_SWIM));
							m_mi.time = when;

							return result;
						}
						else if ((result == START_SWIMMING || m_mi.flags & MOVEMENTFLAG_SWIMMING) && m_mi.pos->z > data.level - swimheight)
						{
							if (result == START_SWIMMING)
								result = ON_GROUND;
							else
								result = END_SWIMMING;
						}
						if (ticks < 100)
						{
							m_game.Log(5, _T("enlarge the move ticks to 100!"));
							when = m_mi.time + 100;
							uint32 now = GetWoWTickCount();
							while (when > now)
							{
								Sleep(when - now);
								now = GetWoWTickCount();
							}
						}
					}
				}
				//else
				//	m_mi.pos->z = z;
				if (data.depth_level != INVALID_HEIGHT && m_mi.pos->z < data.depth_level && m_heightStatus == HEIGHT_STATUS_MAP)
				{
					m_game.Log(5, _T("we will under ground, x:%f, y:%f, bottom:%f, top:%f, got z:%f, ground:%f!!!"), m_mi.pos->x, m_mi.pos->y, bottom, top, z, data.depth_level);
					m_mi.pos->x = oldx;
					m_mi.pos->y = oldy;
					m_mi.pos->z = oldz;
					m_heightStatus = oldheightStatus;
					result = STOP_AT_BARRIER;
				}
				/*else if (pgz >= bottom && pgz <= top)
				{
					m_game.Log(2, _T("Using PG height!"));
					if (pgz < realBottom)
						m_mi.pos->z = realBottom;
					else if (pgz >= top)
						m_mi.pos->z = top;
					else
						m_mi.pos->z = pgz;
				}
				else
				{
					m_game.Log(2, _T("using original height instead"));

				}*/
				////at last check the new height is below the ground and there's no vmap, we stop the step
				//if (data.depth_level != INVALID_HEIGHT && m_mi.pos->z < data.depth_level && vmap_z == INVALID_HEIGHT)
				//{
				//	vmap_z = m_game.m_map.GetVmapHeight(m_mi.pos->x, m_mi.pos->y, fmax(oldz + max_z, data.depth_level), 0.f, FLT_MAX, NULL);
				//	if (vmap_z == INVALID_HEIGHT)
				//	{
				//		m_game.Log(2, _T("stop this step as we will be beneath the ground with time gap:%d"), ticks);
				//		m_mi.pos->x = oldx;
				//		m_mi.pos->y = oldy;
				//		m_mi.pos->z = oldz;
				//		result = STOP_AT_BARRIER;
				//	}
				//}
			}
		}
	}
	else
	{
		float diff_z = m_z;
		if (max_z < fabs(m_z))
		{
			diff_z = max_z;
			if (m_z < 0.f)
				diff_z = diff_z * (-1.f);
		}
		m_mi.pos->z += diff_z;
		m_z -= diff_z;
		float z = m_game.m_map.GetGroundHeight(m_mi.pos->x, m_mi.pos->y);
		if (z > m_mi.pos->z && z != 0.f)
			m_mi.pos->z = z;
	}
	if (ticks < 50 && fabs(oldz - m_mi.pos->z) > 0.25f)
	{
		m_game.Log(5, _T("enlarge the move ticks to 50!"));
		when = m_mi.time + 50;
		uint32 now = GetWoWTickCount();
		while (when > now)
		{
			Sleep(when - now);
			now = GetWoWTickCount();
		}
	}

	//if (m_mi.flags & MOVEMENTFLAG_SWIMMING)
	//	m_mi.pitch = M_PI / 4;
	if (isSwimming)
	{
		//calculate the distance and time again, if not enough, sleep some ticks
		if (m_mi.pitch == 0.f || result == END_SWIMMING)
		{
			float dz = oldz - m_mi.pos->z;
			if (dz != 0.f)
			{
				float d = sqrtf(step * step + dz * dz);
				uint32 time = d * 1000 / m_mi.xyspeed + 1;
				if (time > ticks)
				{
					when += time - ticks;
					uint32 now = GetWoWTickCount();
					while (when > now)
					{
						Sleep(when - now);
						now = GetWoWTickCount();
					}
				}
			}
		}
	}

	//m_speed = m_runspeed * (speed == 0 ? 1 : speed);
	m_mi.time = when;
	return result;
}

bool CMovement::OnStart(float o, float pitch, float z)
{
	bool result = false;
	if (o != m_mi.pos->o)
	{
		m_mi.pos->o = o;
		m_mi.jump.cosAngle = cos(o);
		m_mi.jump.sinAngle = sin(o);
		result = true;
	}
	else
	{
		m_game.Log(5, _T("Same orientation!!!"));
	}
	m_mi.UpdatePitch(pitch, m_game.m_player.m_player->GetSpeed(m_mi.flags & MOVEMENTFLAG_BACKWARD ? ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM_BACK : MOVE_RUN_BACK) : ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN)));
	m_z = z;
	return result;
}
bool CMovement::UpdatePitch(float d, float endz, GroundState groundState)
{
	if (groundState == DONT_UPDATE_PITCH)
		return false;
	if ((m_mi.flags & MOVEMENTFLAG_SWIMMING) || groundState == CAN_PITCHING_DOWN)
	{
		//check if we are around the target
		bool pitchChanged = false;
		if (d < 15.f && fabs(endz - m_mi.pos->z) > 2.f && groundState != END_PITCHING /* && (m_game.m_player.m_currentMirrorTimer >= CAN_DIVE_MIRROR_TIMER || m_mi.pitch < 0.f)*/)
		{
			if (endz > m_mi.pos->z && groundState == CANT_PITCHING_UP)
				return false;
			float p = atan((endz - m_mi.pos->z) / d);
			//if (((m_mi.flags & MOVEMENTFLAG_BACKWARD) && p < 0.f) || ((m_mi.flags & MOVEMENTFLAG_FORWARD) && p > 0.f))
			if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
				p = p * -1.f;
			//not update if already bigger than this value
			if (fabs(p) > fabs(m_mi.pitch) || ((p < 0.f && m_mi.pitch >= 0.f) || (p > 0.f && m_mi.pitch <= 0.f)))
				pitchChanged = m_mi.UpdatePitch(p, m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_SWIM_BACK : MOVE_SWIM));
		}
		else if (m_mi.flags & MOVEMENTFLAG_SWIMMING)
		{
			if (m_mi.pitch != 0.f && fabs(endz - m_mi.pos->z) <= 2.f)
				pitchChanged = m_mi.UpdatePitch(0.f, m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_SWIM_BACK : MOVE_SWIM));
			//if we are under mirror
			else if (m_game.m_player.m_currentMirrorTimer <= START_PITCH_MIRROR_TIMER && m_mi.pitch >= 0.f)//util we dive to the target
			{
				pitchChanged = m_mi.UpdatePitch(M_PI / 2 * ((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? -1.f : 1.f), m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_SWIM_BACK : MOVE_SWIM));
			}
			else if (m_mi.pitch == 0.f && groundState == CAN_PITCHING_UP)
			{
				pitchChanged = m_mi.UpdatePitch(M_PI / 4 * ((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? -1.f : 1.f), m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_SWIM_BACK : MOVE_SWIM));
			}
		}
		return pitchChanged;
	}
	return false;
}
/*
type: 0 normal
type: 1 hide stop message
type: 2 hide start_forward message
*/
void CMovement::_runto(float fx, float fy, float fz, float endx, float endy, float endz, float speed, float distance, bool corpse, InnerRunningCallback* cb, PathGenerator* pg)
{
	if (IsRooted() || !AllowMove() || m_game.m_player.IsStunned())
	{
		m_game.Lock();
		if ((m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
			Update(CMSG_MOVE_STOP, speed, 0);
			SendPendingAckMessages();
			SendMovementPacket(CMSG_MOVE_STOP, false);
		}
		m_game.Unlock();
		m_game.Log(2, _T("player is rooted, cant move to destination right now"));
		return;
	}
	WorldPosition next;
	WorldPosition end;
	WorldPosition unitpos;
	float distance2d = 0.f;
	float unitDistance = 9999.f;
	bool clearForwardFlag = false;
	float minDistance = FLT_MAX;
	float size = 0.f;
	next.x = fx;
	next.y = fy;
	next.z = fz;
	end.x = endx;
	end.y = endy;
	end.z = endz;
	float steerx, steery, steerz;
	distance2d = m_game.m_player.m_player->GetTrueDistance2d(fx, fy);
	const WorldPosition& pos = m_game.m_player.GetPosition();
	VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);

	float d = m_game.m_player.m_player->GetDistance2d(end.x, end.y);
	if (d < distance && ((distance < 5.f && fabs(end.z - m_mi.pos->z) < 2.f) || (!(m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING)) && vmgr->isInLineOfSight(m_game.GetMapID(), pos.x, pos.y, pos.z + 2, end.x, end.y, end.z + 2))))
	{
		if ((m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			float o = CalculateOrientation(pos.x, pos.y, fx, fy, m_mi.flags & MOVEMENTFLAG_BACKWARD);
			if (fabs(o - m_mi.pos->o) > 0.05f)
			{
				//bool mainx = (abs(end.x - pos.x) < abs(end.y - pos.y)) ? false : true;
				//WorldPosition oldpos = pos;
				m_game.Lock();
				Update(CMSG_MOVE_SET_FACING, speed, 0);
				OnStart(CalculateOrientation(pos.x, pos.y, fx, fy, m_mi.flags & MOVEMENTFLAG_BACKWARD), 0.f, 0);//calculate once again
				SendPendingAckMessages();
				SendMovementPacket(CMSG_MOVE_SET_FACING, false);
				m_game.Unlock();
				//if (mainx ? (pos.x >= end.x) != (oldpos.x >= end.x) : (pos.y >= end.y) != (oldpos.y >= end.y))
				//	return;
			}
		}
		return;
	}
	float realspeed = speed == 0 ? 1 : speed;
	const uint32 runticks = m_stepMode ? 100 : MOVE_TIME_PIECE;
	const uint32 swimticks = min((uint32)SWIM_TIME_PIECE, runticks);
	const float runlength = ((float)runticks) / 1000.f;
	const float swimlength = ((float)swimticks) / 1000.f;
	const float TOLERANCE_TO_END = 0.2666666f;

	bool laststep = false;
	bool jumpmode = speed != 0.f && speed != 1.f;
	float fallingFromHeight = 0.f;
	uint32 last_stop_at_barrier = 0;
	GroundState groundState = ON_GROUND;
	uint32 lastSentTicks = GetWoWTickCount();
	bool jump = false;
	bool mainx = (fabs(next.x - pos.x) < fabs(next.y - pos.y)) ? false : true;
	bool hasnext = true;
	//uint32 cost = 0;
	while (!laststep)
	{
		if (m_game.m_action.IsActionEnd(corpse ? CActionState::_CORPSERUN : CActionState::_RUN))
		{
			m_game.Log(2, _T("run action ended"));
			return;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("pending state, break running"));
			if (cb)
				cb->result = RUN_RESULT_CROSSING_BORDER;
			m_game.Lock();
			if ((m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD))
			{
				m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
				Update(CMSG_MOVE_STOP, speed, 0);
				SendPendingAckMessages();
				SendMovementPacket(CMSG_MOVE_STOP, false);
			}
			m_game.Unlock();
			return;
		}
		bool interrupted = false;
		bool changingDirection = false;
		unsigned short expectedCmd = CMSG_MOVE_HEARTBEAT;
		uint32 normalticks = (m_mi.flags & MOVEMENTFLAG_SWIMMING) ? swimticks : runticks;
		uint32 ticks = jumpmode ? 20 : normalticks;
		float normal_len = ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? swimlength : runlength) * m_mi.xyspeed * realspeed;
		float hearbeat_len = normal_len + TOLERANCE_TO_END;
		uint32 Jerking = 0;
		bool stopAtLast = false;

		if ((m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			uint32 noww = GetWoWTickCount();
			if (noww > m_mi.time + 500) // means windows os jerk?
			{
				m_game.Log(5, _T("Windows OS Jerking, reset move time to current:%x, old move time:%x"), noww, m_mi.time);
				//SendMoveTimeSkipped(noww - m_mi.time);
				Jerking = noww - m_mi.time;
				m_mi.time = noww;
			}
			hasnext = false;
			if (cb && cb->IsInterrupted(stopAtLast))
			{
				ticks = 10;
				clearForwardFlag = true;
				laststep = true;
			}
			else
			{
				m_game.Log(5, _T("left d:%f, heartbeat d:%f"), distance2d, hearbeat_len);
				if (distance2d < hearbeat_len)
				{
					if (cb && cb->Callback(fx, fy, fz, end.x, end.y, end.z, steerx, steery, steerz, hearbeat_len))
					{
						//alway update, if the client force update the z info(when fly or swim at last step)
						next.z = fz;
						if (next.x != fx || next.y != fy)
						{
							float newo = CalculateOrientation(next.x, next.y, fx, fy, m_mi.flags & MOVEMENTFLAG_BACKWARD);
							//check if we have same orientation
							if (fabs(m_mi.pos->o - newo) < 0.01f)
							{
								next.x = fx;
								next.y = fy;
								next.z = fz;
								distance2d = m_game.m_player.m_player->GetTrueDistance2d(next.x, next.y);
								if (distance2d < normal_len - 0.001f)
								{
									if (cb->Callback(fx, fy, fz, end.x, end.y, end.z, steerx, steery, steerz, hearbeat_len))
										hasnext = true;
									else
										clearForwardFlag = true;
								}
								//m_game.Log(5, _T("has same orientation, left d:%f, heartbeat d:%f"), distance2d, hearbeat_len);
							}
							else
								hasnext = true;
						}
					}
					else
						//not found the new position, it's the last step
						clearForwardFlag = true;
					if (distance2d < hearbeat_len)
					{
						laststep = true;
						//add TOLERANCE_TO_END to avoid some spans,
						//sometimes we will kicked off by server if we just at the foot of walls
						ticks = distance2d * 1000.f / (m_mi.xyspeed * realspeed);
						expectedCmd = CMSG_MOVE_SET_FACING;
					}
				}
			}

			if (ticks > 200 && cb)
				cb->BetweendHearbeatCallback();

			//cost += GetWoWTickCount() - wowTick;
			/*if (mainx ? (pos.x + stepx >= end.x) != (pos.x >= end.x) : (pos.y + stepy >= end.y) != (pos.y >= end.y))
			{
				if (!(m_mi.flags & MOVEMENTFLAG_FALLING) || jumpmode)//otherwise we need fall_land then stop
				{
					laststep = true;
					//if (state == RUNSTATE_LAST_STEP	|| nextOrientation != m_mi.pos->o)//
					{
						expectedCmd = CMSG_MOVE_SET_FACING;
						ticks = distance2d * 1000 / (m_mi.jump.xyspeed * realspeed);
						if (ticks < 0)
							ticks = 0;
					}
				}
			}*/
			if (ticks < 10)
				ticks = 10;
			if (ticks > normalticks)
				ticks = normalticks;
			uint32 current = GetWoWTickCount();
			//while (current < ticks)
			if (current < (ticks + m_mi.time))
				//int32 sleepTicks = ticks;
				//while (sleepTicks > 0)
			{
				//uint32 current = GetWoWTickCount();
				uint32 sleepticks = ticks + m_mi.time - current;
				m_game.Log(5, _T("ticks=%d, sleep %d, current is:%x"), ticks, sleepticks, current);
				m_game.m_action.Reset(corpse ? CActionState::_CORPSERUN : CActionState::_RUN);
				interrupted = m_game.m_action.Lock(sleepticks);
				if (interrupted)
				{
					m_game.Log(5, _T("run interrupted:%x"), m_game.m_action.m_nMagic);
					if (cb)
						cb->Interrupted(m_game.m_action.m_nMagic);
				}
				current = GetWoWTickCount();
				if (interrupted && m_game.m_action.m_nMagic == SMSG_MOVE_SET_RUN_SPEED)
				{
					//if (current < (m_mi.time + 100) && (m_mi.time + 100 < sleepticks))
				}
				//interrupted = m_game.m_action.Lock(sleepTicks);
				//sleepTicks -= (GetWoWTickCount() - current);
			}
		}
		m_game.Lock();
		if (!(m_mi.flags & MOVEMENTFLAG_FORWARD) && !(m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			uint32 current = GetWoWTickCount();
			while (m_mi.time > current)
			{
				m_game.Log(2, _T("last end time is bigger than start time"));
				//current = m_mi.time;
				Sleep(m_mi.time - current);
				current = GetWoWTickCount();
			}
			m_mi.time = current;//just start moving...
		}
		else
		{
			if (!interrupted && HasBreakMessage())
			{
				interrupted = true;
				m_game.m_action.m_nMagic = HasBreakMessage();
			}
			if (!interrupted || (m_game.m_action.m_nMagic != CMSG_MOVE_TELEPORT_ACK && m_game.m_action.m_nMagic != SMSG_ON_MONSTER_MOVE))
			{
				WorldPosition oldpos = pos;
				uint32 oldtime = m_mi.time;
				if (!stopAtLast)
					groundState = Update(interrupted ? m_game.m_action.m_nMagic : expectedCmd, speed, /*(!interrupted && (expectedCmd == CMSG_MOVE_HEARTBEAT)) ? ticks + m_mi.time : 0*/interrupted ? 0 : ticks + m_mi.time, fallingFromHeight, m_startFallTime, pg);
				else
					m_mi.time += ticks;
				ticks = m_mi.time - oldtime;
				m_game.Log(2, _T("i got move time is %d from %x to %x"), ticks, oldtime, m_mi.time);

				if (!laststep && !(m_mi.flags & MOVEMENTFLAG_FALLING))
				{
					//if (mainx ? (pos.x >= end.x) != (oldpos.x >= end.x) : (pos.y >= end.y) != (oldpos.y >= end.y))
					//	laststep = true;
				}
				if (laststep && speed != 0.0f && speed != 1.0f)
					m_mi.pos->z = next.z;
				if (interrupted && m_game.m_action.m_nMagic != SMSG_MOVE_SET_RUN_SPEED)
				{
					if (m_game.m_action.m_nMagic == SMSG_HIGHEST_THREAT_UPDATE)//in combat
					{
						//if (cb)
						//	cb->IsInterrupted();//update result
					}
					laststep = true;
					clearForwardFlag = true;
				}
			}
			else
			{
				m_mi.time = GetWoWTickCount();
				if (m_game.m_action.m_nMagic == SMSG_ON_MONSTER_MOVE)
				{
					laststep = true;
					clearForwardFlag = true;
				}
			}
		}
		//update the orientation etc...
		if ((!laststep || (!clearForwardFlag)) && !(m_mi.flags & MOVEMENTFLAG_FALLING) && (!interrupted || m_game.m_action.m_nMagic == SMSG_MOVE_SET_RUN_SPEED))
		{
			d = m_game.m_player.m_player->GetDistance2d(end.x, end.y);
			if (fabsf(end.z - pos.z) < 2.f)
			{
				if (d < minDistance)
					minDistance = d;
				else if (minDistance < 6.f)
				{
					m_game.Log(3, _T("WARNING!WARNING:you are leaving the target min:%f now:%f"), minDistance, d);
				}
			}
			if (corpse && m_game.m_player.m_player->GetDistance(end.x, end.y, end.z) < distance)
			{
				m_game.Log(3, _T("pick corpse is now in the range"));
				laststep = true;
				//OnStart(o, zDiff);
				//m_mi.pos->o = o;
				clearForwardFlag = true;
			}
			else if (d < 0.25f && fabsf(end.z - pos.z) < 2.f)
			{
				m_game.Log(3, _T("we almost get to the dest"));
				laststep = true;
				//OnStart(o, zDiff);
				//m_mi.pos->o = o;
				clearForwardFlag = true;
			}
			else if (d <= distance && ((distance <= 5.0f && fabsf(end.z - pos.z) < 2.f) || (!(m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING)) && vmgr->isInLineOfSight(m_game.GetMapID(), pos.x, pos.y, pos.z + 2, end.x, end.y, end.z + 2))))
			{
				m_game.Log(3, _T("we got the target:the distance is %f and the target is in light"), d);
				laststep = true;
				//OnStart(o, zDiff);
				//m_mi.pos->o = o;
				clearForwardFlag = true;
			}
			else
			{
				float o = m_mi.pos->o;
				if (hasnext)
				{
					next.x = fx;
					next.y = fy;
					next.z = fz;
					OnStart(CalculateOrientation(pos.x, pos.y, next.x, next.y, m_mi.flags & MOVEMENTFLAG_BACKWARD), m_mi.pitch, next.z - pos.z);
				}
				distance2d = m_game.m_player.m_player->GetTrueDistance2d(next.x, next.y);
				changingDirection = o != m_mi.pos->o;
				m_game.Log(3, _T("distance to end %f and required:%f"), d, distance);

				if (!clearForwardFlag && cb && (m_mi.flags & (MOVEMENTFLAG_BACKWARD | MOVEMENTFLAG_FORWARD)) && m_game.m_player.IsDead() == 0)
				{
					float step = (distance2d < hearbeat_len) ? distance2d : normal_len;
					float x = m_mi.pos->x;
					float y = m_mi.pos->y;
					float z = m_mi.pos->z;
					if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
					{
						x -= step * m_mi.jump.cosAngle;
						y -= step * m_mi.jump.sinAngle;
					}
					else
					{
						x += step * m_mi.jump.cosAngle;
						y += step * m_mi.jump.sinAngle;
					}
					if (cb->CheckMonsters(x, y, z))
					{
						laststep = true;
						clearForwardFlag = true;
						m_game.Log(3, _T("check safe failed"), d);
					}
				}
			}
		}

		if (!(m_mi.flags & MOVEMENTFLAG_FORWARD) && !(m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			if (laststep && clearForwardFlag)
			{
				m_game.Log(2, _T("No need to start moving"));
				m_game.Unlock();
				return;
			}
		}

		if (groundState == STOP_AT_BARRIER)
		{
			last_stop_at_barrier++;
			//stop running if we cant get out of this
			if (last_stop_at_barrier > 0)
			{
				m_game.Log(2, _T("Stuck at the place, stop running now"));
				laststep = true;
				clearForwardFlag = true;
			}
		}
		else
			last_stop_at_barrier = 0;
		m_game.Log(3, _T("Move to x:%.02f y:%.02f z:%.02f, o:%.02f."), pos.x, pos.y, pos.z, pos.o);
		//if ((m_mi.flags & MOVEMENTFLAG_FORWARD))
		//	TimeSkipped();
		uint32 sentTicks = GetWoWTickCount();
		if (m_mi.time > (sentTicks))
			Sleep(m_mi.time - sentTicks);
		if (Jerking)
			SendMoveTimeSkipped(Jerking);
		if (m_ackMessages.size() > 0 && !jumpmode)
		{
			//if (laststep || interrupted)
			if (laststep || (interrupted && m_game.m_action.m_nMagic != CMSG_MOVE_TELEPORT_ACK))
			{
				//ByteBuffer packet(0x40);
				//m_mi.Append(state != RUNSTATE_LAST_STEP ? CMSG_MOVE_HEARTBEAT : CMSG_MOVE_STOP, packet);
				//m_game.SendPacket(state != RUNSTATE_LAST_STEP ? CMSG_MOVE_HEARTBEAT : CMSG_MOVE_STOP, packet);
			}
			SendPendingAckMessages();
		}
		bool juststart = false;
		if (!(m_mi.flags & MOVEMENTFLAG_FORWARD) && !(m_mi.flags & MOVEMENTFLAG_BACKWARD))
		{
			if (m_mi.flags & MOVEMENTFLAG_ROOT || interrupted)//this function is not start...prevent it...
			{
				m_game.Unlock();
				return;
			}
			if (!m_backward)
				m_mi.flags |= MOVEMENTFLAG_FORWARD;
			else
				m_mi.flags |= MOVEMENTFLAG_BACKWARD;
			OnStart(CalculateOrientation(pos.x, pos.y, next.x, next.y, m_mi.flags & MOVEMENTFLAG_BACKWARD), 0.f, next.z - pos.z);
			juststart = true;
		}
		else if (laststep && clearForwardFlag)//if last step...if it rooted the flag will be set in the message
		{
			m_mi.flags &= ~(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD);
			if (groundState == START_SWIMMING)
				m_mi.flags |= MOVEMENTFLAG_SWIMMING;
			else if (groundState == END_SWIMMING)
				m_mi.flags &= ~MOVEMENTFLAG_SWIMMING;
		}

		if (interrupted && (m_game.m_action.m_nMagic == SMSG_MOVE_SET_RUN_SPEED || m_game.m_action.m_nMagic == SMSG_MOVE_KNOCK_BACK) && !laststep)
		{
			interrupted = false;
			m_mi.UpdateSpeed(m_game.m_player.m_player->GetSpeed(m_mi.flags & MOVEMENTFLAG_BACKWARD ? ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM_BACK : MOVE_RUN_BACK) : ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN)));//for next calculation		
		}
		else if (!jumpmode)
		{
			lastSentTicks = sentTicks;

			ByteBuffer packet(0x100);
			OpcodeClient cmd = CMSG_MOVE_STOP;
			float tonextd = m_game.m_player.m_player->GetDistance2d(steerx, steery);
			if (juststart)
			{
				UpdatePitch(tonextd, steerz, groundState);
				if (m_mi.flags & MOVEMENTFLAG_BACKWARD)
					cmd = CMSG_MOVE_START_BACKWARD;
				else
					cmd = CMSG_MOVE_START_FORWARD;
			}
			else if (!laststep || (m_mi.flags & MOVEMENTFLAG_FORWARD) || (m_mi.flags & MOVEMENTFLAG_BACKWARD))
			{
				if (groundState == START_SWIMMING)
				{
					cmd = CMSG_MOVE_START_SWIM;
					m_mi.UpdatePitch(0.f, m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_SWIM_BACK : MOVE_SWIM));

				}
				else if (groundState == END_SWIMMING)
				{
					cmd = CMSG_MOVE_STOP_SWIM;
					//m_mi.jump.xyspeed = m_game.m_player.m_player->GetSpeed((m_mi.flags & MOVEMENTFLAG_BACKWARD) ? MOVE_RUN_BACK : MOVE_RUN);//for next calculation
				}
				else if (laststep || changingDirection)
					cmd = CMSG_MOVE_SET_FACING;
				else
					cmd = CMSG_MOVE_HEARTBEAT;

				if (groundState == END_SWIMMING)
					m_mi.UpdatePitch(0.f, m_game.m_player.m_player->GetSpeed(m_mi.flags & MOVEMENTFLAG_BACKWARD ? MOVE_RUN_BACK : MOVE_RUN));
				else if (cmd == CMSG_MOVE_STOP || groundState == END_PITCHING)
					m_mi.UpdatePitch(0.f, m_game.m_player.m_player->GetSpeed(m_mi.flags & MOVEMENTFLAG_BACKWARD ? ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM_BACK : MOVE_RUN_BACK) : ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN)));
				else if (groundState != DONT_UPDATE_PITCH && UpdatePitch(tonextd, next.z, groundState) && (cmd == CMSG_MOVE_HEARTBEAT || cmd == CMSG_MOVE_SET_FACING))
					cmd = CMSG_MOVE_SET_FACING_HEARTBEAT;
			}
			else //stop here
				m_mi.UpdatePitch(0.f, m_game.m_player.m_player->GetSpeed(m_mi.flags & MOVEMENTFLAG_BACKWARD ? ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM_BACK : MOVE_RUN_BACK) : ((m_mi.flags & MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN)));
			bool sent = false;
			//make sure the back speed is below forward speed
			//as SMSG_MOVE_SET_RUN_SPEED not notify the swim back speed
			if ((m_mi.flags & MOVEMENTFLAG_BACKWARD) && ((m_mi.flags & MOVEMENTFLAG_SWIMMING) || cmd == CMSG_MOVE_START_SWIM))
			{
				float forwardSpeed = m_game.m_player.m_player->GetSpeed(MOVE_SWIM);
				//m_mi.jump.xyspeed should be swim_back speed
				if (m_mi.jump.xyspeed > forwardSpeed)
					m_mi.UpdateSpeed(forwardSpeed * 4.5f / 7.0f);
			}
			if (m_mi.flags & MOVEMENTFLAG_FALLING)
			{
				m_mi.jump.fallTime = m_mi.time - m_startFallTime;
				if (!jump)
				{
					if (groundState == END_JUMPING)
					{
						m_startFallTime = 0;
						//m_mi.flags &= (~MOVEMENTFLAG_FALLING);
						//cmd = CMSG_MOVE_FALL_LAND;
						FallLand(m_mi.time);
						sent = true;
					}
					else
						laststep = false;
				}
				else //jump mode and
				{
					jump = false;
					FallLand(m_mi.time);
					m_mi.jump.zspeed = 0;//if jump mode, it has value, now reset it
					sent = true;
				}
			}
			//if we are at transport
			UpdateTransport();
			bool bTrans = !m_mi.transport.guid.IsEmpty();
			if (cmd == CMSG_MOVE_STOP && bTrans)
			{
				m_mi.transport.guid = 0;
				m_mi.transport.pos = *m_mi.pos;
				//m_mi.
				//m_mi.transport.sentTime = m_mi.time;
				cmd = CMSG_MOVE_CHANGE_TRANSPORT;
			}
			if (!sent || cmd == CMSG_MOVE_STOP)
				SendMovementPacket(cmd, bTrans);
			if (!clearForwardFlag)
				laststep = false;
			CheckAreaTriggers(pos);
		}
		else//jumpmode
		{
			if (m_ackMessages.size() > 0)
			{
				SendPendingAckMessages();
				if (interrupted && (m_game.m_action.m_nMagic == CMSG_MOVE_TELEPORT_ACK || m_game.m_action.m_nMagic == SMSG_MOVE_KNOCK_BACK))
				{
					m_game.Unlock();
					return;
				}
			}
			float jumpspeed = m_mi.jump.xyspeed;
			if (juststart)
			{
				m_mi.pos->x = next.x;
				m_mi.pos->y = next.y;
				m_mi.pos->z = next.z;
				m_mi.flags |= MOVEMENTFLAG_FORWARD;
				//m_mi.flags |= MOVEMENTFLAG_FALLING;
				//m_mi.flags2 &= ~(0x0800);
				jumpspeed = m_mi.jump.xyspeed * speed;
				ByteBuffer packet(0x40);
				m_mi.jump.xyspeed = jumpspeed;
				m_mi.jump.zspeed = -7.955547;
				m_mi.Append(CMSG_MOVE_HEARTBEAT, packet);
				m_game.SendPacket(CMSG_MOVE_HEARTBEAT, packet);
				m_mi.jump.fallTime = 0;
				/*m_mi.flags |= MOVEMENTFLAG_FALLING;
				packet.clear();
				m_mi.jump.xyspeed = jumpspeed;
				m_mi.jump.zspeed = -7.955547;
				m_mi.Append(CMSG_MOVE_JUMP, packet);
				m_game.SendPacket(CMSG_MOVE_JUMP, packet);*/
			}
			else
			{
				ByteBuffer packet(0x40);
				if (laststep)
				{
					/*m_mi.flags |= MOVEMENTFLAG_PENDING_STOP;
					m_mi.Append(CMSG_MOVE_STOP, packet);//last packet,ignore the jump speed
					m_game.SendPacket(CMSG_MOVE_STOP, packet);
					m_mi.flags &= (~MOVEMENTFLAG_PENDING_STOP) & (~MOVEMENTFLAG_FORWARD) & (~MOVEMENTFLAG_FALLING);
					packet.clear();
					m_mi.jump.fallTime = m_mi.time - m_startFallTime;//always update this before fallland
					m_mi.Append(CMSG_MOVE_FALL_LAND, packet);;
					m_game.SendPacket(CMSG_MOVE_FALL_LAND, packet);*/
					m_mi.flags &= ~MOVEMENTFLAG_FORWARD;
					m_mi.Append(CMSG_MOVE_FALL_LAND, packet);
					m_game.SendPacket(CMSG_MOVE_FALL_LAND, packet);

				}
				else
				{
					/*m_mi.jump.fallTime = m_mi.time - m_startFallTime;
					m_mi.flags &= ~MOVEMENTFLAG_FALLING;
					m_mi.Append(CMSG_MOVE_FALL_LAND, packet);
					m_game.SendPacket(CMSG_MOVE_FALL_LAND, packet);
					m_mi.flags |= MOVEMENTFLAG_FALLING;
					packet.clear();
					m_mi.jump.fallTime = 0;
					m_mi.jump.xyspeed = jumpspeed;
					m_mi.Append(CMSG_MOVE_JUMP, packet);
					m_game.SendPacket(CMSG_MOVE_JUMP, packet);*/
					ByteBuffer packet(0x40);
					m_mi.Append(CMSG_MOVE_HEARTBEAT, packet);
					m_game.SendPacket(CMSG_MOVE_HEARTBEAT, packet);
					m_mi.jump.fallTime = 0;
				}
			}
		}
		m_game.Unlock();
		laststep = (laststep || interrupted);
	}
}

/////////////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////////////

class RunningToPositionCallback : public InnerRunningCallback
{
public:
	RunningToPositionCallback(WoWGUID& r, CGame& game, float* dst, list<uint32>* l, list<LPCTSTR>* m, int min, int max, MonsterExcludeCallback* e, bool c, bool direct, bool check, RunningCallback* cb, std::map<WoWGUID, uint32>& g) :
		InnerRunningCallback(r),
		m_game(game),
		pgnext(m_game.m_cs, m_game.m_map),
		pos(m_game.m_player.GetPosition()),
		end(dst),
		//lids(l), 
		monsters(m),
		nMinLevel(min),
		nMaxLevel(max),
		excludes(e),
		corpse(c),
		direct_to_pos(direct),
		check_timeout(check),
		callback(cb),
		gathered(g)
	{
		if (l && l->size() > 0)
		{
			for (std::list<uint32>::iterator i = l->begin(); i != l->end(); i++)
			{
				lids[*i] = *i;
			}
		}
		//dtVcopy(end, dst);

	}

	void BuildPolyPath()
	{
		steerPos[0] = 0.f;
		steerPos[1] = 0.f;
		steerPos[2] = 0.f;
		at_end = false;
		onMypath = false;
		attacked = false;

		result = RUN_RESULT_INITIAL;
		next[2] = pos.x;
		next[0] = pos.y;
		next[1] = pos.z;
		m_game.UpdateMonstersPositions();

		if (!pgnext.GetFilter())
		{
			pgnext.CreateFilter(m_game.m_monsterGrid);
			pgnext.BuildPolyPath(next, end);
		}
		else
		{
			//we use the last time result to help it
			pgnext.BuildPolyPathReuse(next, end);

		}
		if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_SHORTCUT && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
		{
			result = RUN_RESULT_PATH_ERROR;
			m_game.Log(2, _T("run to position: Build poly path failed: %x"), pgnext.GetPathType());
		}
	}
	void Interrupted(uint32 reason)
	{
		if (reason == SMSG_QUEST_UPDATE_ADD_CREDIT)
			result = RUN_RESULT_QUEST_OBJECTIVE_UPDATED;
		else if (reason == SMSG_CONNECT_TO || reason == SMSG_NEW_WORLD)
			result = RUN_RESULT_CROSSING_BORDER;
		else if (reason == SMSG_HIGHEST_THREAT_UPDATE)
			result = RUN_RESULT_COMBAT;
		else
			result = RUN_RESULT_INTERRUPTED;
	}
	bool NormalCheck()
	{
		if (check_timeout && m_game.IsTimerOut())
		{
			m_game.Log(2, _T("run to position action: time out"));
			return false;
		}
		if (m_game.m_action.IsActionEnd(corpse ? CActionState::_CORPSERUN : CActionState::_RUN))
		{
			m_game.Log(2, _T("run to position:run action ended"));
			return false;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("run to position:pending state, break running"));
			result = RUN_RESULT_CROSSING_BORDER;
			return false;
		}

		WoWGUID attackme;
		if (!callback && !direct_to_pos && !(attackme = m_game.NeedAssistAllMonsters(true)).IsEmpty())
		{
			m_game.Log(2, _T("run to position:while we are running, we are under attack, break it!"));
			result = attackme;
			attacked = true;
			return false;
		}
		if (callback)
		{
			if (!callback->Callback(end[2], end[0], end[1]))
			{
				m_game.Log(5, _T("run to position:callback get new position error"));
				return false;
			}
		}
		if (fabsf(end[1] - pos.z) < 2.f && m_game.m_player.GetDistance2d(end[2], end[0]) < 0.5f)
		{
			result = RUN_RESULT_SUCCEED;
			return false;
		}
		//move this function here because it takes lots of time, may cause run d/c
		WoWGUID monster;
		if (lids.size() > 0/* || monsters*/ && //m_game.m_object.GetClosestMonster(lids, monsters, pos, 10000, nMinLevel, nMaxLevel, NULL, 0, &monster, excludes))
			m_game.GetSafeMonsterObject(&lids, NULL, NULL, m_game.m_player.GetPosition(), 60.f, &monster))
		{
			m_game.Log(2, _T("run to position:found monster:%x %x %x %x close to me, break patrol!"), monster);
			result = monster;
			return false;
		}

		/*if (m_game.m_player.GetDistance2d(end[2], end[0]) < 0.5f)
		{
			result = RUN_RESULT_SUCCEED;
			return false;
		}*/
		return true;
	}
	bool UpdateNextStep(float& x, float& y, float& z, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		float from[VERTEX_SIZE] = { pos.y, pos.z, pos.x };
		/*vertex_arrary tmp = Split(from, next);
		if (tmp.value[0] != next[0] || tmp.value[2] != next[2])
		{
			x = tmp.value[2];
			y = tmp.value[0];
			z = tmp.value[1];
			return true;
		}
		else*/
		{
			bool atEndPoly = TRUE;
			bool flyOrSwim = false;
			//if (pgnext.GetPathType() == PATHFIND_INCOMPLETE ? pgnext.GetPolyLength() < 20 : !pgnext.IsPositionAtEndPoly(end[2], end[0], end[1]))
			if (!dtVequal(end, steerPos) && !pgnext.IsSameStartEndPoint(next, end) && (pgnext.GetPathType() == PATHFIND_INCOMPLETE ? pgnext.GetPolyLength() < 10
				: ((pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], &atEndPoly) && pgnext._steerRefIndex > 5 && pgnext.GetHeightRefIndex() > 5)
					|| (pgnext.GetPathType() != PATHFIND_NORMAL && !atEndPoly && pgnext.GetPolyLength() <= 6)
					|| (pgnext.GetPathType() == PATHFIND_NORMAL && !atEndPoly && pgnext.GetPolyLength() <= 10))))//as monster move
				//|| pgnext.GetPathType() == PATHFIND_NORMAL && !atEndPoly))) this will result infinite loop -2359.733398, -2473.333252, 0.046192 -->>  -2362.473145, -2461.069580, -20.891283
			{
				m_game.Log(2, _T("run to position: Rebuild poly path:%d poly length:%d"), pgnext.GetPathType(), pgnext.GetPolyLength());
				//pgnext.ResetTo0();
				pgnext.Reset();
				m_game.UpdateMonstersPositions();
				//pgnext.BuildPolyPath(next, end);
				pgnext.BuildPolyPath(next, end);
				if (pgnext.GetPathType() == PATHFIND_INCOMPLETE && pgnext.GetPolyLength() < 5 && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], &atEndPoly))
				{
					m_game.Log(2, _T("run to position: stack: at last step"));
					result = RUN_RESULT_PATH_ERROR;
					return false;
				}
				if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_SHORTCUT && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
				{
					m_game.Log(2, _T("run to position: Build poly path failed: %x"), pgnext.GetPathType());
					result = RUN_RESULT_PATH_ERROR;
					return false;
				}
				steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
				at_end = false;
			}
			if (steerPos[0] == 0.f && steerPos[1] == 0.f && steerPos[2] == 0.f)
			{
				if (dtVequal(next, end))
				{
					y = steery = end[0];
					z = steerz = end[1];
					x = steerx = end[2];
					result = RUN_RESULT_SUCCEED;
					return true;
				}
				m_game.Log(5, _T("run to position:build point path from:%f, %f, %f to:%f, %f, %f"), next[2], next[0], next[1], end[2], end[0], end[1]);
				uint32 result2 = pgnext.BuildPointPath(next, end, steerPos);
				if (result2 == PATHFIND_NORMAL || result2 == PATHFIND_END_POINT)
				{
					if (pgnext.GetPathType() == PATHFIND_NORMAL && pgnext.GetPolyLength() == 1
						&& m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER
						&& m_game.IsSwimOrFly())
					{
						m_game.Log(5, _T("run to position:only 1 poly and we are swimming, directly use the end point"));
						dtVcopy(steerPos, end);
					}
					else
					{
						m_game.Log(5, _T("run to position:build point path result:%f %f %f"), steerPos[2], steerPos[0], steerPos[1]);
						if ((pgnext.GetPolyLength() < 5 || pgnext._steerRefIndex > pgnext.GetPolyLength() - 5) && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))//almost the last
						{
							//if (flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
							//	|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
							//{
							//	pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
							//	dtVcopy(steerPos, end);
							//	m_game.Log(5, _T("As we fly/swim, and we close to the dest, directly use the end point"));
							//}
						}
					}
					/*vertex_arrary tmp = Split(next, next2);
					x = tmp.value[2];
					y = tmp.value[0];
					z = tmp.value[1];*/
				}
				else
				{
					if ((flyOrSwim = (m_game.IsSwimOrFly()
							|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
						&& m_game.m_map.isInLineOfSight(pos.x, pos.y, pos.z + 2.f, end[2], end[0], end[1] + 2.f))
					{
						dtVcopy(steerPos, end);
						pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
						m_game.Log(5, _T("As we fly/swim, directly use the end point: %f %f %f"), end[2], end[0], end[1]);
					}
					else
					{
						m_game.Log(2, _T("run to position:build point path failed:%x"), pgnext.GetPathType());
						result = RUN_RESULT_PATH_ERROR;
						return false;
					}
				}
			}
			else
			{
				if (pgnext._steerRefIndex == pgnext.GetPolyLength() - 1 && !dtVequal(steerPos, end) && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))
				{
					if (flyOrSwim = (m_game.IsSwimOrFly()
						|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					{
						pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
						dtVcopy(steerPos, end);
						m_game.Log(5, _T("As we fly/swim, and steer to the last, directly use the end point"));
					}
				}
			}

			if (at_end && steerPos[0] != 0.f && steerPos[2] != 0.f && dtVdist2DSqr(steerPos, end) > 0.25f)
			{
				VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
				if (vmgr->isInLineOfSight(m_game.GetMapID(), next[2], next[0], next[1] + 2.f, end[2], end[0], end[1] + 2.f))
					dtVcopy(steerPos, end);
			}
			float next2[VERTEX_SIZE] = { steerPos[0], steerPos[1], steerPos[2] };
			steery = steerPos[0];
			steerz = steerPos[1];
			steerx = steerPos[2];
			pgnext.SplitPath(next, next2, heartbeat > 4.f ? 4.f : heartbeat, m_game.IsSwimOrFly() || flyOrSwim);
			/*
			//check if next step is dangerous
			if (!corpse && danger_check && m_game.m_monsterGrid.GetLastMonsterCloseTick() > pgnext.GetBuildTick() && m_game.IsDangerAround(next2[2], next2[0], next2[1], false, NULL))
			{
				m_game.Log(2, _T("run to position:next step is dangerous, quit run!"));
				result = RUN_RESULT_DANGER_AROUND;
				return false;
			}*/
			if (steerPos[0] == next2[0] && steerPos[2] == next2[2])
				steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
			x = next2[2];
			y = next2[0];
			z = next2[1];
			dtVcopy(next, next2);
			if (!at_end && steerPos[0] == end[0] && steerPos[2] == end[2])
				at_end = true;
			return true;
		}
	}
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}
		return false;
	}
	bool Callback(float& nextx, float& nexty, float& nextz, float& endx, float& endy, float& endz, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		if (callback)
		{
			endy = end[0];
			endz = end[1];
			endx = end[2];
		}
		if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_SHORTCUT && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
		{
			return false;
		}
		bool r = UpdateNextStep(nextx, nexty, nextz, steerx, steery, steerz, heartbeat);
		if (r)
		{
			/*WoWGUID monster;
			WorldPosition endpos;
			endpos.x = end[2];
			endpos.y = end[0];
			endpos.z = end[1];
			WorldPosition next;
			next.x = nextx;
			next.y = nexty;
			next.z = nextz;
			std::map<uint32, uint32> lid;
			lid[0] = 0;//dummy
			if (!direct_to_pos && m_game.m_object.GetClosestMonsterObject(&lid, NULL, pos, &endpos, &next, 10000, &monster, excludes))
			{
				m_game.Log(2, _T("run to position:found monster:%x %x %x %x on my path, this would attack me!"), monster);
				result = monster;
				onMypath = true;
				return false;
			}
			endx = end[2];
			endy = end[0];
			endz = end[1];*/
		}
		else
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
		}
		return r;
	}
	void BetweendHearbeatCallback()
	{
	}
	bool CheckMonsters(float nextx, float nexty, float nextz)
	{
		m_game.m_monsterGrid.UpdateCloseMonstersPositions();
		//check if next step is dangerous
		if (!corpse && danger_check && m_game.m_monsterGrid.GetLastMonsterCloseTick() > pgnext.GetBuildTick() && m_game.IsDangerAround(nextx, nexty, nextz, false, NULL))
		{
			m_game.Log(2, _T("run to position:next step is dangerous, quit run!"));
			result = RUN_RESULT_DANGER_AROUND;
			return true;
		}
		if (!corpse && danger_check && m_game.IsDangerAround(end[2], end[0], end[1], false, NULL))
		{
			m_game.Log(2, _T("run to position:around dest monster is dangerous, quit run!"));
			result = RUN_RESULT_DANGER_AROUND;
			return true;
		}
		//player is in combat, not need to check monsters on the path
		if (m_game.IsInCombat())
			return false;
		uint32 state = 0;
		WoWGUID monster = m_game.m_monsterGrid.GetAroundMonsters(nextx, nexty, nextz, 8, state, gathered);
		if (!monster.IsEmpty())
		{
			m_game.Log(2, _T("run to position: found monster:%I64x %I64x on my path, this would attack me, state:%d!"), monster._high, monster._low, state);
			WorldPosition upos;
			uint32 health;
			if (m_game.m_object.GetUnitPosition(monster, upos, NULL, 0, false) && m_game.m_object.GetUnitHealth(monster, health))
				m_game.Log(2, _T("monster position:%f, %f, %f, health:%d!"), upos.x, upos.y, upos.z, health);
			if (state < 3)
				onMypath = true;
			result = monster;
			return true;
		}
		return false;
	}

	CGame& m_game;
	const WorldPosition& pos;
	//list<uint32> *lids;
	map<uint32, uint32> lids;
	list<LPCTSTR>* monsters;
	int nMinLevel;
	int nMaxLevel;
	MonsterExcludeCallback* excludes;
	bool corpse;
	bool direct_to_pos;
	bool check_timeout;
	RunningCallback* callback;
	StepPathGenerator pgnext;
	float* end;// [VERTEX_SIZE] ;
	float next[VERTEX_SIZE];
	float steerPos[VERTEX_SIZE] = { 0.f, 0.f, 0.f };

	bool danger_check = true;
	bool at_end = false;
	std::map<WoWGUID, uint32>& gathered;

};

class UnitRunningCallback : public RunningCallback
{
public:
	UnitRunningCallback(CGame& game, WoWGUID& r, WoWGUID u) : m_game(game), result(r), unit(u) {};
	bool Callback(float& x, float& y, float& z)
	{
		WorldPosition upos;
		if (unit.IsCreature() ? !m_game.m_object.GetUnitPosition(unit, upos, NULL, 0, false) : !m_game.m_object.GetObjectPosition(unit, upos, NULL))
		{
			m_game.Log(2, _T("Get unit:%I64x %I64x position error!"), unit._high, unit._low);
			result = RUN_RESULT_UNKNOWN_ERROR;
			return false;
		}
		if (upos.x != x || upos.y != y || upos.z != z)
		{
			x = upos.x;
			y = upos.y;
			z = upos.z;
			m_game.Log(2, _T("Got unit new position ......x=%f y=%f z=%f"), upos.x, upos.y, upos.z);
		}
		return true;
	}
	CGame& m_game;
	WoWGUID unit;
	WoWGUID& result;

};

class RunningToUnitCallback : public RunningToPositionCallback
{
public:
	RunningToUnitCallback(WoWGUID& r, CGame& game, const WoWGUID u, bool fight, bool pull, bool direct, float* dst, bool check, MonsterExcludeCallback* excludes, std::map<WoWGUID, uint32>& g)
		: unitCallback(game, r, u), RunningToPositionCallback(r, game, dst, NULL, NULL, -1, -1, excludes, false, direct, check, NULL, g), unit(u), fight_mode(fight), pull_mode(pull)
	{
		callback = &unitCallback;
	};
	bool NormalCheck()
	{
		if (!RunningToPositionCallback::NormalCheck())
			return false;
		WoWGUID attackingme;
		uint32 health = -1;
		uint32 flag = 0;
		if ((!direct_to_pos && fight_mode && !(attackingme = m_game.NeedAssistAllMonsters(true)).IsEmpty() && (pull_mode || unit != attackingme) && (!excludes || !excludes->Callback(m_game.GetGamePlay(), attackingme, false))) ||
			(fight_mode && m_game.m_object.GetUnitHealth(unit, health) && health == 0) ||
			(fight_mode && (m_game.m_object.GetObjectDynamicFlag(unit, flag) && (flag & UNIT_DYNFLAG_TAPPED) && m_game.m_object.GetUnitTarget(unit) != m_game.GetID())) ||
			(fight_mode && (flag & UNIT_DYNFLAG_DEAD)))
		{
			//interupted the current movement and return;
			if (!attackingme.IsEmpty())
			{
				m_game.Log(2, _T("run to unit: while we are running, we are under attack/or need assist others, break it!"));
				attacked = true;
			}
			else if (fight_mode)
			{
				if (health == 0)
					m_game.Log(2, _T("run to unit: while we are running, target is dead!"));
				else
					m_game.Log(2, _T("run to unit: while we are running, target is tapped by other player!"));
			}
			result = attackingme;
			return false;
		}
		return true;
	}

	void BetweendHearbeatCallback()
	{
		float distance_target = FLT_MAX;
		if (fight_mode && unit.IsCreature() && (distance_target = m_game.m_player.GetDistance2d(unit, false, true)) < 30.f)//instant fight now
		{
			//if (m_game.m_player.GetTrueDistance2d(next[2], next[0]) > 3.f)//ensure this step takes enough time
																		  //casting function will consume some time
			{
				m_game.Log(5, _T("run to unit: fight mode:distance to target:%f"), distance_target);
				if (m_game.IsHostileTo(unit))
					m_game.InstantFight(unit, distance_target, true);
				else if (m_game.IsInParty(unit))
					m_game.InstantHeal(unit, distance_target);
			}
		}
	}
	bool CheckMonsters(float nextx, float nexty, float nextz)
	{
		gathered[unit] = GetWoWTickCount();
		return RunningToPositionCallback::CheckMonsters(nextx, nexty, nextz);
	}

	bool fight_mode;
	bool pull_mode = false;
	WoWGUID unit;
	UnitRunningCallback unitCallback;

};

class TraceUnitCallback : public RunningToPositionCallback
{
public:
	TraceUnitCallback(WoWGUID& r, CGame& game, const WoWGUID u, float* dst, std::map<WoWGUID, uint32>& g) 
		: RunningToPositionCallback(r, game, dst, NULL, NULL, -1, -1, NULL, false, false, false, NULL, g), 
		unit(u),
		unitCallback(game, r, u)
	{
		callback = &unitCallback;
	};
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}
		if (!m_game.IsMonsterTargetUs(unit))
		{
			m_game.Log(2, _T("trace unit: no longer target me, break it"));
			return TRUE;
		}
		uint32 health;
		if ((m_game.m_object.GetUnitHealth(unit, health) && health == 0) ||
			((m_game.m_object.GetObjectDynamicFlag(unit, health) && (health & UNIT_DYNFLAG_TAPPED) && m_game.m_object.GetUnitTarget(unit) != m_game.GetID())) ||
			((health & UNIT_DYNFLAG_DEAD)))
		{
			if (health == 0)
				m_game.Log(2, _T("trace unit: while we are running, target is dead!"));
			else
				m_game.Log(2, _T("trace unit: while we are running, target is tapped by other player!"));
			return TRUE;
		}
		return FALSE;
	}
	void BetweendHearbeatCallback()
	{
		float distance_target = FLT_MAX;
		if (unit.IsCreature() && (distance_target = m_game.m_player.GetDistance2d(unit, false, true)) < 30.f)//instant fight now
		{
			//if (m_game.m_player.GetTrueDistance2d(next[2], next[0]) > 3.f)//ensure this step takes enough time
																		  //casting function will consume some time
			{
				m_game.Log(5, _T("run to unit: fight mode:distance to target:%f"), distance_target);
				if (m_game.IsHostileTo(unit))
					m_game.InstantFight(unit, distance_target, true);
				else if (m_game.IsInParty(unit))
					m_game.InstantHeal(unit, distance_target);
			}
		}
	}
	bool CheckMonsters(float nextx, float nexty, float nextz)
	{
		return false;
	}
	WoWGUID unit;
	UnitRunningCallback unitCallback;

};

class FleeCallback : public InnerRunningCallback
{
public:
	FleeCallback(CGame& game, WoWGUID& r, float fr, BOOL k) : InnerRunningCallback(r),
		m_game(game), fleePath(m_game.m_cs, m_game.m_map), pos(m_game.m_player.GetPosition()), radius(fr), kite(k)
	{
		startpos = pos;
		fleePath.CreateFilter(m_game.m_monsterGrid);
	}
	void Reset()
	{
		fleePath.Reset();
		steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
	}
	void BuildFleePath()
	{
		BuildFleePath(pos.x, pos.y, pos.z);
	}
	void BuildFleePath(float x, float y, float z)
	{
		next[2] = x;
		next[0] = y;
		next[1] = z;
		m_game.UpdateMonstersPositions();
		G3D::Vector3 endPoint = fleePath.BuildPolyPath(next, radius);
		if (fleePath.GetPathType() != PATHFIND_NORMAL && fleePath.GetPathType() != PATHFIND_INCOMPLETE)
		{
			//fleePath.Reset();
			m_game.Log(2, _T("Flee: Build poly path failed: %x"), fleePath.GetPathType());
		}
		end[0] = endPoint.y;
		end[1] = endPoint.z;
		end[2] = endPoint.x;
		m_game.Log(2, _T("Flee to %f  %f  %f"), endPoint.x, endPoint.y, endPoint.z);
	}
	bool NormalCheck()
	{
		if (m_game.m_action.IsActionEnd(CActionState::_RUN))
		{
			m_game.Log(2, _T("run action ended"));
			return false;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("pending state, break flee"));
			result = RUN_RESULT_CROSSING_BORDER;
			return false;
		}
		if (!m_game.IsInCombat())
		{
			m_game.Log(2, _T("Flee:out of combat, break flee"));
			return false;
		}
		if (m_game.m_object.GetRangeMonsterAttackingme(m_game.GetID()).IsEmpty())
		{
			if (!m_game.m_player.AttackingMeIsDangerous())
			{
				m_game.Log(2, _T("Flee: no danger now"));
				result = RUN_RESULT_FLEE_NO_DANGER;
				return false;
			}
		}
		if (kite)
		{
			WoWGUID target = m_game.m_player.GetTarget();
			if (!target.IsEmpty() && m_game.m_player.m_combat.m_attacked == target)
			{
				uint32 health = 0;
				uint32 monster = 0;
				if (m_game.m_player.IsMelee()
					&& GetTickCount() > m_game.m_player.m_combat.m_nextSwingTick
					&& m_game.m_object.GetMonsterAttackMeCount(0, NULL) > 1
					&& (((health = m_game.m_player.GetHealthPercentage()) > MIN_KITE_HEALTH) && (health > 70 || (health > m_game.GetUnitHealthPercentage(target)))))
				{
					result = target;
					m_game.Log(2, _T("Flee: next swing ready"));
					return false;
				}
			}
		}
		return true;
	}
	bool UpdateNextStep(float& x, float& y, float& z, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		bool flyOrSwim = false;
		float from[VERTEX_SIZE] = { pos.y, pos.z, pos.x };
		if (m_game.m_player.GetDistance2d(end[2], end[0]) < (radius > 50.f ? radius - 50.f : 5.f))
		{
			m_game.Log(2, _T("Flee:Try next flee"));
			Reset();
			BuildFleePath(next[2], next[0], next[1]);
		}
		if (steerPos[0] == 0.f && steerPos[1] == 0.f && steerPos[2] == 0.f)
		{
			m_game.Log(5, _T("Flee: build point path from:%f, %f, %f to:%f, %f, %f"), next[2], next[0], next[1], end[2], end[0], end[1]);
			uint32 result2 = fleePath.BuildPointPath(next, end, steerPos);
			if (result2 == PATHFIND_NORMAL || result2 == PATHFIND_END_POINT)
			{
				m_game.Log(5, _T("Flee: build point path result:%f %f %f"), steerPos[2], steerPos[0], steerPos[1]);
				if ((fleePath.GetPolyLength() < 5 || fleePath._steerRefIndex > fleePath.GetPolyLength() - 5) && fleePath.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))//almost the last
				{
					//if (flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
					//	|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					//{
					//	fleePath._steerRefIndex = fleePath.GetPolyLength() - 1;
					//	dtVcopy(steerPos, end);
					//	m_game.Log(5, _T("As we fly/swim, and we close to the dest, directly use the end point"));
					//}
				}
			}
			else
			{
				if ((flyOrSwim = (m_game.IsSwimOrFly()
						|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					&& m_game.m_map.isInLineOfSight(pos.x, pos.y, pos.z + 2.f, end[2], end[0], end[1] + 2.f))
				{
					fleePath._steerRefIndex = fleePath.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, directly use the end point: %f %f %f"), end[2], end[0], end[1]);
				}
				else
				{
					m_game.Log(2, _T("Flee: build point path failed:%x"), fleePath.GetPathType());
					return false;
				}
			}
		}
		else
		{
			if (fleePath._steerRefIndex == fleePath.GetPolyLength() - 1 && !dtVequal(steerPos, end) && fleePath.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))
			{
				if (flyOrSwim = (m_game.IsSwimOrFly()
					|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
				{
					fleePath._steerRefIndex = fleePath.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, and steer to the last, directly use the end point"));
				}
			}
		}

		float next2[VERTEX_SIZE];
		steery = next2[0] = steerPos[0];
		steerz = next2[1] = steerPos[1];
		steerx = next2[2] = steerPos[2];
		fleePath.SplitPath(next, next2, heartbeat, m_game.IsSwimOrFly() || flyOrSwim);
		if (steerPos[0] == next2[0] && steerPos[2] == next2[2])
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		x = next2[2];
		y = next2[0];
		z = next2[1];
		dtVcopy(next, next2);
		return true;
	}
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}

		return FALSE;
	}
	bool Callback(float& nextx, float& nexty, float& nextz, float& endx, float& endy, float& endz, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		if (fleePath.GetPathType() != PATHFIND_NORMAL && fleePath.GetPathType() != PATHFIND_INCOMPLETE)
		{
			return false;
		}
		bool r = UpdateNextStep(nextx, nexty, nextz, steerx, steery, steerz, heartbeat);
		endx = end[2];
		endy = end[0];
		endz = end[1];
		return r;
	}
	void BetweendHearbeatCallback()
	{
		if (m_game.m_fight->InstantHeal(m_game, m_game.GetID()))
			return;
		uint32 healthPercentage = m_game.GetHealthPercentage();
		if (healthPercentage < 8)
		{
			uint8 bag, slot;
			WoWGUID item = m_game.m_player.m_itemmanager.GetPotion(false, m_game.GetLevel(), 0, bag, slot);
			if (!item.IsEmpty() && (m_game.m_player.UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF, 0)))
			{
			}
		}
	}
	bool CheckMonsters(float nextx, float nexty, float z)
	{
		return false;
	}

	CGame& m_game;
	float radius;
	const WorldPosition& pos;
	WorldPosition startpos;
	FleePathGenerator fleePath;
	float end[VERTEX_SIZE];
	float next[VERTEX_SIZE];
	float steerPos[VERTEX_SIZE] = { 0.f, 0.f, 0.f };
	BOOL kite;
};

class FightPathCallback : public InnerRunningCallback
{
public:
	FightPathCallback(CGame& game, const WoWGUID& t, WoWGUID& r, float fr, bool fm, bool meleeCheck) : InnerRunningCallback(r),
		m_game(game), target(t), fightPath(m_game.m_cs, m_game.m_map), pos(m_game.m_player.GetPosition()), radius(fr), fightmode(fm)
	{
		meleeTarget = !meleeCheck || (target.IsEmpty() ? true : m_game.IsMeleer(target));
		fightPath.CreateFilter(m_game.m_monsterGrid);

		BuildFightPath();
	}
	void BuildFightPath()
	{
		result = RUN_RESULT_UNKNOWN_ERROR;
		next[2] = pos.x;
		next[0] = pos.y;
		next[1] = pos.z;
		m_game.UpdateMonstersPositions();
		G3D::Vector3 endPoint = fightPath.BuildPolyPath(next, radius);
		if (fightPath.GetPathType() != PATHFIND_NORMAL)
		{
			m_game.Log(2, _T("Fight path: Build poly path failed: %x"), fightPath.GetPathType());
		}
		end[0] = endPoint.y;
		end[1] = endPoint.z;
		end[2] = endPoint.x;
		m_game.Log(5, _T("Fight path to %f  %f  %f"), endPoint.x, endPoint.y, endPoint.z);
	}
	bool IsBuildSucceed()
	{
		if (fightPath.GetPathType() != PATHFIND_NORMAL)
			return false;
		if (end[0] == -431602080.f)
			return false;

		return (fabs(pos.x - end[2]) > 0.5f || fabs(pos.y - end[0]) > 0.5f);
	}

	bool NormalCheck()
	{
		if (m_game.m_action.IsActionEnd(CActionState::_RUN))
		{
			m_game.Log(2, _T("run action ended"));
			return false;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("pending state, break fight path"));
			result = RUN_RESULT_CROSSING_BORDER;
			return false;
		}
		if (fightmode && !m_game.IsInCombat())
		{
			m_game.Log(2, _T("fight path:out of combat, break it"));
			return false;
		}
		if (!meleeTarget && !m_game.m_object.IsUnitAtMelee(target))
		{
			m_game.Log(2, _T("fight path:target not at melee state"));
			return false;
		}
		if (m_game.m_object.IsFleeing(target))
		{
			m_game.Log(2, _T("fight path:target is fleeing"));
			return false;
		}
		if (fabsf(end[1] - pos.z) < 2.f && m_game.m_player.GetDistance2d(end[2], end[0]) < 0.5f)
		{
			result = RUN_RESULT_SUCCEED;
			return false;
		}
		return true;
	}
	bool UpdateNextStep(float& x, float& y, float& z, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		bool flyOrSwim = false;
		float from[VERTEX_SIZE] = { pos.y, pos.z, pos.x };
		if (steerPos[0] == 0.f && steerPos[1] == 0.f && steerPos[2] == 0.f)
		{
			m_game.Log(5, _T("fight path: build point path from:%f, %f, %f to:%f, %f, %f"), next[2], next[0], next[1], end[2], end[0], end[1]);
			uint32 result2 = fightPath.BuildPointPath(next, end, steerPos);
			if (result2 == PATHFIND_NORMAL || result2 == PATHFIND_END_POINT)
			{
				m_game.Log(5, _T("fight path: build point path result:%f %f %f"), steerPos[2], steerPos[0], steerPos[1]);
				if ((fightPath.GetPolyLength() < 5 || fightPath._steerRefIndex > fightPath.GetPolyLength() - 5) && fightPath.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))//almost the last
				{
					//if (flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
					//	|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					//{
					//	fightPath._steerRefIndex = fightPath.GetPolyLength() - 1;
					//	dtVcopy(steerPos, end);
					//	m_game.Log(5, _T("As we fly/swim, and we close to the dest, directly use the end point"));
					//}
				}
			}
			else
			{
				if ((flyOrSwim = (m_game.IsSwimOrFly()
						|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					&& m_game.m_map.isInLineOfSight(pos.x, pos.y, pos.z + 2.f, end[2], end[0], end[1] + 2.f))
				{
					fightPath._steerRefIndex = fightPath.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, directly use the end point: %f %f %f"), end[2], end[0], end[1]);
				}
				else
				{
					m_game.Log(2, _T("fight path: build point path failed:%x"), fightPath.GetPathType());
					return false;
				}
			}
		}
		else
		{
			if (fightPath._steerRefIndex == fightPath.GetPolyLength() - 1 && !dtVequal(steerPos, end) && fightPath.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))
			{
				if (flyOrSwim = (m_game.IsSwimOrFly()
					|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
				{
					fightPath._steerRefIndex = fightPath.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, and steer to the last, directly use the end point"));
				}
			}
		}

		float next2[VERTEX_SIZE];
		steery = next2[0] = steerPos[0];
		steerz = next2[1] = steerPos[1];
		steerx = next2[2] = steerPos[2];
		fightPath.SplitPath(next, next2, heartbeat, m_game.IsSwimOrFly() || flyOrSwim);
		if (steerPos[0] == next2[0] && steerPos[2] == next2[2])
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		x = next2[2];
		y = next2[0];
		z = next2[1];
		dtVcopy(next, next2);
		return true;
	}
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}
		return FALSE;
	}
	bool Callback(float& nextx, float& nexty, float& nextz, float& endx, float& endy, float& endz, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		if (fightPath.GetPathType() != PATHFIND_NORMAL && fightPath.GetPathType() != PATHFIND_INCOMPLETE)
		{
			return false;
		}
		bool r = UpdateNextStep(nextx, nexty, nextz, steerx, steery, steerz, heartbeat);
		endx = end[2];
		endy = end[0];
		endz = end[1];
		return r;
	}
	void BetweendHearbeatCallback()
	{

	}
	bool CheckMonsters(float nextx, float nexty, float nextz)
	{
		m_game.m_monsterGrid.UpdateCloseMonstersPositions();
		uint32 state = 0;
		std::map<WoWGUID, uint32> gathered;
		WoWGUID monster = m_game.m_monsterGrid.GetAroundMonsters(nextx, nexty, nextz, 8, state, gathered);
		if (!monster.IsEmpty() && state > 1)//really close
		{
			m_game.Log(2, _T("Fight path: found monster:%I64x %I64x close to me, this would attack me, state:%d!"), monster._high, monster._low, state);
			result = RUN_RESULT_DANGER_AROUND;
			return true;
		}
		return false;
	}
	CGame& m_game;
	const WoWGUID& target;
	bool meleeTarget = false;
	bool fightmode = true;
	float radius;
	const WorldPosition& pos;
	SafeFightPathGenerator fightPath;
	float end[VERTEX_SIZE];
	float next[VERTEX_SIZE];
	float steerPos[VERTEX_SIZE] = { 0.f, 0.f, 0.f };
	BOOL kite;
};

class PullCallback : public InnerRunningCallback
{
public:
	PullCallback(CGame& game, const WoWGUID& monster, WoWGUID& r, float maxraidus, float minradius, float scortRadius) : InnerRunningCallback(r),
		m_game(game), target(monster), pullPath(m_game.m_cs, m_game.m_map), pos(m_game.m_player.GetPosition()), max_radius(maxraidus), min_radius(minradius), scort_radius(scortRadius)
	{
		result = RUN_RESULT_SUCCEED;
		pullPath.CreateFilter(m_game.m_monsterGrid);
		BuildPullPath(pos.x, pos.y, pos.z);
	}
	void BuildPullPath(float x, float y, float z)
	{
		next[2] = x;
		next[0] = y;
		next[1] = z;
		m_game.UpdateMonstersPositions();
		WorldPosition upos;
		if (m_game.m_object.GetUnitPosition(target, upos, NULL, 0, false))
		{
			float targetPos[3] = {upos.y, upos.z, upos.x};
			G3D::Vector3 endPoint = pullPath.BuildPolyPath(next, targetPos, max_radius, min_radius);
			if (pullPath.GetPathType() != PATHFIND_NORMAL)
			{
				//fleePath.Reset();
				m_game.Log(2, _T("Pull: Build poly path failed: %x"), pullPath.GetPathType());
			}
			end[0] = endPoint.y;
			end[1] = endPoint.z;
			end[2] = endPoint.x;
			m_game.Log(2, _T("Pull to %f  %f  %f"), endPoint.x, endPoint.y, endPoint.z);
		}
	}
	bool NormalCheck()
	{
		if (m_game.m_action.IsActionEnd(CActionState::_RUN))
		{
			m_game.Log(2, _T("run action ended"));
			return false;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("pending state, break pull"));
			result = RUN_RESULT_CROSSING_BORDER;
			return false;
		}
		if (!m_game.IsInCombat())
		{
			m_game.Log(2, _T("Pull:out of combat, break pull"));
			return false;
		}
		if (pullPath.GetPathType() != PATHFIND_NORMAL)
		{
			result = RUN_RESULT_PATH_ERROR;
			return false;
		}
		return true;
	}
	bool UpdateNextStep(float& x, float& y, float& z, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		bool flyOrSwim = false;
		float from[VERTEX_SIZE] = { pos.y, pos.z, pos.x };
		if (steerPos[0] == 0.f && steerPos[1] == 0.f && steerPos[2] == 0.f)
		{
			m_game.Log(5, _T("Pull: build point path from:%f, %f, %f to:%f, %f, %f"), next[2], next[0], next[1], end[2], end[0], end[1]);
			uint32 result2 = pullPath.BuildPointPath(next, end, steerPos);
			if (result2 == PATHFIND_NORMAL || result2 == PATHFIND_END_POINT)
			{
				m_game.Log(5, _T("Pull: build point path result:%f %f %f"), steerPos[2], steerPos[0], steerPos[1]);
				if ((pullPath.GetPolyLength() < 5 || pullPath._steerRefIndex > pullPath.GetPolyLength() - 5) && pullPath.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))//almost the last
				{
					//if (flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
					//	|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					//{
					//	pullPath._steerRefIndex = pullPath.GetPolyLength() - 1;
					//	dtVcopy(steerPos, end);
					//	m_game.Log(5, _T("As we fly/swim, and we close to the dest, directly use the end point"));
					//}
				}
			}
			else
			{
				if ((flyOrSwim = (m_game.IsSwimOrFly()
						|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					&& m_game.m_map.isInLineOfSight(pos.x, pos.y, pos.z + 2.f, end[2], end[0], end[1] + 2.f))
				{
					pullPath._steerRefIndex = pullPath.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, directly use the end point: %f %f %f"), end[2], end[0], end[1]);
				}
				else
				{
					m_game.Log(2, _T("Pull: build point path failed:%x"), pullPath.GetPathType());
					return false;
				}
			}
		}
		else
		{
			if (pullPath._steerRefIndex == pullPath.GetPolyLength() - 1 && !dtVequal(steerPos, end) && pullPath.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))
			{
				if (flyOrSwim = (m_game.IsSwimOrFly()
					|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
				{
					pullPath._steerRefIndex = pullPath.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, and steer to the last, directly use the end point"));
				}
			}
		}

		float next2[VERTEX_SIZE];
		steery = next2[0] = steerPos[0];
		steerz = next2[1] = steerPos[1];
		steerx = next2[2] = steerPos[2];
		pullPath.SplitPath(next, next2, heartbeat, m_game.IsSwimOrFly() || flyOrSwim);
		if (steerPos[0] == next2[0] && steerPos[2] == next2[2])
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		x = next2[2];
		y = next2[0];
		z = next2[1];
		dtVcopy(next, next2);
		return true;
	}
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}
		WorldPosition upos;
		if (m_game.m_object.GetUnitPosition(target, upos, NULL, 0, false))
		{
			VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
			if (!vmgr->isInLineOfSight(m_game.GetMapID(), pos.x, pos.y, pos.z + 2.f, upos.x, upos.y, upos.z + 2.f))
			{
				//double check, for we are hiding correctly
				WorldPosition pos2 = m_game.m_player.m_movement.Forward(1.f);
				if (!vmgr->isInLineOfSight(m_game.GetMapID(), pos2.x, pos2.y, pos2.z + 2.f, upos.x, upos.y, upos.z + 2.f))
				{
					m_game.Log(5, _T("as moster is not in line of sight, break pull"));
					return true;
				}
			}
		}
		if (m_game.IsNotTargetMe(target))
		{
			m_game.Log(2, _T("target has changed while pulling"));
			return true;
		}
		list<WoWGUID> arounds;
		m_game.m_object.GetHostileMonsters(upos, scort_radius + 5.f, 6.f, arounds);
		if (arounds.size() == 0)
		{
			float d = m_game.m_player.GetDistance2d(upos.x, upos.y);
			WoWGUID othermonster;
			if (d > 10.f)
				othermonster = m_game.m_monsterGrid.GetMonsterOnThePath(pos.x, pos.y, pos.z, upos.x, upos.y, upos.z, m_game.m_object.GetUnitLevel(target));
			if (othermonster.IsEmpty())
			{
				m_game.Log(2, _T("Only the target monster around, break the pull"));
				return true;
			}
		}
		return FALSE;
	}
	bool Callback(float& nextx, float& nexty, float& nextz, float& endx, float& endy, float& endz, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		if (pullPath.GetPathType() != PATHFIND_NORMAL && pullPath.GetPathType() != PATHFIND_INCOMPLETE)
		{
			return false;
		}
		bool r = UpdateNextStep(nextx, nexty, nextz, steerx, steery, steerz, heartbeat);
		endx = end[2];
		endy = end[0];
		endz = end[1];
		return r;
	}
	void BetweendHearbeatCallback()
	{
		if (m_game.m_fight->InstantHeal(m_game, m_game.GetID()))
			return;
		uint32 healthPercentage = m_game.GetHealthPercentage();
		if (healthPercentage < 8)
		{
			uint8 bag, slot;
			WoWGUID item = m_game.m_player.m_itemmanager.GetPotion(false, m_game.GetLevel(), 0, bag, slot);
			if (!item.IsEmpty() && (m_game.m_player.UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF, 0)))
			{
			}
		}
	}
	bool CheckMonsters(float nextx, float nexty, float z)
	{
		return false;
	}

	CGame& m_game;
	const WoWGUID& target;
	float max_radius;
	float min_radius;
	float scort_radius = 15.f;
	const WorldPosition& pos;
	PullPathGenerator pullPath;
	float end[VERTEX_SIZE];
	float next[VERTEX_SIZE];
	float steerPos[VERTEX_SIZE] = { 0.f, 0.f, 0.f };
};
WoWGUID CMovement::RunTo(const WoWGUID& unit, bool fixZ, float distance, bool fight_mode, bool pull_mode, bool direct_to_monster, bool check_timeout, bool check_danger, MonsterExcludeCallback* excludes)
{
	std::map<WoWGUID, uint32> gathered;
	WoWGUID lastResult;
	WoWGUID result(1);
	float endPoint[VERTEX_SIZE];
	RunningToUnitCallback rucb(result, m_game, unit, fight_mode, pull_mode, direct_to_monster, endPoint, check_timeout, excludes, gathered);
	while (1)
	{
		WorldPosition upos;
		float bossize;
		if (!m_game.m_object.GetUnitPosition(unit, upos, &bossize, 0, false) && !m_game.m_object.GetObjectPosition(unit, upos, &bossize))
		{
			m_game.Log(2, _T("Get unit:%I64x %I64x position error!"), unit._high, unit._low);
			return WoWGUID(RUN_RESULT_UNKNOWN_ERROR);
		}
		float d = m_game.m_player.m_player->GetDistance2d(upos.x, upos.y);
		if (d < 0.5f && fabsf(upos.z - rucb.pos.z) < 2.f)
			return WoWGUID(RUN_RESULT_SUCCEED);

		rucb.onMypath = false;
		if (rucb.NormalCheck())
		{
			ASSERT(upos.x != 0.f || upos.y != 0.f);
			m_game.Log(2, _T("run to unit:%I64x %I64x ......x=%f y=%f z=%f"), unit._high, unit._low, upos.x, upos.y, upos.z);

			m_game.MapUpdate(upos.x, upos.y);

			float endx, endy, endz;
			endy = endPoint[0] = upos.y;
			endz = endPoint[1] = upos.z;
			endx = endPoint[2] = upos.x;
			rucb.danger_check = check_danger;
			float x, y, z, steerx, steery, steerz;
			rucb.BuildPolyPath();
			if (rucb.Callback(x, y, z, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
				_runto(x, y, z, endx, endy, endz, 1.f, distance, false, &rucb, &rucb.pgnext);
		}
		if (rucb.attacked && result.IsCreature())
			return result;
		if (rucb.onMypath && !result.IsEmpty()/* && lastResult != result && m_game.m_monsterGrid.GetLastMonsterCloseTick() > rucb.pgnext.GetBuildTick()*/)
		{
			lastResult = result;
			continue;
		}
		if (result == RUN_RESULT_COMBAT)
			continue;
		//if (result == RUN_RESULT_DANGER_AROUND && lastResult != result && m_game.m_monsterGrid.GetLastMonsterCloseTick() > rucb.pgnext.GetBuildTick())
		//{
		//	lastResult = result;
		//	continue;
		//}
		return result == RUN_RESULT_INITIAL ? WoWGUID(RUN_RESULT_SUCCEED) : result;
	}
}


WoWGUID CMovement::RunTo(list<uint32>* lids, list<LPCTSTR>* monsters, int nMinLevel, int nMaxLevel, MonsterExcludeCallback* excludes, float x, float y, float z, float speed, float distance, bool corpse, bool direct_to_pos, bool check_timeout, RunningCallback* callback)
{
	std::map<WoWGUID, uint32> gathered;
	WoWGUID lastResult = 0;
	float endPoint[VERTEX_SIZE] = { y, z, x };
	WoWGUID result(1);
	RunningToPositionCallback rpcb(result, m_game, endPoint, lids, monsters, nMinLevel, nMaxLevel, excludes, corpse, direct_to_pos, check_timeout, callback, gathered);
	while (1)
	{
		if ((lids || monsters) && corpse)
		{
			m_game.Log(2, _T("cant run in partol mode while still in corpse run!"));
			return WoWGUID(0);
		}
		const WorldPosition& pos = m_game.m_player.GetPosition();
		float d = m_game.m_player.m_player->GetDistance2d(x, y);
		if (d < 0.5f && fabsf(endPoint[1] - pos.z) < 2.f)
			return WoWGUID(1);
		if (d < distance && !(m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING)))
		{
			VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
			if (vmgr->isInLineOfSight(m_game.GetMapID(), pos.x, pos.y, pos.z + 2, x, y, z + 2))
				return WoWGUID(1);
		}
		if (speed != 1.f)
		{
			_runto(x, y, z, x, y, z, speed, 0.f, corpse);
			return WoWGUID(1);
		}
		rpcb.onMypath = false;
		if (rpcb.NormalCheck())
		{
			m_game.Log(2, _T("run to position:%f %f %f"), x, y, z);
			m_game.MapUpdate(x, y);
			rpcb.danger_check = false;
			float endx = x; float endy = y; float endz = z;
			float xx = x; float yy = y; float zz = z;
			float steerx, steery, steerz;
			rpcb.BuildPolyPath();
			if (rpcb.Callback(xx, yy, zz, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
				_runto(xx, yy, zz, endx, endy, endz, speed, distance, corpse, &rpcb, &rpcb.pgnext);
		}
		if (rpcb.attacked && result.IsCreature())
			return result;
		if (rpcb.onMypath && !result.IsEmpty()/* && lastResult != result && m_game.m_monsterGrid.GetLastMonsterCloseTick() > rpcb.pgnext.GetBuildTick()*/)
		{
			lastResult = result;
			continue;
		}
		if (result == RUN_RESULT_COMBAT)
			continue;

		//if (result == RUN_RESULT_DANGER_AROUND && lastResult != result && m_game.m_monsterGrid.GetLastMonsterCloseTick() > rpcb.pgnext.GetBuildTick())
		//{
		//	lastResult = result;
		//	continue;
		//}
		return result == RUN_RESULT_INITIAL ? WoWGUID(RUN_RESULT_SUCCEED) : result;
	}
}
/*void CMovement::Step(float x, float y, float z, float distance)
{
	m_game.Log(2, _T("step to position:%f %f %f"), x, y, z);
	m_game.MapUpdate(x, y);
	float endPoint[VERTEX_SIZE] = { y, z, x };
	StepCallback sc(m_game, endPoint, distance, NULL);
	float endx, endy, endz;

	SetStepMode(true);
	if (sc.Callback(x, y, z, endx, endy, endz))
		_runto(x, y, z, endx, endy, endz, 1.f, 0.f, false, &sc, &sc.pgnext);
	SetStepMode(false);
}*/
void CMovement::TraceUnit(const WoWGUID& unit, float radius)
{
	std::map<WoWGUID, uint32> gathered;
	WorldPosition upos;
	float bossize;
	if (!m_game.m_object.GetUnitPosition(unit, upos, &bossize, 0, false) && !m_game.m_object.GetObjectPosition(unit, upos, &bossize))
	{
		m_game.Log(2, _T("Get unit:%I64x %I64x position error!"), unit._high, unit._low);
		return;
	}
	float d = m_game.m_player.m_player->GetDistance2d(upos.x, upos.y);
	if (d < 0.5f && fabsf(upos.z - m_game.m_player.GetPosition().z))
		return;
	ASSERT(upos.x != 0.f || upos.y != 0.f);
	m_game.Log(2, _T("trace to unit:%I64x %I64x ......x=%f y=%f z=%f"), unit._high, unit._low, upos.x, upos.y, upos.z);

	float endPoint[VERTEX_SIZE] = { upos.y, upos.z, upos.x };
	WoWGUID result(0);
	TraceUnitCallback tcb(result, m_game, unit, endPoint, gathered);
	float x, y, z;
	float endx, endy, endz;
	float steerx, steery, steerz;
	if (tcb.NormalCheck() && tcb.Callback(x, y, z, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
		_runto(x, y, z, endx, endy, endz, 1.f, radius, false, &tcb, &tcb.pgnext);
}
bool CMovement::Flee(float radius, bool bkite)
{
	m_game.Log(2, _T("FLEE NOW"));
	WoWGUID kite;
	FleeCallback fcb(m_game, kite, radius, bkite);
	float nextx, nexty, nextz, endx, endy, endz, steerx, steery, steerz;
	while (!kite.IsEmpty() || fcb.NormalCheck())
	{
		if (m_game.IsGameEnd() || m_game.IsDead())
			return true;
		if (IsRooted() || !AllowMove() || m_game.m_player.IsStunned())
		{
			m_game.Log(2, _T("player is not allow move!"));
			Sleep(100);
			continue;
		}

		fcb.Reset();
		fcb.BuildFleePath();
		if (!fcb.Callback(nextx, nexty, nextz, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
			return false;
		if (!kite.IsEmpty())
		{
			if (kite.IsCreature())
			{
				m_game.m_player.SetFaceToTarget(kite);
				if (!m_game.m_player.m_combat.Hit(kite, MIN_KITE_HEALTH))
				{
					m_game.Log(2, _T("Kite monster Hit failed!"));
					if (GetTickCount() > m_game.m_player.m_combat.m_nextSwingTick + 10000 && m_game.GetUnitTarget(kite) == m_game.GetID())//keep in mind the monster still target me
					{
						m_game.Log(2, _T("Kite monster try another Hit for monster out of combat"));
						if (!m_game.m_player.m_combat.Hit(kite, MIN_KITE_HEALTH))
						{
							m_game.Log(2, _T("Kite monster all Hit failed!"));
						}
					}
				}
			}
			else if (kite == RUN_RESULT_SUCCEED)
				break;
			kite = 0;
		}
		else
		{
			_runto(nextx, nexty, nextz, endx, endy, endz, 1.f, 0.5f, false, &fcb, &fcb.fleePath);
			if (fcb.result == RUN_RESULT_FLEE_NO_DANGER)
			{
				WoWGUID attackingme = m_game.NeedAssistAllMonsters(true);
				if (!attackingme.IsEmpty())
					m_game.Attack(attackingme, NULL, false);
			}
		}
	}
	if (fcb.fleePath.GetPathType() != PATHFIND_NORMAL && fcb.fleePath.GetPathType() != PATHFIND_INCOMPLETE)
		return false;

	return true;
}
BOOL CMovement::MoveToSafeFightGround(const WoWGUID& target, float radius, float pathRadius, bool fightmode, bool stepmode, bool meleeCheck)
{
	m_game.Log(2, _T("move to safe fight ground"));
	//uint32 attackingHealth = 0;
	//uint32 attackingCount = m_game.m_object.GetMonsterAttackMeCount(target, &attackingHealth);
	//if (attackingCount > 1)
	//	int jjjjj = 0;

	WoWGUID result;
	FightPathCallback fcb(m_game, target, result, pathRadius, fightmode, meleeCheck);
	if (!fcb.IsBuildSucceed())
		return FALSE;
	float nextx, nexty, nextz, endx, endy, endz, steerx, steery, steerz;
	if (fcb.NormalCheck() && fcb.Callback(nextx, nexty, nextz, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
	{
		//float d = radius;
		float dd = m_game.m_player.m_player->GetDistance2d(endx, endy);
		if (radius > dd)
			radius = dd;
		if (fightmode)
		{
			//if (dd > 8.f)
			//	d = dd - 8.f;
			m_backward = true;
		}
		if (stepmode)
		{
			m_stepMode = true;
			//if (dd > 2.5f)
			//	d = dd - 2.5f;
		}
		_runto(nextx, nexty, nextz, endx, endy, endz, 1.f, /*d*/dd - radius, false, &fcb, &fcb.fightPath);
		m_backward = false;
		m_stepMode = false;
		//if (fcb.result == RUN_RESULT_DANGER_AROUND)
		//{
		//	fcb.BuildFightPath();
		//	if (fcb.IsBuildSucceed())
		//		continue;
		//}
		return TRUE;
	}
	return FALSE;
}

void CMovement::RunToSafeGround(float x, float y, float z, float radius, bool corpse)
{
	m_game.Log(2, _T("run to safe ground"));
	WoWGUID result;
	SafePathGenerator spg(m_game.m_cs, m_game.m_map);
	spg.CreateFilter(m_game.m_monsterGrid);

	G3D::Vector3 start, end;
	G3D::Vector3 cur = { m_mi.pos->x, m_mi.pos->y, m_mi.pos->z };
	start.x = x;
	start.y = y;
	start.z = z;
	spg.BuildSafePath(start, end, cur, radius);
	if (spg.GetPathType() == PATHFIND_NORMAL)
		RunTo(NULL, NULL, -1, -1, NULL, end.x, end.y, end.z, 1.f, 0.5f, corpse, FALSE, FALSE, NULL);
	else
		m_game.Log(2, _T("run to safe ground path build failed"));
}
bool CMovement::PullToSafeGround(const WoWGUID& monster, float maxradius, float minradius, float scortRadius)
{
	m_game.Log(2, _T("Pull to Safe place"));
	WoWGUID result;
	PullCallback fcb(m_game, monster, result, maxradius, minradius, scortRadius);
	float nextx, nexty, nextz, endx, endy, endz, steerx, steery, steerz;
	if (fcb.NormalCheck() && fcb.Callback(nextx, nexty, nextz, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
	{
		_runto(nextx, nexty, nextz, endx, endy, endz, 1.f, 0.5f, false, &fcb, &fcb.pullPath);
		return fcb.result == RUN_RESULT_SUCCEED;
	}
	return false;
}
