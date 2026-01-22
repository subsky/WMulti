#pragma once

#include "SharedDefines.h"

#include "DB2Store.h"
#include "DBCStore.h"
#include <map>
#include <unordered_map>
#include <list>
#include "DB2Structure.h"
#include "Spell.h"

using namespace std;

struct _SpellPowerEntry : public SpellPowerEntry
{
	_SpellPowerEntry *next;
	_SpellPowerEntry() : next(0) {};
	_SpellPowerEntry(SpellPowerEntry *power, _SpellPowerEntry *n) : SpellPowerEntry(*power), next(n) {};
};
typedef std::map<uint32, TransportAnimationEntry const*> TransportPathContainer;
typedef std::map<uint32, TransportRotationEntry const*> TransportPathRotationContainer;

struct TC_GAME_API TransportAnimation
{
	TransportAnimation() : TotalTime(0) { }

	TransportPathContainer Path;
	TransportPathRotationContainer Rotations;
	uint32 TotalTime;

	TransportAnimationEntry const* GetAnimNode(uint32& time) const;
	TransportRotationEntry const* GetAnimRotation(uint32 time) const;
};

typedef std::map<uint32, TransportAnimation> TransportAnimationContainer;

using TaxiPathNodeList = std::vector<TaxiPathNodeEntry const*>;
using TaxiPathNodesByPath = std::vector<TaxiPathNodeList>;

class DBStore
{
public:
	~DBStore();

	void Initialize(LPCTSTR path, LPCTSTR local);
	LFGDungeonsEntry const* GetLFGDungeon(LPCTSTR name, Difficulty difficulty);
	LFGDungeonsEntry const* GetLFGDungeon(uint32 id);
	float GetCurveValueAt(uint32 curveId, float x) const;

	bool IsDungeon(uint32 mapId) const
	{
		MapEntry const* pentry = m_dbMap.LookupEntry(mapId);
		if (pentry)
			return pentry->IsDungeon();
		return false;
	};
	std::vector<ItemBonusEntry const*> const* GetItemBonusList(uint32 bonusListId) const
	{
		auto itr = m_ItemBonusList.find(bonusListId);
		if (itr != m_ItemBonusList.end())
			return &itr->second;

		return nullptr;
	}
	DB2Storage<ItemSparseEntry>                     m_ItemSparseStore;
	DB2Storage<ItemEntry>                           m_ItemStore;
	DB2Storage<ItemEffectEntry>                     m_ItemEffectStore;
	std::map<uint32, std::list<ItemEffectEntry*>> m_ItemEffects;
	DB2Storage<SpellEquippedItemsEntry>             m_SpellEquippedItemsStore;
	std::map<uint32, SpellEquippedItemsEntry*> m_SpellEquippedItems;
	DB2Storage<RandPropPointsEntry>                 m_RandomPropertiesPointsStore;
	DB2Storage<SpellItemEnchantmentEntry>           m_SpellItemEnchantmentStore;
	DB2Storage<ItemBonusEntry>                      m_ItemBonusStore;
	std::unordered_map<uint32 /*bonusListId*/, std::vector<ItemBonusEntry const*>> m_ItemBonusList;
	DB2Storage<ItemDamageOneHandEntry>              m_ItemDamageOneHandStore;
	DB2Storage<ItemDamageOneHandCasterEntry>        m_ItemDamageOneHandCasterStore;
	DB2Storage<ItemDamageTwoHandEntry>              m_ItemDamageTwoHandStore;
	DB2Storage<ItemDamageTwoHandCasterEntry>        m_ItemDamageTwoHandCasterStore;
	DB2Storage<ItemArmorQualityEntry>               m_ItemArmorQualityStore;
	DB2Storage<ItemArmorShieldEntry>                m_ItemArmorShieldStore;
	DB2Storage<ItemArmorTotalEntry>                 m_ItemArmorTotalStore;
	DB2Storage<ArmorLocationEntry>                  m_ArmorLocationStore;
	DB2Storage<ScalingStatDistributionEntry>        m_ScalingStatDistributionStore;
	DB2Storage<ItemRandomPropertiesEntry>           m_ItemRandomPropertiesStore;
	DB2Storage<ItemRandomSuffixEntry>               m_ItemRandomSuffixStore;


	//spell
	DB2Storage<SpellNameEntry>                      m_SpellNameStore;
	DB2Storage<SpellEntry>                          m_SpellStore;
	DB2Storage<ChrSpecializationEntry>              m_ChrSpecializationStore;
	ChrSpecializationEntry const* m_ChrSpecializationByIndexArray[MAX_CLASSES][MAX_SPECIALIZATIONS];
	_SpellEntry* m_spells;

	std::map<CString, _SpellEntry*> m_createItemSpells;

	DB2Storage<SpellMiscEntry>                      m_SpellMiscStore;
	DB2Storage<SpellXSpellVisualEntry>              m_SpellXSpellVisualStore;
	std::unordered_map<uint32, SpellVisualMap> m_visualsBySpell;
	DB2Storage<SpellCastingRequirementsEntry>       m_SpellRequirementStore;
	DB2Storage<SpellReagentsEntry>                  m_SpellReagentsStore;
	std::map<uint32, const SpellReagentsEntry*> m_spellReagents;
	//DB2Storage<SpellRuneCostEntry> m_SpellRuneCostStore;
	//object
	std::unordered_map<uint32, FactionTemplateEntry*> m_factiontemplates;
	DB2Storage<FactionTemplateEntry>                m_faction;
	DB2Storage<AreaTriggerEntry>                    m_areatrigger;
	std::map<uint32, std::list<AreaTriggerEntry*>> m_areatriggers;
	//looking for group
	DB2Storage<LFGDungeonsEntry>                    m_LFGDungeonStore;
	DB2Storage<DungeonEncounterEntry>               m_DungeonEncounterStore;
	//map	
	DB2Storage<AreaTableEntry>                      m_dbArea;
	DB2Storage<MapEntry>                            m_dbMap;
	DB2Storage<WMOAreaTableEntry>                   m_dbWMOArea;
	DB2Storage<LiquidTypeEntry>                     m_dbLiquidType;
	std::map<WMOAreaTableTripple, WMOAreaTableEntry*> m_WMOAreaInfo;
	//misc
	DB2Storage<DifficultyEntry>                     m_DifficultyStore;
	DB2Storage<QuestV2Entry>						m_QuestV2Store;
	DB2Storage<LockEntry>                           m_LockStore;
	DB2Storage<TransportAnimationEntry>             m_TransportAnimationStore;
	TransportAnimationContainer m_transportAnimations;
	DB2Storage<TaxiNodesEntry>                      m_TaxiNodesStore;

	DB2Storage<SkillLineEntry>                      m_SkillLineStore;
	DB2Storage<SkillLineAbilityEntry>               m_SkillLineAbilityStore;
	std::map<uint32, const SkillLineAbilityEntry*>	m_SkillLineAbilities;

	DB2Storage<CreatureDisplayInfoEntry>            m_CreatureDisplayInfoStore;
	DB2Storage<CreatureModelDataEntry>              m_CreatureModelDataStore;

	DB2Storage<CurveEntry>                          sCurveStore;
	DB2Storage<CurvePointEntry>                     sCurvePointStore;

	DB2Storage<TaxiPathEntry>                       sTaxiPathStore;
	DB2Storage<TaxiPathNodeEntry>                   sTaxiPathNodeStore;


	std::unordered_map<uint32 /*curveID*/, std::vector<CurvePointEntry const*>> _curvePoints;

	map<uint32,AreaTableEntry *> m_AreaEntryByMapID;
	map<uint32,AreaTableEntry *> m_AreaEntryByAreaFlag;
	uint32 m_PowersByClass[MAX_CLASSES][MAX_POWERS];
	vector<_SpellPowerEntry > m_spellPowerStore;
	vector<_SpellPowerEntry *> m_spellPowerMap;

	TaxiPathNodesByPath sTaxiPathNodesByPath;
	static DBStore g_instance;

private:
	DBStore();

};

