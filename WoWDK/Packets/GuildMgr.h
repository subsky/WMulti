#pragma once
#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>

using namespace std;
namespace GUILD
{
	enum GuildRankRightsFlag
	{
		None = 0x00000000,
		GuildChatListen = 0x00000001,
		GuildChatSpeak = 0x00000002,
		OfficerChatListen = 0x00000004,
		OfficerChatSpeak = 0x00000008,
		Invite = 0x00000010,
		Remove = 0x00000020,
		Roster = 0x00000040,
		Promote = 0x00000080,
		Demote = 0x00000100,
		Unk200 = 0x00000200,
		Unk400 = 0x00000400,
		Unk800 = 0x00000800,
		SetMOTD = 0x00001000,
		EditPublicNote = 0x00002000,
		ViewOfficerNote = 0x00004000,
		EditOfficerNote = 0x00008000,
		ModifyGuildInfo = 0x00010000,
		WithdrawGoldLock = 0x00020000,
		WithdrawRepair = 0x00040000,
		WithdrawGold = 0x00080000,
		CreateGuildEvent = 0x00100000,
		InAuthenticatedRank = 0x00200000,
		EditGuildBankTabInfo = 0x00400000,
		RemoveGuildEvent = 0x00800000,
		Unk1000000 = 0x01000000,
		Unk2000000 = 0x02000000,
		Unk4000000 = 0x04000000,
		Unk8000000 = 0x08000000,
		Unk10000000 = 0x10000000,
		Unk20000000 = 0x20000000,
		Unk40000000 = 0x40000000,
		Unk80000000 = 0x80000000
	};
	enum  GuildCommandType
	{
		CreateGuild = 0,
		InvitePlayer = 1,
		LeaveGuild = 3,
		GetRoster = 5,
		PromotePlayer = 6,
		DemotePlayer = 7,
		RemovePlayer = 8,
		ChangeLeader = 10,
		EditMOTD = 11,
		GuildChat = 13,
		Founder = 14,
		ChangeRank = 16,
		Type_EditPublicNote = 19,
		Type_Unk20 = 20,
		ViewTab = 21,
		MoveItem = 22,
		Repair = 25
	};
	enum GuildCommandError
	{
		Success = 0,
		GuildInternal = 1,
		AlreadyInGuild = 2,
		AlreadyInGuild2 = 3,
		InvitedToGuild = 4,
		AlreadyInvitedToGuild = 5,
		InvalidName = 6,
		NameExists = 7,
		LeaderLeave = 8,
		PlayerNotInGuild = 9,
		PlayerNotInGuild2 = 10,
		PlayerNotFound = 11,
		PlayerOppositeFaction = 12,
		RankTooHigh = 13,
		RankTooLow = 14,
		RanksLocked = 17,
		RankInUse = 18,
		IgnoringYou = 19,
		Error_Unk20 = 20,
		Error_Unk21 = 21,
		Error_Unk24 = 24, // Appears with CommandType ViewTab (21) after SMSG_GUILD_BANK_QUERY_RESULTS 0, 0, -1, 0, 0
		WithdrawLimit = 25,
		NotEnoughMoney = 26,
		BankFull = 28,
		ItemNotFound = 29,
		TooMuchMoney = 31,
		WrongTab = 32,
		RequiresAuthenticator = 34,
		BankVoucherFailed = 35
	};
};

class CGame;
class GuildMgr : public IMessageHandler
{
public:
	GuildMgr(CGame &game);
	~GuildMgr(void);
	void Reset();
	void RegisterMessageHandler(CGame &game);
	bool HasGuild();
	bool HasCompleteChallenge();
	void Quit();
	bool Invite(LPCTSTR name);
	void SetRankPermission(uint8 rank, LPCSTR rank_name, uint32 flags, uint32 withdraw_gold);
	bool BuyPetition(const WoWGUID &npc, LPCSTR guildname);
	bool OfferPetition(const WoWGUID &petition, const WoWGUID &player);
	bool TurnInPetition(const WoWGUID &petition);
	WoWGUID GetPetition();

	int GetPetitionSignatures(WoWGUID *signatures, int len);
	void SetPetitionProvider(const WoWGUID &provider)
	{
		m_petitionProvider = provider;
	};
	void SetGuildInviter(LPCTSTR inviter);
	void OnPetitionSignResult(OpcodeServer cmd, ByteBuffer &packet);
	void OnTurninPetitionResult(OpcodeServer cmd, ByteBuffer &packet);
	void OnPetitionSignatures(OpcodeServer cmd, ByteBuffer &packet);
	void OnChallengeUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnGuildInvite(OpcodeServer cmd, ByteBuffer &packet);
	void OnGuildEventPlayerJoined(OpcodeServer cmd, ByteBuffer &packet);
	void OnGuildEventRankChanged(OpcodeServer cmd, ByteBuffer &packet);


protected:
	CGame &m_game;
	friend class CGame;
	list<WoWGUID> m_signatures;
	WoWGUID m_petitionProvider;
	uint32 challenge_count[6];
	uint32 challenge_maxcount[6];
	CString m_inviter;
	string m_strInvitedPlayer;
};
