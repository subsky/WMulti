#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>
#include "../Item.h"

using namespace std;

enum LootMethod
{
    FREE_FOR_ALL      = 0,
    ROUND_ROBIN       = 1,
    MASTER_LOOT       = 2,
    GROUP_LOOT        = 3,
    NEED_BEFORE_GREED = 4
};

enum PermissionTypes
{
    ALL_PERMISSION              = 0,
    GROUP_PERMISSION            = 1,
    MASTER_PERMISSION           = 2,
    RESTRICTED_PERMISSION       = 3,
    ROUND_ROBIN_PERMISSION      = 4,
    OWNER_PERMISSION            = 5,
    NONE_PERMISSION             = 6
};

enum LootType
{
    LOOT_NONE                   = 0,

    LOOT_CORPSE                 = 1,
    LOOT_PICKPOCKETING          = 2,
    LOOT_FISHING                = 3,
    LOOT_DISENCHANTING          = 4,
                                                            // ignored always by client
    LOOT_SKINNING               = 6,
    LOOT_PROSPECTING            = 7,
    LOOT_MILLING                = 8,

    LOOT_FISHINGHOLE            = 20,                       // unsupported by client, sending LOOT_FISHING instead
    LOOT_INSIGNIA               = 21,                       // unsupported by client, sending LOOT_CORPSE instead
    LOOT_FISHING_JUNK           = 22                        // unsupported by client, sending LOOT_FISHING instead
};


enum LootError
{
    LOOT_ERROR_DIDNT_KILL               = 0,    // You don't have permission to loot that corpse.
    LOOT_ERROR_TOO_FAR                  = 4,    // You are too far away to loot that corpse.
    LOOT_ERROR_BAD_FACING               = 5,    // You must be facing the corpse to loot it.
    LOOT_ERROR_LOCKED                   = 6,    // Someone is already looting that corpse.
    LOOT_ERROR_NOTSTANDING              = 8,    // You need to be standing up to loot something!
    LOOT_ERROR_STUNNED                  = 9,    // You can't loot anything while stunned!
    LOOT_ERROR_PLAYER_NOT_FOUND         = 10,   // Player not found
    LOOT_ERROR_PLAY_TIME_EXCEEDED       = 11,   // Maximum play time exceeded
    LOOT_ERROR_MASTER_INV_FULL          = 12,   // That player's inventory is full
    LOOT_ERROR_MASTER_UNIQUE_ITEM       = 13,   // Player has too many of that item already
    LOOT_ERROR_MASTER_OTHER             = 14,   // Can't assign item to that player
    LOOT_ERROR_ALREADY_PICKPOCKETED     = 15,   // Your target has already had its pockets picked
    LOOT_ERROR_NOT_WHILE_SHAPESHIFTED   = 16    // You can't do that while shapeshifted.
};

// type of Loot Item in Loot View
enum LootSlotType
{
	/*LOOT_SLOT_TYPE_ALLOW_LOOT = 4,                        // player can loot the item.
	LOOT_SLOT_TYPE_ROLL_ONGOING = 7,                        // roll is ongoing. player cannot loot.
	LOOT_SLOT_TYPE_MASTER = 0,                        // item can only be distributed by group loot master.
	LOOT_SLOT_TYPE_LOCKED = 3,                        // item is shown in red. player cannot loot.
	LOOT_SLOT_TYPE_OWNER = 5   //7                      // ignore binding confirmation and etc, for single player looting (6.x no longer used)*/
    LOOT_SLOT_TYPE_ALLOW_LOOT = 0,                        // player can loot the item.
    LOOT_SLOT_TYPE_ROLL_ONGOING = 1,                        // roll is ongoing. player cannot loot.
    LOOT_SLOT_TYPE_MASTER = 3,                        // item can only be distributed by group loot master.
    LOOT_SLOT_TYPE_LOCKED = 2,                        // item is shown in red. player cannot loot.
    LOOT_SLOT_TYPE_OWNER = 4                         // ignore binding confirmation and etc, for single player looting

};

struct sItem
{
	uint32 itemid, suffix, randomid;
};
ByteBuffer& operator >> (ByteBuffer& packet, sItem& item);

struct LootItem : public ItemInstance
{
	bool canTradeToTapList;
	uint8 index, item_type, slot_type, permissionId;
	uint32 icount;
	WoWGUID session;
};
struct RollItem : public LootItem
{
	uint32 timelimit; 
	uint8 rollVoteMask, totalPlayerRolling;
};

class CGame;
class LootMgr : public IMessageHandler
{
public:
	LootMgr(CGame &game);
	~LootMgr(void);

	void RegisterMessageHandler(CGame &game);

	int Start(const WoWGUID &target, int gameobject);
    void Roll(const WoWGUID &session, uint8 index, bool need);

	void OnLootResponse(OpcodeServer cmd, ByteBuffer &packet);
	void OnLootRemove(OpcodeServer cmd, ByteBuffer &packet);
	void OnCoinRemove(OpcodeServer cmd, ByteBuffer &packet);
	void OnLootRelease(OpcodeServer cmd, ByteBuffer &packet);
	void OnStartRoll(OpcodeServer cmd, ByteBuffer &packet);
	void OnInventoryChangeFailed(OpcodeServer cmd, ByteBuffer &packet);
	void OnLootTargets(OpcodeServer cmd, ByteBuffer &packet);
	void OnLootTargetAck(OpcodeServer cmd, ByteBuffer &packet);

private:
	CGame &m_game;
	WoWGUID m_target;
	WoWGUID m_session;

    uint8 m_LootError;

	list<LootItem> m_loots;
	list<RollItem> m_rollitems;
	uint32 m_lootgold;
	uint32 m_lootCount;
};

