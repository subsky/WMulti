#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>

using namespace std;

enum TransferAbortReason
{
    TRANSFER_ABORT_NONE                          = 0,
    TRANSFER_ABORT_TOO_MANY_REALM_INSTANCES      = 1,   // Additional instances cannot be launched, please try again later.
    TRANSFER_ABORT_DIFFICULTY                    = 3,   // <Normal, Heroic, Epic> difficulty mode is not available for %s.
    TRANSFER_ABORT_INSUF_EXPAN_LVL               = 8,   // You must have <TBC, WotLK> expansion installed to access this area.
    TRANSFER_ABORT_NOT_FOUND                     = 10,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_TOO_MANY_INSTANCES            = 11,  // You have entered too many instances recently.
    TRANSFER_ABORT_MAX_PLAYERS                   = 12,  // Transfer Aborted: instance is full
    TRANSFER_ABORT_XREALM_ZONE_DOWN              = 14,  // Transfer Aborted: cross-realm zone is down
    TRANSFER_ABORT_NOT_FOUND_2                   = 15,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_DIFFICULTY_NOT_FOUND          = 16,  // client writes to console "Unable to resolve requested difficultyID %u to actual difficulty for map %d"
    TRANSFER_ABORT_NOT_FOUND_3                   = 17,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_NOT_FOUND_4                   = 18,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_ZONE_IN_COMBAT                = 19,  // Unable to zone in while an encounter is in progress.
    TRANSFER_ABORT_ALREADY_COMPLETED_ENCOUNTER   = 20,  // You are ineligible to participate in at least one encounter in this instance because you are already locked to an instance in which it has been defeated.
    TRANSFER_ABORT_LOCKED_TO_DIFFERENT_INSTANCE  = 24,  // You are already locked to %s
    TRANSFER_ABORT_REALM_ONLY                    = 25,  // All players in the party must be from the same realm to enter %s.
    TRANSFER_ABORT_MAP_NOT_ALLOWED               = 27,  // Map cannot be entered at this time.
    TRANSFER_ABORT_SOLO_PLAYER_SWITCH_DIFFICULTY = 28,  // This instance is already in progress. You may only switch difficulties from inside the instance.
    TRANSFER_ABORT_NEED_GROUP                    = 29,  // Transfer Aborted: you must be in a raid group to enter this instance
    TRANSFER_ABORT_UNIQUE_MESSAGE                = 30,  // Until you've escaped TLK's grasp, you cannot leave this place!
    TRANSFER_ABORT_ERROR                         = 31,
    /*
    // Unknown values - not used by the client to display any error
    TRANSFER_ABORT_MANY_REALM_INSTANCES
    TRANSFER_ABORT_AREA_NOT_ZONED
    TRANSFER_ABORT_TIMEOUT
    TRANSFER_ABORT_SHUTTING_DOWN
    TRANSFER_ABORT_PLAYER_CONDITION
    TRANSFER_ABORT_BUSY
    TRANSFER_ABORT_DISCONNECTED
    TRANSFER_ABORT_LOGGING_OUT
    TRANSFER_ABORT_NEED_SERVER
    */
};


struct HomeInfo
{
	float x, y, z;
	uint32 map;
	uint32 area;
};

class CGame;
class World : public IMessageHandler
{
public:
	World(CGame &game);
	~World(void);

	void Reset(bool changingarea);

	void RegisterMessageHandler(CGame &game);

	uint32 Logout();
	void CancelLogout();

	int ChangeArea(uint32 area, bool corpse);
	void AreaTrigger(uint32 area, bool enter);

	bool ScenarioComplete()
	{
		return m_scenarioComplete;
	};
	bool ScenarioEventComplete(uint32 id)
	{
		return m_scenarioCompletedState.find(id) != m_scenarioCompletedState.end();
	};

	void QueryPlayedTime();
	int ResetInstances();

	void SetHome(WoWGUID &npc);

	bool IsInEngageUnit();

	void OnNewWorld(OpcodeServer cmd, ByteBuffer &packet);
	void OnLoginVerifyWorld(OpcodeServer cmd, ByteBuffer &packet);
	void OnTimeAdjustment(OpcodeServer cmd, ByteBuffer& packet);
	void OnTimeSyncReq(OpcodeServer cmd, ByteBuffer& packet);
	void OnAllAccountCritieria(OpcodeServer cmd, ByteBuffer& packet);
	void OnUpdateAccountData(OpcodeServer cmd, ByteBuffer& packet);
	void OnSuspendToken(OpcodeServer cmd, ByteBuffer& packet);
	void OnResumeToken(OpcodeServer cmd, ByteBuffer& packet);

	void OnTranferPending(OpcodeServer cmd, ByteBuffer& packet);
	void OnTranferAborted(OpcodeServer cmd, ByteBuffer& packet);
	void OnAreaTriggerDenied(OpcodeServer cmd, ByteBuffer& packet);
	void OnPlayedTime(OpcodeServer cmd, ByteBuffer& packet);
	void OnQueryTime(OpcodeServer cmd, ByteBuffer& packet);
	void OnQueryNextMailTime(OpcodeServer cmd, ByteBuffer& packet);
	void OnInstanceInfo(OpcodeServer cmd, ByteBuffer& packet);
	void OnLogout(OpcodeServer cmd, ByteBuffer& packet);
	void OnLogoutCancel(OpcodeServer cmd, ByteBuffer& packet);
	void OnResetInstance(OpcodeServer cmd, ByteBuffer& packet);
	void OnSpellCatalogCooldown(OpcodeServer cmd, ByteBuffer& packet);
	void OnPvpRewards(OpcodeServer cmd, ByteBuffer& packet);

	void OnStandState(OpcodeServer cmd, ByteBuffer& packet);
	void OnBindPointUpdate(OpcodeServer cmd, ByteBuffer& packet);
	void OnBindConfirm(OpcodeServer cmd, ByteBuffer& packet);

	void OnScenarioState(OpcodeServer cmd, ByteBuffer& packet);
	void OnScenarioUpdate(OpcodeServer cmd, ByteBuffer& packet);
	void OnScenarioComplete(OpcodeServer cmd, ByteBuffer& packet);

	void OnInstanceEncounterEngageUnit(OpcodeServer cmd, ByteBuffer& packet);
	void OnInstanceEncounterDisengageUnit(OpcodeServer cmd, ByteBuffer& packet);

	void OnInitialUpdate();
	void OnAreaChanged();
	void OnTaxiPendigUpdated();
	bool m_bStartInitilaRequest;

	bool m_creatingWorld;

	void _OnNewWorld();

	uint32 m_mapid;

private:
	CGame &m_game;

	uint32 m_ScenarioID;
	bool m_requestCooldown;
	uint32 m_suspendToken;
	//bool m_firstResumeToken;
	//bool m_newToken;

	uint8 m_standState;

	HomeInfo m_home;

	map<uint32, uint32> m_scenarioCompletedState;
	bool m_scenarioComplete;
	//bool m_bAccountCriteria;

	map<WoWGUID, uint32> m_engageUnits;

	friend class CGame;
	friend class MyQuestMgr;
};
