#include "../stdafx.h"
#include "GuildMgr.h"
#include "../Game.h"

GuildMgr::GuildMgr(CGame &game) : m_game(game)
{
	Reset();
}


GuildMgr::~GuildMgr(void)
{

}
void GuildMgr::Reset()
{
	memset(challenge_count, 0, sizeof(challenge_count));
	memset(challenge_maxcount, 0, sizeof(challenge_maxcount));
}

void GuildMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_PETITION_SIGN_RESULTS, this, static_cast<MessageFunc>(&GuildMgr::OnPetitionSignResult));
	game.RegisterMessageHandler(SMSG_TURN_IN_PETITION_RESULT, this, static_cast<MessageFunc>(&GuildMgr::OnTurninPetitionResult));
	game.RegisterMessageHandler(SMSG_PETITION_SHOW_SIGNATURES, this, static_cast<MessageFunc>(&GuildMgr::OnPetitionSignatures));
	game.RegisterMessageHandler(SMSG_GUILD_CHALLENGE_UPDATE, this, static_cast<MessageFunc>(&GuildMgr::OnChallengeUpdate));
	game.RegisterMessageHandler(SMSG_GUILD_INVITE, this, static_cast<MessageFunc>(&GuildMgr::OnGuildInvite));
	game.RegisterMessageHandler(SMSG_GUILD_EVENT_PLAYER_JOINED, this, static_cast<MessageFunc>(&GuildMgr::OnGuildEventPlayerJoined));
	game.RegisterMessageHandler(SMSG_GUILD_EVENT_RANK_CHANGED, this, static_cast<MessageFunc>(&GuildMgr::OnGuildEventRankChanged));
}
void GuildMgr::SetGuildInviter(LPCTSTR inviter)
{
	m_game.Log(2, _T("Guild Inviter name:%s"), inviter);
	m_inviter = inviter;
};

bool GuildMgr::HasGuild()
{
	return !m_game.m_player.m_player->m_unitData.GuildGUID->IsEmpty();
}
bool GuildMgr::HasCompleteChallenge()
{
	ByteBuffer bb;
	m_game.m_action.Reset(CActionState::_GUILD_CHALLENGE_UPDATE);
	//m_game.SendPacket(CMSG_GUILD_CHALLENGE_UPDATE_REQUEST, bb);
	if (!m_game.m_action.Lock())
		return false;
	return (challenge_maxcount[0] > 0 && challenge_count[0] == challenge_maxcount[0]);
}
void GuildMgr::Quit()
{
	Reset();
	ByteBuffer bb;
	m_game.SendPacket(CMSG_GUILD_LEAVE, bb, false);
}
bool GuildMgr::Invite(LPCTSTR user)
{
#ifdef UNICODE
	char name[0x40] = { 0 };
	WideCharToMultiByte(CP_UTF8, 0, user, -1, name, sizeof(name) - 1, NULL, NULL);
	m_strInvitedPlayer = name;
#else
	m_strInvitedPlayer = user;
#endif
	ByteBuffer bb;
	bb.WriteBits(m_strInvitedPlayer.length(), 9);
	bb.FlushBits();
	bb.write_string(m_strInvitedPlayer);
	m_game.m_action.Reset(CActionState::_GUILD_INVITE);
	m_game.SendPacket(CMSG_GUILD_INVITE_BY_NAME, bb, false);
	return m_game.m_action.Lock();
}
void GuildMgr::SetRankPermission(uint8 rank, LPCSTR rank_name, uint32 flags, uint32 withdraw_gold)
{
	ByteBuffer packet;
	//RankID,RankOrder,Flags,OldFlags,WithdrawGoldLimit
	uint32 RankOrder = 0;
	packet << rank << RankOrder << (uint32)flags << withdraw_gold;

	for (int i = 0; i < 8; ++i)
	{
		//GuildBankRightsFlag, TabWithdrawItemLimit
		packet << (uint32)0 << (uint32)0;
	}
	packet.WriteBits(strlen(rank_name), 7);
	packet.FlushBits();
	packet.write_string(rank_name);
	m_game.m_action.Reset(CActionState::_GUILD_CHANGE_RANK);
	m_game.SendPacket(CMSG_GUILD_SET_RANK_PERMISSIONS, packet, false);
	m_game.m_action.Lock();
}

WoWGUID GuildMgr::GetPetition()
{
	uint8 bag, slot;
	const uint32 PETITION = 0x16E7;
	return m_game.m_player.m_itemmanager.GetItemInfoFromInventory(_T("Guild Charter"), bag, slot);
}

bool GuildMgr::BuyPetition(const WoWGUID &npc, LPCSTR guildname)
{
	string strTitle = guildname;
	ByteBuffer bb;
	bb.WriteBits(strTitle.length(), 7);
	bb.FlushBits();
	bb << (WoWGUID)npc;
	bb.write_string(strTitle);
	m_game.SendPacket(CMSG_PETITION_BUY, bb);
	WoWGUID petition;
	uint32 start = GetWoWTickCount();
	while (petition.IsEmpty())
	{
		Sleep(200);
		petition = GetPetition();
		if (GetWoWTickCount() > (start + 5000))
			break;
	}
	return !petition.IsEmpty();
}
bool GuildMgr::OfferPetition(const WoWGUID &petition, const WoWGUID &player)
{
	ByteBuffer bb;
	bb << (WoWGUID)petition << (WoWGUID)player;
	m_game.m_action.Reset(CActionState::_GUILD_OFFER_PETITION);
	m_game.SendPacket(CMSG_OFFER_PETITION, bb, false);
	if (!m_game.m_action.Lock() || m_game.m_action.m_nMagic != 0x0B)
		return false;
	return true;
}
bool GuildMgr::TurnInPetition(const WoWGUID &petition)
{
	ByteBuffer bb;
	bb << (WoWGUID)petition;
	m_game.SendPacket(CMSG_TURN_IN_PETITION, bb);
	uint32 start = GetWoWTickCount();
	while (m_game.m_player.m_player->m_unitData.GuildGUID->IsEmpty())
	{
		Sleep(200);
		if (GetWoWTickCount() > (start + 5000))
			break;
	}
	return !m_game.m_player.m_player->m_unitData.GuildGUID->IsEmpty();
}
int GuildMgr::GetPetitionSignatures(WoWGUID *signatures, int len)
{
	if (signatures == 0)
		return 0;
	m_signatures.clear();
	WoWGUID petition = GetPetition();
	if (petition.IsEmpty())
		return 0;
	ByteBuffer bb;
	bb << petition;
	m_game.m_action.Reset(CActionState::_GUILD_QUERY_PETITION_SIGNATURES);
	m_game.SendPacket(CMSG_PETITION_SHOW_SIGNATURES, bb);
	if (!m_game.m_action.Lock())
		return 0;
	int index = 0;
	for (list<WoWGUID>::iterator i = m_signatures.begin(); i != m_signatures.end() && index < len; i++, index ++)
	{
		signatures[index] = *i;
	}
	return index;
}

///////////////////////////////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////////////////////////////
void GuildMgr::OnPetitionSignResult(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID item, player;
	packet >> item >> player;
	uint32 error = packet.ReadBits(4);
	packet.ResetBits();
	m_game.m_action.Unlock(CActionState::_GUILD_OFFER_PETITION, error);
}
void GuildMgr::OnTurninPetitionResult(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 result = packet.ReadBits(4);
	packet.ResetBits();
	m_game.m_action.Unlock(CActionState::_GUILD_TURNIN_PETITION);
}
void GuildMgr::OnPetitionSignatures(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID Item, Owner, OwnerWoWAccount;
	uint32 PetitionID, signaturesCount;
	packet >> Item >> Owner >> OwnerWoWAccount >> PetitionID >> signaturesCount;
	for (int i = 0; i < signaturesCount; i++)
	{
		WoWGUID Signer;
		uint32 Choice;
		packet >> Signer >> Choice;
		m_signatures.push_back(Signer);
	}
	if (Owner == m_game.GetID())
		m_game.m_action.Unlock(CActionState::_GUILD_QUERY_PETITION_SIGNATURES);
	else if (Owner == m_petitionProvider)
	{
		ByteBuffer bb;
		bb << Item << (uint8)1;
		m_game.SendPacket(CMSG_SIGN_PETITION, bb);
	}
}

void GuildMgr::OnChallengeUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	for (int i = 0; i < 6; ++i)
	{
		packet >> challenge_count[i];
	}

	for (int i = 0; i < 6; ++i)
	{
		packet >> challenge_maxcount[i];
	}

	for (int i = 0; i < 6; ++i)
	{
		uint32 MaxLevelGold;
		packet >> MaxLevelGold;
	}

	for (int i = 0; i < 6; ++i)
	{
		uint32 Gold;
		packet >> Gold;
	}

	m_game.m_action.Unlock(CActionState::_GUILD_CHALLENGE_UPDATE);
}
void GuildMgr::OnGuildInvite(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 inviter_len = packet.ReadBits(6);
	uint32 guild_len = packet.ReadBits(7);
	uint32 old_guild_len = packet.ReadBits(7);
	packet.ResetBits();

	uint32 InviterVirtualRealmAddress, GuildVirtualRealmAddress, OldGuildVirtualRealmAddress, EmblemColor, EmblemStyle, BorderColor, BorderStyle, BackgroundColor, AchievementPoints;
	WoWGUID GuildGUID, OldGuildGUID;
	packet >> InviterVirtualRealmAddress >> GuildVirtualRealmAddress >> GuildGUID >> OldGuildVirtualRealmAddress >> OldGuildGUID;
	packet >> EmblemStyle >> EmblemColor >> BorderStyle >> BorderColor  >> BackgroundColor >> AchievementPoints;

	string InviterName, OldGuildName, GuildName;
	packet.read_string(InviterName, inviter_len);
	packet.read_string(GuildName, guild_len);
	packet.read_string(OldGuildName, old_guild_len);

	ByteBuffer bb;
#ifdef ERA
	bb << GuildGUID;
	bb << (uint8)0;
#endif
#ifdef UNICODE
	wchar_t display[0x200] = { 0 };
	MultiByteToWideChar(CP_UTF8, 0, InviterName.c_str(), -1, display, sizeof(display));
	if (_tcscmp(m_inviter, display) == 0)		
#else
	if (_tcscmp(m_inviter, InviterName.c_str()) == 0)
#endif
		m_game.SendPacket(CMSG_ACCEPT_GUILD_INVITE, bb, false);
	else
		m_game.SendPacket(CMSG_GUILD_DECLINE_INVITATION, bb, false);
}

void GuildMgr::OnGuildEventPlayerJoined(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	uint32 VirtualRealmAddress;
	packet >> guid >> VirtualRealmAddress;
	uint32 len = packet.ReadBits(6);
	packet.ResetBits();
	string name;
	packet.read_string(name, len);

	if (name == m_strInvitedPlayer)
		m_game.m_action.Unlock(CActionState::_GUILD_INVITE);
}

void GuildMgr::OnGuildEventRankChanged(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 rankId;
	packet >> rankId;
	m_game.m_action.Unlock(CActionState::_GUILD_CHANGE_RANK);
}
/*
[Parser(Opcode.SMSG_GUILD_CHALLENGE_COMPLETED)]
public static void HandleGuildChallengeCompleted(Packet packet)
{
packet.ReadInt32("ChallengeType");
packet.ReadInt32("CurrentCount");
packet.ReadInt32("MaxCount");
packet.ReadInt32("GoldAwarded");
}
*/
/*
[Parser(Opcode.SMSG_GUILD_COMMAND_RESULT)]
public static void HandleGuildCommandResult(Packet packet)
{
packet.ReadUInt32E<GuildCommandError>("Result");
packet.ReadUInt32E<GuildCommandType>("Command");
var len = packet.ReadBits(8);
packet.ReadWoWString("Name", len);
}
*/