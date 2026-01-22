#include "stdafx.h"
#include "ItemManager.h"
#include "UpdateFields.h"
#include "Item.h"
#include "Game.h"
#include "DataStores/DB2Store.h"

void CItemManager::Unload()
{
	for (map<uint32, ItemProto *>::iterator i = g_itemprotos.begin(); i != g_itemprotos.end(); i ++)
		delete i->second;
}

void CItemManager::LoadConfig()
{
	TCHAR buf[32000];
	int len = GetPrivateProfileSection(_T("Keep Items"), buf, sizeof(buf), _T("conf\\identify.ini"));
	TCHAR *p1 = buf;
	while(p1 - buf < len && *p1)
	{
		TCHAR *p2 = p1;
		while(*p2 != _T('=') && *p2 != 0) p2 ++;
		if (*p2 == _T('='))
		{
			*p2 = 0;
			p2++;
		}
		int keep = 1;
		if (*p2 == _T('0'))
			keep = 0;
		g_keepitems[CString(p1)] = keep;
			p1 = p2;
		while (*p1 != 0) p1 ++;
		p1 ++;
	}

	len = GetPrivateProfileSection(_T("Dont Pick Items"), buf, sizeof(buf), _T("conf\\identify.ini"));
	p1 = buf;
	while(p1 - buf < len && *p1)
	{
		TCHAR *p2 = p1;
		while(*p2 != _T('=') && *p2 != 0) p2 ++;
		if (*p2 == _T('='))
		{
			*p2 = 0;
			p2++;
		}
		/*int keep = 1;
		if (*p2 == _T('0'))
			keep = 0;*/
		g_dontpickitems[CString(p1)] = 1;
	
		p1 = p2;
		while (*p1 != 0) p1 ++;
		p1 ++;
	}
}

CItemManager::CItemManager(CGame &game) : m_game(game)
{
}

CItemManager::~CItemManager(void)
{
}
void CItemManager::Reset(bool changingarea)
{
	if (!changingarea)
	{
		m_keepitems.clear();
		m_KeepItems.clear();
	}
}
uint32 FillMaxDurability(uint32 itemClass, uint32 itemSubClass, uint32 inventoryType, uint32 quality, uint32 itemLevel)
{
    if (itemClass != ITEM_CLASS_ARMOR && itemClass != ITEM_CLASS_WEAPON)
        return 0;

    static float const qualityMultipliers[MAX_ITEM_QUALITY] =
    {
        1.0f, 1.0f, 1.0f, 1.17f, 1.37f, 1.68f, 0.0f, 0.0f
    };

    static float const armorMultipliers[MAX_INVTYPE] =
    {
        0.00f, // INVTYPE_NON_EQUIP
        0.59f, // INVTYPE_HEAD
        0.00f, // INVTYPE_NECK
        0.59f, // INVTYPE_SHOULDERS
        0.00f, // INVTYPE_BODY
        1.00f, // INVTYPE_CHEST
        0.35f, // INVTYPE_WAIST
        0.75f, // INVTYPE_LEGS
        0.49f, // INVTYPE_FEET
        0.35f, // INVTYPE_WRISTS
        0.35f, // INVTYPE_HANDS
        0.00f, // INVTYPE_FINGER
        0.00f, // INVTYPE_TRINKET
        0.00f, // INVTYPE_WEAPON
        1.00f, // INVTYPE_SHIELD
        0.00f, // INVTYPE_RANGED
        0.00f, // INVTYPE_CLOAK
        0.00f, // INVTYPE_2HWEAPON
        0.00f, // INVTYPE_BAG
        0.00f, // INVTYPE_TABARD
        1.00f, // INVTYPE_ROBE
        0.00f, // INVTYPE_WEAPONMAINHAND
        0.00f, // INVTYPE_WEAPONOFFHAND
        0.00f, // INVTYPE_HOLDABLE
        0.00f, // INVTYPE_AMMO
        0.00f, // INVTYPE_THROWN
        0.00f, // INVTYPE_RANGEDRIGHT
        0.00f, // INVTYPE_QUIVER
        0.00f, // INVTYPE_RELIC
    };

    static float const weaponMultipliers[MAX_ITEM_SUBCLASS_WEAPON] =
    {
        0.89f, // ITEM_SUBCLASS_WEAPON_AXE
        1.03f, // ITEM_SUBCLASS_WEAPON_AXE2
        0.77f, // ITEM_SUBCLASS_WEAPON_BOW
        0.77f, // ITEM_SUBCLASS_WEAPON_GUN
        0.89f, // ITEM_SUBCLASS_WEAPON_MACE
        1.03f, // ITEM_SUBCLASS_WEAPON_MACE2
        1.03f, // ITEM_SUBCLASS_WEAPON_POLEARM
        0.89f, // ITEM_SUBCLASS_WEAPON_SWORD
        1.03f, // ITEM_SUBCLASS_WEAPON_SWORD2
        0.00f, // ITEM_SUBCLASS_WEAPON_Obsolete
        1.03f, // ITEM_SUBCLASS_WEAPON_STAFF
        0.00f, // ITEM_SUBCLASS_WEAPON_EXOTIC
        0.00f, // ITEM_SUBCLASS_WEAPON_EXOTIC2
        0.64f, // ITEM_SUBCLASS_WEAPON_FIST_WEAPON
        0.00f, // ITEM_SUBCLASS_WEAPON_MISCELLANEOUS
        0.64f, // ITEM_SUBCLASS_WEAPON_DAGGER
        0.64f, // ITEM_SUBCLASS_WEAPON_THROWN
        0.00f, // ITEM_SUBCLASS_WEAPON_SPEAR
        0.77f, // ITEM_SUBCLASS_WEAPON_CROSSBOW
        0.64f, // ITEM_SUBCLASS_WEAPON_WAND
        0.64f, // ITEM_SUBCLASS_WEAPON_FISHING_POLE
    };

    float levelPenalty = 1.0f;
    if (itemLevel <= 28)
        levelPenalty = 0.966f - float(28u - itemLevel) / 54.0f;

    if (itemClass == ITEM_CLASS_ARMOR)
    {
        if (inventoryType > INVTYPE_ROBE)
            return 0;

        return 5 * uint32(23.0f * qualityMultipliers[quality] * armorMultipliers[inventoryType] * levelPenalty + 0.5f);
    }

    return 5 * uint32(17.0f * qualityMultipliers[quality] * weaponMultipliers[itemSubClass] * levelPenalty + 0.5f);
};

void CItemManager::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_ITEM_PUSH_RESULT, this, static_cast<MessageFunc>(&CItemManager::OnItemPush));
}

ItemProto *CItemManager::GetItemProto(uint32 id, bool wait)
{
	ItemProto *result = NULL;
	g_cs.Lock();
	map<uint32, ItemProto *>::iterator i = g_itemprotos.find(id);
	if (i != g_itemprotos.end())
		result = i->second;
	else
		result = LoadItemProto(id);
	g_cs.Unlock();
	return result;
}

ItemProto * CItemManager::LoadItemProto(uint32 itemId)
{
	ItemSparseEntry const* sparse = DBStore::g_instance.m_ItemSparseStore.LookupEntry(itemId);
    ItemEntry const* db2Data = DBStore::g_instance.m_ItemStore.LookupEntry(itemId);
    if (!db2Data)
        return NULL;
    ItemProto *proto = new ItemProto();
	proto->Id = itemId;
    proto->Class = db2Data->ClassID;
    proto->SubClass = db2Data->SubclassID;
	proto->Name = sparse && /*sparse->Display && */sparse->Display.Str[DEFAULT_LOCALE]  ? sparse->Display.Str[DEFAULT_LOCALE] : "";
	wchar_t display[0x200] = {0};
	assert(MultiByteToWideChar(CP_UTF8, 0, proto->Name.c_str(), -1, display, sizeof(display)) != 0);
	proto->strName = display;
    proto->DisplayInfoID = 0;
    proto->Quality = sparse ? sparse->OverallQualityID : 0;
    proto->Flags = sparse ? sparse->Flags[0] : 0;
	proto->Flags2 = sparse ? sparse->Flags[1] : 0;
	proto->BuyCount = sparse ? std::max<uint32>(sparse->VendorStackCount, 1u) : 0;
    proto->BuyPrice = sparse ? sparse->BuyPrice : 0;
    proto->SellPrice = sparse ? sparse->SellPrice : 0;
    proto->InventoryType = db2Data->InventoryType;
    proto->AllowableClass = sparse ? sparse->AllowableClass : 0;
    proto->AllowableRace = sparse ? sparse->AllowableRace : 0;
    proto->ItemLevel = sparse ? sparse->ItemLevel : 0;
    proto->RequiredLevel = sparse ? sparse->RequiredLevel : 0;
    proto->RequiredSkill = sparse ? sparse->RequiredSkill : 0;
    proto->RequiredSkillRank = sparse ? sparse->RequiredSkillRank : 0;
    proto->RequiredSpell = sparse ? sparse->RequiredSkill : 0;
    //proto->RequiredHonorRank = sparse ? sparse->RequiredHonorRank : 0;
    //proto->RequiredCityRank = sparse ? sparse->RequiredCityRank : 0;
    proto->RequiredReputationFaction = sparse ? sparse->MinFactionID : 0;
    proto->RequiredReputationRank = sparse ? sparse->MinReputation : 0;
    proto->MaxCount = sparse ? sparse->MaxCount : 0;
    proto->Stackable = sparse ? sparse->Stackable : 0;
    proto->ContainerSlots = sparse ? sparse->ContainerSlots : 0;

    for (uint32 i = 0; i < MAX_ITEM_PROTO_STATS; ++i)
    {
        proto->ItemStat[i].ItemStatType = sparse ? sparse->StatModifierBonusStat[i] : -1;
        proto->ItemStat[i].ItemStatValue = sparse ? sparse->StatModifierBonusAmount[i] : 0;
        //proto->ItemStat[i].ScalingValue = sparse ? sparse->ScalingValue[i] : 0;
        //proto->ItemStat[i].SocketCostRate = sparse ? sparse->SocketCostRate[i] : 0;
    }

    //proto->ScalingStatDistribution = sparse ? sparse->ScalingStatDistributionID : 0;
    proto->Damage[0].DamageMin = sparse ? sparse->MinDamage[0] : 0;
	proto->Damage[0].DamageMax = sparse ? sparse->MaxDamage[0] : 0;
	proto->Damage[0].DamageType = sparse ? sparse->DamageType : 0;
	proto->Delay = sparse ? sparse->ItemDelay : 0;
	proto->DmgVariance = sparse ? sparse->DmgVariance : 0.f;
    proto->RangedModRange = sparse ? sparse->ItemRange : 0;
	proto->Armor = sparse ? sparse->Resistances[0] : 0;

	map<uint32, list<ItemEffectEntry *>>::iterator effectItr = DBStore::g_instance.m_ItemEffects.find(itemId);
	list<ItemEffectEntry *>::iterator entryItr;
	if (effectItr != DBStore::g_instance.m_ItemEffects.end())
		entryItr = effectItr->second.begin();
    for (uint32 i = 0; i < MAX_ITEM_PROTO_SPELLS && effectItr != DBStore::g_instance.m_ItemEffects.end() && entryItr != effectItr->second.end(); ++i, entryItr ++)
    {
        proto->Spells[i].SpellId = (*entryItr)->SpellID;//sparse->SpellId[i];
        proto->Spells[i].SpellTrigger = (*entryItr)->TriggerType;//sparse->SpellTrigger[i];
        proto->Spells[i].SpellCharges = (*entryItr)->Charges;//sparse->SpellCharges[i];
        proto->Spells[i].SpellCooldown = (*entryItr)->CoolDownMSec;//sparse->SpellCooldown[i];
        proto->Spells[i].SpellCategory = (*entryItr)->SpellCategoryID;//sparse->SpellCategory[i];
        proto->Spells[i].SpellCategoryCooldown = (*entryItr)->CategoryCoolDownMSec;//sparse->SpellCategoryCooldown[i];

    }

    proto->Bonding = sparse ? sparse->Bonding : 0;
    proto->Description = sparse && /*sparse->Description && */sparse->Description.Str[DEFAULT_LOCALE] ? sparse->Description.Str[DEFAULT_LOCALE] : 0;
    proto->PageText = sparse ? sparse->PageID : 0;
    proto->LanguageID = sparse ? sparse->LanguageID : 0;
    proto->PageMaterial = sparse ? sparse->PageMaterialID : 0;
    proto->StartQuest = sparse ? sparse->StartQuestID : 0;
    proto->LockID = sparse ? sparse->LockID : 0;
    proto->Material = sparse ? sparse->Material : 0;
    proto->Sheath = sparse ? sparse->SheatheType : 0;
    //proto->RandomProperty = sparse ? sparse->RandomProperty : 0;
    //proto->RandomSuffix = sparse ? sparse->RandomSuffix : 0;
    proto->ItemSet = sparse ? sparse->ItemSet : 0;
    proto->MaxDurability = FillMaxDurability(db2Data->ClassID, db2Data->SubclassID, sparse ? sparse->InventoryType : 0, sparse ? sparse->OverallQualityID : 0, sparse ? sparse->ItemLevel : 0);
    proto->Area = sparse ? sparse->ZoneBound[0] : 0;
    proto->Map = sparse ? sparse->InstanceBound : 0;
    proto->BagFamily = sparse ? sparse->BagFamily : 0;
    proto->TotemCategory = sparse ? sparse->TotemCategoryID : 0;

    for (uint32 i = 0; i < MAX_ITEM_PROTO_SOCKETS; ++i)
    {
        proto->Socket[i].Color = sparse ? sparse->SocketType[i] : 0;
        proto->Socket[i].Content = 0;//rse->Content[i];
    }

    proto->socketBonus = sparse ? sparse->SocketMatch_enchantment_ID : 0;
    proto->GemProperties = sparse ? sparse->GemProperties : 0;

    //proto->ArmorDamageModifier = sparse ? sparse->ArmorDamageModifier : 0;
    proto->Duration = sparse ? sparse->DurationInInventory : 0;
    proto->ItemLimitCategory = sparse ? sparse->LimitCategory : 0;
    //proto->HolidayId = sparse ? sparse->RequiredHoliday : 0;

	g_cs.Lock();
	map<uint32, ItemProto *>::iterator origin = g_itemprotos.find(itemId);
	if (origin != g_itemprotos.end())
		delete origin->second;
	g_itemprotos[itemId] = proto;
	g_cs.Unlock();
	return proto;
}


uint32 CItemManager::GetItemProto(LPCTSTR item)
{
	return 0;
}
int GetMainStatType(uint8 Class, uint8 spec)
{
	ItemModType wanted = ITEM_MOD_INTELLECT;
	switch (spec)
	{
	case 0:
	{
		if (Class == CLASS_WARRIOR)
			return ITEM_MOD_STRENGTH;
		else if (Class == CLASS_PALADIN)
			return ITEM_MOD_STRENGTH;
		else if (Class == CLASS_HUNTER)
			return ITEM_MOD_AGILITY;
		else if (Class == CLASS_ROGUE)
			return ITEM_MOD_AGILITY;
		else if (Class == CLASS_DEATH_KNIGHT)
			return ITEM_MOD_STRENGTH;
		else if (Class == CLASS_MONK)
			return ITEM_MOD_AGILITY;
	}
		break;
	case TALENT_SPEC_PALADIN_PROTECTION:
	case TALENT_SPEC_WARRIOR_PROTECTION:
	case TALENT_SPEC_DEATHKNIGHT_BLOOD:
	case TALENT_SPEC_DRUID_BEAR:
	case TALENT_SPEC_MONK_BREWMASTER:
		wanted = ITEM_MOD_STAMINA;
		break;
	case TALENT_SPEC_PALADIN_RETRIBUTION:
	case TALENT_SPEC_WARRIOR_ARMS:
	case TALENT_SPEC_WARRIOR_FURY:
	case TALENT_SPEC_DEATHKNIGHT_FROST:
	case TALENT_SPEC_DEATHKNIGHT_UNHOLY:
		wanted = ITEM_MOD_STRENGTH;
		break;
	case TALENT_SPEC_DRUID_CAT:
	case TALENT_SPEC_HUNTER_BEASTMASTER:
	case TALENT_SPEC_HUNTER_MARKSMAN:
	case TALENT_SPEC_HUNTER_SURVIVAL:
	case TALENT_SPEC_ROGUE_ASSASSINATION:
	case TALENT_SPEC_ROGUE_COMBAT:
	case TALENT_SPEC_ROGUE_SUBTLETY:
	case TALENT_SPEC_SHAMAN_ENHANCEMENT:
	case TALENT_SPEC_MONK_BATTLEDANCER:
		wanted = ITEM_MOD_AGILITY;
		break;

	}
	return wanted;
}

int _GetItemScore(uint8 *modScale, _ItemStat *itemStat)
{
	int result = 0;
	if (itemStat)
	{
		for (int i = 0; i < MAX_ITEM_PROTO_STATS; i++)
		{
			if (itemStat[i].ItemStatType < ITEM_MAX_MOD)
				result += itemStat[i].ItemStatValue * modScale[itemStat[i].ItemStatType];
		}
	}
	return result;
}
int InvtypeToEquipmentSlot[][2] =
{
	{ -1, -1 },//INVTYPE_NON_EQUIP = 0,
	{ EQUIPMENT_SLOT_HEAD, -1 },//INVTYPE_HEAD = 1,
	{ EQUIPMENT_SLOT_NECK, -1 },//INVTYPE_NECK = 2,
	{ EQUIPMENT_SLOT_SHOULDERS, -1 },//INVTYPE_SHOULDERS = 3,
	{ EQUIPMENT_SLOT_BODY, -1 },//INVTYPE_BODY = 4,
	{ EQUIPMENT_SLOT_CHEST, -1 },//INVTYPE_CHEST = 5,
	{ EQUIPMENT_SLOT_WAIST, -1 },//INVTYPE_WAIST = 6,
	{ EQUIPMENT_SLOT_LEGS, -1 },//INVTYPE_LEGS = 7,
	{ EQUIPMENT_SLOT_FEET, -1 },//INVTYPE_FEET = 8,
	{ EQUIPMENT_SLOT_WRISTS, -1 },//INVTYPE_WRISTS = 9,
	{ EQUIPMENT_SLOT_HANDS, -1 },//INVTYPE_HANDS = 10,
	{ EQUIPMENT_SLOT_FINGER1, EQUIPMENT_SLOT_FINGER2 },//INVTYPE_FINGER = 11,
	{ EQUIPMENT_SLOT_TRINKET1, EQUIPMENT_SLOT_TRINKET2 },//INVTYPE_TRINKET = 12,
	{ EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND },//INVTYPE_WEAPON = 13,
	{ EQUIPMENT_SLOT_OFFHAND, -1},//INVTYPE_SHIELD = 14,
	{ EQUIPMENT_SLOT_MAINHAND, -1 },//INVTYPE_RANGED = 15,
	{ EQUIPMENT_SLOT_BACK, -1 },//INVTYPE_CLOAK = 16,
	{ EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND },//INVTYPE_2HWEAPON = 17,//titan fury warrior
	{-1, -1},//INVTYPE_BAG = 18,
	{ EQUIPMENT_SLOT_TABARD, -1},//INVTYPE_TABARD = 19,
	{ EQUIPMENT_SLOT_CHEST, -1 },//INVTYPE_ROBE = 20,
	{ EQUIPMENT_SLOT_MAINHAND, -1},//INVTYPE_WEAPONMAINHAND = 21,
	{ EQUIPMENT_SLOT_OFFHAND , -1},//INVTYPE_WEAPONOFFHAND = 22,
	{ EQUIPMENT_SLOT_OFFHAND, -1},//INVTYPE_HOLDABLE = 23,
	{-1, -1},//INVTYPE_AMMO = 24,
	{ EQUIPMENT_SLOT_RANGED, -1},//INVTYPE_THROWN = 25,
	{ EQUIPMENT_SLOT_MAINHAND, -1},//INVTYPE_RANGEDRIGHT = 26,
	{ -1, -1 },//INVTYPE_SLOT_ITEM = 27,
	{ EQUIPMENT_SLOT_TRINKET1, EQUIPMENT_SLOT_TRINKET2 },//INVTYPE_RELIC = 28,
	{ -1, -1 }//NUM_INVENTORY_TYPES = 29
};

bool CItemManager::IsEquiped(ItemProto* proto)
{
	int* equipslot = InvtypeToEquipmentSlot[proto->InventoryType];
	if (equipslot[0] == -1)
		return false;
	WoWGUID already_guid = GetEquipment(equipslot[0]);
	if (already_guid.IsEmpty())
		return false;
	ItemProto* p = GetItemProto(already_guid);
	return (!p && p->Id == proto->Id);
}


int CItemManager::IsBetter(uint8 level, uint8 Class, uint32 spec, uint8 dmgScale, uint8 *modScale, int entry, int proptyId, uint32 seed)
{
	return IsBetter(level, Class, spec, dmgScale, modScale, GetItemProto(entry, true), proptyId, seed, true);
}

int CItemManager::IsBetter(uint8 level, uint8 Class, uint32 spec, uint8 dmgScale, uint8* modScale, ItemInstance& ii)
{
	ItemProto* proto = GetItemProto(ii.ItemID);
	if (!proto)
		return 0;
	if (proto->ContainerSlots > 0 && proto->BagFamily == BAG_FAMILY_NONE && BetterContainer(proto->ContainerSlots))
		return 0x7fff;
		
	return IsBetter(level, Class, spec, dmgScale, modScale, proto, ii.RandomPropertiesID, ii.RandomPropertiesSeed, false);
}

int CItemManager::IsBetter(uint8 level, uint8 Class, uint32 spec, uint8 dmgScale, uint8 *modScale, ItemProto *proto, int proptyId, uint32 seed, bool returnSlot)
{
	if (!proto)
		return -1;
	if (proto->RequiredLevel > level)
		return -1;
	if (proto->Class != ITEM_CLASS_ARMOR && proto->Class != ITEM_CLASS_WEAPON)
		return -1;
	int canEquip = CanEquip(proto);
	if (canEquip == 0)
		return -1;
	int type = GetMainStatType(Class, spec);
	if (proto->Class == ITEM_CLASS_ARMOR)
	{
		int *equipslot = InvtypeToEquipmentSlot[proto->InventoryType];
		if (equipslot[0] == -1)
			return -1;
		if (equipslot[0] == EQUIPMENT_SLOT_OFFHAND)
		{
			ItemProto *mainhand = GetItemProto(GetEquipment(EQUIPMENT_SLOT_MAINHAND));
			if (mainhand && (mainhand->InventoryType == INVTYPE_2HWEAPON || mainhand->InventoryType == INVTYPE_RANGED || mainhand->InventoryType == INVTYPE_RANGEDRIGHT))//2
			{
				return -1;
			}
			if (spec == TALENT_SPEC_WARRIOR_PROTECTION || spec == TALENT_SPEC_PALADIN_PROTECTION)
			{
				if (proto->SubClass != ITEM_SUBCLASS_ARMOR_SHIELD && proto->SubClass != ITEM_SUBCLASS_ARMOR_BUCKLER)
					return -1;
			}
			if (m_game.m_player.m_bDualWield)
				return -1;
		}
		WoWGUID already_guid = GetEquipment(equipslot[0]);
		ItemProto *already = GetItemProto(already_guid);
		WoWGUID already_guid2;
		ItemProto *already2 = NULL;
		if (equipslot[1] != -1)
		{
			already_guid2 = GetEquipment(equipslot[1]);
			already2 = GetItemProto(already_guid2);
		}
		if (!already)
			return returnSlot ? equipslot[0] : GetItemScore(proto, dmgScale, modScale, proptyId, seed);
		if (equipslot[1] != -1 && !already2)
			return returnSlot ? equipslot[1] : GetItemScore(proto, dmgScale, modScale, proptyId, seed);
		if (canEquip != 1 && proto->InventoryType != INVTYPE_CLOAK)//not the best type we can use
		{
			if (already->SubClass > proto->SubClass)//armor type is higher
				return -1;
		}
		int alStat = GetItemScore(already_guid, dmgScale, modScale);
		int alStat2 = already2 == NULL ? 0 : GetItemScore(already_guid2, dmgScale, modScale);
		int newStat = GetItemScore(proto, dmgScale, modScale, proptyId, seed);
		if (alStat < newStat)
			return returnSlot ? equipslot[0] : newStat - alStat;
		if (equipslot[1] != -1 && alStat2 < newStat)
			return returnSlot ? equipslot[1] : newStat - alStat;
		if (!returnSlot)
			return 0;
		if (alStat == newStat && (already->ItemLevel + already->Quality * 10) < (proto->ItemLevel + proto->Quality * 10))
			return equipslot[0];
		if (already2 && alStat2 == newStat && (already2->ItemLevel + already2->Quality * 10) < (proto->ItemLevel + proto->Quality * 10))
			return equipslot[1];
		return -1;
	}
	else //weapon
	{
		if (Class == CLASS_WARRIOR)
		{
			if ((spec == 0 || spec == TALENT_SPEC_WARRIOR_ARMS) && proto->InventoryType == INVTYPE_WEAPONOFFHAND)
				return -1;
			if (spec == TALENT_SPEC_WARRIOR_PROTECTION && proto->InventoryType != INVTYPE_WEAPONMAINHAND && proto->InventoryType != INVTYPE_WEAPON)
				return -1;
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_POLEARM && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD2 &&
				proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD && proto->SubClass != ITEM_SUBCLASS_WEAPON_THROWN)
				return -1;
		}
		else if (Class == CLASS_PALADIN)
		{
			if ((spec == 0 || spec == TALENT_SPEC_PALADIN_RETRIBUTION) && proto->InventoryType == INVTYPE_WEAPONOFFHAND)
				return -1;
			if (spec == TALENT_SPEC_PALADIN_PROTECTION && proto->InventoryType != INVTYPE_WEAPONMAINHAND && proto->InventoryType != INVTYPE_WEAPON)
				return -1;
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_POLEARM && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD2 &&
				proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD)
				return -1;
		}
		else if (Class == CLASS_HUNTER)
		{
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_STAFF && proto->SubClass != ITEM_SUBCLASS_WEAPON_POLEARM && proto->SubClass != ITEM_SUBCLASS_WEAPON_BOW && proto->SubClass != ITEM_SUBCLASS_WEAPON_GUN && proto->SubClass != ITEM_SUBCLASS_WEAPON_CROSSBOW)
				return -1;
		}
		else if (Class == CLASS_ROGUE)
		{
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD && proto->SubClass != ITEM_SUBCLASS_WEAPON_DAGGER && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_THROWN)
				return -1;
		}
		else if (Class == CLASS_PRIEST)
		{
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_STAFF && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_DAGGER)
				return -1;
		}
		else if (Class == CLASS_DEATH_KNIGHT)
		{
			if (spec == TALENT_SPEC_DEATHKNIGHT_FROST && proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD)
				return -1;
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_POLEARM && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD2)
				return -1;
		}
		else if (Class == CLASS_SHAMAN)
		{
			if (spec == TALENT_SPEC_SHAMAN_ENHANCEMENT && proto->InventoryType != INVTYPE_WEAPON && proto->InventoryType != INVTYPE_WEAPONMAINHAND && proto->InventoryType != INVTYPE_WEAPONOFFHAND)
				return -1;
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_STAFF && proto->SubClass != ITEM_SUBCLASS_WEAPON_DAGGER &&
				proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE2 && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE2)
				return -1;
		}
		else if (Class == CLASS_MAGE || Class == CLASS_WARLOCK)
		{
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_STAFF && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD && proto->SubClass != ITEM_SUBCLASS_WEAPON_DAGGER)
				return -1;
		}
		else if (Class == CLASS_MONK)
		{
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_STAFF)
				return -1;
		}
		else if (Class == CLASS_DRUID)
		{
			if (proto->SubClass != ITEM_SUBCLASS_WEAPON_POLEARM && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_STAFF && proto->SubClass != ITEM_SUBCLASS_WEAPON_DAGGER &&
				proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE2)
				return -1;
		}
		if (type == ITEM_MOD_STAMINA)
		{
			if (Class == CLASS_WARRIOR || Class == CLASS_PALADIN)
			{
				if (proto->SubClass != ITEM_SUBCLASS_WEAPON_AXE && proto->SubClass != ITEM_SUBCLASS_WEAPON_MACE && proto->SubClass != ITEM_SUBCLASS_WEAPON_SWORD)
					return -1;
			}
		}
		int *equipslot = InvtypeToEquipmentSlot[proto->InventoryType];
		if (equipslot[0] == -1)
			return -1;
		WoWGUID already_guid = GetEquipment(equipslot[0]);
		ItemProto *already = GetItemProto(already_guid);
		WoWGUID already_guid2;
		ItemProto *already2 = NULL;
		if (equipslot[1] != -1 && m_game.m_player.m_bDualWield)
		{
			already_guid2 = GetEquipment(equipslot[1]);
			already2 = GetItemProto(already_guid2);
		}
		//how to identify the player can dual the weapon or not?
		if (!already)
			return returnSlot ? equipslot[0] : GetItemScore(proto, dmgScale, modScale, proptyId, seed);
		int alStat = GetItemScore(already_guid, dmgScale, modScale);
		int alStat2 = already2 == NULL ? 0 : GetItemScore(already_guid2, dmgScale, modScale);
		int newStat = GetItemScore(proto, dmgScale, modScale, proptyId, seed);
		if (proto->InventoryType == INVTYPE_2HWEAPON)//2 hand
		{
			if (already->InventoryType == INVTYPE_WEAPON || already->InventoryType == INVTYPE_WEAPONMAINHAND)
				alStat += GetItemScore(GetEquipment(EQUIPMENT_SLOT_OFFHAND), dmgScale, modScale);
		}
		if (alStat < newStat)
			return returnSlot ? equipslot[0] : newStat - alStat;
		if (!returnSlot)
			return 0;
		if (alStat == newStat && (already->ItemLevel + already->Quality * 10) < (proto->ItemLevel + proto->Quality * 10))
			return equipslot[0];
		if (equipslot[1] != -1 && m_game.m_player.m_bDualWield && (!already2 || alStat2 < newStat || ((already2->ItemLevel + already2->Quality * 10) < (proto->ItemLevel + proto->Quality * 10))))
			return equipslot[1];
		return -1;
	}
	return -1;
}

int CItemManager::CanEquip(ItemProto *proto)
{
	const static uint32 ClothMask = 1 << ITEM_SUBCLASS_ARMOR_CLOTH;
	const static uint32 LeatherMask = 1 << ITEM_SUBCLASS_ARMOR_LEATHER;
	const static uint32 MailMask = 1 << ITEM_SUBCLASS_ARMOR_MAIL;
	const static uint32 PlateMask = 1 << ITEM_SUBCLASS_ARMOR_PLATE;
	int result = 0;
	int mask = 1 << proto->SubClass;
	int maskLarger = 1 << (proto->SubClass + 1);
	if (proto->Class == ITEM_CLASS_ARMOR && proto->SubClass == ITEM_SUBCLASS_ARMOR_GENERIC)
		return 1;
	for (list<const SpellEquippedItemsEntry *>::iterator i = m_game.m_player.m_canEquipItems.begin(); i != m_game.m_player.m_canEquipItems.end(); i++)
	{
		if ((*i)->EquippedItemClass == proto->Class)
		{
			if (proto->Class == ITEM_CLASS_ARMOR)
			{
				if ((*i)->EquippedItemSubclass <= PlateMask && (*i)->EquippedItemSubclass >= maskLarger)
					result |= 2;
			}
			if ((*i)->EquippedItemSubclass & mask)
				result |= 1;
		}
	}
	return result;
}


#define IterateBodyItems \
	for (uint16 i = EQUIPMENT_SLOT_START; i < EQUIPMENT_SLOT_END; i ++)\
	{\
		if (!(itemguid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())\
		{

#define IterateBag \
	for (uint16 i = INVENTORY_SLOT_BAG_START; i < INVENTORY_SLOT_BAG_END; i ++)\
	{\
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];\
		if (!bagid.IsEmpty())\
		{

#define IterateInvtory \
	for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i ++)\
	{\
		if (!(itemguid=m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())\
		{

#define IterateBankBag \
	for (uint16 i = BANK_SLOT_ITEM_START; i < BANK_SLOT_ITEM_END; i ++)\
	{\
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]; \
		if (!bagid.IsEmpty())\
		{

int CItemManager::GetEmptyBagSlotCount()
{
	int result = 0;
	for (uint16 i = INVENTORY_SLOT_BAG_START; i < INVENTORY_SLOT_BAG_END; i++)
	{
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];
		if (bagid.IsEmpty())
			result += 1;
	}
	return result;

}
bool CItemManager::EmptyBag(Bag* bag, uint8 bagslot, uint8 keepbag, uint8 keepslot)
{
	if (bag == NULL)
		return true;
	uint8 invfreeslot = INVENTORY_SLOT_ITEM_START, freebag = INVENTORY_SLOT_BAG_START, freebagslot = 0;
	//empty the bag
	for (int i = 0; i < bag->GetSlotCount(); i++)
	{
		if (!bag->GetItem(i).IsEmpty())
		{
			bool swapped = false;
			for (; invfreeslot < INVENTORY_SLOT_ITEM_END; invfreeslot++)
			{
				if (keepbag == 0xFF && keepslot == invfreeslot)
					continue;
				WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[invfreeslot];
				if (bagid.IsEmpty())
				{
					if (swapped = SwapItem(bagslot, i, 0xFF, invfreeslot, true))
						break;
				}
			}
			if (swapped)
				continue;
			for (; freebag < INVENTORY_SLOT_BAG_END; freebag++)
			{
				if (freebag == bagslot)
					continue;
				WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[freebag];
				if (bagid.IsEmpty())
					continue;
				Bag* to = (Bag*)m_game.m_object.Find(bagid);
				if (to)
				{
					for (; freebagslot < to->GetSlotCount(); freebagslot++)
					{
						if (to->GetItem(freebagslot).IsEmpty() 
							&& (swapped = SwapItem(bagslot, i, freebag, freebagslot, true)))
							break;
					}
				}
				if (swapped)
					break;
				freebagslot = 0;
				
			}
			if (!swapped)
				return false;
		}
	}
	return true;
}
bool CItemManager::BetterContainer(uint8 slots)
{
	for (uint16 i = INVENTORY_SLOT_BAG_START; i < INVENTORY_SLOT_BAG_END; i++)
	{
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];
		if (bagid.IsEmpty())
			return true;
		Bag* bag = (Bag*)m_game.m_object.Find(bagid);
		if (bag)
		{
			if (slots > bag->GetSlotCount())
				return true;;
		}
	}
	return false;
}

bool CItemManager::EquipContainer(Bag* container, uint8 bag, uint8 slot)
{
	uint32 slotCount = container->GetSlotCount();
	uint32 toSlot = -1;
	uint32 extendSlots = 0;
	Bag* toBag = NULL;
	for (uint16 i = INVENTORY_SLOT_BAG_START; i < INVENTORY_SLOT_BAG_END; i ++)
	{
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];
		if (bagid.IsEmpty())
		{
			toSlot = i;
			extendSlots = slotCount;
			break;
		}
		Bag* bag = (Bag*)m_game.m_object.Find(bagid);
		if (bag)
		{
			if (slotCount > bag->GetSlotCount() && (slotCount - bag->GetSlotCount()) > extendSlots)
			{
				extendSlots = slotCount - bag->GetSlotCount();
				toSlot = i;
				toBag = bag;
			}
		}
	}
	if (toSlot == -1)//no need to equip
		return true;
	m_game.Unlock();
	if (bag != 0xFF)
	{
		//swap to last slot
		if (!SwapItem(bag, slot, 0xFF, INVENTORY_SLOT_ITEM_START + 15, true))
		{
			m_game.Log(2, _T("equip container:swap to last slot failed"));
			m_game.Lock();
			return false;
		}
		bag = 0xFF;
		slot = INVENTORY_SLOT_ITEM_START + 15;
	}
	if (toBag)
		EmptyBag(toBag, toSlot, 0xFF, INVENTORY_SLOT_ITEM_START + 15);
	bool result = SwapInvItem(bag, slot, 0xFF, toSlot, true);
	m_game.Lock();
	return result;
}

void CItemManager::AutoEquip(uint8 level, uint8 Class, uint32 spec, bool combat)
{
	WoWGUID itemguid;
	m_game.Lock();
	uint8 dmgScale = m_game.GetItemDamageScale();
	uint8 *modScale = m_game.GetItemModScale();
	IterateInvtory
		Item *item = (Item *)m_game.m_object.Find(itemguid);
			if (item)
			{
				ItemProto* proto = GetItemProto(item->GetEntry(), false);
				if (!proto)
					continue;

				if (/*item->IsContainer()*/proto->ContainerSlots && proto->BagFamily == BAG_FAMILY_NONE)
				{
					EquipContainer((Bag*)item, 0xFF, i);
					continue;
				}
				if (combat && proto)
				{
					int* equipslot = InvtypeToEquipmentSlot[proto->InventoryType];
					if (equipslot[0] != EQUIPMENT_SLOT_OFFHAND && equipslot[0] != EQUIPMENT_SLOT_MAINHAND && equipslot[0] != EQUIPMENT_SLOT_RANGED)
						continue;
				}
				int index = -1;
				int propertyId = item->GetRandomPropertiesID();
				uint32 seed = item->GetPropertySeed();
				if (proto && (index = IsBetter(level, Class, spec, dmgScale, modScale, proto, propertyId, seed, true)) != -1)
				//ItemProto *proto = GetItemProto(0x3E3D, false);
				{
					m_game.Unlock();
					SwapItem(0xFF, i, 0xFF, index, true);
					m_game.Lock();
				}
			}
		}
	}
	IterateBag
			Bag *bag = (Bag *)m_game.m_object.Find(bagid);
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
				{
					if (!(itemguid = bag->GetItem(j)).IsEmpty())
					{
						Item *item = (Item *)m_game.m_object.Find(itemguid);
						if (item)
						{
							ItemProto* proto = GetItemProto(item->GetEntry(), false);
							if (!proto)
								continue;
							if (/*item->IsContainer()*/proto->ContainerSlots && proto->BagFamily == BAG_FAMILY_NONE)
							{
								EquipContainer((Bag*)item, i, j);
								continue;
							}
							if (combat && proto)
							{
								int* equipslot = InvtypeToEquipmentSlot[proto->InventoryType];
								if (equipslot[0] != EQUIPMENT_SLOT_OFFHAND && equipslot[0] != EQUIPMENT_SLOT_MAINHAND && equipslot[0] != EQUIPMENT_SLOT_RANGED)
									continue;
							}

							int index = -1;
							int propertyId = item->GetRandomPropertiesID();
							uint32 seed = item->GetPropertySeed();
							if (proto && (index = IsBetter(level, Class, spec, dmgScale, modScale, proto, propertyId, seed, true)) != -1)
							{
								m_game.Unlock();
								SwapItem(i, j, 0xFF, index, true);
								m_game.Lock();
							}
						}
					}
				}
			}
		}
	}
	m_game.Unlock();
}

int CItemManager::GetMinDurability()
{
	int result = 10000;
	WoWGUID itemguid;
	m_game.Lock();
	IterateBodyItems
			Item *item = (Item *)m_game.m_object.Find(itemguid);
			if (item && item->m_itemData.MaxDurability > 0)
			{
				int nDur = item->m_itemData.Durability;
				if (nDur < result)
					result = nDur;
			}
		}
	}
	m_game.Unlock();
	return result;
}
WoWGUID CItemManager::GetKey(LPCTSTR key, uint8 &slot)
{
	/*for (int i = PLAYER_FIELD_KEYRING_SLOT_1; i < PLAYER_FIELD_CURRENCYTOKEN_SLOT_1; i += 2)
	{
		uint64 itemid = m_game.m_player.m_player->GetUInt64Value(i);
		if (itemid)
		{
			ItemProto *ip = GetItemProto(itemid);
			if (ip)
			{
				if (_tcscmp(key, ip->strName) == 0)
				{
					slot = (i - PLAYER_FIELD_INV_SLOT_HEAD) / 2;
					return itemid;
				}
			}
		}
	}*/
	return WoWGUID();
}
WoWGUID CItemManager::GetKey(uint32 lock, uint8 &slot)
{
	/*for (int i = PLAYER_FIELD_KEYRING_SLOT_1; i < PLAYER_FIELD_CURRENCYTOKEN_SLOT_1; i += 2)
	{
		uint64 itemid = m_game.m_player.m_player->GetUInt64Value(i);
		if (itemid)
		{
			ItemProto *proto = GetItemProto(itemid);
			if (proto && proto->LockID == lock)
			{
				slot = (i - PLAYER_FIELD_INV_SLOT_HEAD) / 2;
				return itemid;
			}
		}
	}*/
	return WoWGUID();
}

WoWGUID CItemManager::GetEquipment(uint32 slot)
{
	return m_game.m_player.m_player->m_activePlayerData.InvSlots[slot];
}
WoWGUID CItemManager::GetEquipItem(LPCTSTR item, uint8 &slot)
{
	WoWGUID itemguid;
	IterateBodyItems
			ItemProto *ip = GetItemProto(itemguid);
			if (ip)
			{
				if (_tcscmp(item, ip->strName) == 0)
				{
					slot = i;
					return itemguid;
				}
			}
		}
	}
	return WoWGUID();
}

bool CItemManager::IsEquipmentEnchant(uint32 slot, uint32 effect)
{
	WoWGUID itemid = GetEquipment(slot);
	if (!itemid)
		return false;
	m_game.Lock();
	Item *item = (Item *)m_game.m_object.Find(itemid);
	if (!item)
	{
		m_game.Unlock();
		return false;
	}
	bool result = (item->m_itemData.Enchantment[TEMP_ENCHANTMENT_SLOT].ID == effect);
	m_game.Unlock();
	return result;
}

int CItemManager::GetBagSpace()
{
	int result = 0;
	int total = 16;
	WoWGUID itemguid;
	m_game.Lock();
	IterateInvtory
		}
		else
			result++;
	}
	//check 4 bags now
	IterateBag
			Bag *bag = (Bag *)m_game.m_object.Find(bagid);
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				total += slotcount;
				for (uint16 j = 0; j < slotcount; j ++)
					if (bag->GetItem(j).IsEmpty())
						result ++;
			}
		}
	}
	m_game.Unlock();
	return (result << 16) | total;
}
bool CItemManager::GetFreeBagSlotFromInventory(uint8& bag, uint8& slot)
{
	WoWGUID itemguid;
	m_game.Lock();
	IterateInvtory
		}
		else
		{
			bag = 0xFF;
			slot = i;
			m_game.Unlock();
			return true;
		}
	}
	//check 4 bags now
	IterateBag
			Bag *pbag = (Bag *)m_game.m_object.Find(bagid);
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
					if (pbag->GetItem(j).IsEmpty())
				{
					bag = i;
					slot = j;
					m_game.Unlock();
					return true;
				}
			}
		}
	}
	m_game.Unlock();
	return false;
}
uint32 CItemManager::GetItemCount(uint32 entry)
{
	ItemProto* proto = GetItemProto(entry);
	if (proto->BagFamily == (1 << (BAG_FAMILY_KEYS - 1)))
		return GetKeyCount(entry);

	uint32 result = 0;
	WoWGUID itemguid;
	IterateInvtory
			if (!itemguid.IsEmpty())
			{
				m_game.Lock();
				Item* pItem = (Item*)m_game.m_object.Find(itemguid);
				if (pItem && pItem->GetEntry() == entry)
					result += pItem->GetCount();
				m_game.Unlock();
			}
		}
	}
	//check 4 bags now
	IterateBag
			Bag* pbag = (Bag*)m_game.m_object.Find(bagid);//not safe here
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
					if (!(itemguid = pbag->GetItem(j)).IsEmpty())
					{
						m_game.Lock();
						Item* pItem = (Item*)m_game.m_object.Find(itemguid);
						if (pItem && pItem->GetEntry() == entry)
							result += pItem->GetCount();
						m_game.Unlock();
					}
			}
		}
	}
	//m_game.Unlock();
	return result; 
}

	uint32 CItemManager::GetItemCount(LPCTSTR item)
	{
		uint32 result = 0;
		WoWGUID itemguid;
		IterateInvtory
			if (_tcscmp(item, GetItemName(itemguid)) == 0)
			{
				m_game.Lock();
				Item* pItem = (Item*)m_game.m_object.Find(itemguid);
				result += pItem->GetCount();
				m_game.Unlock();
			}
		}
	}
	//check 4 bags now
	IterateBag
			Bag *pbag = (Bag *)m_game.m_object.Find(bagid);//not safe here
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
				if (!(itemguid = pbag->GetItem(j)).IsEmpty() && _tcscmp(item, GetItemName(itemguid)) == 0)
				{
					m_game.Lock();
					Item *pItem = (Item *)m_game.m_object.Find(itemguid);
					result += pItem->GetCount();
					m_game.Unlock();
				}
			}
		}
	}
	//m_game.Unlock();
	return result;
}
uint32 CItemManager::GetItemCount(const WoWGUID &item)
{
	m_game.Lock();
	Item *pItem = (Item *)m_game.m_object.Find(item);
	uint32 result = pItem == NULL ?  0 : pItem->GetCount();
	m_game.Unlock();
	return result;
}

uint32 CItemManager::GetKeyCount(uint32 key)
{
	WoWGUID itemid;
	uint32 result = 0;
	m_game.Lock();
	for (uint16 i = KEYRING_SLOT_START; i < KEYRING_SLOT_END; i++)
	{
		if (!(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			uint32 entry = itemid.GetEntry();
			if (entry == 0)
			{
				WoWObject* item = m_game.m_object.Find(itemid); 
					entry = item->GetEntry();
			}
			if (entry == key)
				result += 1;
		}
	}
	m_game.Unlock();
	return result;

}

void CItemManager::PrintItem(const WoWGUID &guid, LPCTSTR bagname, uint16 slot)
{
	uint32 entry = 0;
	m_game.Lock();
	WoWObject *item = m_game.m_object.Find(guid);
	if (item)
		entry = item->GetEntry();
	m_game.Unlock();
	if (entry)
	{
		ItemProto *proto = GetItemProto(entry, true);
		if (proto)
			TRACE(_T("%s slot %d with item %s\n"), bagname, slot, (LPCTSTR)proto->strName);
		else
			TRACE(_T("Cant get item proto %x\n"), entry);
	}
}

void CItemManager::PrintInventoryItem()
{
	WoWGUID itemguid;
	IterateInvtory
			PrintItem(itemguid, _T("pack"), i);
		}
	}
	//check 4 bags now
	IterateBag
			m_game.Lock();
			Bag *bag = (Bag *)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (bag)
			{
				TCHAR prefix[10];
				_stprintf(prefix, _T("bag%d"), i);
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
				if (!(itemguid = bag->GetItem(j)).IsEmpty())
					PrintItem(itemguid, prefix, j);
			}
		}
	}
}
ItemProto *CItemManager::GetItemProto(const WoWGUID &id)
{
	uint32 entry = id.GetEntry();
	m_game.Lock();
	WoWObject *item = m_game.m_object.Find(id);
	if (item)
		entry = item->GetEntry();
	m_game.Unlock();
	return entry ? GetItemProto(entry, true) : NULL;
}
uint32 CItemManager::GetItemScore(const WoWGUID &id, uint8 dmgScale, uint8 *modScale)
{
	uint32 entry = 0;
	int propertyId = 0;
	uint32 seed = 0;
	uint32 score = 0;
	m_game.Lock();
	WoWObject *item = m_game.m_object.Find(id);
	if (item && item->IsItem())
	{
		entry = item->GetEntry();
		propertyId = item->ToItem()->GetRandomPropertiesID();
		seed = item->ToItem()->GetPropertySeed();
		score = GetItemScore(GetItemProto(entry, true), dmgScale, modScale, propertyId, seed);
	}
	m_game.Unlock();
	return score;

}

uint32 CItemManager::GetItemScore(ItemProto *proto, uint8 dmgScale, uint8 *modScale, int propertyId, uint32 seed)
{
	if (!proto)
		return 0;
	_ItemStat itemStat[MAX_ITEM_PROTO_STATS];
	memcpy(itemStat, proto->ItemStat, sizeof(itemStat));
	if (propertyId)
		UpdateRandomPropertyPoints(proto, propertyId, seed, itemStat);
	int dmgScore = 0;
	int armorScore = 0;
	if (dmgScale > 0 && proto->Class == ITEM_CLASS_WEAPON)
		dmgScore = (proto->Damage[0].DamageMin + proto->Damage[0].DamageMax) * dmgScale;
	else if (proto->Class == ITEM_CLASS_ARMOR && modScale[ITEM_MOD_EXTRA_ARMOR] > 0)
		armorScore = proto->Armor * modScale[ITEM_MOD_EXTRA_ARMOR];
	return dmgScore + armorScore + _GetItemScore(modScale, itemStat);
}

LPCTSTR CItemManager::GetItemName(const WoWGUID &id)
{
	uint32 entry = 0;
	m_game.Lock();
	WoWObject *item = m_game.m_object.Find(id);
	if (item)
		entry = item->GetEntry();
	m_game.Unlock();
	if (entry)
	{
		ItemProto *proto = GetItemProto(entry, true);
		return proto ? proto->strName : _T("");
	}
	return _T("");
}

void CItemManager::GetMailItem(list<MailItem> &items)
{
	WoWGUID itemguid = 0;
	m_game.Lock();
	IterateInvtory
			Item *item = (Item *)m_game.m_object.Find(itemguid);
			if (item && !item->HasItemFlag(ITEM_FLAGS_BINDED))
			{
				ItemProto *proto = GetItemProto(item->GetEntry(), false);
				if (proto && m_keepitems.find(proto->strName) == m_keepitems.end() && proto->Quality >= ITEM_QUALITY_UNCOMMON)
				{
					MailItem mailitem;
					mailitem.index = items.size();
					mailitem.guid = itemguid;
					items.push_back(mailitem);
				}
			}
		}
	}
	IterateBag
			Bag *bag = (Bag *)m_game.m_object.Find(bagid);
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
				{
					if (!(itemguid = bag->GetItem(j)).IsEmpty())
					{
						Item *item = (Item *)m_game.m_object.Find(itemguid);
						if (item && !item->HasItemFlag(ITEM_FLAGS_BINDED) )
						{
							ItemProto *proto = GetItemProto(item->GetEntry(), false);
							if (proto && m_keepitems.find(proto->strName) == m_keepitems.end() && proto->Quality >= ITEM_QUALITY_UNCOMMON)
							{
								MailItem mailitem;
								mailitem.index = items.size();
								mailitem.guid = itemguid;
								items.push_back(mailitem);
							}
						}
					}
				}
			}
		}
	}
	m_game.Unlock();
}

void CItemManager::AddKeepItem(LPCTSTR item, int keepcount)
{
	if (keepcount == 0)
		m_keepitems.erase(item);
	else
		m_keepitems[item] = keepcount;
}

void CItemManager::AddKeepItem(uint32 item, int keepcount)
{
	//if (keepcount > 100)
	//	keepcount = 100;
	if (keepcount == 0)
		m_KeepItems.erase(item);
	else
		m_KeepItems[item] = keepcount;
}
void CItemManager::GetKeepItemCount(map<CString, int> &itemcount)
{
	for (map<CString, int>::iterator i = m_keepitems.begin(); i != m_keepitems.end(); i ++)
	{
		itemcount[i->first] = GetItemCount(i->first);
	}
}
bool CItemManager::IsLessOfItem(LPCTSTR item, map<CString, int> &itemcount)
{
	map<CString, int>::iterator i = itemcount.find(item);
	if (i != itemcount.end())
	{
		map<CString, int>::iterator j = m_keepitems.find(item);
		return j != m_keepitems.end() && i->second < j->second;
	}
	return false;
}


bool CItemManager::IsItemKeep(const WoWGUID &guid)
{
	uint32 entry = 0;
	bool binded = true;
	m_game.Lock();
	WoWObject *item = m_game.m_object.Find(guid);
	if (item)
	{
		entry = item->GetEntry();
		Item* pitem = dynamic_cast<Item*>(item);
		if (pitem)
			binded = pitem->HasItemFlag(ITEM_FLAGS_BINDED);
	}
	m_game.Unlock();

	return IsItemKeep(entry, binded);
}
bool CItemManager::IsItemKeep(uint32 entry, bool binded)
{
	if (entry)
	{
		ItemProto* proto = GetItemProto(entry, true);
		if (proto)
		{
			map<CString, int>::iterator i = m_keepitems.find(proto->strName);
			if (i != m_keepitems.end() && i->second != 0)
				return true;
			map<uint32, int>::iterator j = m_KeepItems.find(entry);
			if (j != m_KeepItems.end() && j->second != 0)
				return true;
			i = g_keepitems.find(proto->strName);
			if (i != g_keepitems.end() && i->second != 0)
				return true;
			if (!binded && proto->Quality >= ITEM_QUALITY_RARE)
				return true;
			if (proto->SellPrice == 0)
				return true;
			if (m_game.m_questMgr.IsQuestItem(proto->Id))
				return true;
			if (m_game.m_profession.IsNeedItem(proto))
				return true;
			if (!binded && m_game.m_config.m_strMailReceiver.GetLength() > 0 && proto->Quality >= ITEM_QUALITY_UNCOMMON)
				return true;
		}
	}
	return false;
}

bool CItemManager::IsItemPick(uint32 protoid, bool wait)
{
	ItemProto *proto = GetItemProto(protoid, wait);
	return proto == NULL
		|| g_dontpickitems.find(proto->strName) == g_dontpickitems.end()
		|| proto->Class != ITEM_CLASS_MISC
		|| proto->SellPrice > (m_game.GetCoinage() >> 9) // /512
		|| m_game.m_questMgr.IsQuestItem(protoid)
		|| m_KeepItems.find(protoid) != m_KeepItems.end()
		|| m_keepitems.find(proto->strName) != m_keepitems.end()
		|| proto->StartQuest;
}
//////////////////////////////////////////////////////////////////////////////////////////////////
// random stat calculate
//////////////////////////////////////////////////////////////////////////////////////////////////
uint32 CItemManager::GetRandomPropertyPoints(uint32 itemLevel, uint32 quality, uint32 inventoryType, uint32 subClass)
{
	uint32 propIndex;
	switch (inventoryType)
	{
	case INVTYPE_HEAD:
	case INVTYPE_BODY:
	case INVTYPE_CHEST:
	case INVTYPE_LEGS:
	case INVTYPE_RANGED:
	case INVTYPE_2HWEAPON:
	case INVTYPE_ROBE:
	case INVTYPE_THROWN:
		propIndex = 0;
		break;
	case INVTYPE_RANGEDRIGHT:
		if (subClass == ITEM_SUBCLASS_WEAPON_WAND)
			propIndex = 3;
		else
			propIndex = 0;
		break;
	case INVTYPE_WEAPON:
	case INVTYPE_WEAPONMAINHAND:
	case INVTYPE_WEAPONOFFHAND:
		propIndex = 3;
		break;
	case INVTYPE_SHOULDERS:
	case INVTYPE_WAIST:
	case INVTYPE_FEET:
	case INVTYPE_HANDS:
	case INVTYPE_TRINKET:
		propIndex = 1;
		break;
	case INVTYPE_NECK:
	case INVTYPE_WRISTS:
	case INVTYPE_FINGER:
	case INVTYPE_SHIELD:
	case INVTYPE_CLOAK:
	case INVTYPE_HOLDABLE:
		propIndex = 2;
		break;
	case INVTYPE_RELIC:
		propIndex = 4;
	default:
		return 0;
	}
	RandPropPointsEntry const* randPropPointsEntry = DBStore::g_instance.m_RandomPropertiesPointsStore.LookupEntry(itemLevel);
	if (!randPropPointsEntry)
		return 0; 

	switch (quality)
	{
	case ITEM_QUALITY_UNCOMMON:
		return randPropPointsEntry->Good[propIndex];
	case ITEM_QUALITY_RARE:
	case ITEM_QUALITY_HEIRLOOM:
		return randPropPointsEntry->Superior[propIndex];
	case ITEM_QUALITY_EPIC:
	case ITEM_QUALITY_LEGENDARY:
		return randPropPointsEntry->Epic[propIndex];
	}

	return 0;
}

void CItemManager::UpdateRandomPropertyPoints(ItemProto* proto, int proptyId, uint32 seed, _ItemStat* ItemStat)
{
	if (!proptyId || !proto)
		return;
	uint32 points = GetRandomPropertyPoints(proto->ItemLevel, proto->Quality, proto->InventoryType, proto->SubClass);
	//if (!points)
	//	return;
	if (proptyId > 0)
	{
		ItemRandomPropertiesEntry const* entry = DBStore::g_instance.m_ItemRandomPropertiesStore.LookupEntry(proptyId);
		if (entry)
		{
			for (int i = 0; i < MAX_ITEM_RANDOM_PROPERTIES; i++)
			{
				if (!entry->Enchantment[i])
					break;
				SpellItemEnchantmentEntry const* pEnchant = DBStore::g_instance.m_SpellItemEnchantmentStore.LookupEntry(entry->Enchantment[i]);
				if (pEnchant)
				{
					for (int j = 0; j < MAX_ITEM_ENCHANTMENT_EFFECTS; j++)
					{
						if (!pEnchant->Effect[j])
							break;
						if (pEnchant->Effect[j] != ITEM_ENCHANTMENT_TYPE_STAT)//only care about stat
							continue;
						uint32 enchant_amount = pEnchant->EffectPointsMin[j];
						if (!enchant_amount)
							enchant_amount = pEnchant->EffectScalingPoints[j] * points / 10000;
						for (int k = 0; k < MAX_ITEM_PROTO_STATS; k++)
						{
							if (ItemStat[k].ItemStatType == -1 || (ItemStat[k].ItemStatType == 0 && ItemStat[k].ItemStatValue == 0))
							{
								ItemStat[k].ItemStatType = pEnchant->EffectArg[j];
								ItemStat[k].ItemStatValue = enchant_amount;
								break;
							}
							else if (ItemStat[k].ItemStatType == pEnchant->EffectArg[j])
							{
								ItemStat[k].ItemStatValue += enchant_amount;
								break;
							}
						}
					}
					for (int j = 0; j < MAX_ITEM_ENCHANTMENT_EFFECTS; j++)
					{
						if (!pEnchant->Effect[j])
							break;
						if (pEnchant->Effect[j] != ITEM_ENCHANTMENT_TYPE_EQUIP_SPELL)//only care about stat
							continue;
						_SpellEntry* spell = &DBStore::g_instance.m_spells[pEnchant->EffectArg[j]];
						if (spell)
						{
							for (int k = 0; k < MAX_SPELL_EFFECT; k++)
							{
								if (spell->Effect[k] != SPELL_EFFECT_APPLY_AURA)
									continue;
								if (spell->EffectAura[k] != SPELL_AURA_MOD_STAT)
									continue;
								if (spell->EffectMiscValue[k] < STAT_STRENGTH || spell->EffectMiscValue[k] > STAT_INTELLECT)
									continue;
								uint32 type = ITEM_MOD_STRENGTH;
								if (spell->EffectMiscValue[k] == STAT_AGILITY)
									type = ITEM_MOD_AGILITY;
								else if (spell->EffectMiscValue[k] == STAT_STAMINA)
									type = ITEM_MOD_STAMINA;
								else if (spell->EffectMiscValue[k] == STAT_INTELLECT)
									type = ITEM_MOD_INTELLECT;
								for (int k = 0; k < MAX_ITEM_PROTO_STATS; k++)
								{
									if (ItemStat[k].ItemStatType == -1 || (ItemStat[k].ItemStatType == 0 && ItemStat[k].ItemStatValue == 0))
									{
										ItemStat[k].ItemStatType = type;
										ItemStat[k].ItemStatValue = spell->ImplicitTarget[k];
										break;
									}
									else if (ItemStat[k].ItemStatType == type)
									{
										ItemStat[k].ItemStatValue += spell->ImplicitTarget[k];
										break;
									}
								}

							}
						}
					}
				}
			}
		}
		return;
	}

	ItemRandomSuffixEntry const* item_rand = DBStore::g_instance.m_ItemRandomSuffixStore.LookupEntry(abs(proptyId));
	if (!item_rand)
		return;
	for (int i = 0; i < MAX_ITEM_RANDOM_PROPERTIES; i++)
	{
		if (!item_rand->Enchantment[i])
			break;
		uint32 point = (item_rand->AllocationPct[i] * points) / 10000;
		SpellItemEnchantmentEntry const* pEnchant = DBStore::g_instance.m_SpellItemEnchantmentStore.LookupEntry(item_rand->Enchantment[i]);
		if (pEnchant)
		{
			for (int j = 0; j < MAX_ITEM_ENCHANTMENT_EFFECTS; j++)
			{
				if (pEnchant->Effect[j] != ITEM_ENCHANTMENT_TYPE_STAT)//only care about stat
					continue;
				for (int k = 0; k < MAX_ITEM_PROTO_STATS; k++)
				{
					if (ItemStat[k].ItemStatType == -1 || (ItemStat[k].ItemStatType == 0 && ItemStat[k].ItemStatValue == 0))
					{
						ItemStat[k].ItemStatType = pEnchant->EffectArg[j];
						ItemStat[k].ItemStatValue = point;
						break;
					}
					else if (ItemStat[k].ItemStatType == pEnchant->EffectArg[j])
					{
						ItemStat[k].ItemStatValue += point;
						break;
					}
				}
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////
////item packets
/////////////////////////////////////////////////////////////////////////////////////////////////

bool CItemManager::SwapItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, bool wait)
{
	ByteBuffer packet;
	packet.WriteBits(2, 2);
	packet.FlushBits();
	packet << tobag << toslot << frombag << fromslot;
	packet << tobag << frombag << toslot << fromslot;
	WoWGUID bagid = m_game.m_player.m_id;
	uint32 slot = fromslot;
	if (frombag != 0xFF)
	{
		bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[frombag];
		slot = fromslot;
	}
	m_game.m_action.Reset128(CActionState::_SWAPITEM, bagid);
	m_game.m_action.m_nMagic = slot;
	m_game.SendPacket(CMSG_SWAP_ITEM, packet);
	if (wait)
		return m_game.m_action.Lock() && m_game.m_action.m_nMagic == 0;
	return true;
}
bool CItemManager::SwapInvItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, bool wait)
{
	ByteBuffer packet;
	packet.WriteBits(2, 2);
	packet.FlushBits();
	packet << tobag << toslot << frombag << fromslot;
	packet << toslot << fromslot;
	WoWGUID bagid = m_game.m_player.m_id;
	uint32 slot = fromslot;
	if (frombag != 0xFF)
	{
		bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[frombag];
		slot = fromslot;
	}
	m_game.m_action.Reset128(CActionState::_SWAPITEM, bagid);
	m_game.m_action.m_nMagic = slot;
	m_game.SendPacket(CMSG_SWAP_INV_ITEM, packet);
	if (wait)
		return m_game.m_action.Lock() && m_game.m_action.m_nMagic == 0;
	return true;
}
void CItemManager::SplitItem(LPCTSTR item, uint8 count)
{
	uint8 bag, slot, freebag, freeslot;
	WoWGUID itemid = GetItemInfoFromInventory(item, bag, slot);
	if (!itemid.IsEmpty() && GetFreeBagSlotFromInventory(freebag, freeslot))
	{
		SplitItem(bag, slot, freebag, freeslot, count);
	}

}
//2010/10/26 20:23:41:813 [Game Sent - CMSG_SPLIT_ITEM]:FF 17 FF 21 01 00 00 00 
//and some SMSG_COMPRESSED_UPDATE_OBJECT follow
void CItemManager::SplitItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, uint8 count)
{
	ByteBuffer packet;
	packet.WriteBits(0, 2);
	packet.FlushBits();
	packet << frombag << fromslot << tobag << toslot << (uint32)count;
	m_game.SendPacket(CMSG_SPLIT_ITEM, packet);
}


void CItemManager::SaveToBank()
{
	WoWGUID itemguid;
	uint8 bag, slot;
	IterateInvtory

			if (!GetItemInfoFromBank(NULL, bag, slot).IsEmpty())
				return;
			SwapItem(0xFF, i, bag, slot);
		}	
	}
	//check 4 bags now
	IterateBag
			m_game.Lock();
			Bag *pbag = (Bag *)m_game.m_object.Find(bagid);
			m_game.Unlock();
			//bag will never be removed?
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
				if (!(itemguid = pbag->GetItem(j)).IsEmpty())
				{
					if (!GetItemInfoFromBank(NULL, bag, slot).IsEmpty())
						return;
					SwapItem(i, j, bag, slot);
				}
			}
		}
	}
}

WoWGUID CItemManager::GetItemInfoFromInventory(LPCTSTR item, uint8 &bag, uint8 &slot)
{
	WoWGUID itemid;
	for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i ++)
		if (item == NULL ? (itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty() : !(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty() && _tcscmp(item, GetItemName(itemid)) == 0)
	{
		bag = 0xFF;
		slot = i;
		return itemid;
	}
	//check 4 bags now
	IterateBag
			m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
			Bag *pbag = (Bag *)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
				if (item == NULL ? (itemid = pbag->GetItem(j)).IsEmpty() : !(itemid = pbag->GetItem(j)).IsEmpty() && _tcscmp(item, GetItemName(itemid)) == 0)
				{
					bag = i;
					slot = j;
					return itemid;
				}
			}
		}
	}
	return item == NULL ? WoWGUID(1, 0) : WoWGUID();
}
WoWGUID CItemManager::GetItemFromInventory(uint32 item, uint8& bag, uint8& slot)
{
	WoWGUID itemid;
	m_game.Lock();
	for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i++)
		if (!(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			uint32 entry = itemid.GetEntry();
			if (entry == 0)
			{
				WoWObject* item = m_game.m_object.Find(itemid);
				entry = item->GetEntry();
			}
			if (entry == item)
			{
				m_game.Unlock();
				bag = 0xFF;
				slot = i;
				return itemid;
			}
		}
	//check 4 bags now
	IterateBag
			m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
			Bag* pbag = (Bag*)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
				if (!(itemid = pbag->GetItem(j)).IsEmpty())
				{
					uint32 entry = itemid.GetEntry();
					if (entry == 0)
					{
						WoWObject* item = m_game.m_object.Find(itemid);
						entry = item->GetEntry();
					}
					if (entry == item)
					{
						m_game.Unlock();
						bag = i;
						slot = j;
						return itemid;
					}
				}
			}
		}
	}
	m_game.Unlock();
	return WoWGUID(); 
}
WoWGUID CItemManager::GetKey(uint32 item, uint8& bag, uint8& slot)
{
	WoWGUID itemid;
	m_game.Lock();
	for (uint16 i = KEYRING_SLOT_START; i < KEYRING_SLOT_END; i++)
	{
		if (!(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			uint32 entry = itemid.GetEntry();
			if (entry == 0)
			{
				WoWObject* item = m_game.m_object.Find(itemid);
				entry = item->GetEntry();
			}
			if (entry == item)
			{
				m_game.Unlock();
				bag = 0xFF;
				slot = i;
				return itemid;
			}
		}
	}
	m_game.Unlock();
	return WoWGUID(0);
}

WoWGUID CItemManager::GetFood(bool food, uint8 level, uint8& bag, uint8& slot)
{
	WoWGUID itemid, foodid;
	for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i ++)
		if (!(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			ItemProto* proto = GetItemProto(itemid);
			if (proto && (food ? IsFood(proto, level, 0) : IsDrink(proto, level, 0)))
			{
				if (proto->RequiredLevel <= level)
				{
					bag = 0xFF;
					slot = i;
					foodid = itemid;
					level = proto->RequiredLevel;
					//return itemid;
				}
			}
		}
	//check 4 bags now
	IterateBag
			m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
			Bag* pbag = (Bag*)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
					if (!(itemid = pbag->GetItem(j)).IsEmpty())
					{
						ItemProto* proto = GetItemProto(itemid);
						if (proto && (food ? IsFood(proto, level, 0) : IsDrink(proto, level, 0)))
						{
							if (proto->RequiredLevel <= level)
							{
								bag = i;
								slot = j;
								foodid = itemid;
								level = proto->RequiredLevel;
								//return itemid;
							}
						}
					}
			}
		}
	}
	return foodid;
}
WoWGUID CItemManager::GetPotion(bool mana, uint8 level, uint32 needed, uint8& bag, uint8& slot)
{
	uint32 best = 0xFFFF;
	WoWGUID itemid;
	WoWGUID result;
	uint32 point = 0;
	for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i ++)
		if (!(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			ItemProto* proto = GetItemProto(itemid);
			if (proto && (mana ? point = IsManaPotion(proto) : point = IsHealingPotion(proto)))
			{
				if (level >= proto->RequiredLevel && point >= needed && (point - needed) < best)
				{
					bag = 0xFF;
					slot = i;
					best = point - needed;
					result = itemid;
					//return itemid;
				}
			}
		}
	//check 4 bags now
	IterateBag
		m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
	Bag* pbag = (Bag*)m_game.m_object.Find(bagid);
	m_game.Unlock();
	if (pbag)
	{
		uint16 slotcount = (uint16)pbag->GetSlotCount();
		for (uint16 j = 0; j < slotcount; j++)
			if (!(itemid = pbag->GetItem(j)).IsEmpty())
			{
				ItemProto* proto = GetItemProto(itemid);
				if (proto && (mana ? point = IsManaPotion(proto) : point = IsHealingPotion(proto)))
				{
					if (level >= proto->RequiredLevel && point >= needed && (point - needed) < best)
					{
						bag = i;
						slot = j;
						result = itemid;
						best = point - needed;
						//return itemid;

					}
				}
			}
	}
}
	}
	return result;
}
WoWGUID CItemManager::GetBandage(uint32 maxlife, uint8& bag, uint8& slot)
{
	WoWGUID itemid;
	uint32 lastbasepoint = 0;
	uint32 level = m_game.GetLevel();
	uint32 rank = m_game.m_profession.GetFirstAidRank();
	for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i ++)
		if (!(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			ItemProto* proto = GetItemProto(itemid);
			if (!proto) continue;
			if (level < proto->RequiredLevel) continue;
			if (proto->RequiredSkill && proto->RequiredSkill != SKILL_FIRST_AID) continue;
			if (proto->RequiredSkillRank && proto->RequiredSkillRank > rank) continue;
			uint32 basepoint = IsBandage(proto);
			if (basepoint)
			{
				if (maxlife > basepoint * 40) continue;//too low

				bag = 0xFF;
				slot = i;
				return itemid;
			}
		}
	//check 4 bags now
	IterateBag
			m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
			Bag* pbag = (Bag*)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
					if (!(itemid = pbag->GetItem(j)).IsEmpty())
					{
						ItemProto* proto = GetItemProto(itemid);
						if (!proto) continue;
						if (level < proto->RequiredLevel) continue;
						if (proto->RequiredSkill && proto->RequiredSkill != SKILL_FIRST_AID) continue;
						if (proto->RequiredSkillRank && proto->RequiredSkillRank > rank) continue;
						uint32 basepoint = IsBandage(proto);
						if (basepoint)
						{
							if (maxlife > basepoint * 40) continue;//too low

							bag = i;
							slot = j;
							return itemid;
						}
					}
			}
		}
	}
	return 0; 
}

WoWGUID CItemManager::GetNextInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot)
{
	WoWGUID itemid;
	if (bag == 0xFF)
	{
		for (uint16 i = INVENTORY_SLOT_ITEM_START; i < INVENTORY_SLOT_ITEM_END; i ++)
		if (item == NULL ? (itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty() : !(itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty() && _tcscmp(item, GetItemName(itemid)) == 0)
		{
			bag = 0xFF;
			slot = i;
			return itemid;
		}
		slot = 0;
		bag = INVENTORY_SLOT_BAG_START;
	}
	//check 4 bags now
	for (uint16 i = INVENTORY_SLOT_BAG_START ; i < INVENTORY_SLOT_BAG_END; i ++)
	{
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];
		if (!bagid.IsEmpty())
		{
			m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
			Bag *pbag = (Bag *)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = slot; j < slotcount; j ++)
				if (item == NULL ? (itemid = pbag->GetItem(j)).IsEmpty() : !(itemid = pbag->GetItem(j)).IsEmpty() && _tcscmp(item, GetItemName(itemid)) == 0)
				{
					bag = i;
					slot = j;
					return itemid;
				}
			}
		}
		slot = 0;
	}
	return 0;
}

WoWGUID CItemManager::GetItemInfoFromBank(LPCTSTR item, uint8 &bag, uint8 &slot)
{
	WoWGUID itemid;
	for (uint16 i = BANK_SLOT_ITEM_START; i < BANK_SLOT_ITEM_END; i ++)
	if (item == NULL ? (itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty() : !((itemid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty() && _tcscmp(item, GetItemName(itemid)) == 0))
	{
		bag = 0xff;
		slot = i;
		return itemid;
	}
	//check bags now
	IterateBankBag
			m_game.Lock();//actually this is not work, if we exchange a bag, this may result into an exception
			Bag *pbag = (Bag *)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (pbag)
			{
				uint16 slotcount = (uint16)pbag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j ++)
				if (item == NULL ? (itemid = pbag->GetItem(j)).IsEmpty() : !((itemid = pbag->GetItem(j)).IsEmpty() && _tcscmp(item, GetItemName(itemid)) == 0))
				{
					bag = i;
					slot = j;
					return itemid;
				}
			}
		}
	}
	return item == NULL ? WoWGUID(1, 0) : WoWGUID();
}


struct LootSwapInfo
{
	LootSwapInfo() : source(NULL), sourceCount(1), destBag(0), destSlot(0), dest(NULL), value(0), destValue(0), stacked(false) {};
	LootSwapInfo(ItemProto* s, uint32 count) : source(s), sourceCount(count), value((s->SellPrice == 0 ? -1 : s->SellPrice) * count), destBag(0), destSlot(0), dest(NULL), destValue(0), stacked(false) {};
	ItemProto* source;
	uint32 sourceCount;
	uint8 destBag;
	uint8 destSlot;
	ItemProto* dest;
	uint32 value;
	uint32 destValue;
	bool stacked;

	void Swap(LootSwapInfo& dest)
	{
		LootSwapInfo mid;
		mid.destBag = dest.destBag;
		mid.destSlot = dest.destSlot;
		mid.dest = dest.dest;
		mid.destValue = dest.destValue;
		dest.destBag = destBag;
		dest.destSlot = destSlot;
		dest.dest = this->dest;
		dest.destValue = destValue;
		
		destBag = mid.destBag;
		destSlot = mid.destSlot;
		this->dest = mid.dest;
		destValue = mid.destValue;

	}
};

// comparison, not case sensitive.
bool compare_LootSwapInfo(const LootSwapInfo& first, const LootSwapInfo& second)
{
	return first.value > second.value;
}

void CopyLootsInfoToNext(list<LootSwapInfo>::iterator i, list<LootSwapInfo>& loots)
{
	LootSwapInfo* info = &(*i);
	if (!info->destBag)
		return;
	LootSwapInfo before = *info;
	for (i++; i != loots.end(); i++)
	{
		if (i->stacked)
			continue;
		if (i->destValue < before.destValue)
			break;
		before.Swap(*i);
		if (!before.destBag)
			break;
	}
}

bool CheckForDestroy(list<LootSwapInfo>& loots, ItemProto* proto, bool keepItem, uint8 stackcount, uint8 bag, uint8 slot)
{
	bool stacked = false;
	if (proto && stackcount < proto->Stackable)
	{
		list<LootSwapInfo>::iterator i = loots.begin();
		for (; i != loots.end(); i++)
		{
			if (!i->stacked && proto == i->source && stackcount + i->sourceCount < proto->Stackable)
			{
				CopyLootsInfoToNext(i, loots);
				i->dest = proto;
				i->destBag = bag;
				i->destSlot = slot;
				stackcount += i->sourceCount;
				i->destValue = stackcount * proto->SellPrice;
				i->stacked = true;
				stacked = true;
				break;
			}
		}
	}
	if (keepItem)
		return stacked;
	for (list<LootSwapInfo>::iterator i = loots.begin(); i != loots.end(); i++)
	{
		uint32 destvalue = !proto ? 0 : proto->SellPrice * stackcount;
		if (!i->destBag)
		{
			if (i->value > destvalue)
			{
				i->dest = proto;
				i->destBag = bag;
				i->destSlot = slot;
				i->destValue = destvalue;
			}
			return stacked;
		}
		if (!i->stacked && i->destValue > destvalue)
		{
			CopyLootsInfoToNext(i, loots);
			i->dest = proto;
			i->destBag = bag;
			i->destSlot = slot;
			i->destValue = destvalue;
			return stacked;
		}
	}
	return stacked;
}

bool CItemManager::IsFood(ItemProto* proto, uint8 playerlevel, uint32 count)
{
	if (proto->Class != ITEM_CLASS_CONSUMABLE)
		return false;
	if (!proto->Spells[0].SpellId)
		return false;
	//if (proto->RequiredLevel <= (playerlevel > 15 ? playerlevel - 15 : 0) || playerlevel <= proto->RequiredLevel || count > 20)
	//	return false;
	_SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
	for (int i = 0; i < MAX_SPELL_EFFECT; i++)
	{
		if (spell.Effect[i] == SPELL_EFFECT_APPLY_AURA && spell.EffectAura[i] == SPELL_AURA_MOD_REGEN)
			return true;
	}
	return false;
}
bool CItemManager::IsDrink(ItemProto* proto, uint8 playerlevel, uint32 count)
{
	if (proto->Class != ITEM_CLASS_CONSUMABLE)
		return false;
	if (!proto->Spells[0].SpellId)
		return false;
	//if (/*proto->RequiredLevel <= (playerlevel > 15 ? playerlevel - 15 : 0) || */playerlevel <= proto->RequiredLevel || count > 20)
	//	return false;
	_SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
	for (int i = 0; i < MAX_SPELL_EFFECT; i++)
	{
		if (spell.Effect[i] == SPELL_EFFECT_APPLY_AURA && spell.EffectAura[i] == SPELL_AURA_MOD_POWER_REGEN)
			return true;
	}
	return false;
}
uint32 CItemManager::IsHealingPotion(ItemProto* proto)
{
	if (proto->Class != ITEM_CLASS_CONSUMABLE)
		return false;
	if (!proto->Spells[0].SpellId)
		return false;
	_SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
	for (int i = 0; i < MAX_SPELL_EFFECT; i++)
	{
		if (spell.Effect[i] == SPELL_EFFECT_HEAL)
			return spell.EffectBasePoints[i];
	}
	return 0;
}
uint32 CItemManager::IsManaPotion(ItemProto* proto)
{
	if (proto->Class != ITEM_CLASS_CONSUMABLE)
		return false;
	if (!proto->Spells[0].SpellId)
		return false;
	_SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
	for (int i = 0; i < MAX_SPELL_EFFECT; i++)
	{
		if (spell.Effect[i] == SPELL_EFFECT_ENERGIZE)
			return spell.EffectBasePoints[i];;
	}
	return 0;
}
uint32 CItemManager::IsBandage(ItemProto* proto)
{
	if (proto->Class != ITEM_CLASS_CONSUMABLE)
		return 0;
	if (!proto->Spells[0].SpellId)
		return 0;
	_SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
	for (int i = 0; i < MAX_SPELL_EFFECT; i++)
	{
		if (spell.Effect[i] == SPELL_EFFECT_APPLY_AURA && spell.EffectAura[0] == SPELL_AURA_PERIODIC_HEAL)
			return spell.EffectBasePoints[0];
	}
	return 0;
}

uint32 CItemManager::GetProjectileCount(uint32 type)
{
	WoWGUID itemguid;
	uint32 result = 0;
	IterateInvtory
		ItemProto* proto = GetItemProto(itemguid);
		if (proto && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == type)
			result += GetItemCount(itemguid);
		}
	}	
	IterateBag
		m_game.Lock();
		Bag* bag = (Bag*)m_game.m_object.Find(bagid);
		m_game.Unlock();
		if (bag)
		{
			uint16 slotcount = (uint16)bag->GetSlotCount();
			for (uint16 j = 0; j < slotcount; j++)
			if (!(itemguid = bag->GetItem(j)).IsEmpty())
			{
				ItemProto* proto = GetItemProto(itemguid);
				if (proto && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == type)
					result += GetItemCount(itemguid);

			}
		}
	}}
	return result;
}
uint32 CItemManager::GetProjectileItemId(uint32 type)
{
	WoWGUID itemguid;
	IterateInvtory
		ItemProto* proto = GetItemProto(itemguid);
	if (proto && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == type)
		return proto->Id;
}
	}
	IterateBag
		m_game.Lock();
	Bag* bag = (Bag*)m_game.m_object.Find(bagid);
	m_game.Unlock();
	if (bag)
	{
		uint16 slotcount = (uint16)bag->GetSlotCount();
		for (uint16 j = 0; j < slotcount; j++)
			if (!(itemguid = bag->GetItem(j)).IsEmpty())
			{
				ItemProto* proto = GetItemProto(itemguid);
				if (proto && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == type)
					return proto->Id;

			}
	}
	}}
	return 0;
}

bool CItemManager::MakeSpace()
{
	uint32 level = m_game.m_player.GetLevel();
	uint32 klass = m_game.m_player.GetClass();
	bool nomana = (klass == CLASS_WARRIOR || klass == CLASS_ROGUE || klass == CLASS_DEATH_KNIGHT);

	WoWGUID itemguid;
	uint8 destBag = 0;
	uint8 destSlot = 0;
	uint32 destValue = 0;
	ItemProto* todestroy = NULL;
	//we use reverse iterate to fast free slot check
	uint32 foodcount = 0;
	uint32 drinkcount = 0;
	uint32 maxlife = m_game.m_player.GetMaxHealth();
	uint32 projectile = m_game.GetProjectileType();
	for (uint16 i = INVENTORY_SLOT_BAG_END - 1; i >= INVENTORY_SLOT_BAG_START; i --)
	{
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];
		if (!bagid.IsEmpty())
		{
			Bag* bag = (Bag*)m_game.m_object.Find(bagid);
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (int j = slotcount - 1; j >= 0; j--)
				{
					if (!(itemguid = bag->GetItem(j)).IsEmpty())
					{
						ItemProto* dest = GetItemProto(itemguid);
						if (dest)
						{
							if (IsFood(dest, level, foodcount))//minimal keep
							{
								foodcount += GetItemCount(itemguid);
								continue;
							}
							if (!nomana && IsDrink(dest, level, drinkcount))//minimal keep
							{
								drinkcount += GetItemCount(itemguid);
								continue;
							}
							uint32 basepoint = IsBandage(dest);
							if (basepoint && maxlife <= basepoint * 40)
								continue;
							if (IsHealingPotion(dest))
								continue;
							if (!nomana && IsManaPotion(dest))
								continue;

							if (IsItemKeep(itemguid))
								continue;
							if (projectile && dest->Class == ITEM_CLASS_PROJECTILE && dest->SubClass == projectile)
								continue;

							uint32 thisValue = (dest->Stackable > 1 ? GetItemCount(itemguid) : 1) * dest->SellPrice;
							if (!destBag || thisValue < destValue)
							{
								destBag = i;
								destSlot = j;
								destValue = thisValue;
								todestroy = dest;
							}
						}
					}
				}
			}
		}
	}
	for (uint16 i = INVENTORY_SLOT_ITEM_END - 1; i >= INVENTORY_SLOT_ITEM_START; i --)
	{
		if (!(itemguid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			ItemProto* dest = GetItemProto(itemguid);
			if (dest)
			{
				if (IsFood(dest, level, foodcount))//minimal keep
				{
					foodcount += GetItemCount(itemguid);
					continue;
				}
				if (!nomana && IsDrink(dest, level, drinkcount))//minimal keep
				{
					drinkcount += GetItemCount(itemguid);
					continue;
				}
				uint32 basepoint = IsBandage(dest);
				if (basepoint && maxlife <= basepoint * 40)
					continue;
				if (IsHealingPotion(dest))
					continue;
				if (!nomana && IsManaPotion(dest))
					continue;
				if (IsItemKeep(itemguid))
					continue;
				if (projectile && dest->Class == ITEM_CLASS_PROJECTILE && dest->SubClass == projectile)
					continue;
				uint32 thisValue = (dest->Stackable > 1 ? GetItemCount(itemguid) : 1) * dest->SellPrice;
				if (!destBag || thisValue < destValue)
				{
					destBag = 0xFF;
					destSlot = i;
					destValue = thisValue;
					todestroy = dest;
				}
			}
		}
	}
	if (destBag && todestroy)
	{
		m_game.Log(2, _T("Destroy Item 1# %s at %x %x"), todestroy ? todestroy->strName : _T(""), destBag, destSlot);
		DestroyItem(destBag, destSlot, 0);
		return true;
	}
	m_game.Log(2, _T("no suitable bag slot found to destroy something"));
	return false;
}

void CItemManager::MakeSpace(list<LootItem>& toloot)
{
	WoWGUID itemguid;
	uint32 entry = 0;
	uint32 level = m_game.m_player.GetLevel();
	uint32 klass = m_game.m_player.GetClass();
	uint32 spec = m_game.m_player.GetCurrentSpec();
	uint8 dmgScale = m_game.GetItemDamageScale();
	uint8* modScale = m_game.GetItemModScale();

	bool nomana = (klass == CLASS_WARRIOR || klass == CLASS_ROGUE || klass == CLASS_DEATH_KNIGHT);
	uint32 projectile = m_game.GetProjectileType();

	list<LootSwapInfo> loots;
	for (list<LootItem>::iterator i = toloot.begin(); i != toloot.end(); i++)
	{
		loots.emplace_back(GetItemProto(i->ItemID, true), i->icount);
		if ((loots.rbegin())->source->ContainerSlots && (loots.rbegin())->source->BagFamily == BAG_FAMILY_NONE)//slot is special
		{
			IterateBag
					Bag* bag = (Bag*)m_game.m_object.Find(bagid);
					if (bag)
					{
						uint16 slotcount = (uint16)bag->GetSlotCount();
						if ((loots.rbegin())->source->ContainerSlots > slotcount)
						{
							(loots.rbegin())->value = -1;
							break;
						}
					}
					else
					{
						(loots.rbegin())->value = -1;
						break;
					}
				}
			}
		}
		else if (loots.rbegin()->source->StartQuest)
			(loots.rbegin())->value = -1;
		else if (IsItemKeep(loots.rbegin()->source->Id, false))
			(loots.rbegin())->value = -1;
		else if (loots.rbegin()->source->SellPrice > 0 && IsBetter(level, klass, spec, dmgScale, modScale, *i) > 0)
			(loots.rbegin())->value = -1;
	}
	loots.sort(compare_LootSwapInfo);

	//we use reverse iterate to fast free slot check
	uint32 freecount = 0;
	uint32 foodcount = 0;
	uint32 drinkcount = 0;
	uint32 maxlife = m_game.m_player.GetMaxHealth();
	for (uint16 i = INVENTORY_SLOT_BAG_END - 1; i >= INVENTORY_SLOT_BAG_START; i--)
	{
		WoWGUID bagid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i];
		if (!bagid.IsEmpty())
		{
			Bag* bag = (Bag*)m_game.m_object.Find(bagid);
			if (bag)
			{
				int slotcount = (int)bag->GetSlotCount();
				for (int j = slotcount - 1; j >= 0; j--)
				{
					if (!(itemguid = bag->GetItem(j)).IsEmpty())
					{
						ItemProto* dest = GetItemProto(itemguid);
						if (dest)
						{
							if (IsFood(dest, level, foodcount))//minimal keep
							{
								foodcount += GetItemCount(itemguid);
								continue;
							}
							if (!nomana && IsDrink(dest, level, drinkcount))//minimal keep
							{
								drinkcount += GetItemCount(itemguid);
								continue;
							}
							uint32 basepoint = IsBandage(dest);
							if (basepoint && maxlife <= basepoint * 40)
								continue;
							if (IsHealingPotion(dest))
								continue;
							if (!nomana && IsManaPotion(dest))
								continue;

							if (projectile && dest->Class == ITEM_CLASS_PROJECTILE && dest->SubClass == projectile)
								continue;

							freecount += CheckForDestroy(loots, dest, IsItemKeep(itemguid), dest->Stackable > 1 ? GetItemCount(itemguid) : 1, i, j) ? 1 : 0;
						}
					}
					else
					{
						freecount++;
						CheckForDestroy(loots, NULL, IsItemKeep(itemguid), 0, i, j);
					}
					if (freecount >= toloot.size())
						break;
				}
			}
			if (freecount >= toloot.size())
				break;
		}
	}
	for (uint16 i = INVENTORY_SLOT_ITEM_END - 1; i >= INVENTORY_SLOT_ITEM_START; i--)
	{
		if (!(itemguid = m_game.m_player.m_player->m_activePlayerData.InvSlots[i]).IsEmpty())
		{
			ItemProto* dest = GetItemProto(itemguid);
			if (dest)
			{
				if (IsFood(dest, level, foodcount))//minimal keep
				{
					foodcount += GetItemCount(itemguid);
					continue;
				}
				if (!nomana && IsDrink(dest, level, drinkcount))//minimal keep
				{
					drinkcount += GetItemCount(itemguid);
					continue;
				}
				uint32 basepoint = IsBandage(dest);
				if (basepoint && maxlife <= basepoint * 40)
					continue;
				if (IsHealingPotion(dest))
					continue;
				if (!nomana && IsManaPotion(dest))
					continue;
				if (projectile && dest->Class == ITEM_CLASS_PROJECTILE && dest->SubClass == projectile)
					continue;
				freecount += CheckForDestroy(loots, dest, IsItemKeep(itemguid), dest->Stackable > 1 ? GetItemCount(itemguid) : 1, 0xFF, i) ? 1 : 0;
			}
		}
		else
		{
			freecount++;
			CheckForDestroy(loots, NULL, IsItemKeep(itemguid), 0, 0xFF, i);
		}
		if (freecount >= toloot.size())
			break;
	}
	if (freecount >= toloot.size())
		return;

	for (list<LootSwapInfo>::iterator i = loots.begin(); i != loots.end(); i++)
	{
		if (i->value == -1 && i->destBag == 0)//not found the slot that the loot item is we need
												//i must return the shop to sell something
			return;
	}
	for (list<LootSwapInfo>::iterator i = loots.begin(); i != loots.end(); i++)
	{
		if (i->stacked)
			continue;
		if (i->destBag && i->dest)
		{
			m_game.Log(2, _T("Destroy Item 2# %s at %x %x"), i->dest ? i->dest->strName : _T(""), i->destBag, i->destSlot);
			DestroyItem(i->destBag, i->destSlot, 0);
		}
	}
	//update the list
	for (list<LootSwapInfo>::iterator i = loots.begin(); i != loots.end(); i++)
	{
		for (list<LootItem>::iterator j = toloot.begin(); j != toloot.end(); j++)
		{
			if (j->ItemID == i->source->Id)
			{
				if (i->destBag == 0 && i->value != -1)//no space to suit
					toloot.erase(j);
				break;
			}
		}
	}
}

int CItemManager::Sell(const WoWGUID& npc, NPC& cnpc)
{
	//sometimes commit quest/loot item is not recv all the packet we need, as not updated the bag slot
	//so we can equip them, 
	//we must check it here again before it will be sold 
	OpenLootableItem();
	m_game.AutoEquip();

	WoWGUID itemguid;
	int result = 0;
	uint32 foodcount = 0;
	uint32 drinkcount = 0;
	uint8 level = m_game.GetLevel();
	uint32 klass = m_game.m_player.GetClass();
	bool nomana = (klass == CLASS_WARRIOR || klass == CLASS_ROGUE || klass == CLASS_DEATH_KNIGHT);
	uint32 projectile = m_game.GetProjectileType();
	uint32 maxlife = m_game.m_player.GetMaxHealth();

	bool hasBag = false;

	IterateInvtory
		if (!IsItemKeep(itemguid))
		{
			ItemProto* proto = GetItemProto(itemguid);
			if (proto)
			{
				if (proto->ContainerSlots > 0 && proto->BagFamily == BAG_FAMILY_NONE && BetterContainer(proto->ContainerSlots))
				{
					hasBag = true;
					continue;
				}
				if (IsFood(proto, level, foodcount))
				{
					foodcount += GetItemCount(itemguid);
					continue;
				}
				if (!nomana && IsDrink(proto, level, drinkcount))
				{
					drinkcount += GetItemCount(itemguid);
					continue;
				}
				uint32 basepoint = IsBandage(proto);
				if (basepoint && maxlife <= basepoint * 40)
					continue;
				if (IsHealingPotion(proto))
					continue;
				if (!nomana && IsManaPotion(proto))
					continue;
				if (projectile && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == projectile)
					continue;
				m_game.Log(2, _T("Sell item %s"), (LPCTSTR)proto->strName);
				result = cnpc.Sell(npc, itemguid);
			}
		}
	}}

	//check 4 bags now
	IterateBag
			m_game.Lock();
			Bag *bag = (Bag *)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
					if (!(itemguid = bag->GetItem(j)).IsEmpty() && !IsItemKeep(itemguid))
					{
						ItemProto* proto = GetItemProto(itemguid);
						if (proto)
						{
							if (proto->ContainerSlots > 0 && proto->BagFamily == BAG_FAMILY_NONE && BetterContainer(proto->ContainerSlots))
							{
								hasBag = true;
								continue;
							}
							if (IsFood(proto, level, foodcount))
							{
								foodcount += GetItemCount(itemguid);
								continue;
							}
							if (!nomana && IsDrink(proto, level, drinkcount))
							{
								drinkcount += GetItemCount(itemguid);
								continue;
							}
							uint32 basepoint = IsBandage(proto);
							if (basepoint && maxlife <= basepoint * 40)
								continue;
							if (IsHealingPotion(proto))
								continue;
							if (!nomana && IsManaPotion(proto))
								continue;
							if (projectile && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == projectile)
								continue;
							m_game.Log(2, _T("Sell item %s"), (LPCTSTR)proto->strName);
							result = cnpc.Sell(npc, itemguid);
						}
					}
			}
		}
	}
	if (hasBag)
		m_game.AutoEquip();
	return result;
}
bool CItemManager::HasItemSell()
{
	uint32 foodcount = 0;
	uint32 drinkcount = 0;
	uint8 level = m_game.GetLevel();
	uint32 klass = m_game.m_player.GetClass();
	uint32 maxlife = m_game.m_player.GetMaxHealth();
	bool nomana = (klass == CLASS_WARRIOR || klass == CLASS_ROGUE || klass == CLASS_DEATH_KNIGHT);
	WoWGUID itemguid;
	int result = 0;
	IterateInvtory
		if (!IsItemKeep(itemguid))
		{
			ItemProto* proto = GetItemProto(itemguid);
			if (proto)
			{
				if (IsFood(proto, level, foodcount))
				{
					foodcount += GetItemCount(itemguid);
					continue;
				}
				if (!nomana && IsDrink(proto, level, drinkcount))
				{
					drinkcount += GetItemCount(itemguid);
					continue;
				}
				uint32 basepoint = IsBandage(proto);
				if (basepoint && maxlife <= basepoint * 40)
					continue;
				if (IsHealingPotion(proto))
					continue;
				if (!nomana && IsManaPotion(proto))
					continue;
				return true;
			}
		}
	}

	//check 4 bags now
	IterateBag
			m_game.Lock();
			Bag* bag = (Bag*)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
					if (!(itemguid = bag->GetItem(j)).IsEmpty() && !IsItemKeep(itemguid))
					{
						ItemProto* proto = GetItemProto(itemguid);
						if (proto)
						{
							if (IsFood(proto, level, foodcount))
							{
								foodcount += GetItemCount(itemguid);
								continue;
							}
							if (!nomana && IsDrink(proto, level, drinkcount))
							{
								drinkcount += GetItemCount(itemguid);
								continue;
							}
							uint32 basepoint = IsBandage(proto);
							if (basepoint && maxlife <= basepoint * 40)
								continue;
							if (IsHealingPotion(proto))
								continue;
							if (!nomana && IsManaPotion(proto))
								continue;
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}
void CItemManager::LearnRecipe()
{
	uint8 level = m_game.GetLevel();
	uint32 klass = m_game.m_player.GetClass();
	WoWGUID itemguid;
	int result = 0;
	IterateInvtory
			if (itemguid.IsEmpty())
				continue;
			ItemProto* proto = GetItemProto(itemguid);
			if (proto && proto->RequiredSkill && proto->Spells[0].SpellId)
				m_game.m_profession.LearnRecipe(0xFF, i, itemguid, proto);
		}
	}

	//check 4 bags now
	IterateBag
			m_game.Lock();
			Bag* bag = (Bag*)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
				{
					if (itemguid.IsEmpty())
						continue;
					ItemProto* proto = GetItemProto(itemguid);
					if (proto && proto->RequiredSkill && proto->Spells[0].SpellId)
						m_game.m_profession.LearnRecipe(i, j, itemguid, proto);
				}
			}
		}
	}
}

void CItemManager::OpenLootableItem()
{
	uint8 level = m_game.GetLevel();
	uint32 klass = m_game.m_player.GetClass();
	WoWGUID itemguid;
	int result = 0;
	IterateInvtory
			if (itemguid.IsEmpty())
				continue;
			ItemProto* proto = GetItemProto(itemguid);
			if (!proto)
				continue;
			if (proto->Flags & ITEM_FLAG_HAS_LOOT)
			{
				//check lockid
				LockEntry const* lockInfo = NULL;
				if (proto->LockID && !(lockInfo = DBStore::g_instance.m_LockStore.LookupEntry(proto->LockID)))
					continue;
				if (proto->LockID == 0)
				{
					WoWGUID target;
					target._high = 0xFF;
					target._low = i;
					m_game.m_player.Loot(target, 3);
					continue;
				}
				SpellInfo* openSpell = lockInfo ? m_game.m_player.m_spellMgr.FindLockSpell(lockInfo) : NULL;
				if (openSpell)
					m_game.m_player.CastSpell(openSpell, itemguid, WoWGUID(0), NULL, TARGET_FLAG_ITEM, true);
				//open it
			}
			else if (proto->Flags & ITEM_FLAG_PLAYERCAST)
			{
				if (!proto->Spells[0].SpellId || proto->Spells[0].SpellTrigger != ITEM_SPELLTRIGGER_ON_USE)
					continue;
				const _SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
				if (spell.Effect[0] == SPELL_EFFECT_CREATE_RANDOM_ITEM)
				{
					int stackcount = proto->Stackable > 1 ? GetItemCount(itemguid) : 1;
					for (int k = 0; k < stackcount; k++)
					{
						if (k != 0)
							//share cd?
							Sleep(500);
						m_game.UseItem(0xFF, i, itemguid, WoWGUID(0), TARGET_FLAG_SELF, true);
					}
				}
			}
		}
	}

	//check 4 bags now
	IterateBag
			m_game.Lock();
			Bag* bag = (Bag*)m_game.m_object.Find(bagid);
			m_game.Unlock();
			if (bag)
			{
				uint16 slotcount = (uint16)bag->GetSlotCount();
				for (uint16 j = 0; j < slotcount; j++)
				{
					if ((itemguid = bag->GetItem(j)).IsEmpty())
						continue;
					ItemProto* proto = GetItemProto(itemguid);
					if (!proto)
						continue;

					if (proto->Flags & ITEM_FLAG_HAS_LOOT)
					{
						//check lockid
						LockEntry const* lockInfo = NULL;
						if (proto->LockID && !(lockInfo = DBStore::g_instance.m_LockStore.LookupEntry(proto->LockID)))
							continue;
						if (proto->LockID == 0)
						{
							WoWGUID target;
							target._high = i;
							target._low = j;
							m_game.m_player.Loot(target, 3);
							continue;
						}
						SpellInfo* openSpell = lockInfo ? m_game.m_player.m_spellMgr.FindLockSpell(lockInfo) : NULL;
						if (openSpell)
							m_game.m_player.CastSpell(openSpell, itemguid, WoWGUID(0), NULL, TARGET_FLAG_ITEM, true);
						//open it
					}
					else if (proto->Flags & ITEM_FLAG_PLAYERCAST)
					{
						if (!proto->Spells[0].SpellId || proto->Spells[0].SpellTrigger != ITEM_SPELLTRIGGER_ON_USE)
							continue;
						const _SpellEntry& spell = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
						if (spell.Effect[0] == SPELL_EFFECT_CREATE_RANDOM_ITEM)
						{
							int stackcount = proto->Stackable > 1 ? GetItemCount(itemguid) : 1;
							for (int k = 0; k < stackcount; k++)
							{
								if (k != 0)
									//share cd?
									Sleep(500);
								m_game.UseItem(i, j, itemguid, WoWGUID(0), TARGET_FLAG_SELF, true);
							}
						}
					}
				}
			}
		}
	}
}

void CItemManager::OnItemPush(OpcodeServer cmd, ByteBuffer &packet)
{
	uint64 itme,player;
	uint32 received, created, count, itemid, suffix, randomid, itemslot, bagcount;
	uint8 bagslot;


}
int CItemManager::DestroyItem(uint8 bag, uint8 slot, uint8 count)
{
	ByteBuffer packet(6);
	packet << (uint32)count << bag << slot;
	m_game.m_action.Reset(CActionState::_DESTROYITEM, slot);
	m_game.SendPacket(CMSG_DESTROY_ITEM, packet);
	return m_game.m_action.Lock() ? 0 : 2;
}