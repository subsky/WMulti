#pragma once

#include "ByteBuffer.h"
#include "SharedDefines.h"

enum EnchantmentSlot
{
    PERM_ENCHANTMENT_SLOT           = 0,
    TEMP_ENCHANTMENT_SLOT           = 1,
    SOCK_ENCHANTMENT_SLOT           = 2,
    SOCK_ENCHANTMENT_SLOT_2         = 3,
    SOCK_ENCHANTMENT_SLOT_3         = 4,
    BONUS_ENCHANTMENT_SLOT          = 5,
    PRISMATIC_ENCHANTMENT_SLOT      = 6,                    // added at apply special permanent enchantment
    MAX_INSPECTED_ENCHANTMENT_SLOT  = 7,

    PROP_ENCHANTMENT_SLOT_0         = 7,                    // used with RandomSuffix
    PROP_ENCHANTMENT_SLOT_1         = 8,                    // used with RandomSuffix
    PROP_ENCHANTMENT_SLOT_2         = 9,                    // used with RandomSuffix and RandomProperty
    PROP_ENCHANTMENT_SLOT_3         = 10,                   // used with RandomProperty
    PROP_ENCHANTMENT_SLOT_4         = 11,                   // used with RandomProperty
    MAX_ENCHANTMENT_SLOT            = 12
};

#define MAX_VISIBLE_ITEM_OFFSET       2                     // 2 fields per visible item (entry+enchantment)

#define MAX_GEM_SOCKETS               MAX_ITEM_PROTO_SOCKETS// (BONUS_ENCHANTMENT_SLOT-SOCK_ENCHANTMENT_SLOT) and item proto size, equal value expected

enum EnchantmentOffset
{
    ENCHANTMENT_ID_OFFSET       = 0,
    ENCHANTMENT_DURATION_OFFSET = 1,
    ENCHANTMENT_CHARGES_OFFSET  = 2                         // now here not only charges, but something new in wotlk
};

#define MAX_ENCHANTMENT_OFFSET    3

enum InventoryResult : uint8
{
    EQUIP_ERR_OK = 0,
    EQUIP_ERR_CANT_EQUIP_LEVEL_I = 1,  // You must reach level %d to use that item.
    EQUIP_ERR_CANT_EQUIP_SKILL = 2,  // You aren't skilled enough to use that item.
    EQUIP_ERR_WRONG_SLOT = 3,  // That item does not go in that slot.
    EQUIP_ERR_BAG_FULL = 4,  // That bag is full.
    EQUIP_ERR_BAG_IN_BAG = 5,  // Can't put non-empty bags in other bags.
    EQUIP_ERR_TRADE_EQUIPPED_BAG = 6,  // You can't trade equipped bags.
    EQUIP_ERR_AMMO_ONLY = 7,  // Only ammo can go there.
    EQUIP_ERR_PROFICIENCY_NEEDED = 8,  // You do not have the required proficiency for that item.
    EQUIP_ERR_NO_SLOT_AVAILABLE = 9,  // No equipment slot is available for that item.
    EQUIP_ERR_CANT_EQUIP_EVER = 10, // You can never use that item.
    EQUIP_ERR_CANT_EQUIP_EVER_2 = 11, // You can never use that item.
    EQUIP_ERR_NO_SLOT_AVAILABLE_2 = 12, // No equipment slot is available for that item.
    EQUIP_ERR_2HANDED_EQUIPPED = 13, // Cannot equip that with a two-handed weapon.
    EQUIP_ERR_2HSKILLNOTFOUND = 14, // You cannot dual-wield
    EQUIP_ERR_WRONG_BAG_TYPE = 15, // That item doesn't go in that container.
    EQUIP_ERR_WRONG_BAG_TYPE_2 = 16, // That item doesn't go in that container.
    EQUIP_ERR_ITEM_MAX_COUNT = 17, // You can't carry any more of those items.
    EQUIP_ERR_NO_SLOT_AVAILABLE_3 = 18, // No equipment slot is available for that item.
    EQUIP_ERR_CANT_STACK = 19, // This item cannot stack.
    EQUIP_ERR_NOT_EQUIPPABLE = 20, // This item cannot be equipped.
    EQUIP_ERR_CANT_SWAP = 21, // These items can't be swapped.
    EQUIP_ERR_SLOT_EMPTY = 22, // That slot is empty.
    EQUIP_ERR_ITEM_NOT_FOUND = 23, // The item was not found.
    EQUIP_ERR_DROP_BOUND_ITEM = 24, // You can't drop a soulbound item.
    EQUIP_ERR_OUT_OF_RANGE = 25, // Out of range.
    EQUIP_ERR_TOO_FEW_TO_SPLIT = 26, // Tried to split more than number in stack.
    EQUIP_ERR_SPLIT_FAILED = 27, // Couldn't split those items.
    EQUIP_ERR_SPELL_FAILED_REAGENTS_GENERIC = 28, // Missing reagent
    EQUIP_ERR_CANT_TRADE_GOLD = 29, // Gold may only be offered by one trader.
    EQUIP_ERR_NOT_ENOUGH_MONEY = 30, // You don't have enough money.
    EQUIP_ERR_NOT_A_BAG = 31, // Not a bag.
    EQUIP_ERR_DESTROY_NONEMPTY_BAG = 32, // You can only do that with empty bags.
    EQUIP_ERR_NOT_OWNER = 33, // You don't own that item.
    EQUIP_ERR_ONLY_ONE_QUIVER = 34, // You can only equip one quiver.
    EQUIP_ERR_NO_BANK_SLOT = 35, // You must purchase that bag slot first
    EQUIP_ERR_NO_BANK_HERE = 36, // You are too far away from a bank.
    EQUIP_ERR_ITEM_LOCKED = 37, // Item is locked.
    EQUIP_ERR_GENERIC_STUNNED = 38, // You are stunned
    EQUIP_ERR_PLAYER_DEAD = 39, // You can't do that when you're dead.
    EQUIP_ERR_CLIENT_LOCKED_OUT = 40, // You can't do that right now.
    EQUIP_ERR_INTERNAL_BAG_ERROR = 41, // Internal Bag Error
    EQUIP_ERR_ONLY_ONE_BOLT = 42, // You can only equip one quiver.
    EQUIP_ERR_ONLY_ONE_AMMO = 43, // You can only equip one ammo pouch.
    EQUIP_ERR_CANT_WRAP_STACKABLE = 44, // Stackable items can't be wrapped.
    EQUIP_ERR_CANT_WRAP_EQUIPPED = 45, // Equipped items can't be wrapped.
    EQUIP_ERR_CANT_WRAP_WRAPPED = 46, // Wrapped items can't be wrapped.
    EQUIP_ERR_CANT_WRAP_BOUND = 47, // Bound items can't be wrapped.
    EQUIP_ERR_CANT_WRAP_UNIQUE = 48, // Unique items can't be wrapped.
    EQUIP_ERR_CANT_WRAP_BAGS = 49, // Bags can't be wrapped.
    EQUIP_ERR_LOOT_GONE = 50, // Already looted
    EQUIP_ERR_INV_FULL = 51, // Inventory is full.
    EQUIP_ERR_BANK_FULL = 52, // Your bank is full
    EQUIP_ERR_VENDOR_SOLD_OUT = 53, // That item is currently sold out.
    EQUIP_ERR_BAG_FULL_2 = 54, // That bag is full.
    EQUIP_ERR_ITEM_NOT_FOUND_2 = 55, // The item was not found.
    EQUIP_ERR_CANT_STACK_2 = 56, // This item cannot stack.
    EQUIP_ERR_BAG_FULL_3 = 57, // That bag is full.
    EQUIP_ERR_VENDOR_SOLD_OUT_2 = 58, // That item is currently sold out.
    EQUIP_ERR_OBJECT_IS_BUSY = 59, // That object is busy.
    EQUIP_ERR_CANT_BE_DISENCHANTED = 60, // Item cannot be disenchanted
    EQUIP_ERR_NOT_IN_COMBAT = 61, // You can't do that while in combat
    EQUIP_ERR_NOT_WHILE_DISARMED = 62, // You can't do that while disarmed
    EQUIP_ERR_BAG_FULL_4 = 63, // That bag is full.
    EQUIP_ERR_CANT_EQUIP_RANK = 64, // You don't have the required rank for that item
    EQUIP_ERR_CANT_EQUIP_REPUTATION = 65, // You don't have the required reputation for that item
    EQUIP_ERR_TOO_MANY_SPECIAL_BAGS = 66, // You cannot equip another bag of that type
    EQUIP_ERR_LOOT_CANT_LOOT_THAT_NOW = 67, // You can't loot that item now.
    EQUIP_ERR_ITEM_UNIQUE_EQUIPPABLE = 68, // You cannot equip more than one of those.
    EQUIP_ERR_VENDOR_MISSING_TURNINS = 69, // You do not have the required items for that purchase
    EQUIP_ERR_NOT_ENOUGH_HONOR_POINTS = 70, // You don't have enough honor points
    EQUIP_ERR_NOT_ENOUGH_ARENA_POINTS = 71, // You don't have enough arena points
    EQUIP_ERR_ITEM_MAX_COUNT_SOCKETED = 72, // You have the maximum number of those gems in your inventory or socketed into items.
    EQUIP_ERR_MAIL_BOUND_ITEM = 73, // You can't mail soulbound items.
    EQUIP_ERR_INTERNAL_BAG_ERROR_2 = 74, // Internal Bag Error
    EQUIP_ERR_BAG_FULL_5 = 75, // That bag is full.
    EQUIP_ERR_ITEM_MAX_COUNT_EQUIPPED_SOCKETED = 76, // You have the maximum number of those gems socketed into equipped items.
    EQUIP_ERR_ITEM_UNIQUE_EQUIPPABLE_SOCKETED = 77, // You cannot socket more than one of those gems into a single item.
    EQUIP_ERR_TOO_MUCH_GOLD = 78, // At gold limit
    EQUIP_ERR_NOT_DURING_ARENA_MATCH = 79, // You can't do that while in an arena match
    EQUIP_ERR_TRADE_BOUND_ITEM = 80, // You can't trade a soulbound item.
    EQUIP_ERR_CANT_EQUIP_RATING = 81, // You don't have the personal, team, or battleground rating required to buy that item
    EQUIP_ERR_EVENT_AUTOEQUIP_BIND_CONFIRM = 82,
    EQUIP_ERR_NOT_SAME_ACCOUNT = 83, // Account-bound items can only be given to your own characters.
    EQUIP_NONE_3 = 84,
    EQUIP_ERR_ITEM_MAX_LIMIT_CATEGORY_COUNT_EXCEEDED_IS = 85, // You can only carry %d %s
    EQUIP_ERR_ITEM_MAX_LIMIT_CATEGORY_SOCKETED_EXCEEDED_IS = 86, // You can only equip %d |4item:items in the %s category
    EQUIP_ERR_SCALING_STAT_ITEM_LEVEL_EXCEEDED = 87, // Your level is too high to use that item
    EQUIP_ERR_PURCHASE_LEVEL_TOO_LOW = 88, // You must reach level %d to purchase that item.
    EQUIP_ERR_CANT_EQUIP_NEED_TALENT = 89, // You do not have the required talent to equip that.
    EQUIP_ERR_ITEM_MAX_LIMIT_CATEGORY_EQUIPPED_EXCEEDED_IS = 90, // You can only equip %d |4item:items in the %s category
    EQUIP_ERR_SHAPESHIFT_FORM_CANNOT_EQUIP = 91, // Cannot equip item in this form
    EQUIP_ERR_ITEM_INVENTORY_FULL_SATCHEL = 92, // Your inventory is full. Your satchel has been delivered to your mailbox.
    EQUIP_ERR_SCALING_STAT_ITEM_LEVEL_TOO_LOW = 93, // Your level is too low to use that item
    EQUIP_ERR_CANT_BUY_QUANTITY = 94, // You can't buy the specified quantity of that item.
    EQUIP_ERR_ITEM_IS_BATTLE_PAY_LOCKED = 95, // Your purchased item is still waiting to be unlocked
    EQUIP_ERR_REAGENT_BANK_FULL = 96, // Your reagent bank is full
    EQUIP_ERR_REAGENT_BANK_LOCKED = 97,
    EQUIP_ERR_WRONG_BAG_TYPE_3 = 98, // That item doesn't go in that container.
    EQUIP_ERR_CANT_USE_ITEM = 99, // You can't use that item.
    EQUIP_ERR_CANT_BE_OBLITERATED = 100,// You can't obliterate that item
    EQUIP_ERR_GUILD_BANK_CONJURED_ITEM = 101,// You cannot store conjured items in the guild bank
    EQUIP_ERR_CANT_DO_THAT_RIGHT_NOW = 102,// You can't do that right now.
    EQUIP_ERR_BAG_FULL_6 = 103,// That bag is full.
    EQUIP_ERR_CANT_BE_SCRAPPED = 104,// You can't scrap that item
    EQUIP_NONE_4 = 105,
};

enum BuyFailure
{
    BUY_ERR_CANT_FIND_ITEM                    = 0,
    BUY_ERR_ITEM_ALREADY_SOLD                 = 1,
    BUY_ERR_NOT_ENOUGHT_MONEY                 = 2,
    BUY_ERR_SELLER_DONT_LIKE_YOU              = 4,
    BUY_ERR_DISTANCE_TOO_FAR                  = 5,
    BUY_ERR_CANT_CARRY_MORE                   = 8,
    BUY_ERR_LEVEL_REQUIRE                     = 11,
    BUY_ERR_REPUTATION_REQUIRE                = 12
};

enum SellFailure
{
    SELL_ERR_CANT_FIND_ITEM                 = 1,
    SELL_ERR_CANT_SELL_ITEM                 = 2,
    SELL_ERR_CANT_FIND_VENDOR               = 3
};

enum ItemModType
{
	ITEM_MOD_MANA = 0,
	ITEM_MOD_HEALTH = 1,
	ITEM_MOD_AGILITY = 3,
	ITEM_MOD_STRENGTH = 4,
	ITEM_MOD_INTELLECT = 5,
	ITEM_MOD_SPIRIT = 6,
	ITEM_MOD_STAMINA = 7,
	ITEM_MOD_DEFENSE_SKILL_RATING = 12,
	ITEM_MOD_DODGE_RATING = 13,
	ITEM_MOD_PARRY_RATING = 14,
	ITEM_MOD_BLOCK_RATING = 15,
	ITEM_MOD_HIT_MELEE_RATING = 16,
	ITEM_MOD_HIT_RANGED_RATING = 17,
	ITEM_MOD_HIT_SPELL_RATING = 18,
	ITEM_MOD_CRIT_MELEE_RATING = 19,
	ITEM_MOD_CRIT_RANGED_RATING = 20,
	ITEM_MOD_CRIT_SPELL_RATING = 21,
	ITEM_MOD_HIT_TAKEN_MELEE_RATING = 22,
	ITEM_MOD_HIT_TAKEN_RANGED_RATING = 23,
	ITEM_MOD_HIT_TAKEN_SPELL_RATING = 24,
	ITEM_MOD_CRIT_TAKEN_MELEE_RATING = 25,
	ITEM_MOD_CRIT_TAKEN_RANGED_RATING = 26,
	ITEM_MOD_CRIT_TAKEN_SPELL_RATING = 27,
	ITEM_MOD_HASTE_MELEE_RATING = 28,
	ITEM_MOD_HASTE_RANGED_RATING = 29,
	ITEM_MOD_HASTE_SPELL_RATING = 30,
	ITEM_MOD_HIT_RATING = 31,
	ITEM_MOD_CRIT_RATING = 32,
	ITEM_MOD_HIT_TAKEN_RATING = 33,
	ITEM_MOD_CRIT_TAKEN_RATING = 34,
	ITEM_MOD_RESILIENCE_RATING = 35,
	ITEM_MOD_HASTE_RATING = 36,
	ITEM_MOD_EXPERTISE_RATING = 37,
	ITEM_MOD_ATTACK_POWER = 38,
	ITEM_MOD_RANGED_ATTACK_POWER = 39,
	ITEM_MOD_MANA_REGENERATION = 43,
	ITEM_MOD_ARMOR_PENETRATION_RATING = 44,
	ITEM_MOD_SPELL_POWER = 45,
	ITEM_MOD_HEALTH_REGEN = 46,
	ITEM_MOD_SPELL_PENETRATION = 47,
	ITEM_MOD_BLOCK_VALUE = 48,
	ITEM_MOD_MASTERY_RATING = 49,
	ITEM_MOD_EXTRA_ARMOR = 50,
	ITEM_MOD_FIRE_RESISTANCE = 51,
	ITEM_MOD_FROST_RESISTANCE = 52,
	ITEM_MOD_HOLY_RESISTANCE = 53,
	ITEM_MOD_SHADOW_RESISTANCE = 54,
	ITEM_MOD_NATURE_RESISTANCE = 55,
	ITEM_MOD_ARCANE_RESISTANCE = 56,
	ITEM_MAX_MOD = 57
};
enum ITEM_DAMAGE_TYPE
{
    NORMAL_DAMAGE  = 0,
    HOLY_DAMAGE    = 1,
    FIRE_DAMAGE    = 2,
    NATURE_DAMAGE  = 3,
    FROST_DAMAGE   = 4,
    SHADOW_DAMAGE  = 5,
    ARCANE_DAMAGE  = 6
};

enum ItemSpelltriggerType
{
    ITEM_SPELLTRIGGER_ON_USE = 0,                  // use after equip cooldown
    ITEM_SPELLTRIGGER_ON_EQUIP = 1,
    ITEM_SPELLTRIGGER_CHANCE_ON_HIT = 2,
    ITEM_SPELLTRIGGER_SOULSTONE = 4,
    /*
     * ItemSpelltriggerType 5 might have changed on 2.4.3/3.0.3: Such auras
     * will be applied on item pickup and removed on item loss - maybe on the
     * other hand the item is destroyed if the aura is removed ("removed on
     * death" of spell 57348 makes me think so)
     */
     ITEM_SPELLTRIGGER_ON_OBTAIN = 5,
     ITEM_SPELLTRIGGER_LEARN_SPELL_ID = 6,                   // used in ItemEffect in second slot with spell_id with SPELL_GENERIC_LEARN in spell_1
     MAX_SPELLTRIGGER_TYPE
};

enum ITEM_BONDING_TYPE
{
    NO_BIND              = 0,
    BIND_WHEN_PICKED_UP  = 1,
    BIND_WHEN_EQUIPED    = 2,
    BIND_WHEN_USE        = 3,
    //TODO: Better name these
    QUEST_ITEM           = 4,
    QUEST_ITEM1          = 5
};

// masks for ITEM_FIELD_FLAGS field
enum ITEM_FLAGS
{
    ITEM_FLAGS_BINDED = 1
};

enum BAG_FAMILY
{
    BAG_FAMILY_NONE                             = 0,
    BAG_FAMILY_ARROWS                           = 1,
    BAG_FAMILY_BULLETS                          = 2,
    BAG_FAMILY_SOUL_SHARDS                      = 3,
    //BAG_FAMILY_UNK1                           = 4,
    //BAG_FAMILY_UNK1                           = 5,
    BAG_FAMILY_HERBS                            = 6,
    BAG_FAMILY_ENCHANTING_SUPP                  = 7,
    BAG_FAMILY_ENGINEERING_SUPP                 = 8,
    BAG_FAMILY_KEYS                             = 9,
    BAG_FAMILY_GEMS                             = 10,
    //BAG_FAMILY_UNK3                           = 11,
    BAG_FAMILY_MINING_SUPP                      = 12
};

enum INVENTORY_TYPES
{
    INVTYPE_NON_EQUIP      = 0,
    INVTYPE_HEAD           = 1,
    INVTYPE_NECK           = 2,
    INVTYPE_SHOULDERS      = 3,
    INVTYPE_BODY           = 4,
    INVTYPE_CHEST          = 5,
    INVTYPE_WAIST          = 6,
    INVTYPE_LEGS           = 7,
    INVTYPE_FEET           = 8,
    INVTYPE_WRISTS         = 9,
    INVTYPE_HANDS          = 10,
    INVTYPE_FINGER         = 11,
    INVTYPE_TRINKET        = 12,
    INVTYPE_WEAPON         = 13,
    INVTYPE_SHIELD         = 14,
    INVTYPE_RANGED         = 15,
    INVTYPE_CLOAK          = 16,
    INVTYPE_2HWEAPON       = 17,
    INVTYPE_BAG            = 18,
    INVTYPE_TABARD         = 19,
    INVTYPE_ROBE           = 20,
    INVTYPE_WEAPONMAINHAND = 21,
    INVTYPE_WEAPONOFFHAND  = 22,
    INVTYPE_HOLDABLE       = 23,
    INVTYPE_AMMO           = 24,
    INVTYPE_THROWN         = 25,
    INVTYPE_RANGEDRIGHT    = 26,
    INVTYPE_SLOT_ITEM      = 27,
    INVTYPE_RELIC          = 28,
    NUM_INVENTORY_TYPES    = 29
};

enum INVENTORY_CLASS
{
    ITEM_CLASS_CONSUMABLE    = 0,
    ITEM_CLASS_CONTAINER     = 1,
    ITEM_CLASS_WEAPON        = 2,
    ITEM_CLASS_JEWELRY       = 3,
    ITEM_CLASS_ARMOR         = 4,
    ITEM_CLASS_REAGENT       = 5,
    ITEM_CLASS_PROJECTILE    = 6,
    ITEM_CLASS_TRADE_GOODS   = 7,
    ITEM_CLASS_GENERIC       = 8,
    ITEM_CLASS_BOOK          = 9,
    ITEM_CLASS_MONEY         = 10,
    ITEM_CLASS_QUIVER        = 11,
    ITEM_CLASS_QUEST         = 12,
    ITEM_CLASS_KEY           = 13,
    ITEM_CLASS_PERMANENT     = 14,
    ITEM_CLASS_JUNK          = 15,
    ITEM_CLASS_MISC          = 15,
    ITEM_CLASS_GLYPH         = 16
};

// Client understand only 0 subclass for ITEM_CLASS_CONSUMABLE
// but this value used in code as implementation workaround
enum ITEM_SUBCLASS_CONSUMABLE
{
    ITEM_SUBCLASS_POTION                  = 1,
    ITEM_SUBCLASS_ELIXIR                  = 2,
    ITEM_SUBCLASS_FLASK                   = 3,
    ITEM_SUBCLASS_SCROLL                  = 4,
    ITEM_SUBCLASS_FOOD                    = 5,
    ITEM_SUBCLASS_ITEM_ENHANCEMENT        = 6,
    ITEM_SUBCLASS_BANDAGE                 = 7
};

enum ITEM_SUBCLASS_CONTAINER
{
    ITEM_SUBCLASS_CONTAINER                = 0,
    ITEM_SUBCLASS_SOUL_CONTAINER           = 1,
    ITEM_SUBCLASS_HERB_CONTAINER           = 2,
    ITEM_SUBCLASS_ENCHANTING_CONTAINER     = 3,
    ITEM_SUBCLASS_ENGINEERING_CONTAINER    = 4,
    ITEM_SUBCLASS_GEM_CONTAINER            = 5,
    ITEM_SUBCLASS_MINING_CONTAINER         = 6,
    ITEM_SUBCLASS_LEATHERWORKING_CONTAINER = 7,
    ITEM_SUBCLASS_INSCRIPTION_CONTAINER    = 8
};

enum INVENTORY_SUBCLASS_WEAPON
{
    ITEM_SUBCLASS_WEAPON_AXE           = 0,
    ITEM_SUBCLASS_WEAPON_AXE2          = 1,
    ITEM_SUBCLASS_WEAPON_BOW           = 2,
    ITEM_SUBCLASS_WEAPON_GUN           = 3,
    ITEM_SUBCLASS_WEAPON_MACE          = 4,
    ITEM_SUBCLASS_WEAPON_MACE2         = 5,
    ITEM_SUBCLASS_WEAPON_POLEARM       = 6,
    ITEM_SUBCLASS_WEAPON_SWORD         = 7,
    ITEM_SUBCLASS_WEAPON_SWORD2        = 8,
    ITEM_SUBCLASS_WEAPON_obsolete      = 9,
    ITEM_SUBCLASS_WEAPON_STAFF         = 10,
    ITEM_SUBCLASS_WEAPON_EXOTIC        = 11,
    ITEM_SUBCLASS_WEAPON_EXOTIC2       = 12,
    ITEM_SUBCLASS_WEAPON_UNARMED       = 13,
    ITEM_SUBCLASS_WEAPON_GENERIC       = 14,
    ITEM_SUBCLASS_WEAPON_DAGGER        = 15,
    ITEM_SUBCLASS_WEAPON_THROWN        = 16,
    ITEM_SUBCLASS_WEAPON_SPEAR         = 17,
    ITEM_SUBCLASS_WEAPON_CROSSBOW      = 18,
    ITEM_SUBCLASS_WEAPON_WAND          = 19,
    ITEM_SUBCLASS_WEAPON_FISHING_POLE  = 20
};

enum ITEM_SUBCLASS_ARMOR
{
    ITEM_SUBCLASS_ARMOR_GENERIC     = 0,
    ITEM_SUBCLASS_ARMOR_CLOTH       = 1,
    ITEM_SUBCLASS_ARMOR_LEATHER     = 2,
    ITEM_SUBCLASS_ARMOR_MAIL        = 3,
    ITEM_SUBCLASS_ARMOR_PLATE       = 4,
    ITEM_SUBCLASS_ARMOR_BUCKLER     = 5,
    ITEM_SUBCLASS_ARMOR_SHIELD      = 6,
    ITEM_SUBCLASS_ARMOR_LIBRAM      = 7,
    ITEM_SUBCLASS_ARMOR_IDOL        = 8,
    ITEM_SUBCLASS_ARMOR_TOTEM       = 9,
    ITEM_SUBCLASS_ARMOR_SIGIL       = 10
};

enum ITEM_SUBCLASS_PROJECTILE
{
    ITEM_SUBCLASS_ARROW             = 2,
    ITEM_SUBCLASS_BULLET            = 3
};

enum ITEM_SUBCLASS_TRADE_GOODS
{
    ITEM_SUBCLASS_TRADE_GOODS       = 0,
    ITEM_SUBCLASS_PARTS             = 1,
    ITEM_SUBCLASS_EXPLOSIVES        = 2,
    ITEM_SUBCLASS_DEVICES           = 3,
    ITEM_SUBCLASS_JEWELCRAFTING     = 4, 
    ITEM_SUBCLASS_CLOTH             = 5, 
    ITEM_SUBCLASS_LEATHER           = 6, 
    ITEM_SUBCLASS_METAL_STONE       = 7, 
    ITEM_SUBCLASS_MEAT              = 8, 
    ITEM_SUBCLASS_HERB              = 9, 
    ITEM_SUBCLASS_ELEMENTAZL        = 10, 
    ITEM_SUBCLASS_TRADE_GOODS_OTHER = 11, 
    ITEM_SUBCLASS_ENCHANTING        = 12,
    ITEM_SUBCLASS_MATERIAL          = 13,
    ITEM_SUBCLASS_ARMOR_ENCHANTMENT = 14,
    ITEM_SUBCLASS_WEAPON_ENCHANTMENT= 15
};

enum ITEM_SUBCLASS_BOOK
{
    ITEM_SUBCLASS_BOOK                   = 0,
    ITEM_SUBCLASS_LEATHERWORKING_PATTERN = 1,
    ITEM_SUBCLASS_TAILORING_PATTERN      = 2,
    ITEM_SUBCLASS_ENGINEERING_SCHEMATIC  = 3,
    ITEM_SUBCLASS_COOKING_RECIPE         = 5,
    ITEM_SUBCLASS_ALCHEMY_RECIPE         = 6,
    ITEM_SUBCLASS_FIRST_AID_MANUAL       = 7,
    ITEM_SUBCLASS_ENCHANTING_FORMULA     = 8,
    ITEM_SUBCLASS_FISHING_MANUAL         = 9
};

enum ITEM_SUBCLASS_QUIVER
{
    ITEM_SUBCLASS_QUIVER            = 2,
    ITEM_SUBCLASS_AMMO_POUCH        = 3
};

enum ItemFlags : uint32
{
    ITEM_FLAG_NO_PICKUP = 0x00000001,
    ITEM_FLAG_CONJURED = 0x00000002, // Conjured item
    ITEM_FLAG_HAS_LOOT = 0x00000004, // Item can be right clicked to open for loot
    ITEM_FLAG_HEROIC_TOOLTIP = 0x00000008, // Makes green "Heroic" text appear on item
    ITEM_FLAG_DEPRECATED = 0x00000010, // Cannot equip or use
    ITEM_FLAG_NO_USER_DESTROY = 0x00000020, // Item can not be destroyed, except by using spell (item can be reagent for spell)
    ITEM_FLAG_PLAYERCAST = 0x00000040, // Item's spells are castable by players
    ITEM_FLAG_NO_EQUIP_COOLDOWN = 0x00000080, // No default 30 seconds cooldown when equipped
    ITEM_FLAG_MULTI_LOOT_QUEST = 0x00000100,
    ITEM_FLAG_IS_WRAPPER = 0x00000200, // Item can wrap other items
    ITEM_FLAG_USES_RESOURCES = 0x00000400,
    ITEM_FLAG_MULTI_DROP = 0x00000800, // Looting this item does not remove it from available loot
    ITEM_FLAG_ITEM_PURCHASE_RECORD = 0x00001000, // Item can be returned to vendor for its original cost (extended cost)
    ITEM_FLAG_PETITION = 0x00002000, // Item is guild or arena charter
    ITEM_FLAG_HAS_TEXT = 0x00004000, // Only readable items have this (but not all)
    ITEM_FLAG_NO_DISENCHANT = 0x00008000,
    ITEM_FLAG_REAL_DURATION = 0x00010000,
    ITEM_FLAG_NO_CREATOR = 0x00020000,
    ITEM_FLAG_IS_PROSPECTABLE = 0x00040000, // Item can be prospected
    ITEM_FLAG_UNIQUE_EQUIPPABLE = 0x00080000, // You can only equip one of these
    ITEM_FLAG_IGNORE_FOR_AURAS = 0x00100000,
    ITEM_FLAG_IGNORE_DEFAULT_ARENA_RESTRICTIONS = 0x00200000, // Item can be used during arena match
    ITEM_FLAG_NO_DURABILITY_LOSS = 0x00400000, // Some Thrown weapons have it (and only Thrown) but not all
    ITEM_FLAG_USE_WHEN_SHAPESHIFTED = 0x00800000, // Item can be used in shapeshift forms
    ITEM_FLAG_HAS_QUEST_GLOW = 0x01000000,
    ITEM_FLAG_HIDE_UNUSABLE_RECIPE = 0x02000000, // Profession recipes: can only be looted if you meet requirements and don't already know it
    ITEM_FLAG_NOT_USEABLE_IN_ARENA = 0x04000000, // Item cannot be used in arena
    ITEM_FLAG_IS_BOUND_TO_ACCOUNT = 0x08000000, // Item binds to account and can be sent only to your own characters
    ITEM_FLAG_NO_REAGENT_COST = 0x10000000, // Spell is cast ignoring reagents
    ITEM_FLAG_IS_MILLABLE = 0x20000000, // Item can be milled
    ITEM_FLAG_REPORT_TO_GUILD_CHAT = 0x40000000,
    ITEM_FLAG_NO_PROGRESSIVE_LOOT = 0x80000000
};

enum ItemFlags2 : uint32
{
    ITEM_FLAG2_FACTION_HORDE = 0x00000001,
    ITEM_FLAG2_FACTION_ALLIANCE = 0x00000002,
    ITEM_FLAG2_DONT_IGNORE_BUY_PRICE = 0x00000004, // when item uses extended cost, gold is also required
    ITEM_FLAG2_CLASSIFY_AS_CASTER = 0x00000008,
    ITEM_FLAG2_CLASSIFY_AS_PHYSICAL = 0x00000010,
    ITEM_FLAG2_EVERYONE_CAN_ROLL_NEED = 0x00000020,
    ITEM_FLAG2_NO_TRADE_BIND_ON_ACQUIRE = 0x00000040,
    ITEM_FLAG2_CAN_TRADE_BIND_ON_ACQUIRE = 0x00000080,
    ITEM_FLAG2_CAN_ONLY_ROLL_GREED = 0x00000100,
    ITEM_FLAG2_CASTER_WEAPON = 0x00000200,
    ITEM_FLAG2_DELETE_ON_LOGIN = 0x00000400,
    ITEM_FLAG2_INTERNAL_ITEM = 0x00000800,
    ITEM_FLAG2_NO_VENDOR_VALUE = 0x00001000,
    ITEM_FLAG2_SHOW_BEFORE_DISCOVERED = 0x00002000,
    ITEM_FLAG2_OVERRIDE_GOLD_COST = 0x00004000,
    ITEM_FLAG2_IGNORE_DEFAULT_RATED_BG_RESTRICTIONS = 0x00008000,
    ITEM_FLAG2_NOT_USABLE_IN_RATED_BG = 0x00010000,
    ITEM_FLAG2_BNET_ACCOUNT_TRADE_OK = 0x00020000,
    ITEM_FLAG2_CONFIRM_BEFORE_USE = 0x00040000,
    ITEM_FLAG2_REEVALUATE_BONDING_ON_TRANSFORM = 0x00080000,
    ITEM_FLAG2_NO_TRANSFORM_ON_CHARGE_DEPLETION = 0x00100000,
    ITEM_FLAG2_NO_ALTER_ITEM_VISUAL = 0x00200000,
    ITEM_FLAG2_NO_SOURCE_FOR_ITEM_VISUAL = 0x00400000,
    ITEM_FLAG2_IGNORE_QUALITY_FOR_ITEM_VISUAL_SOURCE = 0x00800000,
    ITEM_FLAG2_NO_DURABILITY = 0x01000000,
    ITEM_FLAG2_ROLE_TANK = 0x02000000,
    ITEM_FLAG2_ROLE_HEALER = 0x04000000,
    ITEM_FLAG2_ROLE_DAMAGE = 0x08000000,
    ITEM_FLAG2_CAN_DROP_IN_CHALLENGE_MODE = 0x10000000,
    ITEM_FLAG2_NEVER_STACK_IN_LOOT_UI = 0x20000000,
    ITEM_FLAG2_DISENCHANT_TO_LOOT_TABLE = 0x40000000,
    ITEM_FLAG2_USED_IN_A_TRADESKILL = 0x80000000
};

enum ItemFlags3
{
    ITEM_FLAG3_DONT_DESTROY_ON_QUEST_ACCEPT = 0x00000001,
    ITEM_FLAG3_ITEM_CAN_BE_UPGRADED = 0x00000002,
    ITEM_FLAG3_UPGRADE_FROM_ITEM_OVERRIDES_DROP_UPGRADE = 0x00000004,
    ITEM_FLAG3_ALWAYS_FFA_IN_LOOT = 0x00000008,
    ITEM_FLAG3_HIDE_UPGRADE_LEVELS_IF_NOT_UPGRADED = 0x00000010,
    ITEM_FLAG3_UPDATE_INTERACTIONS = 0x00000020,
    ITEM_FLAG3_UPDATE_DOESNT_LEAVE_PROGRESSIVE_WIN_HISTORY = 0x00000040,
    ITEM_FLAG3_IGNORE_ITEM_HISTORY_TRACKER = 0x00000080,
    ITEM_FLAG3_IGNORE_ITEM_LEVEL_CAP_IN_PVP = 0x00000100,
    ITEM_FLAG3_DISPLAY_AS_HEIRLOOM = 0x00000200, // Item appears as having heirloom quality ingame regardless of its real quality (does not affect stat calculation)
    ITEM_FLAG3_SKIP_USE_CHECK_ON_PICKUP = 0x00000400,
    ITEM_FLAG3_OBSOLETE = 0x00000800,
    ITEM_FLAG3_DONT_DISPLAY_IN_GUILD_NEWS = 0x00001000, // Item is not included in the guild news panel
    ITEM_FLAG3_PVP_TOURNAMENT_GEAR = 0x00002000,
    ITEM_FLAG3_REQUIRES_STACK_CHANGE_LOG = 0x00004000,
    ITEM_FLAG3_UNUSED_FLAG = 0x00008000,
    ITEM_FLAG3_HIDE_NAME_SUFFIX = 0x00010000,
    ITEM_FLAG3_PUSH_LOOT = 0x00020000,
    ITEM_FLAG3_DONT_REPORT_LOOT_LOG_TO_PARTY = 0x00040000,
    ITEM_FLAG3_ALWAYS_ALLOW_DUAL_WIELD = 0x00080000,
    ITEM_FLAG3_OBLITERATABLE = 0x00100000,
    ITEM_FLAG3_ACTS_AS_TRANSMOG_HIDDEN_VISUAL_OPTION = 0x00200000,
    ITEM_FLAG3_EXPIRE_ON_WEEKLY_RESET = 0x00400000,
    ITEM_FLAG3_DOESNT_SHOW_UP_IN_TRANSMOG_UNTIL_COLLECTED = 0x00800000,
    ITEM_FLAG3_CAN_STORE_ENCHANTS = 0x01000000,
    ITEM_FLAG3_HIDE_QUEST_ITEM_FROM_OBJECT_TOOLTIP = 0x02000000,
    ITEM_FLAG3_DO_NOT_TOAST = 0x04000000,
    ITEM_FLAG3_IGNORE_CREATION_CONTEXT_FOR_PROGRESSIVE_WIN_HISTORY = 0x08000000,
    ITEM_FLAG3_FORCE_ALL_SPECS_FOR_ITEM_HISTORY = 0x10000000,
    ITEM_FLAG3_SAVE_ON_CONSUME = 0x20000000,
    ITEM_FLAG3_CONTAINER_SAVES_PLAYER_DATA = 0x40000000,
    ITEM_FLAG3_NO_VOID_STORAGE = 0x80000000
};

enum ItemFlags4
{
    ITEM_FLAG4_HANDLE_ON_USE_EFFECT_IMMEDIATELY = 0x00000001,
    ITEM_FLAG4_ALWAYS_SHOW_ITEM_LEVEL_IN_TOOLTIP = 0x00000002,
    ITEM_FLAG4_SHOWS_GENERATION_WITH_RANDOM_STATS = 0x00000004,
    ITEM_FLAG4_ACTIVATE_ON_EQUIP_EFFECTS_WHEN_TRANSMOGRIFIED = 0x00000008,
    ITEM_FLAG4_ENFORCE_TRANSMOG_WITH_CHILD_ITEM = 0x00000010,
    ITEM_FLAG4_SCRAPABLE = 0x00000020,
    ITEM_FLAG4_BYPASS_REP_REQUIREMENTS_FOR_TRANSMOG = 0x00000040,
    ITEM_FLAG4_DISPLAY_ONLY_ON_DEFINED_RACES = 0x00000080,
    ITEM_FLAG4_REGULATED_COMMODITY = 0x00000100,
    ITEM_FLAG4_CREATE_LOOT_IMMEDIATELY = 0x00000200,
    ITEM_FLAG4_GENERATE_LOOT_SPEC_ITEM = 0x00000400
};



#define MAX_ITEM_PROTO_DAMAGES 2

struct _ItemStat
{
    uint32 ItemStatType;
    uint32 ItemStatValue;

};

struct _ItemSpell
{
	_ItemSpell() : SpellId(0), SpellTrigger(0), SpellCharges(0), SpellCooldown(0), SpellCategory(0), SpellCategoryCooldown(0)
	{
	}
    uint32 SpellId;
    uint32 SpellTrigger;
    uint32 SpellCharges;
    uint32 SpellCooldown;
    uint32 SpellCategory;
    uint32 SpellCategoryCooldown;

};

struct _ItemSocket
{
	uint32 Color;
	uint32 Content;
};

struct _ItemDamage
{
    float DamageMin;
    float DamageMax;
    uint32 DamageType;

};

#define MAX_ITEM_PROTO_STATS  10
#define MAX_ITEM_PROTO_SOCKETS 3
#define MAX_ITEM_PROTO_SPELLS  5
#define MAX_INVTYPE                               29
#define MAX_ITEM_SUBCLASS_WEAPON                  21

struct ItemProto
{
	ItemProto() : Id(0), Class(GetWoWTickCount()), Armor(0) {};
    uint32 Id;
    uint32 Class;
    uint32 SubClass;
    std::string Name;
    uint32 DisplayInfoID;
    uint32 Quality;
    uint32 Flags;
    uint32 Flags2;
    uint32 Faction;
    uint32 BuyCount;
    uint32 BuyPrice;
    uint32 SellPrice;
    uint32 InventoryType;
    uint32 AllowableClass;
    uint32 AllowableRace;
    uint32 ItemLevel;
    uint32 RequiredLevel;
    uint32 RequiredSkill;
    uint32 RequiredSkillRank;
    uint32 RequiredSpell;
    uint32 RequiredHonorRank;
    uint32 RequiredCityRank;
    uint32 RequiredReputationFaction;
    uint32 RequiredReputationRank;
    uint32 MaxCount;
    uint32 Stackable;
    uint32 ContainerSlots;
    uint32 StatsCount;
    _ItemStat ItemStat[MAX_ITEM_PROTO_STATS];
    uint32 ScalingStatDistribution;                         // id from ScalingStatDistribution.dbc
    uint32 ScalingStatValue;                                // mask for selecting column in ScalingStatValues.dbc
    _ItemDamage Damage[5];
    uint32 Armor;
    uint32 HolyRes;
    uint32 FireRes;
    uint32 NatureRes;
    uint32 FrostRes;
    uint32 ShadowRes;
    uint32 ArcaneRes;
	uint32 UnkRes;
    uint32 Delay;
    float DmgVariance;
    uint32 Ammo_type;
    float  RangedModRange;
    _ItemSpell Spells[MAX_ITEM_PROTO_SPELLS];
    uint32 Bonding;
    std::string Description;
    uint32 PageText;
    uint32 LanguageID;
    uint32 PageMaterial;
    uint32 StartQuest;
    uint32 LockID;
    uint32 Material;
    uint32 Sheath;
	uint32 RandomProperty;
	uint32 RandomSuffix;
    uint32 Extra;
	uint32 Unk1;
    uint32 Block;
    uint32 ItemSet;
    uint32 MaxDurability;
	uint32 Area;
	uint32 Map;
	uint32 BagFamily;
	uint32 TotemCategory;
	_ItemSocket Socket[3];
	uint32 socketBonus;
	uint32 GemProperties;
	uint32 ExtendedCost;
    uint32 RequiredArenaRank;
	uint32 RequiredDisenchantSkill;
	float  ArmorDamageModifier;
    int32  Duration;                                        // negative = realtime, positive = ingame time
    uint32 ItemLimitCategory;                               // id from ItemLimitCategory.dbc
    uint32 HolidayId;
	CString strName;
};


#include <vector>
#include "Optional.h"
#include "PacketUtilities.h"

struct ItemBonusInstanceData
{
    uint8 Context = 0;
    std::vector<int32> BonusListIDs;

};
struct ItemInstance
{
    uint32 ItemID = 0;
    uint32 RandomPropertiesSeed = 0, RandomPropertiesID = 0;
    Optional<ItemBonusInstanceData> ItemBonus;
    Optional<CompactArray<int32>> Modifications;
};
struct ItemEnchantData
{
    ItemEnchantData(int32 id, uint32 expiration, int32 charges, uint8 slot) : ID(id), Expiration(expiration), Charges(charges), Slot(slot) { }
    ItemEnchantData() { }
    int32 ID = 0;
    uint32 Expiration = 0;
    int32 Charges = 0;
    uint8 Slot = 0;
};

