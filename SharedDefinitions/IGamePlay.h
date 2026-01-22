#pragma once

#include <list>
#include <map>
#include "ByteBuffer.h"
#include "Spell.h"
#include "Group.h"
#include "IBotListener.h"
#include "ItemDefinitions.h"
#include "Mail.h"

using namespace std;

struct WoWPoint
{
	float x, y, z;
	WoWPoint() : x(0.f), y(0.f), z(0.f)
	{
	} 
	WoWPoint(float X, float Y, float Z) : x(X), y(Y), z(Z)
	{
	} 
};
class IGamePlay;
class StopAssistCallback
{
public:
	virtual bool Callback(IGamePlay *pGame) = 0;
	virtual bool AssistAttack(IGamePlay *pGame, const WoWGUID &target)
	{
		return true;
	};
};
class MonsterExcludeCallback
{
public:
	virtual bool Callback(IGamePlay *pGame, const WoWGUID &monster, bool loot) = 0;
	virtual void UpdateFailed(const WoWGUID &monster) = 0;
	virtual void Remove(const WoWGUID& monster) = 0;
};

class RunningCallback
{
public:
	virtual bool Callback(float &x, float &y, float &z) = 0;
};

enum QuestType
{
	NONE			  = 0,
	NORMAL            = 1,
	PARTIAL           = 2,
	FOLLOW			  = 3,
	HEARTHSTONE       = 4,
	USEHEARTHSTONE    = 5,
	FLIGHTMASTER      = 6,
	FLYTO			  = 7,
	MONSTER_LEVEL	  = 8,
	TRAIN_SPELL		  = 9,
	TRAIN_WEAPON	  = 10,
	TRAIN_PROFESSION  = 11,
	TAKETRANSPORT     = 12,
	REPAIR			  = 13,
	BUY_ITEM		  = 14,
	FARM_ITEM         = 15,
	AUCTION_ITEM	  = 16,
	ESCORT			  = 17,
	REPEATABLE_QUEST  = 18,//those quests can be accepted, but repeatable complete, will check inventory for items to finish it

};

enum QuestAction
{
	ACCEPT			= 1,
	START			= 2,
	TURNIN			= 4,
	AUTO			= ACCEPT | START | TURNIN
};

enum QuestStatus
{
	NOT_FOUND		= 1,
	NOT_START		= 2,
	IN_PROGRESS		= 3,
	COMPLETE	    = 4,
	DONE			= 5,
	FAILED		    = 6,
};

class IQuestCallback
{
public:
	virtual bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId) = 0;
};

class IQuest
{
public:
	virtual ~IQuest() {};
	virtual bool AddQuest(int id, int prev, QuestType type, QuestAction action = QuestAction::AUTO, uint32 maxlevel = 0, uint32 objective = 0, uint32 extraValue = 0, uint32 extraValue2 = 0, IQuestCallback *callback = NULL) = 0;
	virtual void Run() = 0;
	virtual void AcceptQuest(uint32 id) = 0;
	virtual void AcceptQuest(WoWGUID &npc) = 0;
	virtual void CompleteQuest(uint32 id) = 0;//repeatable quest
	virtual void StartSession(const WoWGUID& npc) = 0;
	virtual QuestStatus GetQuestStatus(uint32 quest) = 0;
	virtual QuestStatus GetQuestOriginalStatus(uint32 quest) = 0;

	virtual void AddUniqueCreature(uint32 entry) = 0;

};

enum LootResult
{
	LOOT_RESULT_SUCCEED = 0,
	LOOT_RESULT_FAILED = 1,
	LOOT_RESULT_DANGEROUS = 2,
};


enum class AuctionHouseSortType : uint8
{
	Price = 0,
	Name = 1,
	Level = 2,
	Bid = 3,
	Buyout = 4
};

struct AuctionSort
{
	AuctionHouseSortType type;
	bool ReverseSort;
};

struct ClassFilterSubItem
{
	uint32 subclass;
	uint32 invTypeMask = -1;
};
struct ClassFilter
{
	INVENTORY_CLASS ItemClass;
	std::list<ClassFilterSubItem> subClasses;

};

struct AuctionQuery
{
	uint32 Offset = 0;
	ObjectGuid Auctioneer;
	uint8 MinLevel = 0;
	uint8 MaxLevel = 0;
	ItemQualities Quality = (ItemQualities)-1;
	std::string name;
	bool OnlyUsable;
	bool ExactMatch;
	std::list<ClassFilter> filters;
	std::list<AuctionSort> sorts;


};

struct ItemGemData
{
	uint8 Slot;
	ItemInstance Item;
};

struct AuctionItem
{
	ItemInstance Item;
	int32 Count = 0;
	int32 Charges = 0;
	std::vector<ItemEnchantData> Enchantments;
	int32 Flags = 0;
	int32 AuctionID = 0;
	ObjectGuid Owner;
	uint64 MinBid;
	uint64 MinIncrement;
	uint64 BuyoutPrice;
	uint64 UnitPrice;
	int32 DurationLeft = 0;
	uint8 DeleteReason = 0;
	bool CensorServerSideInfo = false;
	bool CensorBidInfo = false;
	ObjectGuid ItemGuid;
	ObjectGuid OwnerAccountID;
	uint32 EndTime = 0;
	Optional<ObjectGuid> Bidder;
	Optional<uint64> BidAmount;
	std::vector<ItemGemData> Gems;
	Optional<ObjectGuid> Creator;
};

enum class AuctionHouseAction : uint32
{
	Sell = 0, // ERR_AUCTION_STARTED
	Cancel = 1, // ERR_AUCTION_REMOVED
	Bid = 2  // ERR_AUCTION_BID_PLACED
};
enum class AuctionHouseError : uint32
{
	Ok = 0,
	Inventory = 1,
	InternalError = 2,  // ERR_AUCTION_DATABASE_ERROR - default
	NotEnoughMoney = 3,  // ERR_NOT_ENOUGH_MONEY
	ItemNotFound = 4,  // ERR_ITEM_NOT_FOUND
	HigherBid = 5,  // ERR_AUCTION_HIGHER_BID
	IncrementBind = 7,  // ERR_AUCTION_BID_INCREMENT
	CantBidYouAuction = 10, // ERR_AUCTION_BID_OWN
	Restricted = 13  // ERR_RESTRICTED_ACCOUNT
};

class IAuction
{
public:
	virtual bool Hello(WoWGUID &npc) = 0;
	virtual int Query(AuctionQuery& query, std::vector<AuctionItem>&) = 0;
	virtual bool SellItem(uint64 minprice, uint64 buyout, uint32 runTime, const WoWGUID item, uint32 itemCount) = 0;
	virtual uint32 Bid(uint32 itemId, uint64 bidAmount) = 0;
};



class IGamePlay  
{
public:
	IGamePlay() {};
	virtual ~IGamePlay() {};


	virtual void EndGame(int restartseconds, LPCTSTR state = NULL) = 0;
	virtual void RefreshGameServer() = 0;
	virtual int GetTryCount() = 0;

	virtual void Lock() = 0;
	virtual void Unlock() = 0;

	virtual void SetStopTime(uint32 end) = 0;
	virtual BOOL IsTimerOut() = 0;

	virtual BOOL IsGameEnd() = 0;
	virtual BOOL IsGameReady() = 0;
	virtual uint32 IsDead() = 0;
	virtual bool IsDead(const WoWGUID &guid) = 0;
	virtual BOOL IsRooted() = 0;

	virtual uint32 GetClosestPlayer(WoWGUID *guid, float *d, uint32 len, list<LPCTSTR> &excludes) = 0;
	virtual WoWGUID GetPlayer(LPCTSTR name) = 0;

	virtual void GetHomeInfo(WoWPoint &pos, uint32 &map, uint32 &area) = 0;
	virtual bool IsScenarioEventComplete(uint32 id) = 0;
	virtual bool IsScenarioComplete() = 0;

	virtual void DisableAreaTrigger(uint32 id) = 0;
	virtual BOOL ChangeArea() = 0;
	virtual BOOL ChangeArea(uint32 area) = 0;
	virtual BOOL UseHomeStone() = 0;
	virtual BOOL GetOnMount(BOOL fly) = 0;
	virtual BOOL Dismount() = 0;

	virtual WoWGUID & GetID() = 0;
	virtual LPCTSTR GetPlayerName() = 0;
	virtual int GetLevel() = 0;
	virtual uint8 GetRace() = 0;
	virtual uint8 GetClass() = 0;
	virtual uint32 GetCurrentSpec() = 0;

	virtual int GetMemberLevel(const WoWGUID &player) = 0;

	virtual BOOL DispelSpell(const WoWGUID &target) = 0;
	virtual SpellInfo *GetInterruptSpell() = 0;
	virtual SpellInfo *GetTauntSpell() = 0;
	virtual SpellInfo *GetResurrectSpell() = 0;
	virtual SpellInfo *GetDispelSpell() = 0;
	virtual SpellInfo *GetSpell(LPCTSTR spell) = 0;
	virtual BOOL CastSpell(SpellInfo *pSpell, const WoWGUID &target, BOOL wait = TRUE) = 0;
	virtual BOOL CastSpell(SpellInfo *pSpell, const WoWGUID &target, unsigned int type) = 0;
	virtual BOOL CastSpell(SpellInfo *pSpell, WoWPoint *pos) = 0;
	virtual BOOL CastSpell(uint32 spell, const WoWGUID &target, unsigned int type) = 0;
	virtual BOOL CastSpell(LPCTSTR spell, const WoWGUID &target, BOOL wait = TRUE) = 0;
	virtual BOOL CheckSpellPower(SpellInfo *spell) = 0;

	virtual int GetAuras(Aura *auras, int len) = 0;
	virtual int GetAuras(const WoWGUID &target, Aura* auras, int len) = 0;
	virtual BOOL HasAura(const WoWGUID& target, LPCTSTR aura) = 0;
	virtual int GetTotems(Aura* auras, int len) = 0;
	virtual WoWGUID HasPet(const WoWGUID &owner, LPCSTR spellName) = 0;
	virtual WoWGUID HasGuardianPet() = 0;
	virtual BOOL HasPet(const WoWGUID &owner, uint32 entryid) = 0;
	virtual void PetAction(uint32 spell, uint32 flag, const WoWGUID &target, const WoWPoint *pos) = 0;
	virtual void CheckAuras() = 0;

	
	virtual void ChatMessageParty(LPCTSTR msg) = 0;
	virtual void Whisper(const WoWGUID &player, LPCTSTR msg) = 0;

	virtual void GetPosition(float *x, float *y, float *z = NULL, float *o = NULL, uint32 *m = NULL) = 0;
	virtual float GetHeight(float x, float y, float z, float maxSearchDist = 10.f) = 0;
	virtual void SetTrainerNpc(uint32 entry) = 0;
	virtual void SetRepairNpc(uint32 entry) = 0;
	virtual void SetCookNpc(uint32 entry) = 0;
	virtual void SetArrowNpc(uint32 entry) = 0;	
	virtual void SetWeaponMaster(uint32 entry) = 0;
	virtual void SetAuctioneer(uint32 entry) = 0;
	virtual WoWGUID RunTo(float x, float y, float z, float speed, float distance, bool direct = false, bool corpse = false, RunningCallback* callback = NULL) = 0;
	virtual void FallTo(float x, float y, float z) = 0;


	virtual void PrepareFight() = 0;
	/**
	 * 0 succeed
	 * 1 not found the target
	 * 2 target lid doest not exist
	 */
	virtual int Fight() = 0;
	virtual WoWGUID NeedAssist(BOOL includeThreat) = 0;
	virtual void StopAssist() = 0;
	virtual void AssistPlayer(const WoWGUID &player, StopAssistCallback *cb = NULL) = 0;
	virtual bool AssistPlayerOneTarget(const WoWGUID &player, StopAssistCallback *cb = NULL) = 0;

	virtual void SaveItems() = 0;
	virtual BOOL Sell() = 0;
	virtual BOOL Repair() = 0;
	virtual BOOL Buy(uint32 npc, uint32 item, uint32 count) = 0;
	virtual BOOL Train(bool visibleOnly) = 0;
	virtual BOOL ListInventory(const WoWGUID &npc) = 0;

	virtual BOOL GossipNpc(uint32 npctype, list<LPCTSTR> &msgs, BOOL quest) = 0;

	virtual LootResult Loot() = 0;
	virtual LootResult Loot(const WoWGUID &target) = 0;
	virtual void SetLootRadius(float radius) = 0;

	virtual BOOL PickCorpse() = 0;

	virtual Group &GetGroup() = 0;
	virtual Group &GetWorkingGroup() = 0;
	virtual void LeaveGroup() = 0;
	virtual Group &GetLFGroup() = 0;
	virtual void Invite(LPCTSTR user, LPCTSTR realm) = 0;
	virtual void Uninvite(LPCTSTR user) = 0;
	virtual void Accept(LPCTSTR user) = 0;
	virtual void SetLeader(LPCTSTR user) = 0;
	virtual void ChangeLootMethod(uint8 method, uint8 threshold) = 0;
	virtual void ConvertGroupToRaid(bool raid) = 0;
	virtual void SetRole(uint32 role) = 0;
	virtual uint32 GetRole() = 0;
	virtual BOOL LookingForGroup(bool justwaittransfer, list<LPCTSTR> &slots, uint32 type) = 0;
	virtual void LeaveLFG() = 0;
	virtual void ForceRefreshGroupInfo() = 0;

	virtual void ResetGameState() = 0;
	virtual BOOL ResetInstances() = 0;

	virtual void SetDesiredSpec(uint32 spec) = 0;
	virtual void AddInterruptSpell(LPCSTR spell) = 0;
	virtual void AddDispelSpell(LPCSTR spell) = 0;
	virtual void ResetInterruptSpells() = 0;
	virtual void ResetDispelSpells() = 0;
	virtual void AddAvoidGroundEffect(LPCSTR spell) = 0;
	virtual void ResetAvoidGroundEffect() = 0;
	virtual void AddAvoidCastingSpell(LPCSTR spell) = 0;
	virtual void ResetAvoidCastingSpell() = 0;

	virtual void AddNoThreatMonster(LPCSTR name) = 0;
	virtual void ResetNoThreatMonster() = 0;
	/*
	aura or casting spell
	*/
	virtual void AddAvoidUnit(uint32 entry,LPCSTR spell, bool aura, float radius) = 0;
	virtual void ResetAvoidUnit() = 0;
	virtual void AddAvoidLine(WoWPoint &p1, WoWPoint &p2, float width) = 0;
	virtual void ResetAvoidLine() = 0;
	virtual void SetFightMode(bool strength, bool protectOther, bool autoLoot) = 0;
	virtual void SetMonsterExclusive(MonsterExcludeCallback *excludes) = 0;

	virtual BOOL KillClosestMonster(list<uint32> *lids, list<LPCTSTR> *names, int nRadius, int nMinLevel = -1, int nMaxLevel = -1) = 0;
	typedef BOOL (__fastcall *StopAttack)(IGamePlay *pGame, const WoWGUID &monster);
	typedef BOOL(__fastcall* FastLoot)(IGamePlay* pGame, const WoWGUID& monster);
	virtual int Attack(const WoWGUID &target, FastLoot fastLoot, bool forceKill = false, float minDistance = 0.f, StopAttack stop = NULL) = 0;
	virtual bool Pull(const WoWGUID &target) = 0;
	virtual void InstantFight(const WoWGUID &target, float distance, bool facing) = 0;
	virtual void InstantHeal(const WoWGUID &target, float distance) = 0;
	virtual WoWGUID PatrolTo(list<uint32> *lids, list<LPCTSTR> *monsters, int nMinLevel, int nMaxLevel, float x, float y, float z) = 0;

	virtual IQuest* GetQuestMgr() = 0;
	virtual IAuction* GetAuctionMgr() = 0;

	virtual uint32 GetProjectileType() = 0;
	virtual uint32 NeedProjectileCount(uint32 type) = 0;
	virtual uint32 GetProjectileItemId(uint32 type) = 0;
	virtual uint32 GetAmmoId() = 0;
	virtual void SetAmmoId(uint32 ammoId) = 0;

	virtual void BuyProjectile() = 0;

	virtual BOOL NeedRest() = 0;
	virtual BOOL TakeRest(BOOL wait = true) = 0; 

	virtual void ProtectOthers() = 0;

	virtual WoWGUID GetUnitOwner(LPCTSTR name, const WoWGUID &owner) = 0;
	virtual int GetHealth() = 0;
	virtual int GetHealthPercentage() = 0;
	virtual int GetMana() = 0;
	virtual int GetPower() = 0;
	virtual int GetPower(uint32 type) = 0;
	virtual int GetMaxPower(uint32 type) = 0;
	virtual int GetPower(uint32 index, uint32 type) = 0;
	virtual int GetMaxPower(uint32 index, uint32 type) = 0;
	virtual int GetManaPercentage() = 0;
	virtual int GetBaseMana() = 0;
	virtual WoWGUID GetUnitTarget(const WoWGUID &target) = 0;
	virtual int GetUnitHealth(const WoWGUID &target) = 0;
	virtual int GetUnitHealthPercentage(const WoWGUID &target) = 0;
	virtual int GetUnitMana(const WoWGUID &target) = 0;
	virtual int GetUnitManaPercentage(const WoWGUID &target) = 0;
	virtual uint32 GetMonsterAttackMeCount(const WoWGUID target, uint32* enemyHealth) = 0;
	virtual bool GetUnitPosition(const WoWGUID &target, WoWPoint &point, float *size = NULL) = 0;
	virtual float GetDistanceToUnit(const WoWGUID &unit) = 0;
	virtual bool IsUnitAttackable(const WoWGUID& unit) = 0;
	virtual bool GetUnitFlags(const WoWGUID& guid, uint32& flag, uint32& flag2, uint32& flag3, uint32& npcflag, uint32& npcflag2, uint32& dyncFlags) = 0;
	virtual int GetMinDurability() = 0;
	virtual int GetAttackingMeCount() = 0;

	virtual LPCTSTR GetObjectName(const WoWGUID &obj) = 0;
	virtual WoWGUID GetObjectOwner(LPCTSTR name, const WoWGUID &owner) = 0;
	virtual WoWGUID GetObject(LPCTSTR name, bool health, float distance = 1000.f) = 0;
	virtual WoWGUID GetObject(LPCTSTR *name, int len, bool health, float distance = 1000.f) = 0;
	virtual int GetObjects(LPCTSTR name, WoWGUID *results, int nLen) = 0;
	virtual WoWGUID GetObject(uint32 type) = 0;
	virtual WoWGUID GetUnit(uint32 entry) = 0;
	virtual WoWGUID GetGameObject(uint32 entry) = 0;
	virtual bool GetObjectPosition(const WoWGUID& target, WoWPoint& point) = 0;
	virtual uint8 GetGameObjectState(const WoWGUID &obj) = 0;
	virtual WoWGUID IsOnMonsterPatrolPath(LPCTSTR monster, float distance, float guard_radius) = 0;
	virtual BOOL IsDoorOpen(uint32 entry) = 0;
	virtual BOOL OpenDoor(LPCTSTR door, LPCTSTR key) = 0;
	virtual BOOL OpenChest(LPCTSTR chest) = 0;
	virtual BOOL IsHostileTo(const WoWGUID &monster) = 0;
	virtual BOOL IsNeutralTo(const WoWGUID &monster) = 0;
	virtual BOOL IsAttackable(const WoWGUID &monster) = 0;
	virtual WoWGUID GetMonsterAttackMe() = 0;
	virtual WoWGUID GetClosestMonster(float x, float y, float z, float radius) = 0;
	virtual bool WaitSomeonePull(const WoWGUID &monster, uint32 milliseconds) = 0;
	virtual bool WaitUnitToPosition(const WoWGUID &player, WoWPoint &pos, uint32 milliseconds, float radius) = 0;
	virtual bool WaitHealerToPosition(WoWPoint &pos, uint32 milliseconds, float radius) = 0;
	virtual bool WaitAllPlayerToPosition(WoWPoint &pos, uint32 milliseconds, float radius) = 0;
	virtual bool WaitHealerOnline(uint32 milliseconds) = 0;

	virtual void AddKeepItem(LPCTSTR item, int count) = 0;
	virtual void AddKeepItem(uint32 item, int count) = 0;
	virtual WoWGUID GetEquipment(uint32 slot) = 0;
	virtual WoWGUID GetInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot) = 0;
	virtual WoWGUID GetNextInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot) = 0;
	virtual BOOL GetFreeInventorySlot(uint8 &bag, uint8 &slot) = 0;
	virtual uint32 GetItemCount(LPCTSTR item) = 0;
	virtual uint32 GetItemCount(const WoWGUID &itemid) = 0;
	virtual WoWGUID GetEquipItem(LPCTSTR item, uint8 &slot) = 0;
	virtual BOOL UseEquipItem(const WoWGUID &item, uint8 slot, const WoWGUID &target, uint32 type = TARGET_FLAG_UNIT) = 0;
	virtual uint32 UseItem(uint8 bag, uint8 slot, const WoWGUID &item, const WoWGUID &target, uint32 type, BOOL wait = TRUE) = 0;
	virtual void UseItem(uint8 bag, uint8 slot, const WoWGUID &item, uint32 spell, const WoWGUID &target, uint32 type, BOOL wait = TRUE) = 0;
	virtual void OpenGameObject(LPCTSTR obj, BOOL wait = TRUE) = 0;
	virtual BOOL IsEquipmentEnchant(uint32 slot, uint32 effect) = 0;
	virtual _SpellEntry *GetItemSpell(const WoWGUID &item) = 0;
	virtual ItemProto *GetItemProto(const WoWGUID &item) = 0;
	virtual void AutoEquip() = 0;
	virtual bool EquipItem(uint32 entry) = 0;

	virtual void SplitItem(LPCTSTR item, uint8 count) = 0;
	virtual void SwapItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot) = 0;
	virtual void SplitItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, uint8 count) = 0;
	virtual void OpenItem(LPCTSTR item) = 0;

	virtual void Trade(const WoWGUID &player, list<uint32> &items, uint64 gold) = 0;
	virtual void TradeAccept() = 0;
	virtual void TradeAcceptGold(uint64 gold) = 0;

	virtual BOOL IsInCombat() = 0;
	virtual BOOL IsInEngageUnit() = 0;


	virtual BOOL GoFishing() = 0;

	/**
		-3 unknown
		-2 monster attack
		-1 timeout
		0 success
		1:logout response: in combat
		3:moving, cant sit down
	*/
	virtual uint32 Logout() = 0;
	virtual void CancelLogout() = 0;

	virtual BOOL ReadMail() = 0;
	virtual void SendMail(Mail &mail, BOOL wait = FALSE) = 0;

	virtual uint32 GetBagSpace() = 0;
	virtual uint32 GetRange() = 0;

	virtual uint32 GetCoinage() = 0;

	virtual uint32 GetMapID() = 0;
	virtual BOOL IsInDungeon() = 0;
	virtual uint32 GetLFGMapID() = 0;
	virtual uint32 LFGTeleport(bool out) = 0;
	virtual uint32 GetLFGState() = 0;

	//guild related
	virtual bool HasGuild() = 0;
	virtual bool HasCompleteChallenge() = 0;
	virtual bool GuildInvite(LPCTSTR name) = 0;
	virtual void QuitGuild() = 0;
	virtual void SetGuildRankPermission(uint32 rank, LPCSTR rank_name, uint32 flags, uint32 oldflags, uint32 withdraw_gold) = 0;
	virtual bool BuyPetition(LPCSTR guildname) = 0;
	virtual bool OfferPetition(const WoWGUID &player) = 0;
	virtual bool TurnInPetition() = 0;
	virtual int GetPetitionSignatures(WoWGUID *signatures, int len) = 0;
	virtual void SetPetitionProvider(const WoWGUID &provider) = 0;
	virtual void SetGuildInviter(LPCTSTR inviter) = 0;


	virtual void SendPacket(OpcodeClient cmd, ByteBuffer& packet, bool game = true) = 0;

	virtual void Log(int nLevel, LPCTSTR lpszFormat, ...) = 0;
	virtual void PrintGameResult(int flag, int result) = 0;

	virtual void SendInternalMessage(const WoWGUID &to, LPCTSTR message, LPVOID data) = 0;
	virtual WoWGUID FindPlayer(LPCTSTR player, LPCTSTR realm) = 0;
	virtual void StartBot(LPCTSTR player, LPCTSTR realm) = 0;

	virtual int RequestGroupHelper(LPCTSTR name) = 0;
	/*
	 * result 0: succeed
	          1: account in use, wait some ticks
			  2: out of/not available
	*/
	virtual int RequestNewGuild() = 0;
	virtual WoWGUID RequestCreateGuild() = 0;
	virtual int GetGuildRequestList(MemberInfo *info, int len) = 0;
	virtual int GenerateRandomName(LPSTR name, uint8 race, uint8 sex, int nLen) = 0;
	virtual void GuildInviteFinish() = 0;
	virtual void GuildCreateFinish() = 0;

};
