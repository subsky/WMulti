#pragma once

#include "Object.h"
#include "Item.h"
#include <map>
#include <afxmt.h>
#include "MessageHandler.h"
#include "Mail.h"
#include "Packets/NPC.h"
#include "DataStores/DB2Store.h"

using namespace std;

// -1 from client enchantment slot number

class CGame;
struct LootItem;
class CItemManager : public IMessageHandler
{
public:
	CItemManager(CGame &game);
	~CItemManager(void);
	void Reset(bool changingarea);

	void PrintInventoryItem();
	int GetBagSpace();
	bool GetFreeBagSlotFromInventory(uint8 &bag, uint8 &slot);
	int GetMinDurability();

	void GetMailItem(list<MailItem> &items);

	void AddKeepItem(LPCTSTR item, int keepcount = 1);
	void AddKeepItem(uint32 item, int keepcounts);
	void GetKeepItemCount(map<CString, int> &itemcount);
	bool IsLessOfItem(LPCTSTR item, map<CString, int> &itemcount);
	bool IsItemKeep(const WoWGUID &guid);
	bool IsItemKeep(uint32 entry, bool binded);
	bool IsItemPick(uint32 protoid, bool wait);

	bool IsFood(ItemProto *proto, uint8 playerlevel, uint32 count);
	bool IsDrink(ItemProto* proto, uint8 playerlevel, uint32 count);
	uint32 IsHealingPotion(ItemProto* proto);
	uint32 IsManaPotion(ItemProto* proto);
	uint32 IsBandage(ItemProto* proto);
	uint32 GetProjectileCount(uint32 type);
	uint32 GetProjectileItemId(uint32 type);

	void MakeSpace(list<LootItem>& toloot);
	bool MakeSpace();
	int Sell(const WoWGUID &npc, NPC &cnpc);
	bool HasItemSell();
	void LearnRecipe();
	void OpenLootableItem();

	WoWGUID GetKey(LPCTSTR key, uint8 &slot);
	WoWGUID GetKey(uint32 lock, uint8 &slot);

	uint32 GetItemCount(uint32 entry);
	uint32 GetItemCount(LPCTSTR item);
	uint32 GetItemCount(const WoWGUID &item);
	uint32 GetItemProto(LPCTSTR item);


	uint32 GetKeyCount(uint32 key);

	bool SwapItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, bool wait = false);
	bool SwapInvItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, bool wait = false);

	void SplitItem(LPCTSTR item, uint8 count);
	void SplitItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, uint8 count);

	WoWGUID GetEquipment(uint32 slot);
	WoWGUID GetEquipItem(LPCTSTR item, uint8 &slot);
	bool IsEquipmentEnchant(uint32 slot, uint32 effect);
	bool IsEquiped(ItemProto* proto);
	void AutoEquip(uint8 level, uint8 Class, uint32 spec, bool combat);
	bool EmptyBag(Bag* bag, uint8 bagslot, uint8 keepbag, uint8 keepslot);
	bool EquipContainer(Bag* container, uint8 bag, uint8 slot);
	bool BetterContainer(uint8 slots);

	int GetEmptyBagSlotCount();
	int CanEquip(ItemProto *proto);	int IsBetter(uint8 level, uint8 Class, uint32 spec, uint8 dmgScale, uint8* modScale, int entry, int proptyId, uint32 seed);
	int IsBetter(uint8 level, uint8 Class, uint32 spec, uint8 dmgScale, uint8 *modScale, ItemProto *proto, int proptyId, uint32 seed, bool returnSlot);
	int IsBetter(uint8 level, uint8 Class, uint32 spec, uint8 dmgScale, uint8* modScale, ItemInstance &ii);

	ItemProto *GetItemProto(uint32 id, bool wait = false);
	inline ItemProto *GetItemProto(const WoWGUID &id);
	inline uint32 GetItemScore(const WoWGUID &id, uint8 dmgScale, uint8 *modScale);
	inline uint32 GetItemScore(ItemProto *proto, uint8 dmgScale, uint8 *modScale, int propertyId, uint32 seed);
	LPCTSTR GetItemName(const WoWGUID &id);

	WoWGUID GetItemInfoFromInventory(LPCTSTR item, uint8 &bag, uint8 &slot);
	WoWGUID GetItemFromInventory(uint32 item, uint8& bag, uint8& slot);
	WoWGUID GetKey(uint32 item, uint8& bag, uint8& slot);
	WoWGUID GetFood(bool food, uint8 level, uint8& bag, uint8& slot);
	WoWGUID GetPotion(bool mana, uint8 level, uint32 needed, uint8& bag, uint8& slot);
	WoWGUID GetBandage(uint32 maxlife, uint8& bag, uint8& slot);
	WoWGUID GetNextInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot);
	WoWGUID GetItemInfoFromBank(LPCTSTR item, uint8 &bag, uint8 &slot);
	void SaveToBank();

	void RegisterMessageHandler(CGame &game);
	void OnItemPush(OpcodeServer cmd, ByteBuffer &packet);

	ItemProto *LoadItemProto(uint32 id);

	int DestroyItem(uint8 bag, uint8 slot, uint8 count);


	static void LoadConfig();
	static void Unload();
private:
	inline void PrintItem(const WoWGUID &guid, LPCTSTR bagname, uint16 slot);
	uint32 GetRandomPropertyPoints(uint32 itemLevel, uint32 quality, uint32 inventoryType, uint32 subClass);
	void UpdateRandomPropertyPoints(ItemProto* proto, int proptyId, uint32 seed, _ItemStat* ItemStat);

	CGame &m_game;
	map<CString, int> m_keepitems;
	map<uint32, int> m_KeepItems;

	static map<CString, int> g_keepitems;
	static map<CString, int> g_dontpickitems;
	static map<uint32, ItemProto *> g_itemprotos;
	static CCriticalSection g_cs;

	friend class MyQuestMgr;
};
