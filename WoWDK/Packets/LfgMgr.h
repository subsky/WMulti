#pragma once
#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>
#include "../ActionState.h"

using namespace std;

enum LfgRoleCheckStatus
{
    LfgRoleCheckStatus_None        = 0,
    Success     = 1,
    Initiating  = 2,
    MissingRole = 3,
    NoInstance  = 4,
    Aborted     = 5,
    NoRole      = 6
};

enum LfgType
{
    LFG_TYPE_NONE                                = 0,
    LFG_TYPE_DUNGEON                             = 1,
    LFG_TYPE_RAID                                = 2,
    LFG_TYPE_HEROIC                              = 5,
    LFG_TYPE_RANDOM                              = 6
};

enum LfgProposalState
{
    LFG_PROPOSAL_INITIATING                      = 0,
    LFG_PROPOSAL_FAILED                          = 1,
    LFG_PROPOSAL_SUCCESS                         = 2
};

enum LfgJoinResult
{
    // 3 = No client reaction | 18 = "Rolecheck failed"
    LFG_JOIN_OK                                  = 0x00,   // Joined (no client msg)
    LFG_JOIN_FAILED                              = 0x1B,   // RoleCheck Failed
    LFG_JOIN_GROUPFULL                           = 0x1C,   // Your group is full
    LFG_JOIN_INTERNAL_ERROR                      = 0x1E,   // Internal LFG Error
    LFG_JOIN_NOT_MEET_REQS                       = 0x1F,   // You do not meet the requirements for the chosen dungeons
    //LFG_JOIN_PARTY_NOT_MEET_REQS                 = 6,      // One or more party members do not meet the requirements for the chosen dungeons
    LFG_JOIN_MIXED_RAID_DUNGEON                  = 0x20,   // You cannot mix dungeons, raids, and random when picking dungeons
    LFG_JOIN_MULTI_REALM                         = 0x21,   // The dungeon you chose does not support players from multiple realms
    LFG_JOIN_DISCONNECTED                        = 0x22,   // One or more party members are pending invites or disconnected
    LFG_JOIN_PARTY_INFO_FAILED                   = 0x23,   // Could not retrieve information about some party members
    LFG_JOIN_DUNGEON_INVALID                     = 0x24,   // One or more dungeons was not valid
    LFG_JOIN_DESERTER                            = 0x25,   // You can not queue for dungeons until your deserter debuff wears off
    LFG_JOIN_PARTY_DESERTER                      = 0x26,   // One or more party members has a deserter debuff
    LFG_JOIN_RANDOM_COOLDOWN                     = 0x27,   // You can not queue for random dungeons while on random dungeon cooldown
    LFG_JOIN_PARTY_RANDOM_COOLDOWN               = 0x28,   // One or more party members are on random dungeon cooldown
    LFG_JOIN_TOO_MUCH_MEMBERS                    = 0x29,   // You can not enter dungeons with more that 5 party members
    LFG_JOIN_USING_BG_SYSTEM                     = 0x2A,   // You can not use the dungeon system while in BG or arenas
    LFG_JOIN_ROLE_CHECK_FAILED                   = 0x2B    // Role check failed, client shows special error
};
enum LfgUpdateType
{
    LFG_UPDATETYPE_DEFAULT                       = 0,      // Internal Use
    LFG_UPDATETYPE_LEADER_UNK1                   = 1,      // FIXME: At group leave
    LFG_UPDATETYPE_ROLECHECK_ABORTED             = 4,
    LFG_UPDATETYPE_JOIN_QUEUE                    = 6,
    LFG_UPDATETYPE_ROLECHECK_FAILED              = 7,
    LFG_UPDATETYPE_REMOVED_FROM_QUEUE            = 8,
    LFG_UPDATETYPE_PROPOSAL_FAILED               = 9,
    LFG_UPDATETYPE_PROPOSAL_DECLINED             = 10,
    LFG_UPDATETYPE_GROUP_FOUND                   = 11,
    LFG_UPDATETYPE_ADDED_TO_QUEUE                = 13,
    LFG_UPDATETYPE_PROPOSAL_BEGIN                = 14,
    LFG_UPDATETYPE_UPDATE_STATUS                 = 15,
    LFG_UPDATETYPE_GROUP_MEMBER_OFFLINE          = 16,
    LFG_UPDATETYPE_GROUP_DISBAND_UNK16           = 17,     // FIXME: Sometimes at group disband
    LFG_UPDATETYPE_JOIN_QUEUE_INITIAL            = 24,
    LFG_UPDATETYPE_DUNGEON_FINISHED              = 25,
    LFG_UPDATETYPE_PARTY_ROLE_NOT_AVAILABLE      = 43,
    LFG_UPDATETYPE_JOIN_LFG_OBJECT_FAILED        = 45,
};
enum LfgState
{
    LFG_STATE_NONE,                                        // Not using LFG / LFR
    LFG_STATE_ROLECHECK,                                   // Rolecheck active
    LFG_STATE_QUEUED,                                      // Queued
    LFG_STATE_PROPOSAL,                                    // Proposal active
    //LFG_STATE_BOOT,                                      // Vote kick active
    LFG_STATE_DUNGEON = 5,                                 // In LFG Group, in a Dungeon
    LFG_STATE_FINISHED_DUNGEON,                            // In LFG Group, in a finished Dungeon
    LFG_STATE_RAIDBROWSER                                  // Using Raid finder
};
enum LfgTeleportError
{
    // 7 = "You can't do that right now" | 5 = No client reaction
    LFG_TELEPORTERROR_OK                         = 0,      // Internal use
    LFG_TELEPORTERROR_PLAYER_DEAD                = 1,
    LFG_TELEPORTERROR_FALLING                    = 2,
    LFG_TELEPORTERROR_IN_VEHICLE                 = 3,
    LFG_TELEPORTERROR_FATIGUE                    = 4,
    LFG_TELEPORTERROR_INVALID_LOCATION           = 6,
    LFG_TELEPORTERROR_CHARMING                   = 8       // FIXME - It can be 7 or 8 (Need proper data)
};


struct BlackReason
{
	uint32 slot, reason, subreason1, subreason2;
};
struct BlackList
{
	WoWGUID playerId;
	uint32 count;
	list<BlackReason> reasons;
};
struct RideTicket
{
	WoWGUID playerId;
    uint32 id, type;
    uint64 time;
};
struct ProposalInfo : public RideTicket
{
	uint64 InstanceID;
	uint32 ProposalID;
};

class CGame;
class LfgMgr : public IMessageHandler
{
public:
	LfgMgr(CGame &game);
	~LfgMgr(void);
	void Reset();
	void RegisterMessageHandler(CGame &game);

	uint32 GetMapId();
	uint32 Teleport(bool out);
	void SetRole();
	uint8 GetState() {return m_state;};
	void Leave();
	uint32 Start(bool justwaittransfer, list<LPCTSTR> &slots, uint32 difficulty);

	void SendProposal(ProposalInfo &info);

	void OnRoleChosen(OpcodeServer cmd, ByteBuffer &packet);
	void OnJoinResult(OpcodeServer cmd, ByteBuffer &packet);
	void OnUpdateStatus(OpcodeServer cmd, ByteBuffer &packet);
	void OnQueueStatus(OpcodeServer cmd, ByteBuffer &packet);
	void OnProposalUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnPlayerReward(OpcodeServer cmd, ByteBuffer &packet);
	void OnRoleCheckUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnTeleportDenied(OpcodeServer cmd, ByteBuffer &packet);

	//void OnPlayerInfo(unsigned short cmd, ByteBuffer &packet);
	//void OnPartyInfo(unsigned short cmd, ByteBuffer &packet);

private:
	uint32 m_role;
	uint8 m_partyIndex;
	RideTicket m_rt;
	uint32 m_teleportDenied;
	uint32 m_nLastRoleCheckTick;
	uint32 m_nLastProposalCheckTick;

	/*uint32 m_lastPartyInfoTick;
	uint32 m_lastPlayerInfoTick;
	uint32 m_lastPartyInfoRequestTick;
	uint32 m_lastPlayerInfoRequestTick;
	ProposalInfo m_proposal;*/


	uint8 m_state;
	CGame &m_game;
	friend class CGame;
	friend class GroupMgr;
    friend class MyQuestMgr;

};

