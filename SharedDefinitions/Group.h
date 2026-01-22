#pragma once

#include <list>
#include <string>

using namespace std;

enum LfgRoles
{
    PLAYER_ROLE_NONE                             = 0x00,
    PLAYER_ROLE_LEADER                           = 0x01,
    PLAYER_ROLE_TANK                             = 0x02,
    PLAYER_ROLE_HEALER                           = 0x04,
    PLAYER_ROLE_DAMAGE                           = 0x08
};

enum GroupMemberOnlineStatus
{
    MEMBER_STATUS_OFFLINE   = 0x0000,
    MEMBER_STATUS_ONLINE    = 0x0001,                       // Lua_UnitIsConnected
    MEMBER_STATUS_PVP       = 0x0002,                       // Lua_UnitIsPVP
    MEMBER_STATUS_DEAD      = 0x0004,                       // Lua_UnitIsDead
    MEMBER_STATUS_GHOST     = 0x0008,                       // Lua_UnitIsGhost
    MEMBER_STATUS_PVP_FFA   = 0x0010,                       // Lua_UnitIsPVPFreeForAll
    MEMBER_STATUS_UNK3      = 0x0020,                       // used in calls from Lua_GetPlayerMapPosition/Lua_GetBattlefieldFlagPosition
    MEMBER_STATUS_AFK       = 0x0040,                       // Lua_UnitIsAFK
    MEMBER_STATUS_DND       = 0x0080                        // Lua_UnitIsDND
};

enum GroupMemberFlags
{
    MEMBER_FLAG_ASSISTANT   = 0x01,
    MEMBER_FLAG_MAINTANK    = 0x02,
    MEMBER_FLAG_MAINASSIST  = 0x04
};

/* 3.3
enum GroupType                                              // group type flags?
{
    GROUPTYPE_NORMAL = 0x00,
    GROUPTYPE_BG     = 0x01,
    GROUPTYPE_RAID   = 0x02,
    GROUPTYPE_BGRAID = GROUPTYPE_BG | GROUPTYPE_RAID,       // mask
    // 0x04?
    GROUPTYPE_LFD    = 0x08,
    // 0x10, leave/change group?, I saw this flag when leaving group and after leaving BG while in group
};
*/
enum GroupUpdateFlags
{
    GROUP_UPDATE_FLAG_NONE              = 0x00000000,       // nothing
    GROUP_UPDATE_FLAG_STATUS            = 0x00000001,       // uint16 (GroupMemberStatusFlag)
    GROUP_UPDATE_FLAG_CUR_HP            = 0x00000002,       // uint32 (HP)
    GROUP_UPDATE_FLAG_MAX_HP            = 0x00000004,       // uint32 (HP)
    GROUP_UPDATE_FLAG_POWER_TYPE        = 0x00000008,       // uint8 (PowerType)
    GROUP_UPDATE_FLAG_CUR_POWER         = 0x00000010,       // int16 (power value)
    GROUP_UPDATE_FLAG_MAX_POWER         = 0x00000020,       // int16 (power value)
    GROUP_UPDATE_FLAG_LEVEL             = 0x00000040,       // uint16 (level value)
    GROUP_UPDATE_FLAG_ZONE              = 0x00000080,       // uint16 (zone id)
    GROUP_UPDATE_FLAG_UNK100            = 0x00000100,       // int16 (unk)
    GROUP_UPDATE_FLAG_POSITION          = 0x00000200,       // uint16 (x), uint16 (y), uint16 (z)
    GROUP_UPDATE_FLAG_AURAS             = 0x00000400,       // uint8 (unk), uint64 (mask), uint32 (count), for each bit set: uint32 (spell id) + uint16 (AuraFlags)  (if has flags Scalable -> 3x int32 (bps))
    GROUP_UPDATE_FLAG_PET_GUID          = 0x00000800,       // uint64 (pet guid)
    GROUP_UPDATE_FLAG_PET_NAME          = 0x00001000,       // cstring (name, NULL terminated string)
    GROUP_UPDATE_FLAG_PET_MODEL_ID      = 0x00002000,       // uint16 (model id)
    GROUP_UPDATE_FLAG_PET_CUR_HP        = 0x00004000,       // uint32 (HP)
    GROUP_UPDATE_FLAG_PET_MAX_HP        = 0x00008000,       // uint32 (HP)
    GROUP_UPDATE_FLAG_PET_POWER_TYPE    = 0x00010000,       // uint8 (PowerType)
    GROUP_UPDATE_FLAG_PET_CUR_POWER     = 0x00020000,       // uint16 (power value)
    GROUP_UPDATE_FLAG_PET_MAX_POWER     = 0x00040000,       // uint16 (power value)
    GROUP_UPDATE_FLAG_PET_AURAS         = 0x00080000,       // [see GROUP_UPDATE_FLAG_AURAS]
    GROUP_UPDATE_FLAG_VEHICLE_SEAT      = 0x00100000,       // int32 (vehicle seat id)
    GROUP_UPDATE_FLAG_PHASE             = 0x00200000,       // int32 (unk), uint32 (phase count), for (count) uint16(phaseId)

    GROUP_UPDATE_PET = GROUP_UPDATE_FLAG_PET_GUID | GROUP_UPDATE_FLAG_PET_NAME | GROUP_UPDATE_FLAG_PET_MODEL_ID |
                       GROUP_UPDATE_FLAG_PET_CUR_HP | GROUP_UPDATE_FLAG_PET_MAX_HP | GROUP_UPDATE_FLAG_PET_POWER_TYPE |
                       GROUP_UPDATE_FLAG_PET_CUR_POWER | GROUP_UPDATE_FLAG_PET_MAX_POWER | GROUP_UPDATE_FLAG_PET_AURAS, // all pet flags
    GROUP_UPDATE_FULL = GROUP_UPDATE_FLAG_STATUS | GROUP_UPDATE_FLAG_CUR_HP | GROUP_UPDATE_FLAG_MAX_HP |
                        GROUP_UPDATE_FLAG_POWER_TYPE | GROUP_UPDATE_FLAG_CUR_POWER | GROUP_UPDATE_FLAG_MAX_POWER |
                        GROUP_UPDATE_FLAG_LEVEL | GROUP_UPDATE_FLAG_ZONE | GROUP_UPDATE_FLAG_POSITION |
                        GROUP_UPDATE_FLAG_AURAS | GROUP_UPDATE_PET | GROUP_UPDATE_FLAG_PHASE // all known flags, except UNK100 and VEHICLE_SEAT
};


enum GroupType
{
    GROUPTYPE_NORMAL         = 0x00,
    GROUPTYPE_BG             = 0x01,
    GROUPTYPE_RAID           = 0x02,
    GROUPTYPE_BGRAID         = GROUPTYPE_BG | GROUPTYPE_RAID, // mask
    GROUPTYPE_LFG_RESTRICTED = 0x04, // Script_HasLFGRestrictions()
    GROUPTYPE_LFG            = 0x08,
    // 0x10, leave/change group?, I saw this flag when leaving group and after leaving BG while in group
    // GROUPTYPE_ONE_PERSON_PARTY   = 0x20, 4.x Script_IsOnePersonParty()
    // GROUPTYPE_EVERYONE_ASSISTANT = 0x40  4.x Script_IsEveryoneAssistant()
};

struct MemberState
{
	uint16 Status;
	uint8 PowerType;
	uint16 Unk322;
	uint32 CurrentHealth;
	uint32 MaxHealth;
	uint16 CurrentPower;
	uint16 MaxPower;
	uint16 Level;
	uint16 Unk200000;
	uint16 ZoneId;
	uint16 Unk2000000;
	uint32 Unk4000000;
	int16 x;
	int16 y;
	int16 z;
	uint32 VehicleSeat;
};

struct Member
{
	Member() : status(0), groupindex(0), klass(0), roles(0) 
	{
		lastUpdateTime = 0;
		memset(&state, 0, sizeof(MemberState));
	};
	CString name;
	WoWGUID guid;
	uint8 connected;
	uint8 status;
	uint8 groupindex;
	uint8 klass;
	uint8 roles;

	uint32 lastUpdateTime;

	MemberState state;
};

struct Group
{
	Group() : grouptype(0), battleground(0), groupindex(0), flags(0), HasLootSettings(false), lootMethod(0), lootThreshold(0), dungeonDifficulty(0), HasLfgInfo(0), LfgSlot(-1), LfgFlag(0) {};
	void Clear()
	{
		members.clear();
		leader = id = WoWGUID(0);
		HasLfgInfo = 0;
		LfgSlot = -1;
		LfgFlag = 0;
	};
	BOOL IsInParty(const WoWGUID &friendid)
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i ++)
		{
			if (i->guid == friendid)
				return TRUE;
		}
		return FALSE;
	};
	WoWGUID GetMember(LPCTSTR user)
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i ++)
		{
			if (_tcscmp(i->name, user) == 0)
				return i->guid;
		}
		return WoWGUID();
	};
	WoWGUID GetTank()
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i ++)
		{
			if (i->roles & PLAYER_ROLE_TANK)
				return i->guid;
		}
		return WoWGUID();
	};
	WoWGUID GetHealer()
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i ++)
		{
			if (i->roles & PLAYER_ROLE_HEALER)
				return i->guid;
		}
		return WoWGUID();
	};
	void Update(WoWGUID &guid, uint16 status)
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i ++)
		{
			if (i->guid == guid)
			{
				i->status = status;
				break;
			}
		}
	};
	uint16 GetPlayerStatus(const WoWGUID &guid)
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i++)
		{
			if (i->guid == guid)
			{
				return i->status;
			}
		}
		return 0;
	};
	bool IsPlayerConnected(const WoWGUID &guid)
	{
		for (list<Member>::iterator i = members.begin(); i != members.end(); i++)
		{
			if (i->guid == guid)
			{
				return i->connected;
			}
		}
		return 0;
	};
	Group &operator=(Group& group)
	{
		grouptype = group.grouptype;
		battleground = group.battleground;
		groupindex = group.groupindex;
		flags = group.flags;
		id = group.id;
		index = group.index;
		SequenceNum = group.SequenceNum;
		//uint8 count;
		leader = group.leader;

		HasLootSettings = group.HasLootSettings;
		lootMethod = group.lootMethod;
		looter = group.looter;
		lootThreshold = group.lootThreshold;
		dungeonDifficulty = group.dungeonDifficulty;
		HasLfgInfo = group.HasLfgInfo;
		LfgSlot = group.LfgSlot;
		LfgFlag = group.LfgFlag;
		for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
		{
			for (list<Member>::iterator j = members.begin(); j != members.end(); j++)
			{
				if (i->guid == j->guid)
				{
					i->lastUpdateTime = j->lastUpdateTime;
					i->state = j->state;
					break;
				}
			}
		}
		members = group.members;
		return *this;
	}


	list<Member> members;

	uint8 grouptype;
	uint8 battleground;
	uint8 groupindex;
	uint16 flags;
	WoWGUID id;
	uint32 index, SequenceNum;
	//uint8 count;
	WoWGUID leader;

	bool HasLootSettings;
	uint8 lootMethod;
	WoWGUID looter;
	uint8 lootThreshold;
	uint8 dungeonDifficulty;
	bool HasLfgInfo;
	uint8 LfgFlag;
	uint32 LfgSlot;
};
inline ByteBuffer& operator>>(ByteBuffer& bb, Group& p);