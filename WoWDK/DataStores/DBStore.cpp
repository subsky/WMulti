#include "../stdafx.h"
#include "DBStore.h"
#include "DB2LoadInfo.h"
#include "DBCEnums.h"
#include <vector>
#include <list>
#include <bitset>
#include <system_error>
#include <boost/filesystem/operations.hpp>
#include "MPQ.h"

LPCTSTR localeNames[TOTAL_LOCALES] =
{
  _T("enUS"),
  _T("koKR"),
  _T("frFR"),
  _T("deDE"),
  _T("zhCN"),
  _T("zhTW"),
  _T("esES"),
  _T("esMX"),
  _T("ruRU"),
  _T("none"),
  _T("ptBR"),
  _T("itIT")
};

LocaleConstant GetLocaleByName(tstring const& name)
{
	for (uint32 i = 0; i < TOTAL_LOCALES; ++i)
		if (name == localeNames[i])
			return LocaleConstant(i);

	return TOTAL_LOCALES;
}

typedef std::map<uint32 /*hash*/, DB2StorageBase*> StorageMap;

template<typename T>
constexpr std::size_t GetCppRecordSize(DB2Storage<T> const&) { return sizeof(T); }

void LoadDB2(CMPQ &mpq, std::bitset<TOTAL_LOCALES>& availableDb2Locales, StorageMap& stores, DB2StorageBase* storage,
	LocaleConstant defaultLocale, std::size_t cppRecordSize)
{
	// validate structure
	DB2LoadInfo const* loadInfo = storage->GetLoadInfo();
	{
		std::string clientMetaString, ourMetaString;
		for (std::size_t i = 0; i < loadInfo->Meta->FieldCount; ++i)
			for (std::size_t j = 0; j < loadInfo->Meta->Fields[i].ArraySize; ++j)
				clientMetaString += loadInfo->Meta->Fields[i].Type;

		for (std::size_t i = loadInfo->Meta->HasIndexFieldInData() ? 0 : 1; i < loadInfo->FieldCount; ++i)
			ourMetaString += loadInfo->Fields[i].Type;

		ASSERT(clientMetaString == ourMetaString,
			"%s C++ structure fields %s do not match generated types from the client %s",
			storage->GetFileName().c_str(), ourMetaString.c_str(), clientMetaString.c_str());

		// compatibility format and C++ structure sizes
		ASSERT(loadInfo->Meta->GetRecordSize() == cppRecordSize,
			"Size of '%s' set by format string (%u) not equal size of C++ structure (" SZFMTD ").",
			storage->GetFileName().c_str(), loadInfo->Meta->GetRecordSize(), cppRecordSize);
	}
	try
	{
		storage->Load(&mpq, _T(""), defaultLocale);
	}
	catch (std::system_error const& e)
	{
			throw;
	}
	catch (std::exception const& e)
	{
		throw;
		return;
	}

	for (LocaleConstant i = LOCALE_enUS; i < TOTAL_LOCALES; i = LocaleConstant(i + 1))
	{
		if (defaultLocale == i || !availableDb2Locales[i])
			continue;

		try
		{
			storage->LoadStringsFrom(&mpq, (localeNames[i] + '/'), i);
		}
		catch (std::system_error const& e)
		{
			if (e.code() != std::errc::no_such_file_or_directory)
				throw;

			// locale db2 files are optional, do not error if nothing is found
		}
		catch (std::exception const& e)
		{
		}
	}

	for (LocaleConstant i = LOCALE_koKR; i < TOTAL_LOCALES; i = LocaleConstant(i + 1))
		if (availableDb2Locales[i])
			storage->LoadStringsFromDB(i);

	stores[storage->GetTableHash()] = storage;
}



DBStore DBStore::g_instance;

DBStore::DBStore() : 
	m_ItemSparseStore(_T("ItemSparse.db2"), ItemSparseLoadInfo::Instance()),
	m_ItemStore(_T("Item.db2"), ItemLoadInfo::Instance()),
	m_ItemEffectStore(_T("ItemEffect.db2"), ItemEffectLoadInfo::Instance()),
	m_ItemBonusStore(_T("ItemBonus.db2"), ItemBonusLoadInfo::Instance()),
	m_SpellEquippedItemsStore(_T("SpellEquippedItems.db2"), SpellEquippedItemsLoadInfo::Instance()),
	m_RandomPropertiesPointsStore(_T("RandPropPoints.db2"), RandPropPointsLoadInfo::Instance()),
	m_SpellItemEnchantmentStore(_T("SpellItemEnchantment.db2"), SpellItemEnchantmentLoadInfo::Instance()),
	m_ItemDamageOneHandStore(_T("ItemDamageOneHand.db2"), ItemDamageOneHandLoadInfo::Instance()),
	m_ItemDamageOneHandCasterStore(_T("ItemDamageOneHandCaster.db2"), ItemDamageOneHandCasterLoadInfo::Instance()),
	m_ItemDamageTwoHandStore(_T("ItemDamageTwoHand.db2"), ItemDamageTwoHandLoadInfo::Instance()),
	m_ItemDamageTwoHandCasterStore(_T("ItemDamageTwoHandCaster.db2"), ItemDamageTwoHandCasterLoadInfo::Instance()),
	m_ItemArmorQualityStore(_T("ItemArmorQuality.db2"), ItemArmorQualityLoadInfo::Instance()),
	m_ItemArmorShieldStore(_T("ItemArmorShield.db2"), ItemArmorShieldLoadInfo::Instance()),
	m_ItemArmorTotalStore(_T("ItemArmorTotal.db2"), ItemArmorTotalLoadInfo::Instance()),
	m_ArmorLocationStore(_T("ArmorLocation.db2"), ArmorLocationLoadInfo::Instance()),
	m_ScalingStatDistributionStore(_T("ScalingStatDistribution.db2"), ScalingStatDistributionLoadInfo::Instance()),
	m_ItemRandomPropertiesStore(_T("ItemRandomProperties.db2"), ItemRandomPropertiesLoadInfo::Instance()),
	m_ItemRandomSuffixStore(_T("ItemRandomSuffix.db2"), ItemRandomSuffixLoadInfo::Instance()),
	m_ChrSpecializationStore(_T("ChrSpecialization.db2"), ChrSpecializationLoadInfo::Instance()),
	m_SpellNameStore(_T("SpellName.db2"), SpellNameLoadInfo::Instance()),
	m_SpellStore(_T("Spell.db2"), SpellLoadInfo::Instance()),
	m_SpellMiscStore(_T("SpellMisc.db2"), SpellMiscLoadInfo::Instance()),
	m_SpellXSpellVisualStore(_T("SpellXSpellVisual.db2"), SpellXSpellVisualLoadInfo::Instance()),
	m_SpellRequirementStore(_T("SpellCastingRequirements.db2"), SpellCastingRequirementsLoadInfo::Instance()),
	m_SpellReagentsStore(_T("SpellReagents.db2"), SpellReagentsLoadInfo::Instance()),
	m_dbArea(_T("AreaTable.db2"), AreaTableLoadInfo::Instance()),
	m_dbMap(_T("Map.db2"), MapLoadInfo::Instance()),
	m_dbWMOArea(_T("WMOAreaTable.db2"), WMOAreaTableLoadInfo::Instance()),
	m_dbLiquidType(_T("LiquidType.db2"), LiquidTypeLoadInfo::Instance()),
	m_faction(_T("FactionTemplate.db2"), FactionTemplateLoadInfo::Instance()),
	m_areatrigger(_T("AreaTrigger.db2"), AreaTriggerLoadInfo::Instance()),
	m_LFGDungeonStore(_T("LFGDungeons.db2"), LFGDungeonsLoadInfo::Instance()),
	m_DungeonEncounterStore(_T("DungeonEncounter.db2"), DungeonEncounterLoadInfo::Instance()),
	m_DifficultyStore(_T("Difficulty.db2"), DifficultyLoadInfo::Instance()),
	m_QuestV2Store(_T("QuestV2.db2"), QuestV2LoadInfo::Instance()),
	m_LockStore(_T("Lock.db2"), LockLoadInfo::Instance()),
	m_TransportAnimationStore(_T("TransportAnimation.db2"), TransportAnimationLoadInfo::Instance()),
	m_TaxiNodesStore(_T("TaxiNodes.db2"), TaxiNodesLoadInfo::Instance()),
	m_SkillLineStore(_T("SkillLine.db2"), SkillLineLoadInfo::Instance()),
	m_SkillLineAbilityStore(_T("SkillLineAbility.db2"), SkillLineAbilityLoadInfo::Instance()),
	m_CreatureDisplayInfoStore(_T("CreatureDisplayInfo.db2"), CreatureDisplayInfoLoadInfo::Instance()),
	m_CreatureModelDataStore(_T("CreatureModelData.db2"), CreatureModelDataLoadInfo::Instance()),
	sCurveStore(_T("Curve.db2"), CurveLoadInfo::Instance()),
	sCurvePointStore(_T("CurvePoint.db2"), CurvePointLoadInfo::Instance()),
	sTaxiPathStore(_T("TaxiPath.db2"), TaxiPathLoadInfo::Instance()),
	sTaxiPathNodeStore(_T("TaxiPathNode.db2"), TaxiPathNodeLoadInfo::Instance())
{
	m_spells = NULL;
}

#define LOAD_DB2(store) LoadDB2(mpq, availableDb2Locales, _stores, &store, defaultLocale, GetCppRecordSize(store))

void DBStore::Initialize(LPCTSTR path, LPCTSTR locale)
{
	CMPQ mpq;
	tstring datapath = path;
	datapath += _T("/data");
	mpq.Open(datapath.c_str());
	//mpq.EnumFiles();

	std::bitset<TOTAL_LOCALES> availableDb2Locales;
	LocaleConstant l = GetLocaleByName(locale);
	if (IsValidLocale(l))
		availableDb2Locales[l] = true;


	std::vector<std::string> loadErrors;
	StorageMap _stores;
	LocaleConstant defaultLocale = LOCALE_enUS;

	LOAD_DB2(m_ItemStore);
	LOAD_DB2(m_ItemSparseStore);
	LOAD_DB2(m_ItemEffectStore);
    for (uint32 effectId = 0; effectId < m_ItemEffectStore.GetNumRows(); ++effectId)
    {
        ItemEffectEntry * effectEntry = (ItemEffectEntry *)m_ItemEffectStore.LookupEntry(effectId);
        if (!effectEntry)
            continue;
		m_ItemEffects[effectEntry->ParentItemID].push_back(effectEntry);
    }
	LOAD_DB2(m_ItemBonusStore);
	for (ItemBonusEntry const* bonus : m_ItemBonusStore)
		m_ItemBonusList[bonus->ID].push_back(bonus);

	LOAD_DB2(m_SpellEquippedItemsStore);
	for (uint32 i = 0; i < m_SpellEquippedItemsStore.GetNumRows(); ++i)
	{
		if (SpellEquippedItemsEntry* entry = (SpellEquippedItemsEntry*)m_SpellEquippedItemsStore.LookupEntry(i))
			m_SpellEquippedItems[entry->SpellID] = entry;
	}
	LOAD_DB2(m_RandomPropertiesPointsStore);
	LOAD_DB2(m_SpellItemEnchantmentStore);
	LOAD_DB2(m_ItemDamageOneHandStore);
	LOAD_DB2(m_ItemDamageOneHandCasterStore);
	LOAD_DB2(m_ItemDamageTwoHandStore);
	LOAD_DB2(m_ItemDamageTwoHandCasterStore);
	LOAD_DB2(m_ItemArmorQualityStore);
	LOAD_DB2(m_ItemArmorShieldStore);
	LOAD_DB2(m_ItemArmorTotalStore);
	LOAD_DB2(m_ArmorLocationStore);
	LOAD_DB2(m_ScalingStatDistributionStore);
	LOAD_DB2(m_ItemRandomPropertiesStore);
	LOAD_DB2(m_ItemRandomSuffixStore);

	//object
	LOAD_DB2(m_faction);
    for (uint32 i = 0; i < m_faction.GetNumRows(); ++i)
	{
        if (FactionTemplateEntry * entry = (FactionTemplateEntry *)m_faction.LookupEntry(i))
			m_factiontemplates[entry->ID] = entry;
	}
	LOAD_DB2(m_areatrigger);
    for (uint32 i = 0; i < m_areatrigger.GetNumRows(); ++i)
	{
        if (AreaTriggerEntry * entry = (AreaTriggerEntry *)m_areatrigger.LookupEntry(i))
			m_areatriggers[entry->ContinentID].push_back(entry);
	}

	//map
	LOAD_DB2(m_dbArea);
	LOAD_DB2(m_dbMap);
	LOAD_DB2(m_dbWMOArea);
	LOAD_DB2(m_dbLiquidType);
	for (uint32 i = 0; i < m_dbWMOArea.GetNumRows(); ++i)
	{
        if (WMOAreaTableEntry * entry = (WMOAreaTableEntry *)m_dbWMOArea.LookupEntry(i))
			m_WMOAreaInfo[WMOAreaTableTripple(entry->WMOID, entry->NameSetID, entry->WMOGroupID)] = entry;
    }
	for (uint32 i = 0; i < m_dbArea.GetNumRows(); ++i)
	{
        if (AreaTableEntry * entry = (AreaTableEntry *)m_dbArea.LookupEntry(i))
		{
			//g_AreaEntryByAreaID[entry->ID] = entry;
			m_AreaEntryByMapID[entry->ContinentID] = entry;
			m_AreaEntryByAreaFlag[entry->AreaBit] = entry;
		}
    }
	LOAD_DB2(m_DungeonEncounterStore);
	LOAD_DB2(m_LFGDungeonStore);
	LOAD_DB2(m_DifficultyStore);
	//spell
	LOAD_DB2(m_ChrSpecializationStore);
	LOAD_DB2(m_SpellMiscStore);
	std::map<uint32, const SpellMiscEntry*> miscEntries;
	for (uint32 i = 0; i < m_SpellMiscStore.GetNumRows(); ++i)
	{
		SpellMiscEntry const* misc = m_SpellMiscStore.LookupEntry(i);
		if (misc)
			miscEntries[misc->SpellID] = misc;
	}

	LOAD_DB2(m_SpellRequirementStore);
	std::map<uint32, const SpellCastingRequirementsEntry*> reqEntries;
	for (uint32 i = 0; i < m_SpellRequirementStore.GetNumRows(); ++i)
	{
		SpellCastingRequirementsEntry const* req = m_SpellRequirementStore.LookupEntry(i);
		if (req)
			reqEntries[req->SpellID] = req;
	}
	LOAD_DB2(m_SpellNameStore);
	LOAD_DB2(m_SpellStore);
	LOAD_DB2(m_SpellReagentsStore);
	for (uint32 i = 0; i < m_SpellReagentsStore.GetNumRows(); ++i)
	{
		SpellReagentsEntry const* entry = m_SpellReagentsStore.LookupEntry(i);
		if (entry)
			m_spellReagents[entry->SpellID] = entry;
	}

	DB2Storage<SpellPowerEntry>     spellPowerStore(_T("SpellPower.db2"), SpellPowerLoadInfo::Instance());
	LOAD_DB2(spellPowerStore);
	LOAD_DB2(m_SpellXSpellVisualStore);
	for (uint32 i = 0; i < m_SpellXSpellVisualStore.GetNumRows(); ++i)
	{
		SpellXSpellVisualEntry const* visual = m_SpellXSpellVisualStore.LookupEntry(i);
		if (visual)
			m_visualsBySpell[visual->SpellID][visual->DifficultyID].push_back(visual);
	}
	m_spellPowerMap.resize(m_SpellNameStore.GetNumRows());
	m_spellPowerStore.resize(spellPowerStore.GetNumRows());
	for (uint32 i = 0; i < spellPowerStore.GetNumRows(); ++i)
	if (SpellPowerEntry * power = (SpellPowerEntry *)spellPowerStore.LookupEntry(i))
	{
		m_spellPowerStore[i] = _SpellPowerEntry(power, m_spellPowerMap[power->SpellID]);
		m_spellPowerMap[power->SpellID] = &m_spellPowerStore[i];
	}
	DB2Storage<SpellCastTimesEntry>                 sSpellCastTimesStore(_T("SpellCastTimes.db2"), SpellCastTimesLoadInfo::Instance());
	LOAD_DB2(sSpellCastTimesStore);
	DB2Storage<SpellCooldownsEntry>                 spellcooldownfile(_T("SpellCooldowns.db2"), SpellCooldownsLoadInfo::Instance());
	LOAD_DB2(spellcooldownfile);
	std::map<uint32, const SpellCooldownsEntry*> cdEntries;
	for (uint32 i = 0; i < spellcooldownfile.GetNumRows(); ++i)
	{
		SpellCooldownsEntry const* cd = spellcooldownfile.LookupEntry(i);
		if (cd)
			cdEntries[cd->SpellID] = cd;
	}
	DB2Storage<SpellCategoryEntry>                  spellCategoryStore(_T("SpellCategory.db2"), SpellCategoryLoadInfo::Instance());
	LOAD_DB2(spellCategoryStore);
	DB2Storage<SpellCategoriesEntry>                spellCategoriesStore(_T("SpellCategories.db2"), SpellCategoriesLoadInfo::Instance());
	LOAD_DB2(spellCategoriesStore);
	std::map<uint32, const SpellCategoriesEntry*> categoriesEntries;
	for (uint32 i = 0; i < spellCategoriesStore.GetNumRows(); ++i)
	{
		SpellCategoriesEntry const* cd = spellCategoriesStore.LookupEntry(i);
		if (cd)
			categoriesEntries[cd->SpellID] = cd;
	}
	DB2Storage<SpellEffectEntry>                    spelleffectfile(_T("SpellEffect.db2"), SpellEffectLoadInfo::Instance());
	LOAD_DB2(spelleffectfile);
	vector<list<SpellEffectEntry const*>> spellEffectMap(m_SpellNameStore.GetNumRows());
	DB2Storage<SpellRadiusEntry>                    spellradius(_T("SpellRadius.db2"), SpellRadiusLoadInfo::Instance());
	LOAD_DB2(spellradius);
	DB2Storage<SpellRangeEntry>                     spellrange(_T("SpellRange.db2"), SpellRangeLoadInfo::Instance());
	LOAD_DB2(spellrange);
	DB2Storage<SpellClassOptionsEntry>              sSpellClassOptionsStore(_T("SpellClassOptions.db2"), SpellClassOptionsLoadInfo::Instance());
	LOAD_DB2(sSpellClassOptionsStore);
	std::map<uint32, const SpellClassOptionsEntry*> classEntries;
	for (uint32 i = 0; i < sSpellClassOptionsStore.GetNumRows(); ++i)
	{
		SpellClassOptionsEntry const* cd = sSpellClassOptionsStore.LookupEntry(i);
		if (cd)
			classEntries[cd->SpellID] = cd;
	}

    for (uint32 i = 0; i < spelleffectfile.GetNumRows(); ++i)
	{
        if (SpellEffectEntry const* entry = spelleffectfile.LookupEntry(i))
		{
			spellEffectMap[entry->SpellID].push_back(entry);
		}
	}

	m_spells = new _SpellEntry[m_SpellNameStore.GetNumRows()];
	memset(m_spells, 0, sizeof(_SpellEntry) * m_SpellNameStore.GetNumRows());
    for (uint32 i = 0; i < m_SpellNameStore.GetNumRows(); ++i)
	{
        if (SpellNameEntry const* pentry = m_SpellNameStore.LookupEntry(i))
		{
			_SpellEntry &entry = m_spells[pentry->ID];
			entry.spell_entry = pentry;
			unordered_map<uint32, SpellVisualMap>::iterator visual = m_visualsBySpell.find(pentry->ID);
			if (visual != m_visualsBySpell.end())
				entry.visual = &(visual->second);
			const SpellMiscEntry *miscEntry = miscEntries[pentry->ID];
			if (miscEntry)
			{
				entry.RangeIndex = miscEntry->RangeIndex;
				entry.Attributes = miscEntry->Attributes[0];
				entry.Attributes1 = miscEntry->Attributes[1];
				if (SpellCastTimesEntry const *castTime = sSpellCastTimesStore.LookupEntry(miscEntry->CastingTimeIndex))
					entry.SpellCastTime = castTime->Base;
			}
			const SpellCastingRequirementsEntry *requirementEntry = reqEntries[pentry->ID];
			if (requirementEntry)
			{
				entry.FacingCasterFlags = requirementEntry->FacingCasterFlags;
				entry.RequiresSpellFocus = requirementEntry->RequiresSpellFocus;
			}
			SpellEffectEntry const* spellEffect = NULL;
			int effectIndex = 0;
			bool createItem = false;
			for (list<SpellEffectEntry const*>::iterator j = spellEffectMap[entry.spell_entry->ID].begin(); j != spellEffectMap[entry.spell_entry->ID].end(); j++)
			{
				//ASSERT(effectIndex < 3);
				if (effectIndex > 2)
					break;
				spellEffect = *j;
				entry.EffectTriggerSpell[effectIndex] = spellEffect->EffectTriggerSpell;
				entry.Effect[effectIndex] = spellEffect->Effect;
				entry.EffectRadiusMaxIndex[effectIndex] = spellEffect->EffectRadiusIndex[0];
				entry.EffectMiscValue[effectIndex] = spellEffect->EffectMiscValue[0];
				entry.EffectAura[effectIndex] = spellEffect->EffectAura;
				entry.EffectBasePoints[effectIndex] = spellEffect->EffectBasePoints;
				entry.ImplicitTarget[effectIndex] = spellEffect->ImplicitTarget[0];
				if (spellEffect->Effect == SPELL_EFFECT_CREATE_ITEM)
					createItem = true;
				effectIndex++;
			}
			if (SpellCooldownsEntry const* spellCooldown = cdEntries[pentry->ID])
			{
				entry.RecoveryTime = spellCooldown->RecoveryTime;
				entry.CategoryRecoveryTime = spellCooldown->CategoryRecoveryTime;
				entry.StartRecoveryTime = spellCooldown->StartRecoveryTime;
			}
			if (SpellCategoriesEntry const* spellCategories = categoriesEntries[pentry->ID])
			{
				entry.Category = spellCategories->Category;
				if (entry.RecoveryTime == 0 && spellCategories->ChargeCategory)
				{
					if (SpellCategoryEntry const* spellCategory = spellCategoryStore.LookupEntry(spellCategories->ChargeCategory))
						entry.RecoveryTime = spellCategory->ChargeRecoveryTime;
				}
				if (entry.CategoryRecoveryTime == 0 && spellCategories->Category)
				{
					if (SpellCategoryEntry const* spellCategory = spellCategoryStore.LookupEntry(spellCategories->Category))
						entry.CategoryRecoveryTime = spellCategory->ChargeRecoveryTime;
				}
			}
			SpellRadiusEntry const* radius = NULL;
	        if (radius = spellradius.LookupEntry(entry.EffectRadiusMaxIndex[0]))
				entry.RadiusMax = radius->RadiusMax;
			//0 radius, 1 max radius
			else if (spellEffect != NULL && (radius = spellradius.LookupEntry(spellEffect->EffectRadiusIndex[1])))
				entry.RadiusMax = radius->RadiusMax;
			if (SpellRangeEntry const* range = spellrange.LookupEntry(entry.RangeIndex))
				//positive ? 1 : 0
				entry.MaxRangeHostile = range->RangeMax[0];
			if (SpellClassOptionsEntry const* options = classEntries[pentry->ID])
			{
				entry.SpellFamilyName = options->SpellClassSet;
				entry.SpellFamilyFlags = *(flag128 *)&options->SpellClassMask;
			}
			//if (pentry->RuneCostID)
			//	entry.rune_cost = m_SpellRuneCostStore.LookupEntry(pentry->RuneCostID);
#ifdef UNICODE
			assert(MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)pentry->Name.Str[0], -1, entry.strDisplayName, sizeof(entry.strDisplayName)) != 0);
#else
			strcpy(entry.strDisplayName, pentry->Name->Str[0]);
#endif
			strcpy(entry.strSpellName, pentry->Name.Str[0]);

			if (createItem)
				m_createItemSpells[entry.strDisplayName] = &entry;
		}
	}
	DB2Storage<ChrClassesXPowerTypesEntry>          sChrPowerTypesStore(_T("ChrClassesXPowerTypes.db2"), ChrClassesXPowerTypesLoadInfo::Instance());
	LOAD_DB2(sChrPowerTypesStore);
	//powers
	for (uint32 i = 0; i < MAX_CLASSES; ++i)
	for (uint32 j = 0; j < MAX_POWERS; ++j)
		m_PowersByClass[i][j] = MAX_POWERS;
    for (uint32 i = 0; i < sChrPowerTypesStore.GetNumRows(); ++i)
    {
        if (ChrClassesXPowerTypesEntry const* power = sChrPowerTypesStore.LookupEntry(i))
        {
            uint32 index = 0;
            for (uint32 j = 0; j < MAX_POWERS; ++j)
                if (m_PowersByClass[power->ClassID][j] != MAX_POWERS)
                    ++index;

            m_PowersByClass[power->ClassID][power->PowerType] = index;
        }
    }

	LOAD_DB2(m_QuestV2Store);
	LOAD_DB2(m_LockStore);
	LOAD_DB2(m_TransportAnimationStore);
	for (TransportAnimationEntry const* anim : m_TransportAnimationStore)
	{
		TransportAnimation& animNode = m_transportAnimations[anim->TransportID];
		if (animNode.TotalTime < anim->TimeIndex)
			animNode.TotalTime = anim->TimeIndex;

		animNode.Path[anim->TimeIndex] = anim;
	}
	LOAD_DB2(m_TaxiNodesStore);
	LOAD_DB2(m_SkillLineStore);
	LOAD_DB2(m_SkillLineAbilityStore);
	for (SkillLineAbilityEntry const* entry : m_SkillLineAbilityStore)
		m_SkillLineAbilities[entry->Spell] = entry;
	LOAD_DB2(m_CreatureDisplayInfoStore);
	LOAD_DB2(m_CreatureModelDataStore);


	LOAD_DB2(sCurveStore);
	LOAD_DB2(sCurvePointStore);
	for (CurvePointEntry const* curvePoint : sCurvePointStore)
		if (sCurveStore.LookupEntry(curvePoint->CurveID))
			_curvePoints[curvePoint->CurveID].push_back(curvePoint);

	LOAD_DB2(sTaxiPathStore);
	LOAD_DB2(sTaxiPathNodeStore);
	// Calculate path nodes count
	std::vector<uint32> pathLength;
	uint32 pathCount = sTaxiPathStore.GetNumRows();
	pathLength.resize(pathCount);                           // 0 and some other indexes not used
	for (TaxiPathNodeEntry const* entry : sTaxiPathNodeStore)
		if (pathLength[entry->PathID] < entry->NodeIndex + 1u)
			pathLength[entry->PathID] = entry->NodeIndex + 1u;

	// Set path length
	sTaxiPathNodesByPath.resize(pathCount);                 // 0 and some other indexes not used
	for (uint32 i = 0; i < sTaxiPathNodesByPath.size(); ++i)
		sTaxiPathNodesByPath[i].resize(pathLength[i]);

	// fill data
	for (TaxiPathNodeEntry const* entry : sTaxiPathNodeStore)
		sTaxiPathNodesByPath[entry->PathID][entry->NodeIndex] = entry;



	//_SpellEntry *entry = &m_spells[0x04f2f];//judgment
	//SpellRangeEntry const* range = spellrange.LookupEntry(entry->RangeIndex);
	//SpellRadiusEntry const* radius = spellradius.LookupEntry(entry->spell_name->ID);
	//SpellCooldownsEntry const* spellCooldown = spellcooldownfile.LookupEntry(entry->spell_name->CooldownsID);
	//SpellEntry *entry = &g_spells[0x06369];//ÉÁµç¼ý
	//SpellEntry *entry2 = &g_spells[0x06318];//Í´
	//SpellEntry *entry2 = &g_spells[0x0999];//Õ½¶·×ËÌ¬
	//SpellEntry *entry2 = &g_spells[0x2086];//¹í»ê
	//SpellEntry *entry2 = &g_spells[0x1B56];//Âåµ¤Â×µÄ»ØÏì
	//_SpellEntry &entry1 = m_spells[0x04EF9];
	/*_SpellEntry &entry2 = m_spells[0x01A3A4];
	SpellCooldownsEntry const* spellCooldown = spellcooldownfile.LookupEntry(entry2.spell_name->CooldownsID);
	SpellCategoriesEntry const* spellCategories = spellCategoriesStore.LookupEntry(entry2.spell_name->CategoriesID);
	SpellCategoryEntry const* spellCategory = spellCategoryStore.LookupEntry(spellCategories->ChargeCategory);*/

}	

DBStore::~DBStore()
{
	if (m_spells)
		delete [] m_spells;
}

LFGDungeonsEntry const* DBStore::GetLFGDungeon(LPCTSTR name, Difficulty difficulty)
{
 	//char buf[0x200] = {0};
	//WideCharToMultiByte(CP_UTF8, 0, name, -1, buf, sizeof(buf) - 1, NULL, NULL);
    for (uint32 i = 0; i < m_LFGDungeonStore.GetNumRows(); ++i)
    {
        LFGDungeonsEntry const* dungeon = m_LFGDungeonStore.LookupEntry(i);
        if (!dungeon || dungeon->MapID == -1)
            continue;

		//if (strcmp(buf, dungeon->Name_lang) == 0 && Difficulty(dungeon->DifficultyID) == difficulty)
#ifdef UNICODE
		CHAR data[0x40] = { 0 };
		WideCharToMultiByte(CP_UTF8, 0, name, -1, data, sizeof(data) - 1, NULL, NULL);
		if (/*dungeon->Name && */dungeon->Name.Str[LOCALE_enUS] && strcmp(data, dungeon->Name.Str[LOCALE_enUS]) == 0 && Difficulty(dungeon->DifficultyID) == difficulty)
#else
		if (/*dungeon->Name && */dungeon->Name->Str[LOCALE_enUS] && strcmp(name, dungeon->Name->Str[LOCALE_enUS]) == 0 && Difficulty(dungeon->DifficultyID) == difficulty)
#endif
			return dungeon;
    }

    return NULL;
}

LFGDungeonsEntry const* DBStore::GetLFGDungeon(uint32 id)
{
	uint32 ID = id & 0x00FFFFFF;
	uint32 type = id >> 24;
    for (uint32 i = 0; i < m_LFGDungeonStore.GetNumRows(); ++i)
    {
        LFGDungeonsEntry const* dungeon = m_LFGDungeonStore.LookupEntry(i);
        if (!dungeon || dungeon->MapID == -1)
            continue;

		if (dungeon->ID == ID && dungeon->TypeID == type)
            return dungeon;
    }

    return NULL;
}

enum class CurveInterpolationMode : uint8
{
	Linear = 0,
	Cosine = 1,
	CatmullRom = 2,
	Bezier3 = 3,
	Bezier4 = 4,
	Bezier = 5,
	Constant = 6,
};
static CurveInterpolationMode DetermineCurveType(CurveEntry const* curve, std::vector<CurvePointEntry const*> const& points)
{
	switch (curve->Type)
	{
	case 1:
		return points.size() < 4 ? CurveInterpolationMode::Cosine : CurveInterpolationMode::CatmullRom;
	case 2:
	{
		switch (points.size())
		{
		case 1:
			return CurveInterpolationMode::Constant;
		case 2:
			return CurveInterpolationMode::Linear;
		case 3:
			return CurveInterpolationMode::Bezier3;
		case 4:
			return CurveInterpolationMode::Bezier4;
		default:
			break;
		}
		return CurveInterpolationMode::Bezier;
	}
	case 3:
		return CurveInterpolationMode::Cosine;
	default:
		break;
	}

	return points.size() != 1 ? CurveInterpolationMode::Linear : CurveInterpolationMode::Constant;
}

float DBStore::GetCurveValueAt(uint32 curveId, float x) const
{
	auto itr = _curvePoints.find(curveId);
	if (itr == _curvePoints.end())
		return 0.0f;

	CurveEntry const* curve = sCurveStore.AssertEntry(curveId);
	std::vector<CurvePointEntry const*> const& points = itr->second;
	if (points.empty())
		return 0.0f;

	switch (DetermineCurveType(curve, points))
	{
	case CurveInterpolationMode::Linear:
	{
		std::size_t pointIndex = 0;
		while (pointIndex < points.size() && points[pointIndex]->Pos[0] <= x)
			++pointIndex;
		if (!pointIndex)
			return points[0]->Pos[1];
		if (pointIndex >= points.size())
			return points.back()->Pos[1];
		float xDiff = points[pointIndex]->Pos[0] - points[pointIndex - 1]->Pos[0];
		if (xDiff == 0.0)
			return points[pointIndex]->Pos[1];
		return (((x - points[pointIndex - 1]->Pos[0]) / xDiff) * (points[pointIndex]->Pos[1] - points[pointIndex - 1]->Pos[1])) + points[pointIndex - 1]->Pos[1];
	}
	case CurveInterpolationMode::Cosine:
	{
		std::size_t pointIndex = 0;
		while (pointIndex < points.size() && points[pointIndex]->Pos[0] <= x)
			++pointIndex;
		if (!pointIndex)
			return points[0]->Pos[1];
		if (pointIndex >= points.size())
			return points.back()->Pos[1];
		float xDiff = points[pointIndex]->Pos[0] - points[pointIndex - 1]->Pos[0];
		if (xDiff == 0.0)
			return points[pointIndex]->Pos[1];
		return ((points[pointIndex]->Pos[1] - points[pointIndex - 1]->Pos[1]) * (1.0f - std::cos((x - points[pointIndex - 1]->Pos[0]) / xDiff * float(M_PI))) * 0.5f) + points[pointIndex - 1]->Pos[1];
	}
	case CurveInterpolationMode::CatmullRom:
	{
		std::size_t pointIndex = 1;
		while (pointIndex < points.size() && points[pointIndex]->Pos[0] <= x)
			++pointIndex;
		if (pointIndex == 1)
			return points[1]->Pos[1];
		if (pointIndex >= points.size() - 1)
			return points[points.size() - 2]->Pos[1];
		float xDiff = points[pointIndex]->Pos[0] - points[pointIndex - 1]->Pos[0];
		if (xDiff == 0.0)
			return points[pointIndex]->Pos[1];

		float mu = (x - points[pointIndex - 1]->Pos[0]) / xDiff;
		float a0 = -0.5f * points[pointIndex - 2]->Pos[1] + 1.5f * points[pointIndex - 1]->Pos[1] - 1.5f * points[pointIndex]->Pos[1] + 0.5f * points[pointIndex + 1]->Pos[1];
		float a1 = points[pointIndex - 2]->Pos[1] - 2.5f * points[pointIndex - 1]->Pos[1] + 2.0f * points[pointIndex]->Pos[1] - 0.5f * points[pointIndex + 1]->Pos[1];
		float a2 = -0.5f * points[pointIndex - 2]->Pos[1] + 0.5f * points[pointIndex]->Pos[1];
		float a3 = points[pointIndex - 1]->Pos[1];

		return a0 * mu * mu * mu + a1 * mu * mu + a2 * mu + a3;
	}
	case CurveInterpolationMode::Bezier3:
	{
		float xDiff = points[2]->Pos[0] - points[0]->Pos[0];
		if (xDiff == 0.0)
			return points[1]->Pos[1];
		float mu = (x - points[0]->Pos[0]) / xDiff;
		return ((1.0f - mu) * (1.0f - mu) * points[0]->Pos[1]) + (1.0f - mu) * 2.0f * mu * points[1]->Pos[1] + mu * mu * points[2]->Pos[1];
	}
	case CurveInterpolationMode::Bezier4:
	{
		float xDiff = points[3]->Pos[0] - points[0]->Pos[0];
		if (xDiff == 0.0)
			return points[1]->Pos[1];
		float mu = (x - points[0]->Pos[0]) / xDiff;
		return (1.0f - mu) * (1.0f - mu) * (1.0f - mu) * points[0]->Pos[1]
			+ 3.0f * mu * (1.0f - mu) * (1.0f - mu) * points[1]->Pos[1]
			+ 3.0f * mu * mu * (1.0f - mu) * points[2]->Pos[1]
			+ mu * mu * mu * points[3]->Pos[1];
	}
	case CurveInterpolationMode::Bezier:
	{
		float xDiff = points.back()->Pos[0] - points[0]->Pos[0];
		if (xDiff == 0.0f)
			return points.back()->Pos[1];

		std::vector<float> tmp(points.size());
		for (std::size_t i = 0; i < points.size(); ++i)
			tmp[i] = points[i]->Pos[1];

		float mu = (x - points[0]->Pos[0]) / xDiff;
		int32 i = int32(points.size()) - 1;
		while (i > 0)
		{
			for (int32 k = 0; k < i; ++k)
			{
				float val = tmp[k] + mu * (tmp[k + 1] - tmp[k]);
				tmp[k] = val;
			}
			--i;
		}
		return tmp[0];
	}
	case CurveInterpolationMode::Constant:
		return points[0]->Pos[1];
	default:
		break;
	}

	return 0.0f;
}

uint32 _SpellEntry::GetSpellXSpellVisualId() const
{
	if (!visual)
		return 0;
	/*DifficultyEntry const* difficultyEntry = DBStore::g_instance.m_DifficultyStore.LookupEntry(difficulty);
	while (difficultyEntry)
	{
		auto itr = visual->find(difficultyEntry->ID);
		if (itr != visual->end())
		{
			for (SpellXSpellVisualEntry const* v : itr->second)
				if (!v->PlayerConditionID)
					return v->ID;
		}
		difficultyEntry = DBStore::g_instance.m_DifficultyStore.LookupEntry(difficultyEntry->FallbackDifficultyID);
	}*/
	auto itr = visual->find(DIFFICULTY_NONE);
	if (itr != visual->end())
		for (SpellXSpellVisualEntry const* v : itr->second)
			if (!v->CasterPlayerConditionID)
				return v->ID;

	return 0;
}
