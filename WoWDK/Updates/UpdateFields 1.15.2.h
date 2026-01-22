/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef UpdateFields_h__
#define UpdateFields_h__

#include "EnumFlag.h"
#include "ByteBuffer.h"
#include "UpdateField.h"
#include "UpdateMask.h"
#include "Position.h"
#include <cmath>

class WoWObject;
class AreaTrigger;
class AzeriteEmpoweredItem;
class AzeriteItem;
class Bag;
class ByteBuffer;
class Conversation;
class Corpse;
class DynamicObject;
class GameObject;
class Item;
class Object;
class Player;
class Unit;


class IStatUpdate
{
public:
    IStatUpdate(WoWObject *o, bool m) : obj(o), me(m) {};
    bool me;
    WoWObject* obj;
    virtual void OnObjectDynamicFlags(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnUnitLevel(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnUnitHealth( uint32 oldvalue, uint32 newvalue) = 0; 
    virtual void OnUnitPower(uint32 oldvalue, uint32 value, uint32 index) = 0;
    virtual void OnUnitFlags(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnUnitDisplayId(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnUnitAreaId(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnUnitSheatheState(uint8 oldvalue, uint8 newvalue) = 0;
    virtual void OnUnitTarget(const WoWGUID& oldvalue, const WoWGUID& newvalue) = 0;
    virtual void OnFactionTemplate(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnPlayerQuestLogCount(uint32 oldvalue, uint32 value, uint32 index, uint32 objective) = 0;
    virtual void OnPlayerQuestLogId(uint32 oldvalue, uint32 value, uint32 i) = 0;
    virtual void OnActivePlayerSkillLineId(uint32 oldvalue, uint32 value, uint32 index) = 0;
    virtual void OnActivePlayerQuestCompleted(uint32 oldvalue, uint64 value, uint32 index) = 0;
    virtual void OnActivePlayerInvSlot(uint32 oldvalue, uint32 newvalue, uint32 index) = 0;
    virtual void OnActivePlayerCoinage(uint32 oldvalue, uint32 newvalue) = 0;
    virtual void OnContainerSlots(uint32 oldvalue, uint32 newvalue, uint32 index) = 0;
};

struct TC_GAME_API QuaternionData
{
    float x, y, z, w;

    QuaternionData() : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
    {
    }
    QuaternionData(float X, float Y, float Z, float W) : x(X), y(Y), z(Z), w(W)
    {
    }

    bool isUnit() const;
    static QuaternionData fromEulerAnglesZYX(float Z, float Y, float X);

    friend bool operator==(QuaternionData const& left, QuaternionData const& right)
    {
        return left.x == right.x && left.y == right.y && left.z == right.z && left.w == right.w;
    }

    friend bool operator!=(QuaternionData const& left, QuaternionData const& right)
    {
        return !(left == right);
    }
};

namespace UF
{
struct ObjectData : public IsUpdateFieldStructureTag, public HasChangesMask<4>
{
    UpdateField<int32, 0, 1> EntryID;
    struct EntryIDTag : ViewerDependentValueTag<int32> {};
    UpdateField<uint32, 0, 2> DynamicFlags;
    struct DynamicFlagsTag : ViewerDependentValueTag<uint32> {};
    UpdateField<float, 0, 3> Scale;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, IStatUpdate& update);
};

struct ItemEnchantment : public IsUpdateFieldStructureTag, public HasChangesMask<5>
{
    UpdateField<int32, 0, 1> ID;
    UpdateField<uint32, 0, 2> Duration;
    UpdateField<int16, 0, 3> Charges;
    UpdateField<uint16, 0, 4> Inactive;
    //UpdateField<uint8, 0, 4> Unk254;
    //UpdateField<uint8, 0, 5> Unk254_2;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ItemMod : public IsUpdateFieldStructureTag
{
    int32 Value;
    uint8 Type;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ItemModList : public IsUpdateFieldStructureTag, public HasChangesMask<1>
{
    DynamicUpdateField<UF::ItemMod, 0, 0> Values;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct ArtifactPower : public IsUpdateFieldStructureTag
{
    int16 ArtifactPowerID;
    uint8 PurchasedRank;
    uint8 CurrentRankWithBonus;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct SocketedGem : public IsUpdateFieldStructureTag, public HasChangesMask<20>
{
    UpdateField<int32, 0, 1> ItemID;
    UpdateField<uint8, 0, 2> Context;
    UpdateFieldArray<uint16, 16, 3, 4> BonusListIDs;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ItemData : public IsUpdateFieldStructureTag, public HasChangesMask<40>
{
    UpdateField<std::vector<int32>, 0, 1> BonusListIDs;
    DynamicUpdateField<UF::ArtifactPower, 0, 2> ArtifactPowers;
    DynamicUpdateField<UF::SocketedGem, 0, 3> Gems;
    UpdateField<ObjectGuid, 0, 4> Owner;
    UpdateField<ObjectGuid, 0, 5> ContainedIn;
    UpdateField<ObjectGuid, 0, 6> Creator;
    UpdateField<ObjectGuid, 0, 7> GiftCreator;
    UpdateField<uint32, 0, 8> StackCount;
    UpdateField<uint32, 0, 9> Expiration;
    UpdateField<uint32, 0, 10> DynamicFlags;
    //
    UpdateField<int32, 0, 11> PropertySeed;
    //
    UpdateField<int32, 0, 12> RandomPropertiesID;
    UpdateField<uint32, 0, 13> Durability;
    UpdateField<uint32, 0, 14> MaxDurability;
    UpdateField<uint32, 0, 15> CreatePlayedTime;
    UpdateField<uint8, 0, 16> Context;
    //32 -> 64
    UpdateField<int64, 0, 17> CreateTime;
    UpdateField<uint64, 0, 18> ArtifactXP;
    UpdateField<uint8, 0, 19> ItemAppearanceModID;
    //length 18 -> 20
    UpdateField<UF::ItemModList, 0, 20> Modifiers;
    UpdateField<uint32, 0, 21> DynamicFlags2;
    //
    UpdateField<uint16, 0, 22> DEBUGItemLevel;
    UpdateFieldArray<int32, 5, 23, 24> SpellCharges;
    UpdateFieldArray<UF::ItemEnchantment, 13, 29, 30> Enchantment;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ContainerData : public IsUpdateFieldStructureTag, public HasChangesMask<39>
{
    UpdateField<uint32, 0, 1> NumSlots;
    UpdateFieldArray<ObjectGuid, 36, 2, 3> Slots;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, IStatUpdate& update);
};

struct UnitChannel : public IsUpdateFieldStructureTag
{
    int32 SpellID;
    int32 SpellXSpellVisualID;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct VisibleItem : public IsUpdateFieldStructureTag, public HasChangesMask<4>
{
    UpdateField<int32, 0, 1> ItemID;
    //UpdateField<int32, 0, 2> ItemModifiedAppearanceID;
    UpdateField<uint16, 0, 2> ItemAppearanceModID;
    UpdateField<uint16, 0, 3> ItemVisual;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct PassiveSpellHistory : public IsUpdateFieldStructureTag
{
    int32 SpellID;
    int32 AuraSpellID;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct UnitData : public IsUpdateFieldStructureTag, public HasChangesMask<192>
{
    UpdateField<std::vector<uint32>, 0, 1> StateWorldEffectIDs;
    DynamicUpdateField<UF::PassiveSpellHistory, 0, 2> PassiveSpells;
    DynamicUpdateField<int32, 0, 3> WorldEffects;
    DynamicUpdateField<ObjectGuid, 0, 4> ChannelObjects;
    //
    UpdateField<int64, 0, 5> Health;
    UpdateField<int64, 0, 6> MaxHealth;
    UpdateField<int32, 0, 7> DisplayID;
    struct DisplayIDTag : ViewerDependentValueTag<int32> {};
    UpdateField<uint32, 0, 8> StateSpellVisualID;
    UpdateField<uint32, 0, 9> StateAnimID;
    UpdateField<uint32, 0, 10> StateAnimKitID;
    //UpdateField<uint32, 0, 9> StateWorldEffectsQuestObjectiveID;
    //UpdateField<int32, 0, 10> SpellOverrideNameID;
    UpdateField<ObjectGuid, 0, 11> Charm;
    UpdateField<ObjectGuid, 0, 12> Summon;
    UpdateField<ObjectGuid, 0, 13> Critter;
    UpdateField<ObjectGuid, 0, 14> CharmedBy;
    UpdateField<ObjectGuid, 0, 15> SummonedBy;
    UpdateField<ObjectGuid, 0, 16> CreatedBy;
    UpdateField<ObjectGuid, 0, 17> DemonCreator;
    UpdateField<ObjectGuid, 0, 18> LookAtControllerTarget;
    UpdateField<ObjectGuid, 0, 19> Target;
    UpdateField<ObjectGuid, 0, 20> BattlePetCompanionGUID;
    UpdateField<uint64, 0, 21> BattlePetDBID;
    UpdateField<UF::UnitChannel, 0, 22> ChannelData;
    UpdateField<uint32, 0, 23> SummonedByHomeRealm;
    UpdateField<uint8, 0, 24> Race;
    UpdateField<uint8, 0, 25> ClassId;
    UpdateField<uint8, 0, 26> PlayerClassId;
    UpdateField<uint8, 0, 27> Sex;
    UpdateField<uint8, 0, 28> DisplayPower;
    UpdateField<uint32, 0, 29> OverrideDisplayPowerID;
    //UpdateField<int64, 0, 30> Health;
    //UpdateField<int64, 0, 31> MaxHealth;s
    UpdateField<int32, 0, 30> Level;
    UpdateField<int32, 0, 31> EffectiveLevel;
    UpdateField<int32, 32, 33> ContentTuningID;
    UpdateField<int32, 32, 34> ScalingLevelMin;
    UpdateField<int32, 32, 35> ScalingLevelMax;
    UpdateField<int32, 32, 36> ScalingLevelDelta;
    UpdateField<int32, 32, 37> ScalingFactionGroup;
    UpdateField<int32, 32, 38> ScalingHealthItemLevelCurveID;
    UpdateField<int32, 32, 39> ScalingDamageItemLevelCurveID;
    UpdateField<int32, 32, 40> FactionTemplate;
    struct FactionTemplateTag : ViewerDependentValueTag<int32> {};
    UpdateField<uint32, 32, 41> Flags;
    struct FlagsTag : ViewerDependentValueTag<uint32> {};
    UpdateField<uint32, 32, 42> Flags2;
    UpdateField<uint32, 32, 43> Flags3;
    UpdateField<uint32, 32, 44> AuraState;
    struct AuraStateTag : ViewerDependentValueTag<uint32> {};
    UpdateField<uint32, 32, 45> RangedAttackRoundBaseTime;
    UpdateField<float, 32, 46> BoundingRadius;
    UpdateField<float, 32, 47> CombatReach;
    UpdateField<float, 32, 48> DisplayScale;
    //UpdateField<int32, 32, 51> CreatureFamily;
    //UpdateField<int32, 32, 52> CreatureType;
    UpdateField<int32, 32, 49> NativeDisplayID;
    UpdateField<float, 32, 50> NativeXDisplayScale;
    UpdateField<int32, 32, 51> MountDisplayID;
    //UpdateField<int32, 32, 56> CosmeticMountDisplayID;
    UpdateField<float, 32, 52> MinDamage;
    UpdateField<float, 32, 53> MaxDamage;
    UpdateField<float, 32, 54> MinOffHandDamage;
    UpdateField<float, 32, 55> MaxOffHandDamage;
    UpdateField<uint8, 32, 56> StandState;
    UpdateField<uint8, 32, 57> PetTalentPoints;
    UpdateField<uint8, 32, 58> VisFlags;
    UpdateField<uint8, 32, 59> AnimTier;
    UpdateField<uint32, 32, 60> PetNumber;
    UpdateField<uint32, 32, 61> PetNameTimestamp;
    UpdateField<uint32, 32, 62> PetExperience;
    UpdateField<uint32, 32, 63> PetNextLevelExperience;
    UpdateField<float, 64, 65> ModCastingSpeed;
    //UpdateField<float, 64, 71> ModCastingSpeedNeg;
    UpdateField<float, 64, 66> ModSpellHaste;
    UpdateField<float, 64, 67> ModHaste;
    UpdateField<float, 64, 68> ModRangedHaste;
    UpdateField<float, 64, 69> ModHasteRegen;
    UpdateField<float, 64, 70> ModTimeRate;
    UpdateField<int32, 64, 71> CreatedBySpell;
    UpdateField<int32, 64, 72> EmoteState;
    //
    UpdateField<uint16, 64, 73> TrainingPointsUsed;
    UpdateField<uint16, 64, 74> TrainingPointsTotal;
    UpdateField<int32, 64, 75> BaseMana;
    UpdateField<int32, 64, 76> BaseHealth;
    UpdateField<uint8, 64, 77> SheatheState;
    UpdateField<uint8, 64, 78> PvpFlags;
    struct PvpFlagsTag : ViewerDependentValueTag<uint8> {};
    UpdateField<uint8, 64, 79> PetFlags;
    UpdateField<uint8, 64, 80> ShapeshiftForm;
    UpdateField<int32, 64, 81> AttackPower;
    UpdateField<int32, 64, 82> AttackPowerModPos;
    UpdateField<int32, 64, 83> AttackPowerModNeg;
    UpdateField<float, 64, 84> AttackPowerMultiplier;
    UpdateField<int32, 64, 85> RangedAttackPower;
    UpdateField<int32, 64, 86> RangedAttackPowerModPos;
    UpdateField<int32, 64, 87> RangedAttackPowerModNeg;
    UpdateField<float, 64, 88> RangedAttackPowerMultiplier;

    //UpdateField<int32, 64, 93> MainHandWeaponAttackPower;
    //UpdateField<int32, 64, 94> OffHandWeaponAttackPower;
    //UpdateField<int32, 64, 95> RangedWeaponAttackPower;

    UpdateField<int32, 64, 89> SetAttackSpeedAura;
    UpdateField<float, 64, 90> Lifesteal;
    UpdateField<float, 64, 91> MinRangedDamage;
    UpdateField<float, 64, 92> MaxRangedDamage;
    
    //UpdateField<float, 96, 101> ManaCostModifierModifier;

    UpdateField<float, 64, 93> MaxHealthModifier;
    UpdateField<float, 64, 94> HoverHeight;
    UpdateField<int32, 64, 95> MinItemLevelCutoff;
    UpdateField<int32, 96, 97> MinItemLevel;
    UpdateField<int32, 96, 98> MaxItemLevel;

    //UpdateField<int32, 96, 107> AzeriteItemLevel;

    UpdateField<int32, 96, 99> WildBattlePetLevel;
    UpdateField<uint32, 96, 100> BattlePetCompanionNameTimestamp;
    UpdateField<int32, 96, 101> InteractSpellID;
    UpdateField<int32, 96, 102> ScaleDuration;
    UpdateField<int32, 96, 103> LooksLikeMountID;
    UpdateField<int32, 96, 104> LooksLikeCreatureID;
    UpdateField<int32, 96, 105> LookAtControllerID;

    //UpdateField<int32, 96, 115> TaxiNodesID;

    UpdateField<ObjectGuid, 96, 106> GuildGUID;
    UpdateField<ObjectGuid, 96, 107> SkinningOwnerGUID;
    //UpdateField<uint32, 96, 118> SilencedSchoolMask;
    //
    UpdateField<uint32, 96, 108> CurrentAreaID;
    UpdateField<ObjectGuid, 96, 109> ComboTarget;
    

    UpdateFieldArray<uint32, 2, 110, 111> NpcFlags;
    struct NpcFlagsTag : ViewerDependentValueTag<uint32> {};
    //
    UpdateFieldArray<float, 10, 112, 113> Unk340;
    UpdateFieldArray<float, 10, 112, 120> Unk340_2;
    
    UpdateFieldArray<int32, 10, 112, 127> Power;
    UpdateFieldArray<int32, 10, 112, 134> MaxPower;
    UpdateFieldArray<float, 10, 112, 141> ModPowerRegen;

    //UpdateFieldArray<float, 6, 122, 141> PowerRegenInterruptedFlatModifier;

    UpdateFieldArray<UF::VisibleItem, 3, 148, 149> VirtualItems;
    UpdateFieldArray<uint32, 2, 152, 153> AttackRoundBaseTime;
    //array length  4->5
    UpdateFieldArray<int32, 5, 155, 156> Stats;
    UpdateFieldArray<int32, 5, 155, 161> StatPosBuff;
    UpdateFieldArray<int32, 5, 155, 166> StatNegBuff;
    
    UpdateFieldArray<int32, 7, 171, 172> Resistances;

    //UpdateFieldArray<int32, 7, 167, 175> BonusResistanceMods;

    UpdateFieldArray<int32, 7, 171, 179> PowerCostModifier;
    //
    UpdateFieldArray<float, 7, 171, 186> PowerCostMultiplier;
    //
    UpdateFieldArray<int32, 7, 171, 193> ResistanceBuffModsPositive;
    //
    UpdateFieldArray<int32, 7, 171, 200> ResistanceBuffModsNegative;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, IStatUpdate& update);
};

struct ChrCustomizationChoice : public IsUpdateFieldStructureTag
{
    uint32 ChrCustomizationOptionID;
    uint32 ChrCustomizationChoiceID;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct QuestLog : public IsUpdateFieldStructureTag, public HasChangesMask<31>
{
    UpdateField<uint64, 0, 1> EndTime;
    UpdateField<int32, 0, 2> QuestID;
    UpdateField<uint32, 0, 3> StateFlags;
    UpdateField<uint32, 0, 4> AcceptTime;

    //UpdateField<uint32, 0, 5> Field_10;

    UpdateFieldArray<uint16, 24, 5, 5> ObjectiveProgress;

    void Reset()
    {
        QuestID._value = 0;
        StateFlags._value = 0;
        EndTime._value = 0;
        AcceptTime._value = 0;
        for (int i = 0; i < 24; i++)
        {
            ObjectiveProgress[i] = 0;
        }
    }

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, uint32 index, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, uint32 index, IStatUpdate& update);
};

struct ArenaCooldown : public IsUpdateFieldStructureTag, public HasChangesMask<8>
{
    UpdateField<int32, 0, 1> SpellID;
    UpdateField<int32, 0, 2> ItemID;
    UpdateField<int32, 0, 3> Charges;
    UpdateField<uint32, 0, 4> Flags;
    UpdateField<uint32, 0, 5> StartTime;
    UpdateField<uint32, 0, 6> EndTime;
    UpdateField<uint32, 0, 7> NextChargeTime;
    UpdateField<uint8, 0, 8> MaxCharges;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct DeclinedNames : public IsUpdateFieldStructureTag, public HasChangesMask<8>
{
    UpdateFieldArray<std::string, 5, 0, 8> names;
    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct CustomTabardInfo : public IsUpdateFieldStructureTag, public HasChangesMask<8>
{
    UpdateField<int32, 0, 1> EmblemStyle;
    UpdateField<int32, 0, 2> EmblemColor;
    UpdateField<int32, 0, 3> BorderStyle;
    UpdateField<uint32, 0, 4> BorderColor;
    UpdateField<uint32, 0, 5> BackgroundColor;    
    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};


struct PlayerData : public IsUpdateFieldStructureTag, public HasChangesMask<192>
{
    //UpdateField<bool, 0, 1> HasQuestSession;
    //UpdateField<bool, 0, 2> HasLevelLink;

    DynamicUpdateField<UF::ChrCustomizationChoice, 0, 1> Customizations;
    DynamicUpdateField<UF::ArenaCooldown, 0, 2> ArenaCooldowns;
    DynamicUpdateField<uint32, 0, 3> VisualItemReplacements;
    UpdateField<ObjectGuid, 0, 4> DuelArbiter;
    UpdateField<ObjectGuid, 0, 5> WowAccount;
    UpdateField<ObjectGuid, 0, 6> LootTargetGUID;
    UpdateField<uint32, 0, 7> PlayerFlags;
    UpdateField<uint32, 0, 8> PlayerFlagsEx;
    UpdateField<uint32, 0, 9> GuildRankID;
    UpdateField<uint32, 0, 10> GuildDeleteDate;
    UpdateField<int32, 0, 11> GuildLevel;
    UpdateField<uint8, 0, 12> PartyType;
    UpdateField<uint8, 0, 13> NativeSex;
    UpdateField<uint8, 0, 14> Inebriation;
    UpdateField<uint8, 0, 15> PvpTitle;
    UpdateField<uint8, 0, 16> ArenaFaction;
    //
    UpdateField<uint8, 0, 17> PvpRank;
    //
    UpdateField<uint32, 0, 18> Unk254;

    UpdateField<uint32, 0, 19> DuelTeam;
    UpdateField<int32, 0, 20> GuildTimeStamp;
    UpdateField<int32, 0, 21> PlayerTitle;
    UpdateField<int32, 0, 22> FakeInebriation;
    UpdateField<uint32, 0, 23> VirtualPlayerRealm;
    UpdateField<uint32, 0, 24> CurrentSpecID;
    UpdateField<int32, 0, 25> TaxiMountAnimKitID;
    UpdateField<uint8, 0, 26> CurrentBattlePetBreedQuality;
    UpdateField<int32, 0, 27> HonorLevel;

    //UpdateField<int32, 0, 28> Field_B0;
    //UpdateField<int32, 0, 29> Field_B4;
    //UpdateField<UF::CTROptions, 0, 30> CtrOptions;
    //UpdateField<int32, 0, 31> CovenantID;
    //UpdateField<int32, 32, 33> SoulbindID;
    //length 125->25
    UpdateFieldArray<UF::QuestLog, 25, 27, 28> QuestLog;
    UpdateFieldArray<UF::VisibleItem, 19, 53, 54> VisibleItems;
    //length 4->6
    UpdateFieldArray<float, 6, 73, 74> AvgItemLevel;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, IStatUpdate& update);
};

struct SkillInfo : public IsUpdateFieldStructureTag, public HasChangesMask<1793>
{
    UpdateFieldArray<uint16, 256, 0, 1> SkillLineID;
    UpdateFieldArray<uint16, 256, 0, 257> SkillStep;
    UpdateFieldArray<uint16, 256, 0, 513> SkillRank;
    UpdateFieldArray<uint16, 256, 0, 769> SkillStartingRank;
    UpdateFieldArray<uint16, 256, 0, 1025> SkillMaxRank;
    UpdateFieldArray<int16, 256, 0, 1281> SkillTempBonus;
    UpdateFieldArray<uint16, 256, 0, 1537> SkillPermBonus;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, IStatUpdate& update);
};

struct RestInfo : public IsUpdateFieldStructureTag, public HasChangesMask<3>
{
    UpdateField<uint32, 0, 1> Threshold;
    UpdateField<uint8, 0, 2> StateID;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct PVPInfo : public IsUpdateFieldStructureTag, public HasChangesMask<10>
{
    UpdateField<bool, 0, 1> Disqualified;
    UpdateField<uint8, 0, 2> Bracket;
    UpdateField<uint32, 0, 3> PvpRatingID;
    UpdateField<uint32, 0, 4> WeeklyPlayed;
    UpdateField<uint32, 0, 5> WeeklyWon;
    UpdateField<uint32, 0, 6> SeasonPlayed;
    UpdateField<uint32, 0, 7> SeasonWon;
    UpdateField<uint32, 0, 8> Rating;
    UpdateField<uint32, 0, 9> WeeklyBestRating;
    UpdateField<uint32, 0, 10> SeasonBestRating;
    UpdateField<uint32, 0, 11> PvpTierID;
    UpdateField<uint32, 0, 12> WeeklyBestWinPvpTierID;
    UpdateField<uint32, 0, 13> Field_28;
    UpdateField<uint32, 0, 14> Field_2C;
    UpdateField<uint32, 0, 15> WeeklyRoundsPlayed;
    UpdateField<uint32, 0, 16> WeeklyRoundsWon;
    UpdateField<uint32, 0, 17> SeasonRoundsPlayed;
    UpdateField<uint32, 0, 18> SeasonRoundsWon;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct CharacterRestriction : public IsUpdateFieldStructureTag
{
    int32 Field_0;
    int32 Field_4;
    int32 Field_8;
    uint32 Type;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct SpellPctModByLabel : public IsUpdateFieldStructureTag
{
    int32 ModIndex;
    float ModifierValue;
    int32 LabelID;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct SpellFlatModByLabel : public IsUpdateFieldStructureTag
{
    int32 ModIndex;
    int32 ModifierValue;
    int32 LabelID;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct Research : public IsUpdateFieldStructureTag
{
    int16 ResearchProjectID;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct GlyphInfo : public IsUpdateFieldStructureTag, public HasChangesMask<3>
{
    UpdateField<uint32, 0, 1> GlyphSlot;
    UpdateField<uint32, 0, 2> Glyph;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct TraitEntry : public IsUpdateFieldStructureTag, public HasChangesMask<5>
{
    UpdateField<int32, 0, 1> TraitNodeID;
    UpdateField<int32, 0, 2> TraitNodeEntryID;
    UpdateField<int32, 0, 3> Rank;
    UpdateField<int32, 0, 4> GrantedRanks;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct TraitConfig : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    UpdateField<int32, 0, 1> ID;
    UpdateField<int32, 0, 2> Type;
    UpdateField<int32, 0, 3> SkillLineID;
    UpdateField<int32, 0, 4> ChrSpecializationID;
    UpdateField<int32, 0, 5> CombatConfigFlags;
    UpdateField<int32, 0, 6> LocalIdentifier;
    UpdateField<int32, 0, 7> TraitSystemID;
    DynamicUpdateField<UF::TraitEntry, 0, 14> Entries;
    UpdateField<std::string, 0, 8> name;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct StablePetInfo : public IsUpdateFieldStructureTag, public HasChangesMask<5>
{
    UpdateField<uint32, 0, 1> PetSlot;
    UpdateField<uint32, 0, 2> PetNumber;
    UpdateField<uint32, 0, 3> CreatureID;
    UpdateField<uint32, 0, 4> DisplayID;
    UpdateField<uint32, 0, 5> ExperienceLevel;
    UpdateField<uint8, 0, 6> PetFlags;
    UpdateField<std::string, 0, 7> Name;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct StableInfo : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    UpdateField<WoWGUID, 0, 1> StableMaster;
    DynamicUpdateField<UF::StablePetInfo, 0, 2> Pets;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct CompletedProject : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    UpdateField<uint32, 0, 1> ProjectID;
    UpdateField<int64, 0, 2> FirstCompleted;
    UpdateField<uint32, 0, 3> CompletionCount;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct ResearchHistory : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    DynamicUpdateField<UF::CompletedProject, 0, 1> CompletedProjects;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct PlayerDataElement : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct BankTabSettings : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};
struct CategoryCooldownMod : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    UpdateField<int32, 0, 1> SpellCategoryID;
    UpdateField<int32, 0, 2> ModCooldown;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct WeeklySpellUse : public IsUpdateFieldStructureTag, public HasChangesMask<9>
{
    UpdateField<int32, 0, 1> SpellCategoryID;
    UpdateField<uint8, 0, 2> Uses;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ActivePlayerData : public IsUpdateFieldStructureTag, public HasChangesMask<1494>
{
    UpdateFieldArray<DynamicUpdateField<uint64, 0, 0>, 8, 0, 0> DataFlags;
    UpdateField<bool, 0, 1> InsertItemsLeftToRight;
    DynamicUpdateField<UF::PlayerDataElement, 17, 18> CharacterDataElements;
    DynamicUpdateField<UF::PlayerDataElement, 17, 18> AccountDataElements;
    DynamicUpdateField<UF::BankTabSettings, 17, 18> AccountBankTabSettings;
    UpdateFieldArray<DynamicUpdateFieldBase<UF::Research>, 1, 17, 18> Research;
    DynamicUpdateField<uint64, 0, 2> KnownTitles;
    DynamicUpdateField<uint16, 0, 3> ResearchSites;
    DynamicUpdateField<uint32, 0, 4> ResearchSiteProgress;
    DynamicUpdateField<int32, 0, 5> DailyQuestsCompleted;
    DynamicUpdateField<int32, 0, 6> AvailableQuestLineXQuestIDs;
    DynamicUpdateField<int32, 0, 7> Unk254;
    DynamicUpdateField<int32, 0, 8> Heirlooms;
    DynamicUpdateField<uint32, 0, 9> HeirloomFlags;
    DynamicUpdateField<int32, 0, 10> Toys;
    DynamicUpdateField<uint32, 0, 11> Transmog;
    DynamicUpdateField<int32, 0, 12> ConditionalTransmog;
    DynamicUpdateField<int32, 0, 13> SelfResSpells;
    DynamicUpdateField<UF::SpellPctModByLabel, 0, 15> SpellPctModByLabel;
    DynamicUpdateField<UF::SpellFlatModByLabel, 0, 16> SpellFlatModByLabel;
    DynamicUpdateField<UF::CharacterRestriction, 0, 14> CharacterRestrictions;

    UpdateField<ObjectGuid, 0, 19> FarsightObject;
    UpdateField<ObjectGuid, 0, 20> SummonedBattlePetGUID;
    UpdateField<uint64, 0, 21> Coinage;
    UpdateField<int32, 0, 22> XP;
    UpdateField<int32, 0, 23> NextLevelXP;
    UpdateField<int32, 0, 24> TrialXP;
    UpdateField<UF::SkillInfo, 0, 25> Skill;
    UpdateField<int32, 0, 26> CharacterPoints;
    UpdateField<int32, 0, 27> MaxTalentTiers;
    UpdateField<uint32, 0, 28> TrackCreatureMask;
    UpdateField<float, 0, 29> MainhandExpertise;
    UpdateField<float, 0, 30> OffhandExpertise;
    UpdateField<float, 0, 31> RangedExpertise;
    UpdateField<float, 0, 32> CombatRatingExpertise;
    UpdateField<float, 0, 33> BlockPercentage;
    UpdateField<float, 34, 35> DodgePercentage;
    UpdateField<float, 34, 36> DodgePercentageFromAttribute;
    UpdateField<float, 34, 37> ParryPercentage;
    UpdateField<float, 34, 38> ParryPercentageFromAttribute;
    UpdateField<float, 34, 39> CritPercentage;
    UpdateField<float, 34, 40> RangedCritPercentage;
    UpdateField<float, 34, 41> OffhandCritPercentage;
    UpdateField<int32, 34, 42> ShieldBlock;

    UpdateField<float, 34, 43> Mastery;
    UpdateField<float, 34, 44> Speed;
    UpdateField<float, 34, 45> Avoidance;
    UpdateField<float, 34, 46> Sturdiness;
    UpdateField<float, 34, 47> Unk340_3;
    UpdateField<int32, 34, 48> Versatility;
    UpdateField<float, 34, 49> VersatilityBonus;
    UpdateField<float, 34, 50> PvpPowerDamage;
    UpdateField<float, 34, 51> PvpPowerHealing;
    UpdateField<int32, 34, 52> ModHealingDonePos;
    UpdateField<float, 34, 53> ModHealingPercent;
    UpdateField<float, 34, 54> ModHealingDonePercent;
    UpdateField<float, 34, 55> ModPeriodicHealingDonePercent;
    UpdateField<float, 34, 56> ModSpellPowerPercent;
    UpdateField<float, 34, 57> ModResiliencePercent;
    UpdateField<float, 34, 58> OverrideSpellPowerByAPPercent;
    UpdateField<float, 34, 59> OverrideAPBySpellPowerPercent;
    UpdateField<int32, 34, 60> ModTargetResistance;
    UpdateField<int32, 34, 61> ModTargetPhysicalResistance;
    UpdateField<uint32, 34, 62> LocalFlags;
    UpdateField<uint8, 34, 63> GrantableLevels;
    UpdateField<uint8, 34, 64> MultiActionBars;
    UpdateField<uint8, 34, 65> LifetimeMaxRank;
    UpdateField<uint8, 66, 67> NumRespecs;
    UpdateField<int32, 66, 68> AmmoID;
    UpdateField<uint32, 66, 69> PvpMedals;
    UpdateField<uint16, 66, 70> TodayHonorableKills;
    UpdateField<uint16, 66, 71> TodayDishonorableKills;
    UpdateField<uint16, 66, 72> YesterdayHonorableKills;
    UpdateField<uint16, 66, 73> YesterdayDishonorableKills;
    UpdateField<uint16, 66, 74> LastWeekHonorableKills;
    UpdateField<uint16, 66, 75> LastWeekDishonorableKills;
    UpdateField<uint16, 66, 76> ThisWeekHonorableKills;
    UpdateField<uint16, 66, 77> ThisWeekDishonorableKills;
    UpdateField<uint32, 66, 78> ThisWeekContribution;
    UpdateField<uint32, 66, 79> LifetimeHonorableKills;
    UpdateField<uint32, 66, 80> LifetimeDishonorableKills;
    UpdateField<uint32, 66, 81> YesterdayContribution;
    UpdateField<uint32, 66, 82> LastWeekContribution;
    UpdateField<uint32, 66, 83> LastWeekRank;
    UpdateField<int32, 66, 84> WatchedFactionIndex;
    UpdateField<int32, 66, 85> MaxLevel;
    UpdateField<int32, 66, 86> ScalingPlayerLevelDelta;
    UpdateField<int32, 66, 87> MaxCreatureScalingLevel;
    UpdateField<int32, 66, 88> PetSpellPower;
    UpdateField<float, 66, 89> UiHitModifier;
    UpdateField<float, 66, 90> UiSpellHitModifier;
    UpdateField<int32, 66, 91> HomeRealmTimeOffset;
    UpdateField<float, 66, 92> ModPetHaste;
    UpdateField<uint8, 66, 93> LocalRegenFlags;
    UpdateField<uint8, 66, 94> AuraVision;
    UpdateField<uint8, 66, 95> NumBackpackSlots;
    UpdateField<int32, 66, 96> OverrideSpellsID;
    UpdateField<int32, 66, 97> LfgBonusFactionID;
    UpdateField<uint16, 98, 99> LootSpecID;
    UpdateField<uint32, 98, 100> OverrideZonePVPType;
    UpdateField<int32, 98, 101> Honor;
    UpdateField<int32, 98, 102> HonorNextLevel;
    UpdateField<int32, 98, 103> PvpTierMaxFromWins;
    UpdateField<int32, 98, 104> PvpLastWeeksTierMaxFromWins;
    UpdateField<uint8, 98, 105> NumBankSlots;
    UpdateField<int32, 98, 106> TransportServerTime;
    UpdateField<uint16, 98, 107> GlyphsEnabled;
    UpdateField<uint8, 98, 108> LfgRoles;
    UpdateFieldArray<ObjectGuid, 129 + 12, 109, 110> InvSlots;
    UpdateFieldArray<uint32, 2, 239, 240> TrackResourceMask;
    UpdateFieldArray<float, 7, 242, 243> SpellCritPercentage;
    UpdateFieldArray<int32, 7, 242, 250> ModDamageDonePos;
    UpdateFieldArray<int32, 7, 242, 257> ModDamageDoneNeg;
    UpdateFieldArray<float, 7, 242, 264> ModDamageDonePercent;
    UpdateFieldArray<UF::RestInfo, 2, 512, 513> RestInfo;
    UpdateFieldArray<float, 3, 515, 516> WeaponDmgMultipliers;
    UpdateFieldArray<float, 3, 515, 519> WeaponAtkSpeedMultipliers;
    UpdateFieldArray<uint32, 12, 522, 523> BuybackPrice;
    UpdateFieldArray<int64, 12, 522, 535> BuybackTimestamp;
    UpdateFieldArray<int32, 32, 547, 548> CombatRatings;
    UpdateFieldArray<UF::PVPInfo, 9, 580, 581> PvpInfo;
    UpdateFieldArray<uint32, 4, 587, 588> NoReagentCostMask;
    UpdateFieldArray<int32, 2, 592, 593> ProfessionSkillLine;
    UpdateFieldArray<uint32, 4, 595, 596> BagSlotFlags;
    UpdateFieldArray<uint32, 7, 600, 601> BankBagSlotFlags;
    UpdateFieldArray<uint64, 950, 608, 609> QuestCompleted;
    UpdateFieldArray<UF::GlyphInfo, 9, 1484, 1485> GlyphInfos;
    DynamicUpdateField<UF::QuestLog, 0, 14> TaskQuests;
    DynamicUpdateField<UF::TraitConfig, 0, 14> TraitConfigs;
    UpdateField<UF::StableInfo, 0, 43> StableInfo;
    UpdateField<UF::ResearchHistory, 0, 43> ResearchHistory;
    DynamicUpdateField<UF::CategoryCooldownMod, 0, 43> CategoryCooldownMods;
    DynamicUpdateField<UF::WeeklySpellUse, 0, 43> WeeklySpellUses;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update);
    void ReadUpdate(ByteBuffer& data, IStatUpdate& update);

};

struct GameObjectData : public IsUpdateFieldStructureTag, public HasChangesMask<20>
{
    UpdateField<std::vector<uint32>, 0, 1> StateWorldEffectIDs;
    DynamicUpdateField<int32, 0, 2> EnableDoodadSets;
    UpdateField<int32, 0, 3> DisplayID;
    UpdateField<uint32, 0, 4> SpellVisualID;
    UpdateField<uint32, 0, 5> StateSpellVisualID;
    UpdateField<uint32, 0, 6> SpawnTrackingStateAnimID;
    UpdateField<uint32, 0, 7> SpawnTrackingStateAnimKitID;
    UpdateField<ObjectGuid, 0, 8> CreatedBy;
    UpdateField<ObjectGuid, 0, 9> GuildGUID;
    UpdateField<uint32, 0, 10> Flags;
    struct FlagsTag : ViewerDependentValueTag<uint32> {};
    UpdateField<QuaternionData, 0, 11> ParentRotation;
    UpdateField<int32, 0, 12> FactionTemplate;
    //new order here 
    UpdateField<int32, 0, 13> Level;
    UpdateField<int8, 0, 14> State;
    UpdateField<int8, 0, 15> TypeID;
    UpdateField<uint8, 0, 16> PercentHealth;
    UpdateField<uint32, 0, 17> ArtKit;
    UpdateField<uint32, 0, 18> CustomParam;
    //level old order  here
    DynamicUpdateField<int32, 0, 19> WorldEffects;

    //UpdateField<uint32, 0, 20> AnimGroupInstance;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct DynamicObjectData : public IsUpdateFieldStructureTag, public HasChangesMask<7>
{
    UpdateField<ObjectGuid, 0, 1> Caster;
    //type order here
    UpdateField<uint8, 0, 2> Type;
    UpdateField<int32, 0, 3> SpellXSpellVisualID;
    UpdateField<int32, 0, 4> SpellID;
    UpdateField<float, 0, 5> Radius;
    UpdateField<uint32, 0, 6> CastTime;
    //old type order here


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct CorpseData : public IsUpdateFieldStructureTag, public HasChangesMask<40>
{
    DynamicUpdateField<UF::ChrCustomizationChoice, 0, 1> Customizations;
    UpdateField<uint32, 0, 2> DynamicFlags;
    UpdateField<ObjectGuid, 0, 3> Owner;
    UpdateField<ObjectGuid, 0, 4> PartyGUID;
    UpdateField<ObjectGuid, 0, 5> GuildGUID;
    UpdateField<uint32, 0, 6> DisplayID;
    UpdateField<uint8, 0, 7> RaceID;
    UpdateField<uint8, 0, 8> Sex;
    UpdateField<uint8, 0, 9> Class;
    UpdateField<uint32, 0, 10> Flags;
    UpdateField<int32, 0, 11> FactionTemplate;
    
    //UpdateField<uint32, 0, 12> StateSpellVisualKitID;
    
    UpdateFieldArray<uint32, 19, 12, 13> Items;



    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ScaleCurve : public IsUpdateFieldStructureTag, public HasChangesMask<7>
{
    UpdateField<bool, 0, 1> OverrideActive;
    UpdateField<uint32, 0, 2> StartTimeOffset;
    UpdateField<uint32, 0, 3> ParameterCurve;
    UpdateFieldArray<TaggedPosition<Position::XY>, 2, 4, 5> Points;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};


struct VisualAnim : public IsUpdateFieldStructureTag, public HasChangesMask<5>
{
    UpdateField<bool, 0, 1> Field_C;
    UpdateField<uint32, 0, 2> AnimationDataID;
    UpdateField<uint32, 0, 3> AnimKitID;
    UpdateField<uint32, 0, 4> AnimProgress;

    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct AreaTriggerData : public IsUpdateFieldStructureTag, public HasChangesMask<14>
{
    UpdateField<UF::ScaleCurve, 0, 1> OverrideScaleCurve;
    UpdateField<UF::ScaleCurve, 0, 2> ExtraScaleCurve;
    UpdateField<UF::ScaleCurve, 0, 2> OverrideMoveCurveX;
    UpdateField<UF::ScaleCurve, 0, 2> OverrideMoveCurveY;
    UpdateField<UF::ScaleCurve, 0, 2> OverrideMoveCurveZ;
    UpdateField<ObjectGuid, 0, 3> Caster;
    UpdateField<uint32, 0, 4> Duration;
    UpdateField<uint32, 0, 5> TimeToTarget;
    UpdateField<uint32, 0, 6> TimeToTargetScale;
    UpdateField<uint32, 0, 7> TimeToTargetExtraScale;
    UpdateField<uint32, 0, 7> TimeToTargetPos;
    UpdateField<int32, 0, 8> SpellID;
    UpdateField<int32, 0, 9> SpellForVisuals;
    UpdateField<int32, 0, 10> SpellXSpellVisualID;
    UpdateField<float, 0, 11> BoundsRadius2D;
    UpdateField<uint32, 0, 12> DecalPropertiesID;
    UpdateField<ObjectGuid, 0, 13> CreatingEffectGUID;
    //
    UpdateField<ObjectGuid, 0, 14> Field_80;
    //
    UpdateField<UF::VisualAnim, 0, 15> VisualAnim;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct SceneObjectData : public IsUpdateFieldStructureTag, public HasChangesMask<5>
{
    UpdateField<int32, 0, 1> ScriptPackageID;
    UpdateField<uint32, 0, 2> RndSeedVal;
    UpdateField<ObjectGuid, 0, 3> CreatedBy;
    UpdateField<uint32, 0, 4> SceneType;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
    void ClearChangesMask();
};

struct ConversationLine : public IsUpdateFieldStructureTag
{
    int32 ConversationLineID;
    uint32 StartTime;
    struct StartTimeTag : ViewerDependentValueTag<uint32> {};
    int32 UiCameraID;
    uint8 ActorIndex;
    uint8 Flags;
    //uint8 ChatType;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ConversationActor : public IsUpdateFieldStructureTag
{
    uint32 Type;
    int32 Id;
    ObjectGuid ActorGUID;
    uint32 CreatureID;
    uint32 CreatureDisplayInfoID;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

struct ConversationData : public IsUpdateFieldStructureTag, public HasChangesMask<5>
{
    UpdateField<std::vector<UF::ConversationLine>, 0, 1> Lines;
    DynamicUpdateField<UF::ConversationActor, 0, 2> Actors;
    UpdateField<int32, 0, 3> LastLineEndTime;
    struct LastLineEndTimeTag : ViewerDependentValueTag<int32> {};
    UpdateField<uint32, 0, 4> Progress;


    void ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags);
    void ReadUpdate(ByteBuffer& data);
};

}

#endif // UpdateFields_h__
