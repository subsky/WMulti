#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <string>
#include <list>
#include "Spell.h"
#include <map>
#include <set>
#include "../Movement.h"
#include "../DataStores/DB2Store.h"
#include "PlayerInfo.h"
#include "../AssistModule.h"
#include "Optional.h"
#include <array>

using namespace std;

struct CancelAura
{

    ObjectGuid CasterGUID;
    int32 SpellID = 0;
};
struct CancelChannelling
{
    int32 ChannelSpell = 0;
    int32 Reason = 0;       // 40 = /run SpellStopCasting(), 16 = movement/AURA_INTERRUPT_FLAG_MOVE, 41 = turning/AURA_INTERRUPT_FLAG_TURNING
                            // does not match SpellCastResult enum
};

struct PetCancelAura
{
    ObjectGuid PetGUID;
    uint32 SpellID = 0;
};

struct CategoryCooldownInfo
{
public:
    std::vector<CategoryCooldown> CategoryCooldowns;
};

struct SendKnownSpells
{
    bool InitialLogin = false;
    std::vector<uint32> KnownSpells;
    std::vector<uint32> FavoriteSpells;         // tradeskill recipes
};

struct UpdateActionButtons
{
    static std::size_t constexpr NumActionButtons = 132;
    UpdateActionButtons()
    {
        ActionButtons.fill(0);
    }
    std::array<uint64, NumActionButtons> ActionButtons;
    uint8 Reason = 0;
    /*
        Reason can be 0, 1, 2
        0 - Sends initial action buttons, client does not validate if we have the spell or not
        1 - Used used after spec swaps, client validates if a spell is known.
        2 - Clears the action bars client sided. This is sent during spec swap before unlearning and before sending the new buttons
    */
};

struct SetActionButton
{
    uint64 Action = 0; ///< two packed uint32 (action and type)
    uint8 Index = 0;
};

struct SendUnlearnSpells
{
    std::vector<uint32> Spells;
};

struct ContentTuningParams
{
    enum ContentTuningType : uint32
    {
        TYPE_PLAYER_TO_PLAYER = 7, // NYI
        TYPE_PLAYER_TO_PLAYER_HEALING = 8,
        TYPE_CREATURE_TO_PLAYER_DAMAGE = 1,
        TYPE_PLAYER_TO_CREATURE_DAMAGE = 2,
        TYPE_CREATURE_TO_CREATURE_DAMAGE = 4
    };

    uint32 Type = 0;
    int16 PlayerLevelDelta = 0;
    uint16 PlayerItemLevel = 0;
    uint16 TargetItemLevel = 0;
    uint16 ScalingHealthItemLevelCurveID = 0;
    uint8 TargetLevel = 0;
    uint8 Expansion = 0;
    uint8 TargetMinScalingLevel = 0;
    uint8 TargetMaxScalingLevel = 0;
    int8 TargetScalingLevelDelta = 0;
    bool ScalesWithItemLevel = false;
};
struct AuraDataInfo
{
    ObjectGuid CastID;
    int32 SpellID = 0;
    int32 SpellXSpellVisualID = 0;
    uint8 Flags = 0;
    uint32 ActiveFlags = 0;
    uint16 CastLevel = 1;
    uint8 Applications = 1;
    int32 ContentTuningID = 0;
    Optional<ContentTuningParams> ContentTuning;
    Optional<ObjectGuid> CastUnit;
    Optional<int32> Duration;
    Optional<int32> Remaining;
    Optional<float> TimeMod;
    std::vector<float> Points;
    std::vector<float> EstimatedPoints;
};

struct AuraInfo
{
    uint8 Slot = 0;
    Optional<AuraDataInfo> AuraData;
};

struct AuraUpdate
{
    bool UpdateAll = false;
    ObjectGuid UnitGUID;
    std::vector<AuraInfo> Auras;
};

struct TargetLocation
{
    ObjectGuid Transport;
    WorldPosition Location;
};

struct SpellTargetData
{
    uint32 Flags = 0;
    ObjectGuid Unit;
    ObjectGuid Item;
    Optional<TargetLocation> SrcLocation;
    Optional<TargetLocation> DstLocation;
    Optional<float> Orientation;
    Optional<int32> MapID;
    std::string Name;
};

struct MissileTrajectoryRequest
{
    float Pitch = 0.0f;
    float Speed = 0.0f;
};

struct SpellWeight
{
    uint32 Type = 0;
    int32 ID = 0;
    uint32 Quantity = 0;
};

struct SpellCastRequest
{
    ObjectGuid CastID;
    int32 SpellID = 0;
    uint32 SpellXSpellVisualID = 0;
    uint8 SendCastFlags = 0;
    SpellTargetData Target;
    MissileTrajectoryRequest MissileTrajectory;
    Optional<MovementInfo> MoveUpdate;
    std::vector<SpellWeight> Weight;
    ObjectGuid CraftingNPC;
    int32 Misc[2] = { };

    SpellCastRequest(uint32 spellId, uint32 visual, uint32 targetFlags) : SpellID(spellId), SpellXSpellVisualID(visual),
        SendCastFlags(0)/*, m_type(0), m_orientation(0), m_pitch(0.f), m_mvInfo(0)*/
    {
        Target.Flags = targetFlags;
    };
};

struct SpellHitStatus
{
    SpellHitStatus() { }
    SpellHitStatus(uint8 reason) : Reason(reason) { }

    uint8 Reason;
};

struct SpellMissStatus
{
    SpellMissStatus() { }
    SpellMissStatus(uint8 reason, uint8 reflectStatus) : Reason(reason), ReflectStatus(reflectStatus) { }

    uint8 Reason = 0;
    uint8 ReflectStatus = 0;
};

struct SpellPowerData
{
    int32 Cost = 0;
    int8 Type = 0;
};

struct RuneData
{
    uint8 Start = 0;
    uint8 Count = 0;
    std::vector<uint8> Cooldowns;
};

struct MissileTrajectoryResult
{
    uint32 TravelTime = 0;
    float Pitch = 0.0f;
};

struct SpellAmmo
{
    int32 DisplayID = 0;
    int8 InventoryType = 0;
};

struct CreatureImmunities
{
    uint32 School = 0;
    uint32 Value = 0;
};

struct SpellHealPrediction
{
    ObjectGuid BeaconGUID;
    uint32 Points = 0;
    uint8 Type = 0;
};

struct SpellCastData
{
    SpellCastData() : DestLocSpellCastIndex(0), SpellID(0), SpellXSpellVisualID(0), 
        CastFlags(0), CastTime(0)/*, m_type(0), m_orientation(0), m_pitch(0.f), m_mvInfo(0), m_targetFlags(-1)*/
    {
        Reset();
    };
    SpellCastData(uint32 spellId, uint32 visual, uint8 castIndex, uint32 targetFlags) : DestLocSpellCastIndex(castIndex), SpellID(spellId), SpellXSpellVisualID(visual), 
        CastFlags(0), CastTime(0)/*, m_type(0), m_orientation(0), m_pitch(0.f), m_mvInfo(0)*/
    {
        Reset();
        Target.Flags = targetFlags;
    };
    void Reset()
    {

        //m_srcX = m_srcY = m_srcZ = 0;
        //m_dstX = m_dstY = m_dstZ = 0;
    };

    ObjectGuid CasterGUID;
    ObjectGuid CasterUnit;
    ObjectGuid CastID;
    ObjectGuid OriginalCastID;
    int32 SpellID = 0;
    uint32 SpellXSpellVisualID = 0;
    uint32 CastFlags = 0;
    uint32 CastFlagsEx = 0;
    uint32 CastTime = 0;
    std::vector<ObjectGuid> HitTargets;
    std::vector<ObjectGuid> MissTargets;
    std::vector<SpellHitStatus> HitStatus;
    std::vector<SpellMissStatus> MissStatus;
    SpellTargetData Target;
    std::vector<SpellPowerData> RemainingPower;
    Optional<RuneData> RemainingRunes;
    MissileTrajectoryResult MissileTrajectory;
    SpellAmmo Ammo;
    uint8 DestLocSpellCastIndex = 0;
    std::vector<TargetLocation> TargetPoints;
    CreatureImmunities Immunities;
    SpellHealPrediction Predict;
};

class CGame;
class SpellFaceTargetModule : public AssistModule
{
public:
	SpellFaceTargetModule() {};
	virtual ~SpellFaceTargetModule() {};
	void Do(CGame *pGame);
	WoWGUID target;
};
class SpellMgr : public IMessageHandler
{
public:
	SpellMgr(CGame &game);
	~SpellMgr(void);
	void RegisterMessageHandler(CGame &game);
	void Reset()
	{
		m_castIndex = 0;
		m_tauntSpell = NULL;
		m_resurrectSpell = NULL;
		m_interruptSpell = NULL;
		m_dispelSpell = NULL;
        m_openspells.clear();
        m_allspells.clear();
        m_learnedspell.clear();
        m_spellgroups.clear();
        m_learnedspellNames.clear();
	};

	int Cast(const SpellInfo *spell, const WoWGUID &target, const WoWGUID &itemTarget, const WoWPoint *pos, uint32 targetFlags, BOOL wait);
	int Cast(uint32 spell, uint32 spellVisual, const WoWGUID &target, const WoWGUID &itemTarget, const WoWPoint *pos, uint32 targetFlags, BOOL wait);
	int UseItem(uint8 bag, uint8 slot, const WoWGUID &item, uint32 spell, const WoWGUID &target, uint32 targetFlags, uint32 waitTime = 5000);
	void ObjectReportUse(const WoWGUID &target);
	void InterruptCurrentCasting();
	
    void OnSpellPrepare(OpcodeServer cmd, ByteBuffer& packet);
	void OnSpellStart(OpcodeServer cmd, ByteBuffer &packet);
	void OnSpellGo(OpcodeServer cmd, ByteBuffer &packet);
	void OnChannelUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnChannelStart(OpcodeServer cmd, ByteBuffer &packet);
	void OnCastFailed(OpcodeServer cmd, ByteBuffer &packet);
	void OnSpellFailure(OpcodeServer cmd, ByteBuffer &packet);

	void OnInitialSpell(OpcodeServer cmd, ByteBuffer &packet);
	void OnLearnedSpell(OpcodeServer cmd, ByteBuffer &packet);
    void OnUnlearnedSpell(OpcodeServer cmd, ByteBuffer& packet);
    void OnSupercededSpell(OpcodeServer cmd, ByteBuffer& packet);
	void OnSpellCooldown(OpcodeServer cmd, ByteBuffer &packet);
	void OnSpellHistory(OpcodeServer cmd, ByteBuffer &packet);
	void OnSpellCatalogCooldown(OpcodeServer cmd, ByteBuffer& packet);
	void OnCooldownEvent(OpcodeServer cmd, ByteBuffer &packet);
	void OnClearCooldown(OpcodeServer cmd, ByteBuffer &packet);
	void OnSpellModifierFlat(OpcodeServer cmd, ByteBuffer &packet);

	void OnAuraUpdate(Aura &aura);

    BOOL IsSpellLearned(LPCTSTR spell);

    bool IsCatalogCooldown(uint32 spell);

    SpellInfo* GetSpell(LPCTSTR spell);
    SpellInfo *GetSpell(uint32 spell);

	void LoadSpell(uint32 spell);
	void LoadSpell(SpellInfo &info, _SpellEntry &entry);
    void RemoveSpell(uint32 spell);
	static _SpellEntry *GetSpellEntry(uint32 id);

    SpellInfo* FindLockSpell(LockEntry const* lock);

	SpellInfo *m_tauntSpell;
	SpellInfo *m_resurrectSpell;
	SpellInfo *m_interruptSpell;
	SpellInfo *m_dispelSpell;


private:
	CGame &m_game;
	uint8 m_castIndex;

	SpellFaceTargetModule m_facetarget;
	bool CheckSpellSpecial(WoWGUID &caster, uint32 spell);

    map<CString, list<SpellInfo*>> m_spellgroups;

    list<SpellInfo> m_allspells;
	map<uint32, SpellInfo*> m_learnedspell;
	//map<uint32, list<_SpellPowerEntry>> m_auraPowerMap;
    map<uint32, uint32> m_auraPowerMap;
	map<uint32, CategoryCooldown> m_categoryCooldowns;
    map<uint32, SpellInfo *> m_openspells;
    set<CString> m_learnedspellNames;

    friend class CGame;

};

