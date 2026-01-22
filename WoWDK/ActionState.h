
#pragma once

#include <afxmt.h>
#include "ByteBuffer.h"


class CGame;
class CActionState
{
public:
	enum ActionType 
	{
					_READY,
					_STOP,
					_PAUSE,
					_RUN,

					_CHANGEAREA,
					_CHANGEAREA_REQUEST_LFG_MEMBERSTATE,
					_CHANGEAREA_BY_RUN,

					_FISHING,

					_MAIL,

					_HIT,
					_ATTACK,
					_CAST,
					_CHANNELING,
					_WAITAURA,
					_WAITAURA_REMOVE,
					_DISMOUNT,
					_USE_HOMESTONE,

					_BANK,

					_DESTROYITEM,
					_SWAPITEM,
					_WAIT_LOOTABLE,
					_START_LOOT,
					_LOOT_MONEY,
					_LOOT_ITEM,
					_RESETINSTANCES,

					_TRADE,

					_LISTINVENTROY,
					_TRAIN_SPELL,
					_TRAINER_WEAPON,
					_TRAINER_PROFESSION,
					_NPCGOSSIP,
					_ENDGOSSIP,
					_REPAIR,
					_SELL,
					_BUY,
					_SETHOME,

					_TAXI_ENABLE,
					_TAXI_ACTIVATE,
					_TAXI_NODELIST,

					_GUILD_INVITE,
					_GUILD_CHANGE_RANK,
					_GUILD_CHALLENGE_UPDATE,
					_GUILD_OFFER_PETITION,
					_GUILD_QUERY_PETITION_SIGNATURES,
					_GUILD_TURNIN_PETITION,

					_QUEST_QUERY,
					_QUEST_SESSION,
					_QUEST_ACCEPT,
					_QUEST_REMOVE,

					_PET_ACTION,

					_AUCTION_HELLO,
					_AUCTION_OWNER_LIST,
					_AUCTION_BIDDER_LIST,
					_AUCTION_QUERY,
					_AUCTION_PENDING_SALES,
					_AUCTION_COMMAND,


					_WAITING_UNIT_RESPAWN,
					_WAITING_GAMEOBJECT_RESPAWN,

					_WAITING_STAND,


					_CORPSE = 0x60000000,
					_CORPSEQUERY,
					_RELEASESPIRIT,
					_RELEASESPIRIT2,
					_CORPSERUN,
					_PICKUPCORPSE,
					_CORPSE_CHANGEAREA,
					_CORPSE_END,

					//below are those actions that we can do it in corpse state
					_LOGOUT = 0x70000000,
					_GROUP,
					_LFG,
					_MEMBERSTATE,
					_SINGLEITEMQUERY,
					_QUERYPLAYERNAME,
					_QUERYREALMNAME,
					_QUERYCREATURETEMPLATE,
					_QUERYGAMEOBJECTTEMPLATE,

					_NONE=0xFFFFFFFF
	} m_type;

	enum MAGIC
	{
		RIGHT_RETURN = -1
	};
	void ResetDatas();
	void Reset(ActionType type, int nMagic = 0);
	void Reset64(ActionType type, __int64 nMagic);
	void Reset128(ActionType type, const WoWGUID &nMagic);
	BOOL Lock(ActionType type, int nTicks = g_nDefaultWaitTicks);
	BOOL Lock(int nTicks = g_nDefaultWaitTicks);
	BOOL Unlock(ActionType type, int nMagic = 0);
	BOOL Unlock(ActionType type, int nMagic, ActionType newtype);
	void Unlock64(ActionType type, __int64 nMagic = 0);

	void SetStopTime(uint32 end)
	{
		m_nTimeOut = GetWoWTickCount() + end;
	};
	BOOL IsTimerOut()
	{
		return GetWoWTickCount() > m_nTimeOut;
	};

	inline BOOL IsActionEnd(ActionType type)
	{
		return ((m_nState & STATE_END) || ((m_nState & STATE_DEAD) && type < _CORPSE));
	};
	inline BOOL IsActionEnd()
	{
		return IsActionEnd(m_type);
	};
	BOOL IsEnd()
	{
		return m_nState & STATE_END;
	};
	BOOL IsPending()
	{
		return m_nState & STATE_PENDING;
	};
	void TakeSnapshot()
	{
		m_snapshotType = m_type;
		m_snapshotMagic = m_nMagic;;
		m_snapshotMagic64 = m_nMagic64;
		m_snapshotMagicGuid = m_nMagicGuid;
	};
	void RestoreSnapShot()
	{
		m_type = m_snapshotType;
		m_nMagic = m_snapshotMagic;
		m_nMagic64 = m_snapshotMagic64;
		m_nMagicGuid = m_snapshotMagicGuid;
	}

	CActionState(CGame &game);
	virtual ~CActionState();

	enum
	{
		STATE_NORMAL = 0,
		STATE_END = 0x00000001,
		STATE_DEAD = 0x00000002,
		STATE_PENDING = 0x00000004,
		STATE_DONTSTARTCLIENT = 0x00000008,
	};

	uint32 m_nState;
	int m_nMagic;
	__int64 m_nMagic64;
	WoWGUID m_nMagicGuid;
	CEvent m_event;
	CGame &m_game;
	uint32 m_nTimeOut;

	ActionType m_snapshotType;
	int m_snapshotMagic;
	__int64 m_snapshotMagic64;
	WoWGUID m_snapshotMagicGuid;

	static int g_nDefaultWaitTicks;
};
