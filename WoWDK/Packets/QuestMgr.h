#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include "Group.h"
#include <list>
#include "../Item.h"

using namespace std;

#define MAX_QUEST_LOG_SIZE 25

#define QUEST_ITEM_DROP_COUNT 4
#define QUEST_REWARD_CHOICES_COUNT 6
#define QUEST_REWARD_ITEM_COUNT 4
#define QUEST_DEPLINK_COUNT 10
#define QUEST_REWARD_REPUTATIONS_COUNT 5
#define QUEST_EMOTE_COUNT 4
#define QUEST_REWARD_CURRENCY_COUNT 4
#define QUEST_REWARD_DISPLAY_SPELL_COUNT 3

#define WILL_PASS_POS_TICKS     100000
#define DANGEROUS_POS_TICKS     100000

enum QuestFailedReason
{
    INVALIDREASON_DONT_HAVE_REQ                 = 0,
    INVALIDREASON_QUEST_FAILED_LOW_LEVEL        = 1,        // You are not high enough level for that quest.
    INVALIDREASON_QUEST_FAILED_WRONG_RACE       = 6,        // That quest is not available to your race.
    INVALIDREASON_QUEST_ALREADY_DONE            = 7,        // You have completed that quest.
    INVALIDREASON_QUEST_ONLY_ONE_TIMED          = 12,       // You can only be on one timed quest at a time.
    INVALIDREASON_QUEST_ALREADY_ON              = 13,       // You are already on that quest.
    INVALIDREASON_QUEST_FAILED_EXPANSION        = 16,       // This quest requires an expansion enabled account.
    INVALIDREASON_QUEST_ALREADY_ON2             = 18,       // You are already on that quest.
    INVALIDREASON_QUEST_FAILED_MISSING_ITEMS    = 21,       // You don't have the required items with you. Check storage.
    INVALIDREASON_QUEST_FAILED_NOT_ENOUGH_MONEY = 23,       // You don't have enough money for that quest.
    INVALIDREASON_DAILY_QUESTS_REMAINING        = 26,       // You have already completed 25 daily quests today.
    INVALIDREASON_QUEST_FAILED_CAIS             = 27,       // You cannot complete quests once you have reached tired time.
    INVALIDREASON_DAILY_QUEST_COMPLETED_TODAY   = 29        // You have completed that daily quest today.
};

enum QuestShareMessages
{
    QUEST_PARTY_MSG_SHARING_QUEST           = 0,
    QUEST_PARTY_MSG_CANT_TAKE_QUEST         = 1,
    QUEST_PARTY_MSG_ACCEPT_QUEST            = 2,
    QUEST_PARTY_MSG_DECLINE_QUEST           = 3,
    QUEST_PARTY_MSG_BUSY                    = 4,
    QUEST_PARTY_MSG_LOG_FULL                = 5,
    QUEST_PARTY_MSG_HAVE_QUEST              = 6,
    QUEST_PARTY_MSG_FINISH_QUEST            = 7,
    QUEST_PARTY_MSG_CANT_BE_SHARED_TODAY    = 8,
    QUEST_PARTY_MSG_SHARING_TIMER_EXPIRED   = 9,
    QUEST_PARTY_MSG_NOT_IN_PARTY            = 10
};

enum QuestTradeSkill
{
    QUEST_TRSKILL_NONE           = 0,
    QUEST_TRSKILL_ALCHEMY        = 1,
    QUEST_TRSKILL_BLACKSMITHING  = 2,
    QUEST_TRSKILL_COOKING        = 3,
    QUEST_TRSKILL_ENCHANTING     = 4,
    QUEST_TRSKILL_ENGINEERING    = 5,
    QUEST_TRSKILL_FIRSTAID       = 6,
    QUEST_TRSKILL_HERBALISM      = 7,
    QUEST_TRSKILL_LEATHERWORKING = 8,
    QUEST_TRSKILL_POISONS        = 9,
    QUEST_TRSKILL_TAILORING      = 10,
    QUEST_TRSKILL_MINING         = 11,
    QUEST_TRSKILL_FISHING        = 12,
    QUEST_TRSKILL_SKINNING       = 13,
    QUEST_TRSKILL_JEWELCRAFTING  = 14
};

enum _QuestStatus
{
    QUEST_STATUS_NONE           = 0,
    QUEST_STATUS_COMPLETE       = 1,
    //QUEST_STATUS_UNAVAILABLE    = 2,
    QUEST_STATUS_INCOMPLETE     = 3,
    //QUEST_STATUS_AVAILABLE      = 4,
    QUEST_STATUS_FAILED         = 5,
    QUEST_STATUS_REWARDED       = 6,        // Not used in DB
    MAX_QUEST_STATUS
};

enum QuestGiverStatus
{
    DIALOG_STATUS_NONE                     = 0x000,
    DIALOG_STATUS_UNK                      = 0x001,
    DIALOG_STATUS_UNAVAILABLE              = 0x002,
    DIALOG_STATUS_LOW_LEVEL_AVAILABLE      = 0x004,
    DIALOG_STATUS_LOW_LEVEL_REWARD_REP     = 0x008,
    DIALOG_STATUS_LOW_LEVEL_AVAILABLE_REP  = 0x010,
    DIALOG_STATUS_INCOMPLETE               = 0x020,
    DIALOG_STATUS_REWARD_REP               = 0x040,
    DIALOG_STATUS_AVAILABLE_REP            = 0x080,
    DIALOG_STATUS_AVAILABLE                = 0x100,
    DIALOG_STATUS_REWARD2                  = 0x200,         // no yellow dot on minimap
    DIALOG_STATUS_REWARD                   = 0x400,         // yellow dot on minimap

    // Custom value meaning that script call did not return any valid quest status
    DIALOG_STATUS_SCRIPTED_NO_STATUS       = 0x1000
};

enum QuestFlags
{
    QUEST_FLAGS_NONE                    = 0x00000000,
    QUEST_FLAGS_STAY_ALIVE              = 0x00000001,   // Not used currently
    QUEST_FLAGS_PARTY_ACCEPT            = 0x00000002,   // Not used currently. If player in party, all players that can accept this quest will receive confirmation box to accept quest CMSG_QUEST_CONFIRM_ACCEPT/SMSG_QUEST_CONFIRM_ACCEPT
    QUEST_FLAGS_EXPLORATION             = 0x00000004,   // Not used currently
    QUEST_FLAGS_SHARABLE                = 0x00000008,   // Can be shared: Player::CanShareQuest()
    QUEST_FLAGS_HAS_CONDITION           = 0x00000010,   // Not used currently
    QUEST_FLAGS_HIDE_REWARD_POI         = 0x00000020,   // Not used currently: Unsure of content
    QUEST_FLAGS_RAID                    = 0x00000040,   // Not used currently
    QUEST_FLAGS_TBC                     = 0x00000080,   // Not used currently: Available if TBC expansion enabled only
    QUEST_FLAGS_NO_MONEY_FROM_XP        = 0x00000100,   // Not used currently: Experience is not converted to gold at max level
    QUEST_FLAGS_HIDDEN_REWARDS          = 0x00000200,   // Items and money rewarded only sent in SMSG_QUESTGIVER_OFFER_REWARD (not in SMSG_QUESTGIVER_QUEST_DETAILS or in client quest log(SMSG_QUEST_QUERY_RESPONSE))
    QUEST_FLAGS_TRACKING                = 0x00000400,   // These quests are automatically rewarded on quest complete and they will never appear in quest log client side.
    QUEST_FLAGS_DEPRECATE_REPUTATION    = 0x00000800,   // Not used currently
    QUEST_FLAGS_DAILY                   = 0x00001000,   // Used to know quest is Daily one
    QUEST_FLAGS_FLAGS_PVP               = 0x00002000,   // Having this quest in log forces PvP flag
    QUEST_FLAGS_UNAVAILABLE             = 0x00004000,   // Used on quests that are not generically available
    QUEST_FLAGS_WEEKLY                  = 0x00008000,
    QUEST_FLAGS_AUTOCOMPLETE            = 0x00010000,   // Quests with this flag player submit automatically by special button in player gui
    QUEST_FLAGS_DISPLAY_ITEM_IN_TRACKER = 0x00020000,   // Displays usable item in quest tracker
    QUEST_FLAGS_OBJ_TEXT                = 0x00040000,   // use Objective text as Complete text
    QUEST_FLAGS_AUTO_ACCEPT             = 0x00080000,   // The client recognizes this flag as auto-accept. However, NONE of the current quests (3.3.5a) have this flag. Maybe blizz used to use it, or will use it in the future.
    QUEST_FLAGS_UNK1                    = 0x00100000,   //
    QUEST_FLAGS_AUTO_TAKE               = 0x00200000,   // Automatically suggestion of accepting quest. Not from npc.
    //QUEST_FLAGS_UNK2                    = 0x00400000,
    //QUEST_FLAGS_UNK3                    = 0x00800000,   // Found in quest 14069
    //QUEST_FLAGS_UNK4                    = 0x01000000,
    // ... 4.x added flags up to 0x80000000 - all unknown for now
};

enum QuestSpecialFlags
{
    QUEST_SPECIAL_FLAGS_NONE                 = 0x000,
    // Trinity flags for set SpecialFlags in DB if required but used only at server
    QUEST_SPECIAL_FLAGS_REPEATABLE           = 0x001,   // Set by 1 in SpecialFlags from DB
    QUEST_SPECIAL_FLAGS_EXPLORATION_OR_EVENT = 0x002,   // Set by 2 in SpecialFlags from DB (if required area explore, spell SPELL_EFFECT_QUEST_COMPLETE casting, table `FECT_QUEST_COMPLETE casting, table `*_script` command SCRIPT_COMMAND_QUEST_EXPLORED use, set from script)
    QUEST_SPECIAL_FLAGS_AUTO_ACCEPT          = 0x004,   // Set by 4 in SpecialFlags in DB if the quest is to be auto-accepted.
    QUEST_SPECIAL_FLAGS_DF_QUEST             = 0x008,   // Set by 8 in SpecialFlags in DB if the quest is used by Dungeon Finder.
    QUEST_SPECIAL_FLAGS_MONTHLY              = 0x010,   // Set by 16 in SpecialFlags in DB if the quest is reset at the begining of the month
    QUEST_SPECIAL_FLAGS_CAST                 = 0x020,   // Set by 32 in SpecialFlags in DB if the quest requires RequiredOrNpcGo killcredit but NOT kill (a spell cast)
    // room for more custom flags

    QUEST_SPECIAL_FLAGS_DB_ALLOWED = QUEST_SPECIAL_FLAGS_REPEATABLE | QUEST_SPECIAL_FLAGS_EXPLORATION_OR_EVENT | QUEST_SPECIAL_FLAGS_AUTO_ACCEPT | QUEST_SPECIAL_FLAGS_DF_QUEST | QUEST_SPECIAL_FLAGS_MONTHLY | QUEST_SPECIAL_FLAGS_CAST,

    QUEST_SPECIAL_FLAGS_DELIVER              = 0x080,   // Internal flag computed only
    QUEST_SPECIAL_FLAGS_SPEAKTO              = 0x100,   // Internal flag computed only
    QUEST_SPECIAL_FLAGS_KILL                 = 0x200,   // Internal flag computed only
    QUEST_SPECIAL_FLAGS_TIMED                = 0x400,   // Internal flag computed only
    QUEST_SPECIAL_FLAGS_PLAYER_KILL          = 0x800    // Internal flag computed only
};

enum QuestObjectiveType
{
    QUEST_OBJECTIVE_MONSTER                 = 0,
    QUEST_OBJECTIVE_ITEM                    = 1,
    QUEST_OBJECTIVE_GAMEOBJECT              = 2,
    QUEST_OBJECTIVE_TALKTO                  = 3,
    QUEST_OBJECTIVE_CURRENCY                = 4,
    QUEST_OBJECTIVE_LEARNSPELL              = 5,
    QUEST_OBJECTIVE_MIN_REPUTATION          = 6,
    QUEST_OBJECTIVE_MAX_REPUTATION          = 7,
    QUEST_OBJECTIVE_MONEY                   = 8,
    QUEST_OBJECTIVE_PLAYERKILLS             = 9,
    QUEST_OBJECTIVE_AREATRIGGER             = 10,
    QUEST_OBJECTIVE_WINPETBATTLEAGAINSTNPC  = 11,
    QUEST_OBJECTIVE_DEFEATBATTLEPET         = 12,
    QUEST_OBJECTIVE_WINPVPPETBATTLES        = 13
};


enum QuestSlotOffsets
{
    QUEST_ID_OFFSET = 0,
    QUEST_STATE_OFFSET = 1,
    QUEST_COUNTS_OFFSET = 2,
    QUEST_TIME_OFFSET = 14
};

#define MAX_QUEST_COUNTS 25
#define MAX_QUEST_OFFSET 16

enum QuestSlotStateMask
{
    QUEST_STATE_NONE = 0x0000,
    QUEST_STATE_COMPLETE = 0x0001,
    QUEST_STATE_FAIL = 0x0002
};

struct QuestPOIPoint
{
    uint32 Index; // Client expects a certain order although this is not on sniffs
    float X;
    float Y;
	uint32 Build;
};

struct QuestPOI
{
    uint32 ObjectiveIndex;
    uint32 Map;
    uint32 WorldMapAreaId;
    uint32 FloorId;
    uint32 UnkInt1;
    uint32 UnkInt2;
    uint32 BuildId;
    uint32 Idx;
    list<QuestPOIPoint> Points;
};
struct QuestPOIBlobPoint
{
    int32 X;
    int32 Y;

    QuestPOIBlobPoint() : X(0), Y(0) { }
    QuestPOIBlobPoint(int32 _X, int32 _Y) : X(_X), Y(_Y) { }
};
struct QuestPOIBlobData
{
    int32 BlobIndex;
    int32 ObjectiveIndex;
    int32 QuestObjectiveID;
    int32 QuestObjectID;
    int32 MapID;
    int32 UiMapID;
    int32 Priority;
    int32 Flags;
    int32 WorldEffectID;
    int32 PlayerConditionID;
    int32 SpawnTrackingID;
    std::vector<QuestPOIBlobPoint> QuestPOIBlobPointStats;
    bool AlwaysAllowMergingBlobs;

    QuestPOIBlobData() : BlobIndex(0), ObjectiveIndex(0), QuestObjectiveID(0), QuestObjectID(0), MapID(0), UiMapID(0), Priority(0), Flags(0), WorldEffectID(0),
        PlayerConditionID(0), SpawnTrackingID(0), AlwaysAllowMergingBlobs(false) { }
    QuestPOIBlobData(int32 blobIndex, int32 objectiveIndex, int32 questObjectiveID, int32 questObjectID, int32 mapID, int32 uiMapID, int32 priority,
        int32 flags, int32 worldEffectID, int32 playerConditionID, int32 spawnTrackingID, std::vector<QuestPOIBlobPoint> questPOIBlobPointStats,
        bool alwaysAllowMergingBlobs) : BlobIndex(blobIndex), ObjectiveIndex(objectiveIndex), QuestObjectiveID(questObjectiveID),
        QuestObjectID(questObjectID), MapID(mapID), UiMapID(uiMapID), Priority(priority), Flags(flags), WorldEffectID(worldEffectID),
        PlayerConditionID(playerConditionID), SpawnTrackingID(spawnTrackingID), QuestPOIBlobPointStats(std::move(questPOIBlobPointStats)),
        AlwaysAllowMergingBlobs(alwaysAllowMergingBlobs) { }
};
struct QuestPOIData
{
    int32 QuestID = 0;
    std::vector<QuestPOIBlobData> QuestPOIBlobDataStats;

    void InitializeQueryData();
    ByteBuffer QueryDataBuffer;
};


struct QuestObjective
{
    uint32 ID;
    uint8  Type;
    uint8   StorageIndex;
    int32  ObjectID;
    int32  Amount;
    uint32 Flags;
    uint32 Flags2 = 0;
    float  ProgressBarWeight;
    std::string Description;
    std::vector<int32> VisualEffects;
	QuestObjective() : ID(0), Type(0), StorageIndex(0), ObjectID(0), Amount(0), Flags(0), ProgressBarWeight(0.f)
	{
	}
};
struct QuestObjectiveSimple
{
    int32 ID       ;
    int32 ObjectID ;
    int32 Amount   ;
    uint8 Type     ;
};

struct QuestInfoChoiceItem
{
    int32 ItemID;
    int32 Quantity;
    int32 DisplayID;
};
struct sQuestInfo
{
    int32 QuestID                   ;
    int32 QuestType                 ; // Accepted values: 0, 1 or 2. 0 == IsAutoComplete() (skip objectives/details)
    int32 QuestLevel                ; // may be -1, static data, in other cases must be used dynamic level: Player::GetQuestLevel (0 is not known, but assuming this is no longer valid for quest intended for client)
    int32 QuestPackageID            ;
    int32 QuestScalingFactionGroup = 0;
    int32 QuestMaxScalingLevel = 255;
    int32 QuestMinLevel             ;
    int32 QuestSortID               ; // zone or sort to display in quest log
    int32 QuestInfoID               ;
    int32 SuggestedGroupNum         ;
    int32 RewardNextQuest           ; // client will request this quest from NPC, if not 0
    int32 RewardXPDifficulty        ; // used for calculating rewarded experience
    float RewardXPMultiplier = 1.0f;
    int32 RewardMoney               ; // reward money (below max lvl)
    int32 RewardMoneyDifficulty     ; // used in XP calculation at client
    float RewardMoneyMultiplier = 1.0f;
    int32 RewardBonusMoney          ;
    int32 RewardDisplaySpell[QUEST_REWARD_DISPLAY_SPELL_COUNT]; // reward spell, this spell will be displayed (icon)
    int32 RewardSpell               ;
    int32 RewardHonor               ;
    float RewardKillHonor           ;
    int32 RewardArtifactXPDifficulty = 0;
    float RewardArtifactXPMultiplier = 0.0f;
    int32 RewardArtifactCategoryID = 0;
    int32 StartItem                 ;
    uint32 Flags                    ;
    uint32 FlagsEx                  ;
    uint32 FlagsEx2 = 0;
    int32 POIContinent              ;
    float POIx                      ;
    float POIy                      ;
    int32 POIPriority               ;
    std::string LogTitle;
    std::string LogDescription;
    std::string QuestDescription;
    std::string AreaDescription;
    int32 RewardTitle               ; // new 2.4.0, player gets this title (id from CharTitles)
    int32 RewardArenaPoints         ;
    int32 RewardSkillLineID         ; // reward skill id
    int32 RewardNumSkillUps         ; // reward skill points
    int32 PortraitGiver             ; // quest giver entry ?
    int32 PortraitGiverMount = 0;
    int32 PortraitGiverModelSceneID = 0;

    int32 PortraitTurnIn            ; // quest turn in entry ?
    std::string PortraitGiverText;
    std::string PortraitGiverName;
    std::string PortraitTurnInText;
    std::string PortraitTurnInName;
    std::string QuestCompletionLog;
    int32 RewardFactionFlags        ; // rep mask (unsure on what it does)
    int32 AcceptedSoundKitID        ;
    int32 CompleteSoundKitID        ;
    int32 AreaGroupID               ;
    int64 TimeAllowed               ;
    int32 TreasurePickerID = 0;
    int32 Expansion = 0;
    int32 ManagedWorldStateID = 0;
    int32 QuestSessionBonus = 0;

    std::vector<QuestObjective> Objectives;
    int32 RewardItems[QUEST_REWARD_ITEM_COUNT];
    int32 RewardAmount[QUEST_REWARD_ITEM_COUNT];
    int32 ItemDrop[QUEST_ITEM_DROP_COUNT];
    int32 ItemDropQuantity[QUEST_ITEM_DROP_COUNT];
    QuestInfoChoiceItem UnfilteredChoiceItems[QUEST_REWARD_CHOICES_COUNT];
    int32 RewardFactionID[QUEST_REWARD_REPUTATIONS_COUNT];
    int32 RewardFactionValue[QUEST_REWARD_REPUTATIONS_COUNT];
    int32 RewardFactionOverride[QUEST_REWARD_REPUTATIONS_COUNT];
    int32 RewardFactionCapIn[QUEST_REWARD_REPUTATIONS_COUNT] = { };
    int32 RewardCurrencyID[QUEST_REWARD_CURRENCY_COUNT];
    int32 RewardCurrencyQty[QUEST_REWARD_CURRENCY_COUNT];

    // Non JAM data
    float Float13;
    uint64 AllowableRaces;
};
struct QuestChoiceItem
{
    ItemInstance Item;
    int32 Quantity ;
};

struct QuestRewards
{
    int32 ChoiceItemCount           ;
    int32 ItemCount                 ;
    int32 Money                     ;
    int32 XP                        ;
    uint64 ArtifactXP = 0;
    int32 ArtifactCategoryID = 0;
    int32 Honor = 0;
    int32 Title                     ;
    int32 FactionFlags              ;
    int32 SpellCompletionDisplayID[QUEST_REWARD_DISPLAY_SPELL_COUNT] = { };
    int32 SpellCompletionID         ;
    int32 SkillLineID               ;
    int32 NumSkillUps               ;
    int32 TreasurePickerID = 0;
    QuestChoiceItem ChoiceItems[QUEST_REWARD_CHOICES_COUNT];
    int32 ItemID[QUEST_REWARD_ITEM_COUNT];
    int32 ItemQty[QUEST_REWARD_ITEM_COUNT];
    int32 FactionID[QUEST_REWARD_REPUTATIONS_COUNT];
    int32 FactionValue[QUEST_REWARD_REPUTATIONS_COUNT];
    int32 FactionOverride[QUEST_REWARD_REPUTATIONS_COUNT];
    int32 FactionCapIn[QUEST_REWARD_REPUTATIONS_COUNT] = { };
    int32 CurrencyID[QUEST_REWARD_CURRENCY_COUNT];
    int32 CurrencyQty[QUEST_REWARD_CURRENCY_COUNT];
};
struct QuestDescEmote
{
    QuestDescEmote(int32 type = 0, uint32 delay = 0) : Type(type), Delay(delay) {}
    int32 Type;
    uint32 Delay;
};

struct QuestGiverQuestDetails
{
    WoWGUID QuestGiverGUID;
    WoWGUID InformUnit;
    int32 QuestID           ;
    int32 QuestPackageID    ;
    uint32 QuestFlags[3]    ;
    int32 SuggestedPartyMembers ;
    QuestRewards Rewards;
    std::vector<QuestObjectiveSimple> Objectives;
    std::vector<QuestDescEmote> DescEmotes;
    std::vector<int32> LearnSpells;
    int32 PortraitTurnIn;
    int32 PortraitGiver;
    int32 PortraitGiverMount = 0;
    int32 PortraitGiverModelSceneID = 0;
    int32 QuestStartItemID = 0;
    int32 QuestSessionBonus = 0;
    std::string PortraitTurnInText;
    std::string PortraitTurnInName;
    std::string PortraitGiverText;
    std::string PortraitGiverName;
    std::string QuestTitle;
    std::string LogDescription;
    std::string DescriptionText;
    bool DisplayPopup;
    bool StartCheat;
    bool AutoLaunched;
};

#include "IGamePlay.h"
#include <set>
#include "../DataStores/TargetInfo.h"
class CGame;
struct MyQuest
{
    int questId;
    int prev;
    QuestType type;
    QuestAction action;
    uint32 objectiveId;
    uint32 extraValue;
    uint32 extraValue2;
    //void* progress;
    UF::QuestLog *log = 0;
    list<QuestObjective> objectives;
    uint32 level;
    uint32 minlevel;
    uint32 nextId;
    uint32 klass;
    IQuestCallback* callback;
    bool hasInfoed = false;
    bool IsComplete(CGame *game);

};

struct QuestExtraInfo
{
    QuestExtraInfo() : questId(0), questType(0), action(0), objectiveType(0), objectId(0), extraValue(0), extraValue2(0), targetCount(0), atDanger(0) {};
    QuestExtraInfo(uint32 quest, uint8 t, uint8 a, uint8 o, uint32 id, uint32 e, uint32 e2) : questId(quest), questType(t), action(a), objectiveType(o), objectId(id), extraValue(e), extraValue2(e2), targetCount(0), atDanger(0) {};
    uint32 questId;
    uint8 questType;
    uint8 action;
    uint8 objectiveType;
    uint32 objectId;
    uint32 extraValue;
    uint32 extraValue2;

    uint32 targetCount;
    uint32 atDanger;
};

struct DangerZoneInfo
{
    uint32 lastUpdate;
    uint32 count;
};

template<class T> class MyZoneInfo
{
public:
    BOOL find(uint64 key, T** value)
    {
        std::map<uint64, T>::iterator i = zoneInfo.find(key);
        if (i == zoneInfo.end())
        {
            i = zoneInfo.find(key - (((uint64)1) << 32));
            if (i == zoneInfo.end())
                i = zoneInfo.find(key + (((uint64)1) << 32));
        }
        if (i != zoneInfo.end())
        {
            if (value)
                *value = &(i->second);
            return TRUE;
        }
        return FALSE;
    }
    std::map<uint64, T> zoneInfo;
};
class MyDangerZoneInfo : public MyZoneInfo<DangerZoneInfo>
{
public:
    inline bool UpdateZoneInfo(uint64 grid, uint32 count)
    {
        DangerZoneInfo* zone = NULL;
        bool result = find(grid, &zone);
        if (result)
        {
            zone->count = count;
            zone->lastUpdate = GetTickCount();
        }
        else
        {
            zoneInfo[grid].count = count;
            zoneInfo[grid].lastUpdate = GetTickCount();
        }
        return result;
    }

    bool UpdateZoneInfo(TargetPos* dest, uint32 count)
    {
        return UpdateZoneInfo(dest->ToGrid(), count);

    }
    bool UpdateZoneInfo(float *dest, uint32 count)
    {
        return UpdateZoneInfo(TargetPos::ToGrid(dest[2], dest[0], dest[1]), count);
    }
    bool UpdateZoneInfo(float x, float y, float z, uint32 count)
    {
        return UpdateZoneInfo(TargetPos::ToGrid(x, y, z), count);
    }
};

bool AroundDest(TargetPos* dest, const WorldPosition& pos);
class MyQuestMgr : public IQuest, public MonsterExcludeCallback
{
public:
    MyQuestMgr(CGame& game);
    void Reset()
    {
        quests.clear();
        lastObjectiveCompleteTicks = 0;
        groupQuestRun = 0;
        groupedQuestId = 0;
        atQuestPosition = false;
        currentTargetPos = NULL;
        lastGroupInvitingMsg = 0;
        readyForMerchant = 1;
    };

    bool Prepare();
    void Repair();
    void SendMail();

    virtual bool AddQuest(int id, int prev, QuestType type, QuestAction action = QuestAction::AUTO, uint32 level = 0, uint32 objective = 0, uint32 extraValue = 0, uint32 extraValue2 = 0, IQuestCallback *callback = NULL);
    virtual void Run();
    virtual QuestStatus GetQuestStatus(uint32 quest);
    virtual QuestStatus GetQuestOriginalStatus(uint32 quest);
    virtual void AcceptQuest(uint32 id);
    virtual void CompleteQuest(uint32 id);//repeatable quest
    virtual void AcceptQuest(WoWGUID& npc);
    virtual void StartSession(const WoWGUID& npc);

    virtual void AddUniqueCreature(uint32 entry)
    {
        m_uniqueCreatures.insert(entry);
    };


    bool IsQuestDone(uint32 quest);
    bool IsTaskDone(MyQuest& task);
    QuestInfo* IsPrevQuestDone(MyQuest& task);
    void RemoveFailedQuests();

    uint16 FindQuestSlot(uint32 quest_id) const;
    uint32 GetQuestSlotQuestId(uint16 slot) const;
    uint32 GetQuestSlotState(uint16 slot)   const;
    uint16 GetQuestSlotCounter(uint16 slot, uint8 counter) const;
    uint32 GetQuestSlotTime(uint16 slot) const;

    void GatherObjectives(uint8 action, std::map<TargetInfo*, QuestExtraInfo>& targets, std::map<TargetInfo*, QuestExtraInfo>& follow);
    TargetPos* GetClosestPos(std::map<TargetInfo*, QuestExtraInfo>& targets, QuestExtraInfo **questInfo);

    bool AllCurrentObjectiveDone(uint8 action, bool includeFollow);

    QuestAction Run(uint8 action, bool follow);

    void UpdateState();
    void UpdateObjectiveState();

    void OnQuestUpdate(uint32 questId, uint32 counterIndex, uint16 newValue);

    void OnQuestAccepted(uint32 quest);
    void OnQuestTurnedIn(uint32 quest);

    void OnEnterCombat()
    {
        readyForMerchant = 1;
    }

    bool IsQuestItem(uint32 item);
    uint32 IsQuestNeeded(uint32 item);

    WoWGUID RunTo(map<uint32, uint32>* lids, map<uint32, uint32>* objects, int nMinLevel, int nMaxLevel, map<WoWGUID, uint64>* excludes, int *resultType, float x, float y, float z, float distance, bool checkDanger, bool forcekill, MyDangerZoneInfo& danger);
    void Escort(uint32 questId, uint32 entry);
    void _Escort(uint32 questId, WoWGUID& npc);

    std::map<int, MyQuest> quests;
    std::map<uint32, uint32> preQuests;
    std::map<uint32, uint32> nextQuests;
    uint64 lastObjectiveCompleteTicks;
    MyZoneInfo<uint32> lastVisitedPos;
    MyDangerZoneInfo dangerousZone;
    MyDangerZoneInfo destDangerousZone;

    TargetInfo dummy;
    TargetInfo* GetDummy();

    void UpdateLastVisited(uint64 grid);
    void UpdateLastVisitedNear(uint64 grid, std::map<TargetInfo*, QuestExtraInfo>& targets);

    void ClearDangerZone();
    void ClearExcludes();

    bool IsTargetAllAtDangerZone(QuestExtraInfo *);


    virtual bool Callback(IGamePlay* pGame, const WoWGUID& monster, bool loot);
    virtual void UpdateFailed(const WoWGUID& monster)
    {
        m_excludes[monster] = GetTickCount64();
    }
    virtual void Remove(const WoWGUID& monster)
    {
        m_excludes.erase(monster);
    }
    void Clear()
    {
        m_excludes.clear();
    }
    QuestExtraInfo* info = NULL;
    uint32 currentObjectId = 0;
    map<WoWGUID, uint64> m_excludes;
    int readyForMerchant = 0;

    uint32 groupQuestRun = 0;
    uint32 groupedQuestId = 0;
    bool atQuestPosition = false;
    TargetPos* currentTargetPos = NULL;
    uint64 lastGroupInvitingMsg = 0;

    set<uint32> m_uniqueCreatures;

    void QueryAllExistQuests();

private:
    CGame& m_game;

};
class QuestMgr : public IMessageHandler
{
public:
	QuestMgr(CGame &game);
	~QuestMgr(void);

	void RegisterMessageHandler(CGame &game);

	void Reset()
	{
	};

    void StartSession(const WoWGUID& npc);

	bool QueryQuest(const WoWGUID &npc, uint32 questId);
    void QueryQuestNoWait(uint32 questId);
    bool AcceptQuest(const WoWGUID &npc, uint32 quest);
	bool CompleteQuest(const WoWGUID &npc, uint32 quest);
    bool RequestReward(const WoWGUID& npc, uint32 quest);
    bool ChooseReward(const WoWGUID& npc, uint32 quest, uint32 item);
    bool ListInhandQuests(list<uint32> &quest);
	bool AbandonQuest(uint8 slot, uint32 questId);

	void OnQuestPoiQueryResponse(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestQueryResponse(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverDetail(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverStatus(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverStatusMultiple(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestCompletionNpcResponse(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverQuestComplete(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverOfferReward(OpcodeServer cmd, ByteBuffer& packet);
    void OnQuestGiverQuestFailed(OpcodeServer cmd, ByteBuffer& packet);
    void OnQuestUpdateAddCredit(OpcodeServer cmd, ByteBuffer& packet);
	void OnClearQuestCompletedBits(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverQuestList(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverRequestItems(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestUpdateComplete(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestUpdateAddCreditSimple(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestPushResult(OpcodeServer cmd, ByteBuffer& packet);
	void OnSetQuestCompletedBit(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestGiverInvalidQuest(OpcodeServer cmd, ByteBuffer& packet);
	void OnDailyQuestReset(OpcodeServer cmd, ByteBuffer& packet);
	void OnQuestConfirmAccept(OpcodeServer cmd, ByteBuffer& packet);

    void OnGossipQuest(WoWGUID& npc, uint32 count, ByteBuffer& packet);


private:
	CGame &m_game;
};
