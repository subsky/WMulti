#pragma once

#include "ByteBuffer.h"
#include "Object.h"
#include <list>

using namespace std;

#define SWIM_SCALE 0.75f


#ifndef M_PI
#define M_PI       3.14159265358979323846
#endif


enum MovementFlags
{
    MOVEMENTFLAG_NONE                  = 0x00000000,
    MOVEMENTFLAG_FORWARD               = 0x00000001,
    MOVEMENTFLAG_BACKWARD              = 0x00000002,
    MOVEMENTFLAG_STRAFE_LEFT           = 0x00000004,
    MOVEMENTFLAG_STRAFE_RIGHT          = 0x00000008,
    MOVEMENTFLAG_LEFT                  = 0x00000010,
    MOVEMENTFLAG_RIGHT                 = 0x00000020,
    MOVEMENTFLAG_PITCH_UP              = 0x00000040,
    MOVEMENTFLAG_PITCH_DOWN            = 0x00000080,
    MOVEMENTFLAG_WALKING               = 0x00000100,               // Walking
    MOVEMENTFLAG_DISABLE_GRAVITY       = 0x00000200,               // Former MOVEMENTFLAG_LEVITATING. This is used when walking is not possible.
    MOVEMENTFLAG_ROOT                  = 0x00000400,               // Must not be set along with MOVEMENTFLAG_MASK_MOVING
    MOVEMENTFLAG_FALLING               = 0x00000800,               // damage dealt on that type of falling
    MOVEMENTFLAG_FALLING_FAR           = 0x00001000,
    MOVEMENTFLAG_PENDING_STOP          = 0x00002000,
    MOVEMENTFLAG_PENDING_STRAFE_STOP   = 0x00004000,
    MOVEMENTFLAG_PENDING_FORWARD       = 0x00008000,
    MOVEMENTFLAG_PENDING_BACKWARD      = 0x00010000,
    MOVEMENTFLAG_PENDING_STRAFE_LEFT   = 0x00020000,
    MOVEMENTFLAG_PENDING_STRAFE_RIGHT  = 0x00040000,
    MOVEMENTFLAG_PENDING_ROOT          = 0x00080000,
    MOVEMENTFLAG_SWIMMING              = 0x00100000,               // appears with fly flag also
    MOVEMENTFLAG_ASCENDING             = 0x00200000,               // press "space" when flying
    MOVEMENTFLAG_DESCENDING            = 0x00400000,
    MOVEMENTFLAG_CAN_FLY               = 0x00800000,               // Appears when unit can fly AND also walk
    MOVEMENTFLAG_FLYING                = 0x01000000,               // unit is actually flying. pretty sure this is only used for players. creatures use disable_gravity
    MOVEMENTFLAG_SPLINE_ELEVATION      = 0x02000000,               // used for flight paths
    MOVEMENTFLAG_WATERWALKING          = 0x04000000,               // prevent unit from falling through water
    MOVEMENTFLAG_FALLING_SLOW          = 0x08000000,               // active rogue safe fall spell (passive)
    MOVEMENTFLAG_HOVER                 = 0x10000000,               // hover, cannot jump
    MOVEMENTFLAG_DISABLE_COLLISION     = 0x20000000,
};

enum MovementFlags2
{
    MOVEMENTFLAG2_NONE                     = 0x00000000,
    MOVEMENTFLAG2_NO_STRAFE                = 0x00000001,
    MOVEMENTFLAG2_NO_JUMPING               = 0x00000002,
    MOVEMENTFLAG2_FULL_SPEED_TURNING       = 0x00000004,
    MOVEMENTFLAG2_FULL_SPEED_PITCHING      = 0x00000008,
    MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING    = 0x00000010,
    MOVEMENTFLAG2_UNK5                     = 0x00000020,
    MOVEMENTFLAG2_UNK6                     = 0x00000040,
    MOVEMENTFLAG2_UNK7                     = 0x00000080,
    MOVEMENTFLAG2_UNK8                     = 0x00000100,
    MOVEMENTFLAG2_UNK9                     = 0x00000200,
    MOVEMENTFLAG2_CAN_SWIM_TO_FLY_TRANS    = 0x00000400,
    MOVEMENTFLAG2_UNK11                    = 0x00000800,
    MOVEMENTFLAG2_UNK12                    = 0x00001000,
    MOVEMENTFLAG2_INTERPOLATED_MOVEMENT    = 0x00002000,
    MOVEMENTFLAG2_INTERPOLATED_TURNING     = 0x00004000,
    MOVEMENTFLAG2_INTERPOLATED_PITCHING    = 0x00008000
};

struct AckMessage
{
	AckMessage(uint16 m, uint32 i, float s) : message(m), index(i), speed(s), value1(0), value2(0), value3(0), value4(0) {};
	AckMessage(uint16 m, uint32 i, float s, uint32 v1, uint32 v2, uint32 v3, uint32 v4) : message(m), index(i), speed(s), value1(v1), value2(v2), value3(v3), value4(v4) {};
	AckMessage() : message(0), index(0), speed(0), value1(0), value2(0), value3(0), value4(0) {};
	uint16 message;
	uint32 index;
	float speed;
	union
	{
		uint32 value1;
		float float1;
	};
	union
	{
		uint32 value2;
		float float2;
	};
	union
	{
		uint32 value3;
		float float3;
	};
	union
	{
		uint32 value4;
		float float4;
	};
};

enum MonsterMoveType
{
    MonsterMoveNormal       = 0,
    MonsterMoveStop         = 1,
    MonsterMoveFacingPoint  = 2,
    MonsterMoveFacingTarget = 3,
    MonsterMoveFacingAngle  = 4
};


class CGame;
struct MovementInfo
{
    // common
    WoWGUID guid;
	uint32 index;
	uint32 count;
	list<WoWGUID> RemoveForcesIDs;
    uint32 flags;
	//bool force_write_jump_info;
    uint32 flags2;
	uint32 flags3;
    WorldPosition *pos;
    uint32 time;
	uint32 splineId;


    MovementInfo(CGame &game, WorldPosition *pp);

    // transport
    struct TransportInfo
    {
        void Reset()
        {
			guid.Clear();
			pos.Reset();
            seat = 0;
            time = 0;
			prevTime = 0;
			vehicleId = 0;
        }

        WoWGUID guid;
        WorldPosition pos;
        uint8 seat;
        uint32 time;
        uint32 prevTime;
        uint32 vehicleId;
		//
    } transport;
	//bool HasStandingOnGameObject = false;


    // swimming/flying
    float pitch = 0.f;

	float cosPitch = 1.f;
	float sinPitch = 0.f;
	float xyspeed = 0.f;
	float zspeed = 0.f;

	bool UpdatePitch(float p, float s)
	{
		if (pitch == p && jump.xyspeed == s)
			return false;
		bool result = false;
		if (pitch != p)
		{
			pitch = p;
			cosPitch = cosf(p);
			sinPitch = sinf(p);
			/*if (p == 0.f)
				flags &= ~(MOVEMENTFLAG_PITCH_DOWN | MOVEMENTFLAG_PITCH_UP);
			else if (p > 0.f)
				flags |= MOVEMENTFLAG_PITCH_UP;
			else
				flags |= MOVEMENTFLAG_PITCH_DOWN;
			pitch = fabsf(pitch);*/
			result = true;
		}
		UpdateSpeed(s);
		return result;
	}
	void UpdateSpeed(float s)
	{
		jump.xyspeed = s;
		xyspeed = s * cosPitch;
		zspeed = s * sinPitch;
	}


    // jumping
    struct JumpInfo
    {
        void Reset()
        {
            fallTime = 0;
            zspeed = sinAngle = cosAngle = xyspeed = 0.0f;
        }

        uint32 fallTime;

        float zspeed, sinAngle, cosAngle, xyspeed;

    } jump;

    // spline
    float splineElevation;

	void Reset()
	{
		guid.Clear();
		flags = 0;
		flags2 = 0;
		time = 0;
		pitch = 0.f;
		cosPitch = 1.f;
		sinPitch = 0.f;
		splineId = 0;
		splineElevation = 0.0f;
		if(pos)
			pos->Reset();
        transport.Reset();
        jump.Reset();

		//HasStandingOnGameObject = false;

	};

    void SetMovementFlags(uint32 _flags)
    {
        flags = _flags;
    }

	void ReadMovementInfo(OpcodeServer opcode, ByteBuffer &packet);
	void Append(OpcodeClient cmd, ByteBuffer &packet, bool bTrans = false);
	void UpdatePositionByTransport(uint32 time);
	void UpdateTransportTime();

	void ToString(TCHAR *buf, bool bTrans)
	{
		int count = _stprintf(buf, _T("Write movement info: time=%x, x=%.9f, y=%.9f, z=%.9f, o=%.9f, pitch=%.9f, flag=%x, flag2=%x, falltime=%x, zspeed=%f, cos=%.9f, sin=%.9f, xyspeed=%.9f"),
		time, pos->x, pos->y, pos->z, pos->o, pitch, flags, flags2, jump.fallTime, jump.zspeed, jump.cosAngle, jump.sinAngle, jump.xyspeed);
		if (transport.guid != 0 || bTrans)
		{
			_stprintf(buf + count, _T("\ntransport info: %llX %llX, x=%f, y=%f, z=%f, o=%f, seat=%x, time=%x"),
				transport.guid._high, transport.guid._low, transport.pos.x, transport.pos.y, transport.pos.z, transport.pos.o, transport.seat, transport.time);
		}
	};

	CGame &m_game;

};
inline ByteBuffer& operator>>(ByteBuffer& packet, MovementInfo& mi)
{
	mi.ReadMovementInfo(SMSG_NULL, packet);
	return packet;
};
inline ByteBuffer& operator<<(ByteBuffer& packet, MovementInfo& mi)
{
	mi.Append(CMSG_NULL, packet);
	return packet;
}

#include "Path/PathGenerator.h"
#include "Path/Detour/DetourCommon.h"
#include "Opcodes.h"
struct vertex_arrary
{
	vertex_arrary(float* v)
	{
		dtVcopy(value, v);
	};
	float value[VERTEX_SIZE];
}; 
enum RUN_RESULT {
	RUN_RESULT_INITIAL = -1,
	RUN_RESULT_UNKNOWN_ERROR = 0,
	RUN_RESULT_SUCCEED = 1,
	RUN_RESULT_DANGER_AROUND = 2,
	RUN_RESULT_ENDPOINT_POLY_ERROR = 3,
	RUN_RESULT_PATH_ERROR = 4,
	RUN_RESULT_QUEST_OBJECTIVE_UPDATED = 5,
	RUN_RESULT_CROSSING_BORDER = 6,
	RUN_RESULT_INTERRUPTED = 7,
	RUN_RESULT_GET_ON_MOUNT = 8,
	RUN_RESULT_FARAWAY_FROM_ASSISTING = 9,
	RUN_RESULT_COMBAT = 10,
	RUN_RESULT_FLEE_NO_DANGER = 11,
	RUN_RESULT_MAX = 11
};

class InnerRunningCallback
{
public:
	InnerRunningCallback(WoWGUID& r) : result(r), onMypath(false) {};
	virtual bool IsInterrupted(bool &stopAtLast) = 0;
	virtual void Interrupted(uint32 reason)
	{
		if (reason == SMSG_CONNECT_TO || reason == SMSG_NEW_WORLD)
			result = RUN_RESULT_CROSSING_BORDER;
		else
			result = RUN_RESULT_INTERRUPTED;
	};
	virtual bool Callback(float &nextx, float &nexty, float &nextz, float &endx, float &endy, float &endz, float& steerx, float& steery, float& steerz, float heartbeat) = 0;
	virtual bool CheckMonsters(float nextx, float nexty, float z) = 0;
	virtual void BetweendHearbeatCallback() = 0;
	WoWGUID& result;
	bool onMypath = false;
	bool attacked = false;

};
class PathGenerator;
class CMovement
{
public:
	CMovement(CGame &game);
	~CMovement(void);

	inline bool IsRooted()
	{
		return (m_mi.flags & MOVEMENTFLAG_ROOT);
	};
	inline bool AllowMove()
	{
		return m_allowmove == 1;
	}
	void AllowMove(uint8 allow);

	enum GroundState
	{
		ON_GROUND = 0,
		START_JUMPING = 1,
		END_JUMPING = 2,
		START_SWIMMING = 3,
		END_SWIMMING = 4,
		CAN_PITCHING_UP = 5,
		CAN_PITCHING_DOWN = 6,
		END_PITCHING = 7,
		CANT_PITCHING_UP = 8,
		DONT_UPDATE_PITCH = 9,
		STOP_AT_BARRIER = 10,	
	};
	void DisableAreaTrigger(uint32 id);
	void CheckAreaTriggers(const WorldPosition &pos, bool check_z = true);
	GroundState Update(unsigned short expectedCmd, float speed = 0, uint32 when = 0, float fallingFromHeight = 0.f, uint32 fallTime = 0, PathGenerator *pg = NULL);
	bool UpdatePitch(float d, float endz, GroundState groundState);
	WorldPosition Forward(float d);

	void RunToSafeGround(float x, float y, float z, float radius, bool corpse);
	bool PullToSafeGround(const WoWGUID& monster, float maxradius, float minradius, float scortRadius);
	WoWGUID RunTo(const WoWGUID &unit, bool fixZ, float distances, bool fight_mode, bool pull_mode, bool direct_to_monster, bool check_timeout, bool check_danger, MonsterExcludeCallback *excludes);
	WoWGUID RunTo(list<uint32> *lids, list<LPCTSTR> *monsters, int nMinLevel, int nMaxLevel, MonsterExcludeCallback *excludes, float x, float y, float z, float speed, float distance, bool corpse, bool direct_to_pos, bool check_timeout, RunningCallback *callback);
	//void Step(float x, float y, float z, float distance);
	void SetStepMode(bool step)
	{
		m_stepMode = step;
	};
	bool Flee(float radius, bool bkite);
	void TraceUnit(const WoWGUID& unit, float radius);
	BOOL MoveToSafeFightGround(const WoWGUID& target, float radius, float pathRadius, bool fightmode, bool stepmode, bool meleeCheck);

	void SetFace(float x, float y, float o = 0);
	void UpdateTransportPos(WorldPosition &pos)
	{
		m_mi.transport.pos = pos;
	};
	void UpdateTransport();
	void ChangeTransport(const WoWGUID &transport, bool enter, uint8 seat, const WorldPosition &pos);
	void ChangeTransportManual(const WoWGUID& transport, uint8 seat, WorldPosition& pos, uint32 mtime, uint32 transTime);
	void CheckTimeSkip();
	void MonsterSplineAck(uint32 splineId, uint32 time);
	void MarkPlayerReady(bool initial, uint32 splineId, uint32 time);
	void FallLand(uint32 current = 0);
	void MoveStop(uint32 current = 0);
	void ActiveMover();
	void SendActiveMover(bool newstart);
	void StartTick();
	void LostControlWhenStart();

	static float CalculateOrientation(float fromX, float fromY, float toX, float toY, bool backward);
	inline uint32 CalculateFallingTime(float height);
	inline float CalculateFallingHeight(uint32 time);
	uint32 Jump(float height);
	void FallTo(float x, float y, float z);

	inline void SendPendingAckMessages();
	inline void SendPendingTimeSyncMessages();
	void SendAckMessage(uint16 message, uint32 index, float speed, uint32 mountId, uint32 reason, uint32 value3, uint32 value4);
	inline void TimeSkipped(uint32 diff = 100);
	inline void SendMoveTimeSkipped(uint32 time);

	bool OnStart(float o, float pitch, float z);
	void OnDismount();
	void OnAckMessage(uint16 message, uint32 index, float speed, uint32 value1 = 0, uint32 value2 = 0, uint32 value3 = 0, uint32 value4 = 0);
	void OnSetCollisionHeight(uint16 message, uint32 index, float sacle, float height, uint32 mountId, uint32 reason);
	void OnKnockBack(OpcodeServer cmd, ByteBuffer &packet);
	void OnClientControlUpdate(uint8 allowmove);

	void OnNewWorld(bool initial);
	void OnTaxiPendigUpdated();


	void OnDeathStateUpdate(int health);

	inline bool CanFall();
	inline void StartFall(uint32 startfall);

	bool IsSwimming()
	{
		return m_mi.flags & MOVEMENTFLAG_SWIMMING;
	}
	//void OnServerSwitching();

	void Reset();

	//WorldPosition *m_pos;
	CGame &m_game;

	bool m_stepMode;
	bool m_backward;
	uint8 m_allowmove;
	bool m_lostcontrolOnStart;
	//this is used for client send messages
	MovementInfo m_mi;
	HeightStatus m_heightStatus = HEIGHT_STATUS_UNKNONW;
	float m_z;
	//float m_knockback_xyspeed;
	//float m_knockback_zspeed;

	list<AckMessage> m_ackMessages;
	uint32 m_lastActiveRequest;
	uint32 m_startFallTime;
	list<AreaTriggerEntry *> m_enterAreaTriggers;
	map<uint32, uint32> m_disableAreaTrigger;

private:
	void SendMovementPacket(OpcodeClient cmd, bool bTrans);

	void _runto(float x, float y, float z, float endx, float endy, float endz, float speed, float distance, bool corpse, InnerRunningCallback *cb = NULL, PathGenerator *pg = NULL);
	bool IsBreakMessage(uint16 msg);
	uint16 HasBreakMessage();

	friend class MyQuestMgr;
};
