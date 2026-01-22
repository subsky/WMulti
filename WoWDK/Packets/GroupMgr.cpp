#include "../stdafx.h"
#include "GroupMgr.h"
#include "../Game.h"

GroupMgr::GroupMgr(CGame &game) : m_game(game)
{
}


GroupMgr::~GroupMgr(void)
{

}

void GroupMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_PARTY_UPDATE, this, static_cast<MessageFunc>(&GroupMgr::OnGroupList));
	game.RegisterMessageHandler(SMSG_PARTY_MEMBER_FULL_STATE, this, static_cast<MessageFunc>(&GroupMgr::OnPartyMemberState));
	game.RegisterMessageHandler(SMSG_PARTY_INVITE, this, static_cast<MessageFunc>(&GroupMgr::OnGroupInvite));
	game.RegisterMessageHandler(SMSG_PARTY_COMMAND_RESULT, this, static_cast<MessageFunc>(&GroupMgr::OnPartyCommandResult));
}


void GroupMgr::LeaveGroup()
{
	ByteBuffer packet;
	packet << (uint8)0x7F;
	LFGDungeonsEntry const*entry = NULL;
	uint32 wait_ticks = 5000;
	if (!m_lfgGroup.leader.IsEmpty() && m_lfgGroup.LfgSlot != -1 && (entry = DBStore::g_instance.GetLFGDungeon(m_lfgGroup.LfgSlot)) && m_game.GetMapID() == entry->MapID)
	{
		wait_ticks = 30000;
		m_game.m_action.Reset(CActionState::_CHANGEAREA);
	}
	else
		m_game.m_action.Reset(CActionState::_GROUP);
	m_game.SendPacket(CMSG_LEAVE_GROUP, packet, false);
	m_game.m_action.Lock(wait_ticks);
}
void GroupMgr::Invite(LPCTSTR user, LPCTSTR realm)
{
	WoWGUID playerGuid;
#ifdef UNICODE
	CHAR name[0x40] = {0};
	WideCharToMultiByte(CP_UTF8, 0, user, -1, name, sizeof(name) - 1, NULL, NULL);
	CHAR bufRealm[0x40] = {0};
	WideCharToMultiByte(CP_UTF8, 0, realm, -1, bufRealm, sizeof(bufRealm) - 1, NULL, NULL);
	string strname = name;
	string crossRealm = bufRealm;
#else
	string strname = user;
	string crossRealm = realm; 
#endif
	ByteBuffer packet;
	packet << (uint8)0x7F;
	packet.WriteBits(strname.length(), 9);//player name len
	packet.WriteBits(crossRealm.length(), 9);//realm len
	packet.FlushBits();
	packet << (uint32)0;//realm id
	packet << playerGuid;//player guid
	packet.write_string(strname);
	packet.write_string(crossRealm);
	m_game.m_action.Reset(CActionState::_GROUP);
	m_game.SendPacket(CMSG_PARTY_INVITE, packet, false);
	m_game.m_action.Lock();
}
void GroupMgr::Invite(const WoWGUID &playerGuid)
{
	ByteBuffer packet;
	packet << (uint8)0x7F;
	packet << (uint32)0;//realm id
	packet << playerGuid;//player guid
	packet.WriteBits(0, 9);//player name len
	packet.WriteBits(0, 9);//realm len
	packet.FlushBits();
	packet.write_string(string());
	packet.write_string(string());
	m_game.SendPacket(CMSG_PARTY_INVITE, packet, false);
}
WoWPoint GroupMgr::GetMemberPosition(const WoWGUID &member)
{
	RequestMemberState(member, true);
	WoWPoint result;
	m_game.Lock();
	Group &group = m_lfgGroup.id.IsEmpty() ? m_group : m_lfgGroup;
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		if (i->guid == member)
		{
			result.x = i->state.x;
			result.y = i->state.y;
			result.z = i->state.z;
			break;
		}
	}
	m_game.Unlock();
	return result;
}
uint32 GroupMgr::GetMemberLevel(const WoWGUID &member)
{
	RequestMemberState(member, true);
	uint32 result = 0;
	m_game.Lock();
	Group &group = m_lfgGroup.id.IsEmpty() ? m_group : m_lfgGroup;
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		if (i->guid == member)
		{
			result = i->state.Level;
			break;
		}
	}
	m_game.Unlock();
	return result;
}
void GroupMgr::RequestMemberState(const WoWGUID &member, bool wait)
{
	bool request = false;
	m_game.Lock();
	uint32 now = GetWoWTickCount();
	Group &group = m_lfgGroup.id.IsEmpty() ? m_group : m_lfgGroup;
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		if (i->guid == member)
		{
			if ((now - 10000) > i->lastUpdateTime)
			{
				i->lastUpdateTime = now;
				ByteBuffer stat;
				stat << i->groupindex;
				stat << i->guid;
				m_game.m_action.Reset128(CActionState::_MEMBERSTATE, member);
				m_game.SendPacket(CMSG_REQUEST_PARTY_MEMBER_STATS, stat, false);
				request = true;
			}
			break;
		}
	}
	m_game.Unlock();
	if (wait && request)
		m_game.m_action.Lock();
}

void GroupMgr::Uninvite(LPCTSTR user, LPCTSTR reason)
{
	string strreason;
	WoWGUID guid = m_group.GetMember(user);;
	if (guid == 0)
		return;
#ifdef UNICODE
	char buf[0x200] = {0};
	WideCharToMultiByte(CP_UTF8, 0, user, -1, buf, sizeof(buf) - 1, NULL, NULL);
	strreason = buf;
#else
	strreason = user;
#endif
	ByteBuffer packet;
	packet << (uint8)0x7F;//unk
	packet << guid;
	packet.WriteBits(strreason.length(), 8);
	packet.FlushBits();
	packet.write_string(strreason);
	m_game.m_action.Reset(CActionState::_GROUP);
	m_game.SendPacket(CMSG_PARTY_UNINVITE, packet, false);
	m_game.m_action.Lock();
}
void GroupMgr::Accept(LPCTSTR user)
{
	for (list<CString>::iterator i = m_acceptInviters.begin(); i != m_acceptInviters.end(); i++)
	{
		if (i->Compare(user) == 0)
			return;
	}
	m_acceptInviters.push_back((CString)user);
}
void GroupMgr::SetLeader(LPCTSTR user)
{
	WoWGUID guid = m_group.GetMember(user);;
	if (guid == 0)
		return;
	if (guid == m_group.leader)
		return;
	ByteBuffer packet;
	packet << (uint8)0x7F;//unk
	packet << guid;
	m_game.m_action.Reset(CActionState::_GROUP);
	m_game.SendPacket(CMSG_SET_PARTY_LEADER, packet, false);
	m_game.m_action.Lock();
}

void GroupMgr::ChangeLootMethod(uint8 method, uint8 threshold)
{
	ByteBuffer packet(16);
	uint8 party = 0;
	if (!m_lfgGroup.id.IsEmpty() && m_lfgGroup.members.size() > 0)
	{
		if (m_lfgGroup.leader != m_game.GetID())
			return;
		party = m_lfgGroup.groupindex;
	}
	else if (!m_group.id.IsEmpty() && m_group.members.size() > 0)
	{
		if (m_group.leader != m_game.GetID())
			return;
		party = m_group.groupindex;
	}
	packet << party;//party index
	packet << (uint8)method;//method
	WritePackedGuid(packet, m_game.GetID());//master
	packet << (uint32)threshold;
	m_game.SendPacket(CMSG_SET_LOOT_METHOD, packet, false);
}
void GroupMgr::ConvertGroupToRaid(bool raid, bool wait)
{
	ByteBuffer packet;
	packet.WriteBit(raid);//convert to raid, 0 to group
	packet.FlushBits();
	if (wait)
		m_game.m_action.Reset(CActionState::_GROUP);
	m_game.SendPacket(CMSG_CONVERT_RAID, packet, false);
	if (wait)
		m_game.m_action.Lock();
}
void GroupMgr::RefreshGroupInformation()
{
	//CMSG_VOICE_SESSION_ENABLE seems refresh the party info
	ChangeLootMethod(3/*GroupLoot*/, 3/*rare*/);
	ChangeLootMethod(3/*GroupLoot*/, 2/*Uncommon*/);
}
void GroupMgr::SendGroupInfoRequests()//not gurantee
{
	/*ByteBuffer result;
	result.clear();
	result << (uint8)0x00;
	result << m_game.GetID();
	m_game.SendPacket(CMSG_REQUEST_PARTY_MEMBER_STATS, result, false);
	*/
	//for raid marks, seems not workable
	/*ByteBuffer result;
	result.clear();
	result << (uint8)0x01;
	m_game.SendPacket(CMSG_REQUEST_PARTY_JOIN_UPDATES, result, false);*/
	/*result.clear();
	result << (uint8)0x00;
	m_game.SendPacket(CMSG_REQUEST_PARTY_JOIN_UPDATES, result, false);*/
	//result.clear();
	//WritePackedGuid(result, WoWGUID(0));
	//m_game.SendPacket(CMSG_REQUEST_GUILD_PARTY_STATE, result, true);
}

ByteBuffer& operator>>(ByteBuffer& data, PartyLFGInfo& lfgInfos)
{
	data >> uint8(lfgInfos.MyFlags);
	data >> uint32(lfgInfos.Slot);
	data >> uint32(lfgInfos.MyRandomSlot);
	data >> uint8(lfgInfos.MyPartialClear);
	data >> float(lfgInfos.MyGearDiff);
	data >> uint8(lfgInfos.MyStrangerCount);
	data >> uint8(lfgInfos.MyKickVoteCount);
	data >> uint8(lfgInfos.BootCount);
	lfgInfos.Aborted = data.ReadBit();
	lfgInfos.MyFirstReward = data.ReadBit();
	data.ResetBits();

	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, PartyLootSettings& lootSettings)
{
	data >> uint8(lootSettings.Method);
	data >> lootSettings.LootMaster;
	data >> uint8(lootSettings.Threshold);

	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, PartyDifficultySettings& difficultySettings)
{
	data >> uint32(difficultySettings.DungeonDifficultyID);
	data >> uint32(difficultySettings.RaidDifficultyID);
	data >> uint32(difficultySettings.LegacyRaidDifficultyID);

	return data;
}
inline ByteBuffer& operator>>(ByteBuffer& bb, Group& p)
{
	//p.Clear();
	bb >> p.flags >> p.groupindex >> p.grouptype;
	uint32 count;
	bb >> p.index;

    p.id = ReadPackedGuid(bb);
    bb >> p.SequenceNum;
	p.leader = ReadPackedGuid(bb);
	if (p.index == -1 && p.leader.IsEmpty())//disband
	{
		p.HasLfgInfo = false;
		p.LfgSlot = -1;
	}
	uint8 LeaderFactionGroup;
	bb >> LeaderFactionGroup;
    bb >> count;
	p.HasLfgInfo = bb.ReadBit();
	p.LfgSlot = 0;
	p.HasLootSettings = bb.ReadBit();
	bool HasDifficultySettings = bb.ReadBit();
	bb.ResetBits();

    for (uint32 i = 0; i < count; i++)
    {
		Member member;
		uint32 bits76 = bb.ReadBits(6);
		uint32 VoiceStateIDSize = bb.ReadBits(6);
		member.connected = bb.ReadBit();
		bool VoiceChatSilenced = bb.ReadBit();
		bool FromSocialQueue = bb.ReadBit();
		bb.ResetBits();
		uint8 FactionGroup, flags;
		string name;
		member.guid = ReadPackedGuid(bb);
		bb >> /*member.status >> */member.groupindex >> flags >> member.roles >> member.klass;
		bb >> FactionGroup;
		bb.read_string(name, bits76);
		if (VoiceStateIDSize > 1)
		{
			string voice;
			bb >> voice;
		}

		wchar_t display[0x200] = {0};
		assert(MultiByteToWideChar(CP_UTF8, 0, name.c_str(), -1, display, sizeof(display)) != 0);
		member.name = display;
		p.members.push_back(member);
    }


	if (p.HasLootSettings)
	{
		PartyLootSettings loot;
		bb >> loot;
	}

	if (HasDifficultySettings)
	{
		PartyDifficultySettings settings;
		bb >> settings;
	}

    if (p.HasLfgInfo)
    {
		PartyLFGInfo info;
		bb >> info;
	}
	if (count == 0)
		p.id = WoWGUID(0);

    return bb;
}

void GroupMgr::OnGroupList(OpcodeServer cmd, ByteBuffer &packet)
{
	Group group;
	packet >> group;
	m_game.Lock();
	/*if (group.SequenceNum == 1)
	{
		for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
		{
			if (i->guid != m_game.GetID() && (GetWoWTickCount() - 10000) > i->lastUpdateTime)
			{
				ByteBuffer stat;
				stat << i->groupindex;
				stat << i->guid;
				i->lastUpdateTime = GetWoWTickCount();
				m_game.SendPacket(CMSG_REQUEST_PARTY_MEMBER_STATS, stat, false);
			}
		}
	}*/
	if (group.grouptype & GROUPTYPE_LFG)
		m_lfgGroup = group;
	else
		m_group = group;
	m_game.Unlock();
	m_game.m_action.Unlock(CActionState::_GROUP);
}


ByteBuffer& operator>>(ByteBuffer& data, PartyMemberPhase& phase)
{
	data >> uint16(phase.Flags);
	data >> uint16(phase.Id);

	return data;
}

ByteBuffer& operator>>(ByteBuffer& data, PartyMemberPhaseStates& phases)
{
	data >> (phases.PhaseShiftFlags);
	uint32 size;
	data >> size;
	data >> phases.PersonalGUID;

	for (uint32 i = 0; i < size; i++)
	{
		PartyMemberPhase phase;
		data >> phase;
	}
	return data;
}

ByteBuffer& operator>>(ByteBuffer& data, PartyMemberAuraStates& aura)
{
	data >> int32(aura.SpellID);
	data >> uint8(aura.Flags);
	data >> uint32(aura.ActiveFlags);
	uint32 size;
	data >> size;
	for (uint32 i = 0; i < size; i++)
	{
		float point;
		data >> point;
		aura.Points.push_back(point);
	}
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, PartyMemberPetStats& petStats)
{
	data >> petStats.GUID;
	data >> (petStats.ModelId);
	data >> int32(petStats.CurrentHealth);
	data >> int32(petStats.MaxHealth);
	uint32 size;
	data >> size;
	for (uint32 i = 0; i < size; i++)
	{
		PartyMemberAuraStates aura;
		data >> aura;
	}
	uint32 length = data.ReadBits(8);
	data.ResetBits();
	data.read_string(petStats.Name, length);

	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, PartyMemberStats& memberStats)
{
	for (uint32 i = 0; i < 2; i++)
		data >> (uint8&)memberStats.PartyType[i];

	data >> uint16(memberStats.Status);
	data >> uint8(memberStats.PowerType);
	data >> uint16(memberStats.PowerDisplayID);
	data >> int32(memberStats.CurrentHealth);
	data >> int32(memberStats.MaxHealth);
	data >> uint16(memberStats.CurrentPower);
	data >> uint16(memberStats.MaxPower);
	data >> uint16(memberStats.Level);
	data >> uint16(memberStats.SpecID);
	data >> uint16(memberStats.ZoneID);
	data >> uint16(memberStats.WmoGroupID);
	data >> uint32(memberStats.WmoDoodadPlacementID);
	data >> int16(memberStats.PositionX);
	data >> int16(memberStats.PositionY);
	data >> int16(memberStats.PositionZ);
	data >> int32(memberStats.VehicleSeat);
	uint32 auraSize;
	data >> auraSize;
	data >> memberStats.Phases;

	for (uint32 i = 0; i < auraSize; i++)
	{
		PartyMemberAuraStates aura;
		data >> aura;
	}
	bool hasPetStat = data.ReadBit();
	data.ResetBits();

	if (hasPetStat)
	{
		data >> *memberStats.PetStats;
	}

	return data;
}

void GroupMgr::OnPartyMemberState(OpcodeServer cmd, ByteBuffer &packet)
{
	bool ForEnemy = packet.ReadBit();
	packet.ResetBits();
	WoWGUID guid = ReadPackedGuid(packet);
	MemberState stat;

	for (int i = 0; i < 2; i++)
	{
		uint8 Unk704;
		packet >> Unk704;
	}
	packet >> stat.Status >> stat.PowerType >> stat.Unk322;
	packet >> stat.CurrentHealth >> stat.MaxHealth >> stat.CurrentPower >> stat.MaxPower >> stat.Level >> stat.Unk200000;
	packet >> stat.ZoneId >> stat.Unk2000000 >> stat.Unk4000000;
	uint16 WmoGroupID = packet.read<uint16>();
	uint32 WmoDoodadPlacementID = packet.read<uint32>();
	packet >> stat.x >> stat.y >> stat.z;
	packet >> stat.VehicleSeat;
	uint32 auracount = packet.read<uint32>();
	//phase info
	uint32 PhaseShiftFlags = packet.read<uint32>();
	uint32 phasecount = packet.read<uint32>();
	ObjectGuid PersonalGUID;
	packet >> PersonalGUID;
	for (int i = 0; i < phasecount; i++)
	{
		uint16 PhaseFlags, Id;
		packet >> PhaseFlags >> Id;
	}
	for (int i = 0; i < auracount; i++)
	{
		uint32 SpellId = packet.read<uint32>();
		uint8 flags = packet.read<uint8>();
		uint32 ActiveFlags = packet.read<uint32>();
		uint32 PointsCount = packet.read<uint32>();
		for (int j = 0; j < PointsCount; j++)
			float Points = packet.read<float>();
	}

	bool hasPet = packet.ReadBit();
	packet.ResetBits();
	if (hasPet) // Pet
	{
		ObjectGuid PetGuid;
		uint32 PetDisplayID, PetMaxHealth, PetHealth, petAuraCount;
		packet >> PetGuid >> PetDisplayID >> PetMaxHealth >> PetHealth;
		packet >> petAuraCount;
		for (int i = 0; i < petAuraCount; i++)
		{
			uint32 SpellId = packet.read<uint32>();
			uint8 flags = packet.read<uint8>();
			uint32 ActiveFlags = packet.read<uint32>();
			uint32 PointsCount = packet.read<uint32>();
			for (int j = 0; j < PointsCount; j++)
				float Points = packet.read<float>();
		}
		uint32 len = packet.ReadBits(8);
		string PetName;
		packet.read_string(PetName, len);
	}
	ObjectGuid MemberGuid;
	packet >> MemberGuid;

	m_game.Lock();
	Group &group = m_lfgGroup.id.IsEmpty() ? m_group : m_lfgGroup;
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		if (i->guid == guid)
		{
			i->state = stat;
			i->lastUpdateTime = GetWoWTickCount();//used for new world change area check
			break;
		}
	}
	m_game.Unlock();
	if (m_game.m_action.m_nMagicGuid == guid)
		m_game.m_action.Unlock(CActionState::_MEMBERSTATE);
}

void GroupMgr::OnGroupInvite(OpcodeServer cmd, ByteBuffer &packet)
{
	bool CanAccept = packet.ReadBit();
	bool MightCRZYou = packet.ReadBit();
	bool IsXRealm = packet.ReadBit();
	bool MustBeBNetFriend = packet.ReadBit();
	bool AllowMultipleRoles = packet.ReadBit();
#ifdef WLK
	bool unknownbit = packet.ReadBit();
#endif
	uint32 inviter_len = packet.ReadBits(6);
	packet.ResetBits();
	WoWGUID inviterGuid, inviterBnetGuid;
	uint32 InviterVirtualRealmAddress;
	packet >> InviterVirtualRealmAddress;
	bool isLocal = packet.ReadBit();
	bool unk6 = packet.ReadBit();
	uint32 realm1_len = packet.ReadBits(8);
	uint32 realm2_len = packet.ReadBits(8);
	packet.ResetBits();
	string inviter, realm1, realm2;
	packet.read_string(realm1, realm1_len);
	packet.read_string(realm2, realm2_len);
	packet >> inviterGuid >> inviterBnetGuid;

	uint16 unk1;
	packet >> unk1;
#ifdef WLK
	uint8 LfgSlotsCount;
	uint32 ProposedRoles, LfgCompletedMask;
#else
	uint32 ProposedRoles, LfgSlotsCount, LfgCompletedMask;
#endif
	packet >> ProposedRoles >> LfgSlotsCount >> LfgCompletedMask;
	packet.read_string(inviter, inviter_len);

	for (uint32 i = 0; i < LfgSlotsCount; i ++)
	{
		uint32 LfgSlots;
		packet >> LfgSlots;
	}

	bool accept = false;
	for (list<CString>::iterator i = m_acceptInviters.begin(); i != m_acceptInviters.end(); i ++)
	{
#ifdef UNICODE
		TCHAR display[0x200] = { 0 };
		MultiByteToWideChar(CP_UTF8, 0, inviter.c_str(), -1, display, sizeof(display) - 1);
		if (_tcscmp(*i, display) == 0)
#else
		if (_tcscmp(*i, inviter.c_str()) == 0)
#endif
		{
			accept = true;
			break;
		}
	}
	//check if we are @ group quest run
	if (!accept)
	{
		if ((m_game.m_questMgr.atQuestPosition || (m_game.m_questMgr.currentTargetPos && AroundDest(m_game.m_questMgr.currentTargetPos, m_game.m_player.GetPosition()))) 
			&& m_game.m_questMgr.groupQuestRun && m_game.m_object.GetPlayerDistance(inviterGuid) < 50.f)
		{
			//check if the invitation is close to me
			accept = true;
			m_game.m_questMgr.groupedQuestId = m_game.m_questMgr.groupQuestRun;
		}
	}
	ByteBuffer result;
	//result << (uint8)0x7F;//partyIndex
	result.WriteBit(0);//unknown
	result.WriteBit(accept);
	result.WriteBit(0);//hasRolesDesired;
	result.FlushBits();
	//if (hasRolesDesired)
	//	result << (uint32)role;
	m_game.SendPacket(CMSG_PARTY_INVITE_RESPONSE, result, false);//CMSG_GROUP_DECLINE
}

void GroupMgr::OnPartyCommandResult(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 namelength = packet.ReadBits(9);
	uint32 command = packet.ReadBits(4);
	uint32 result = packet.ReadBits(6);
	packet.ResetBits();
	uint32 ResultData;
	WoWGUID resultGUID;
	string name;
	packet >> ResultData >> resultGUID;
	packet.read_string(name, namelength);
	if (command == Unk6 && result != 0)//about lfg change area failed
	{
		m_game.m_lfg.m_teleportDenied = result;
		m_game.m_action.Unlock(CActionState::_CHANGEAREA);
	}
}
