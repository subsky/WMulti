#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include "Group.h"
#include "IGamePlay.h"
#include <list>
#include "Optional.h"

using namespace std;

enum PartyCommand
{
	Invite = 0,
	Uninvite = 1,
	Leave = 2,
	PartySwap = 3,
	RaidSwap = 4, // Used in 4.2.2+
	Unk6 = 6  // Teleport? Seen with Result: LfgTeleportIncombat
};

struct PartyMemberPhase
{
	uint16 Flags = 0u;
	uint16 Id = 0u;
};
struct PartyMemberPhaseStates
{
	uint32 PhaseShiftFlags = 0;
	ObjectGuid PersonalGUID;
	std::vector<PartyMemberPhase> List;
};

struct PartyMemberAuraStates
{
	int32 SpellID = 0;
	uint8 Flags = 0;
	uint32 ActiveFlags = 0u;
	std::vector<float> Points;
};
struct PartyMemberPetStats
{
	ObjectGuid GUID;
	std::string Name;
	int16 ModelId = 0;

	int32 CurrentHealth = 0;
	int32 MaxHealth = 0;

	std::vector<PartyMemberAuraStates> Auras;
};
struct PartyMemberStats
{
	uint16 Level = 0;
	uint16 Status = 0;

	int32 CurrentHealth = 0;
	int32 MaxHealth = 0;

	uint8 PowerType = 0u;
	uint16 CurrentPower = 0;
	uint16 MaxPower = 0;

	uint16 ZoneID = 0;
	int16 PositionX = 0;
	int16 PositionY = 0;
	int16 PositionZ = 0;

	int32 VehicleSeat = 0;

	PartyMemberPhaseStates Phases;
	std::vector<PartyMemberAuraStates> Auras;
	Optional<PartyMemberPetStats> PetStats;

	uint16 PowerDisplayID = 0;
	uint16 SpecID = 0;
	uint16 WmoGroupID = 0;
	uint32 WmoDoodadPlacementID = 0;
	int8 PartyType[2];
};
struct PartyLFGInfo
{
	uint8 MyFlags = 0;
	uint32 Slot = 0;
	uint8 BootCount = 0;
	uint32 MyRandomSlot = 0;
	bool Aborted = false;
	uint8 MyPartialClear = 0;
	float MyGearDiff = 0.0f;
	uint8 MyStrangerCount = 0;
	uint8 MyKickVoteCount = 0;
	bool MyFirstReward = false;
};

struct PartyLootSettings
{
	uint8 Method = 0u;
	ObjectGuid LootMaster;
	uint8 Threshold = 0u;
};

struct PartyDifficultySettings
{
	uint32 DungeonDifficultyID = 0u;
	uint32 RaidDifficultyID = 0u;
	uint32 LegacyRaidDifficultyID = 0u;
};

class CGame;
class GroupMgr : public IMessageHandler
{
public:
	GroupMgr(CGame &game);
	~GroupMgr(void);

	void RegisterMessageHandler(CGame &game);

	Group &GetGroup() {return m_group;};
	Group &GetLFGroup() {return m_lfgGroup;};
	void Reset(bool changingarea)
	{
		if (!changingarea)
		{
			m_group.Clear();
			m_lfgGroup.Clear();
			m_acceptInviters.clear();
		}
	};

	void LeaveGroup();
	void Invite(LPCTSTR user, LPCTSTR realm);
	void Invite(const WoWGUID &);
	void Uninvite(LPCTSTR user, LPCTSTR reason);
	void Accept(LPCTSTR user);
	void SetLeader(LPCTSTR user);
	void ChangeLootMethod(uint8 method, uint8 threshold);
	void ConvertGroupToRaid(bool raid = true, bool wait = true);
	void RefreshGroupInformation();//not gurantee
	void SendGroupInfoRequests();//not gurantee
	void RequestMemberState(const WoWGUID &member, bool wait);
	WoWPoint GetMemberPosition(const WoWGUID &member);
	uint32 GetMemberLevel(const WoWGUID &member);

	void OnGroupList(OpcodeServer cmd, ByteBuffer &packet);
	void OnPartyMemberState(OpcodeServer cmd, ByteBuffer &packet);
	void OnGroupInvite(OpcodeServer cmd, ByteBuffer &packet);
	void OnPartyCommandResult(OpcodeServer cmd, ByteBuffer &packet);
	
private:
	CGame &m_game;
	Group m_group;
	Group m_lfgGroup;
	list<CString> m_acceptInviters;
};
