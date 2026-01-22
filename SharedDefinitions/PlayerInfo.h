#pragma once

#include "ByteBuffer.h"

enum TalentSpecialization // talent tabs
{
    TALENT_SPEC_MAGE_ARCANE             = 62,
    TALENT_SPEC_MAGE_FIRE               = 63,
    TALENT_SPEC_MAGE_FROST              = 64,
    TALENT_SPEC_PALADIN_HOLY            = 65,
    TALENT_SPEC_PALADIN_PROTECTION      = 66,
    TALENT_SPEC_PALADIN_RETRIBUTION     = 70,
    TALENT_SPEC_WARRIOR_ARMS            = 71,
    TALENT_SPEC_WARRIOR_FURY            = 72,
    TALENT_SPEC_WARRIOR_PROTECTION      = 73,
    TALENT_SPEC_DRUID_BALANCE           = 102,
    TALENT_SPEC_DRUID_CAT               = 103,
    TALENT_SPEC_DRUID_BEAR              = 104,
    TALENT_SPEC_DRUID_RESTORATION       = 105,
    TALENT_SPEC_DEATHKNIGHT_BLOOD       = 250,
    TALENT_SPEC_DEATHKNIGHT_FROST       = 251,
    TALENT_SPEC_DEATHKNIGHT_UNHOLY      = 252,
    TALENT_SPEC_HUNTER_BEASTMASTER      = 253,
    TALENT_SPEC_HUNTER_MARKSMAN         = 254,
    TALENT_SPEC_HUNTER_SURVIVAL         = 255,
    TALENT_SPEC_PRIEST_DISCIPLINE       = 256,
    TALENT_SPEC_PRIEST_HOLY             = 257,
    TALENT_SPEC_PRIEST_SHADOW           = 258,
    TALENT_SPEC_ROGUE_ASSASSINATION     = 259,
    TALENT_SPEC_ROGUE_COMBAT            = 260,
    TALENT_SPEC_ROGUE_SUBTLETY          = 261,
    TALENT_SPEC_SHAMAN_ELEMENTAL        = 262,
    TALENT_SPEC_SHAMAN_ENHANCEMENT      = 263,
    TALENT_SPEC_SHAMAN_RESTORATION      = 264,
    TALENT_SPEC_WARLOCK_AFFLICTION      = 265,
    TALENT_SPEC_WARLOCK_DEMONOLOGY      = 266,
    TALENT_SPEC_WARLOCK_DESTRUCTION     = 267,
    TALENT_SPEC_MONK_BREWMASTER         = 268,
    TALENT_SPEC_MONK_BATTLEDANCER       = 269,
    TALENT_SPEC_MONK_MISTWEAVER         = 270
};
class ClassSpec
{
public:

	static uint32 GetRoleBySpec(uint32 spec)
	{
		uint32 role = 8;
		switch (spec)
		{
		case TALENT_SPEC_WARRIOR_PROTECTION:
		case TALENT_SPEC_PALADIN_PROTECTION:
		case TALENT_SPEC_DEATHKNIGHT_BLOOD:
		case TALENT_SPEC_MONK_BREWMASTER:
		case TALENT_SPEC_DRUID_BEAR:
			role = 2;
			break;
		case TALENT_SPEC_PALADIN_HOLY:
		case TALENT_SPEC_PRIEST_DISCIPLINE:
		case TALENT_SPEC_PRIEST_HOLY:
		case TALENT_SPEC_SHAMAN_RESTORATION:
		case TALENT_SPEC_MONK_MISTWEAVER:
		case TALENT_SPEC_DRUID_RESTORATION:
			role = 4;
			break;
		}
		return role;
	}
};

/*enum Races
{
    RACE_HUMAN          = 1,
    RACE_ORC            = 2,
    RACE_DWARF          = 3,
    RACE_NIGHTELF       = 4,
    RACE_UNDEAD_PLAYER  = 5,
    RACE_TAUREN         = 6,
    RACE_GNOME          = 7,
    RACE_TROLL          = 8,
    //RACE_GOBLIN         = 9,
    RACE_BLOODELF       = 10,
    RACE_DRAENEI        = 11,
    //RACE_FEL_ORC        = 12,
    //RACE_NAGA           = 13,
    //RACE_BROKEN         = 14,
    //RACE_SKELETON       = 15,
    //RACE_VRYKUL         = 16,
    //RACE_TUSKARR        = 17,
    //RACE_FOREST_TROLL   = 18,
    //RACE_TAUNKA         = 19,
    //RACE_NORTHREND_SKELETON = 20,
    //RACE_ICE_TROLL      = 21
};*/

enum PlayerFlags
{
    PLAYER_FLAGS_GROUP_LEADER      = 0x00000001,
    PLAYER_FLAGS_AFK               = 0x00000002,
    PLAYER_FLAGS_DND               = 0x00000004,
    PLAYER_FLAGS_GM                = 0x00000008,
    PLAYER_FLAGS_GHOST             = 0x00000010,
    PLAYER_FLAGS_RESTING           = 0x00000020,
    PLAYER_FLAGS_UNK7              = 0x00000040,
    PLAYER_FLAGS_UNK8              = 0x00000080,            // pre-3.0.3 PLAYER_FLAGS_FFA_PVP flag for FFA PVP state
    PLAYER_FLAGS_CONTESTED_PVP     = 0x00000100,            // Player has been involved in a PvP combat and will be attacked by contested guards
    PLAYER_FLAGS_IN_PVP            = 0x00000200,
    PLAYER_FLAGS_HIDE_HELM         = 0x00000400,
    PLAYER_FLAGS_HIDE_CLOAK        = 0x00000800,
    PLAYER_FLAGS_PARTIAL_PLAY_TIME = 0x00001000,            // played long time
    PLAYER_FLAGS_NO_PLAY_TIME      = 0x00002000,            // played too long time
    PLAYER_FLAGS_IS_OUT_OF_BOUNDS  = 0x00004000,            // Lua_IsOutOfBounds
    PLAYER_FLAGS_UNK16             = 0x00008000,            // strange visual effect (2.0.1), looks like PLAYER_FLAGS_GHOST flag
    PLAYER_FLAGS_UNK17             = 0x00010000,            // pre-3.0.3 PLAYER_FLAGS_SANCTUARY flag for player entered sanctuary
    PLAYER_FLAGS_TAXI_BENCHMARK    = 0x00020000,            // taxi benchmark mode (on/off) (2.0.1)
    PLAYER_FLAGS_PVP_TIMER         = 0x00040000,            // 3.0.2, pvp timer active (after you disable pvp manually)
    PLAYER_FLAGS_COMMENTATOR       = 0x00080000,
    PLAYER_FLAGS_UNK21             = 0x00100000,
    PLAYER_FLAGS_UNK22             = 0x00200000,
    PLAYER_FLAGS_COMMENTATOR2      = 0x00400000,            // something like COMMENTATOR_CAN_USE_INSTANCE_COMMAND
    PLAYER_FLAGS_UNK24             = 0x00800000,            // EVENT_SPELL_UPDATE_USABLE and EVENT_UPDATE_SHAPESHIFT_USABLE, disabled all abilitys on tab except autoattack
    PLAYER_FLAGS_UNK25             = 0x01000000,            // EVENT_SPELL_UPDATE_USABLE and EVENT_UPDATE_SHAPESHIFT_USABLE, disabled all melee ability on tab include autoattack
    PLAYER_FLAGS_XP_USER_DISABLED  = 0x02000000,
};

enum EquipmentSlots                                         // 19 slots
{
    EQUIPMENT_SLOT_START        = 0,
    EQUIPMENT_SLOT_HEAD         = 0,
    EQUIPMENT_SLOT_NECK         = 1,
    EQUIPMENT_SLOT_SHOULDERS    = 2,
    EQUIPMENT_SLOT_BODY         = 3,
    EQUIPMENT_SLOT_CHEST        = 4,
    EQUIPMENT_SLOT_WAIST        = 5,
    EQUIPMENT_SLOT_LEGS         = 6,
    EQUIPMENT_SLOT_FEET         = 7,
    EQUIPMENT_SLOT_WRISTS       = 8,
    EQUIPMENT_SLOT_HANDS        = 9,
    EQUIPMENT_SLOT_FINGER1      = 10,
    EQUIPMENT_SLOT_FINGER2      = 11,
    EQUIPMENT_SLOT_TRINKET1     = 12,
    EQUIPMENT_SLOT_TRINKET2     = 13,
    EQUIPMENT_SLOT_BACK         = 14,
    EQUIPMENT_SLOT_MAINHAND     = 15,
    EQUIPMENT_SLOT_OFFHAND      = 16,
    EQUIPMENT_SLOT_RANGED       = 17,
    EQUIPMENT_SLOT_TABARD       = 18,
    EQUIPMENT_SLOT_END          = 19
};


enum ProfessionSlots : uint8
{
    PROFESSION_SLOT_PROFESSION1_TOOL = 19,
    PROFESSION_SLOT_PROFESSION1_GEAR1 = 20,
    PROFESSION_SLOT_PROFESSION1_GEAR2 = 21,
    PROFESSION_SLOT_PROFESSION2_TOOL = 22,
    PROFESSION_SLOT_PROFESSION2_GEAR1 = 23,
    PROFESSION_SLOT_PROFESSION2_GEAR2 = 24,
    PROFESSION_SLOT_COOKING_TOOL = 25,
    PROFESSION_SLOT_COOKING_GEAR1 = 26,
    PROFESSION_SLOT_FISHING_TOOL = 27,
    PROFESSION_SLOT_FISHING_GEAR1 = 28,
    PROFESSION_SLOT_FISHING_GEAR2 = 29,

    PROFESSION_SLOT_END,
    PROFESSION_SLOT_START = PROFESSION_SLOT_PROFESSION1_TOOL,

    PROFESSION_SLOT_MAX_COUNT = PROFESSION_SLOT_PROFESSION2_TOOL - PROFESSION_SLOT_PROFESSION1_TOOL
};


enum InventorySlots                                         // 4 slots
{
    INVENTORY_SLOT_BAG_START    = 30,
    INVENTORY_SLOT_BAG_END      = 34
};

enum ReagentBagSlots                                        // 1 slot
{
    REAGENT_BAG_SLOT_START = 34,
    REAGENT_BAG_SLOT_END = 35
};

enum InventoryPackSlots                                     // 16 slots
{
    INVENTORY_SLOT_ITEM_START   = 35,
#ifdef ERA
    INVENTORY_SLOT_ITEM_END     = 51
#else
    INVENTORY_SLOT_ITEM_END     = 55
#endif
};

enum BankItemSlots                                          // 28 slots
{
#ifdef ERA
    BANK_SLOT_ITEM_START        = 51,
    BANK_SLOT_ITEM_END          = 79
#else
    BANK_SLOT_ITEM_START        = 55,
    BANK_SLOT_ITEM_END          = 83
#endif
};

enum BankBagSlots                                           // 7 slots
{
#ifdef ERA
    BANK_SLOT_BAG_START         = 79,
    BANK_SLOT_BAG_END           = 86
#else
    BANK_SLOT_BAG_START = 83,
    BANK_SLOT_BAG_END = 90
#endif
};

enum BuyBackSlots                                           // 12 slots
{
#ifdef ERA
    // stored in m_buybackitems
    BUYBACK_SLOT_START          = 86,
    BUYBACK_SLOT_END            = 98
#else
    BUYBACK_SLOT_START = 90,
    BUYBACK_SLOT_END = 102
#endif
};

enum KeyRingSlots                                           // 32 slots
{
#ifdef ERA
    KEYRING_SLOT_START          = 98,
    KEYRING_SLOT_END            = 130
#else
    KEYRING_SLOT_START = 102,
    KEYRING_SLOT_END = 134
#endif
};

enum CurrencyTokenSlots                                     // 32 slots
{
#ifdef ERA
    CURRENCYTOKEN_SLOT_START    = 130,
    CURRENCYTOKEN_SLOT_END      = 162
#else
    CURRENCYTOKEN_SLOT_START = 134,
    CURRENCYTOKEN_SLOT_END = 166
#endif
};

enum SheathState
{
    SHEATH_STATE_UNARMED  = 0,                              // non prepared weapon
    SHEATH_STATE_MELEE    = 1,                              // prepared melee weapon
    SHEATH_STATE_RANGED   = 2                               // prepared ranged weapon
};

enum MeleeHitOutcome
{
    MELEE_HIT_EVADE, MELEE_HIT_MISS, MELEE_HIT_DODGE, MELEE_HIT_BLOCK, MELEE_HIT_PARRY,
    MELEE_HIT_GLANCING, MELEE_HIT_CRIT, MELEE_HIT_CRUSHING, MELEE_HIT_NORMAL
};

enum VictimState
{
    VICTIMSTATE_INTACT         = 0, // set when attacker misses
    VICTIMSTATE_HIT            = 1, // victim got clear/blocked hit
    VICTIMSTATE_DODGE          = 2,
    VICTIMSTATE_PARRY          = 3,
    VICTIMSTATE_INTERRUPT      = 4,
    VICTIMSTATE_BLOCKS         = 5, // unused? not set when blocked, even on full block
    VICTIMSTATE_EVADES         = 6,
    VICTIMSTATE_IS_IMMUNE      = 7,
    VICTIMSTATE_DEFLECTS       = 8
};

enum ChatMessageType
{
    SYstem               = 0,
    Say                  = 1,
    Party                = 2,
    Raid                 = 3,
    Guild                = 4,
    Officer              = 5,
    Yell                 = 6,
    Whisper              = 7,
    WhisperForeign       = 8,
    WhisperInform        = 9,
    Emote                = 10,
    TextEmote            = 11,
    MonsterSay           = 12,
    MonsterParty         = 13,
    MonsterYell          = 14,
    MonsterWhisper       = 15,
    MonsterEmote         = 16,
    Channel              = 17,
    ChannelJoin          = 18,
    ChannelLeave         = 19,
    ChannelList          = 20,
    ChannelNotice        = 21,
    ChannelNoticeUser    = 22,
    Afk                  = 23,
    Dnd                  = 24,
    Ignored              = 25,
    Skill                = 26,
    Loot                 = 27,
    Money                = 28,
    Opening              = 29,
    Tradeskills          = 30,
    PetInfo              = 31,
    CombatMiscInfo       = 32,
    CombatXPGain         = 33,
    CombatHonorGain      = 34,
    CombatFactionChange  = 35,
    BattlegroundNeutral  = 36,
    BattlegroundAlliance = 37,
    BattlegroundHorde    = 38,
    RaidLeader           = 39,
    RaidWarning          = 40,
    RaidBossEmote        = 41,
    RaidBossWhisper      = 42,
    Filtered             = 43,
    Battleground         = 44,
    BattlegroundLeader   = 45,
    Restricted           = 46,
    BattleNet            = 47,
    Achievement          = 48,
    GuildAchievement     = 49,
    ArenaPoints          = 50,
    PartyLeader          = 51,
    Addon
};


#define MAX_RUNES       6
#define RUNE_COOLDOWN   10000                               // msec

enum RuneType
{
    RUNE_BLOOD      = 0,
    RUNE_UNHOLY     = 1,
    RUNE_FROST      = 2,
    RUNE_DEATH      = 3,
    NUM_RUNE_TYPES  = 4
};

struct RuneInfo
{
    RuneType BaseRune;
    RuneType CurrentRune;
    uint32 Cooldown;
};

struct Runes
{
    RuneInfo runes[MAX_RUNES];
    uint8 runeState;                                        // mask of available runes

    void SetRuneState(uint8 index, bool set = true)
    {
        if(set)
            runeState |= (1 << index);                      // usable
        else
            runeState &= ~(1 << index);                     // on cooldown
    }
};