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

#include "UpdateFields.h"
#include "ByteBuffer.h"

#if TRINITY_COMPILER == TRINITY_COMPILER_GNU
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#else
#pragma warning(push)
#pragma warning(disable: 4100)
#endif

namespace UF
{

    template<typename T>
    T& EnsureCapasity(std::vector<T> values, uint32 index)
    {
        values.emplace(values.begin() + index);

        return values[index];
    }


void ObjectData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update)
{
    data >> EntryID._value;
    data >> DynamicFlags._value;
    data >> Scale._value;
    //update.OnObjectDynamicFlags(0, DynamicFlags);
}

void ObjectData::ReadUpdate(ByteBuffer& data, IStatUpdate& update)
{
    uint32 mask = data.ReadBits(4);
    UpdateMask<4> changesMask(mask);
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> EntryID._value;
        }
        if (changesMask[2])
        {
            uint32 old = DynamicFlags;
            data >> DynamicFlags._value;
            update.OnObjectDynamicFlags(old, DynamicFlags);  
        }
        if (changesMask[3])
        {
            data >> Scale._value;
        }
    }
}

void ItemEnchantment::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ID._value;
    data >> Duration._value;
    data >> Charges._value;
    data >> Inactive._value;
    //data >> Unk254._value;
    //data >> Unk254_2._value;
}

void ItemEnchantment::ReadUpdate(ByteBuffer& data)
{
    uint32 mask = data.ReadBits(5);
    UpdateMask<5> changesMask(mask);
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> ID._value;
        }
        if (changesMask[2])
        {
            data >> Duration._value;
        }
        if (changesMask[3])
        {
            data >> Charges._value;
        }
        if (changesMask[4])
        {
            data >> Inactive._value;
            //data >> Unk254._value;
        }
        //if (changesMask[5])
        //{
        //    data >> Unk254_2._value;
        //}
    }
}

void ItemMod::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> Type;
    data >> Value;
}

void ItemMod::ReadUpdate(ByteBuffer& data)
{
    data >> Type;
    data >> Value;
}


void ItemModList::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    uint32 size = data.ReadBits(6);
    data.ResetBits();
    for (std::size_t i = 0; i < size; ++i)
    {
        Values[i].ReadCreate(data, fieldVisibilityFlags);
    }
}

void ItemModList::ReadUpdate(ByteBuffer& data)
{
    uint32 mask = data.ReadBits(1);
    UpdateMask<1> changesMask(mask);
    uint32 size = 0;

    if (changesMask[0])
    {
        if (changesMask[0])
        {
            Values.ReadUpdateMask(data, 6);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[0])
        {
            for (std::size_t i = 0; i < Values.UpdatedSize(); ++i)
            {
                if (Values.HasChanged(i))
                {
                    Values[i].ReadUpdate(data);
                }
            }
        }
    }
}

void ArtifactPower::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ArtifactPowerID;
    data >> PurchasedRank;
    data >> CurrentRankWithBonus;
}

void ArtifactPower::ReadUpdate(ByteBuffer& data)
{
    data >> ArtifactPowerID;
    data >> PurchasedRank;
    data >> CurrentRankWithBonus;
}

void SocketedGem::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ItemID._value;
    for (std::size_t i = 0; i < 16; ++i)
    {
        data >> BonusListIDs[i];
    }
    data >> Context._value;
}

void SocketedGem::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<32> changesMask;
    if (data.ReadBit())
        changesMask.Update(data.ReadBits(32));
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> ItemID._value;
        }
        if (changesMask[2])
        {
            data >> Context._value;
        }
    }
    if (changesMask[3])
    {
        for (std::size_t i = 0; i < 16; ++i)
        {
            if (changesMask[4 + i])
            {
                data >> BonusListIDs[i];
            }
        }
    }
}

void ItemData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
 
    data >> Owner._value;
    data >> ContainedIn._value;
    data >> Creator._value;
    data >> GiftCreator._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> StackCount._value;
        data >> Expiration._value;
        for (std::size_t i = 0; i < 5; ++i)
        {
            data >> SpellCharges[i];
        }
    }
    data >> DynamicFlags._value;
    for (std::size_t i = 0; i < 13; ++i)
    {
        Enchantment[i].ReadCreate(data, fieldVisibilityFlags);
    }
    data >> PropertySeed._value;
    data >> RandomPropertiesID._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> Durability._value;
        data >> MaxDurability._value;
    }
    data >> CreatePlayedTime._value;
    data >> Context._value;
    data >> CreateTime._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> ArtifactXP._value;
        data >> ItemAppearanceModID._value;
    }
    uint32 apSize = data.read<uint32>();
    uint32 gemSize = data.read<uint32>();
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> DynamicFlags2._value;
    }
    uint32 itemId = data.read<uint32>();
    uint32 size = data.read<uint32>();
    for (std::size_t i = 0; i < size; ++i)
    {
        uint32 id = data.read<uint32>();
        BonusListIDs._value.push_back(id);

    }
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> DEBUGItemLevel._value;
    }

    for (std::size_t i = 0; i < apSize; ++i)
    {
        ArtifactPowers[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < gemSize; ++i)
    {
        Gems[i].ReadCreate(data, fieldVisibilityFlags);
    }
    Modifiers._value.ReadCreate(data, fieldVisibilityFlags);
}

void ItemData::ReadUpdate(ByteBuffer& data)
{
    uint32 maskdata[2] = { 0, 0 };
    UpdateMask<2> mask1(data.ReadBits(2));
    for (std::size_t i = 0; i < 2; ++i)
        if (mask1[i])
            maskdata[i] = data.ReadBits(32);
    UpdateMask<64> changesMask(maskdata, sizeof(maskdata)/sizeof(uint32));
    /*if (changesMask[0] && changesMask[1])
    {
        uint32 size = data.ReadBits(32);
        for (std::size_t i = 0; i < size; ++i)
        {
            data >> EnsureCapasity(BonusListIDs._value, i);
        }
    }*/
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
            ArtifactPowers.ReadUpdateMask(data);
        if (changesMask[2])
             Gems.ReadUpdateMask(data);
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            for (std::size_t i = 0; i < ArtifactPowers.UpdatedSize(); ++i)
            {
                if (ArtifactPowers.HasChanged(i))
                {
                    ArtifactPowers[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[2])
        {
            for (std::size_t i = 0; i < Gems.UpdatedSize(); ++i)
            {
                if (Gems.HasChanged(i))
                {
                    Gems[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[3])
            data >> Owner._value;
        if (changesMask[4])
            data >> ContainedIn._value;
        if (changesMask[5])
            data >> Creator._value;
        if (changesMask[6])
            data >> GiftCreator._value;
        if (changesMask[7])
            data >> StackCount._value;//verified @3.4.2
        if (changesMask[8])
            data >> Expiration._value;
        if (changesMask[9])
            data >> DynamicFlags._value;
        if (changesMask[10])
            data >> PropertySeed._value;
        if (changesMask[11])
            data >> RandomPropertiesID._value;
        if (changesMask[12])
            data >> Durability._value;
        if (changesMask[13])
            data >> MaxDurability._value;
        if (changesMask[14])
            data >> CreatePlayedTime._value;
        if (changesMask[15])
            data >> Context._value;
        if (changesMask[16])
            data >> CreateTime._value;
        if (changesMask[17])
            data >> ArtifactXP._value;
        if (changesMask[18])
            data >> ItemAppearanceModID._value;
        if (changesMask[19])
            Modifiers._value.ReadUpdate(data);
        if (changesMask[20])
            data >> DynamicFlags2._value;
        if (changesMask[21])
        {
            uint32 itemId = data.read<uint32>();
            uint32 size = data.read<uint32>();
            for (std::size_t i = 0; i < size; ++i)
            {
                uint32 id = data.read<uint32>();
                BonusListIDs._value.push_back(id);

            }
        }
        if (changesMask[22])
            data >> DEBUGItemLevel._value;

    }
    if (changesMask[23])
    {
        for (std::size_t i = 0; i < 5; ++i)
        {
            if (changesMask[23 + i])
                data >> SpellCharges[i];
        }
    }
    if (changesMask[29])
    {
        for (std::size_t i = 0; i < 13; ++i)
        {
            if (changesMask[30 + i])
            {
                Enchantment[i].ReadUpdate(data);
            }
        }
    }
}

void ContainerData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update)
{
    for (std::size_t i = 0; i < 36; ++i)
    {
        data >> Slots[i];
    }
    data >> NumSlots._value;
}

void ContainerData::ReadUpdate(ByteBuffer& data, IStatUpdate& update)
{
    uint32 maskdata[2] = { 0, 0 };
    UpdateMask<2> mask1(data.ReadBits(2));
    for (std::size_t i = 0; i < 2; ++i)
        if (mask1[i])
            maskdata[i] = data.ReadBits(32);
    UpdateMask<64> changesMask(maskdata, sizeof(maskdata)/sizeof(uint32));

    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> NumSlots._value;
        }
    }
    if (changesMask[2])
    {
        for (std::size_t i = 0; i < 36; ++i)
        {
            if (changesMask[3 + i])
            {
                uint32 old = 0;
                data >> Slots[i];
                update.OnContainerSlots(0, Slots[i]._low, i);
            }
        }
    }
}

void UnitChannel::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> SpellID;
    data >> SpellXSpellVisualID;
}

void UnitChannel::ReadUpdate(ByteBuffer& data)
{
    data >> SpellID;
    data >> SpellXSpellVisualID;
}

void VisibleItem::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ItemID._value;
    data >> ItemAppearanceModID._value;
    data >> ItemVisual._value;
}

void VisibleItem::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<4> changesMask(data.ReadBits(4));

    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> ItemID._value;
        }
        if (changesMask[2])
            data >> ItemAppearanceModID._value;

        if (changesMask[3])
        {
            data >> ItemVisual._value;
        }
    }
}

void PassiveSpellHistory::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> SpellID;
    data >> AuraSpellID;
}

void PassiveSpellHistory::ReadUpdate(ByteBuffer& data)
{
    data >> SpellID;
    data >> AuraSpellID;
}

void UnitData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update)
{
    data >> Health._value;
    update.OnUnitHealth(0, Health);
    data >> MaxHealth._value;
    data >> DisplayID._value;
    for (std::size_t i = 0; i < 2; ++i)
    {
        data >> NpcFlags[i];
    }
    data >> StateSpellVisualID._value;
    data >> StateAnimID._value;
    data >> StateAnimKitID._value;
    uint32 size = data.read<uint32>();
    for (std::size_t i = 0; i < size; ++i)
    {
        data >> EnsureCapasity(StateWorldEffectIDs._value, i);
    }
    data >> Charm._value;
    data >> Summon._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> Critter._value;
    }
    data >> CharmedBy._value;
    data >> SummonedBy._value;
    data >> CreatedBy._value;
    data >> DemonCreator._value;
    data >> LookAtControllerTarget._value;
    data >> Target._value;
    data >> BattlePetCompanionGUID._value;
    data >> BattlePetDBID._value;
    ChannelData._value.ReadCreate(data, fieldVisibilityFlags);
    data >> SummonedByHomeRealm._value;
    data >> Race._value;
    data >> ClassId._value;
    data >> PlayerClassId._value;
    data >> Sex._value;
    data >> DisplayPower._value;
    data >> OverrideDisplayPowerID._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner | UpdateFieldFlag::UnitAll))
    {
        for (std::size_t i = 0; i < 10; ++i)//7 -> 10
        {
            data >> Unk340[i];//PowerRegenFlatModifier
            data >> Unk340_2[i];//PowerRegenInterruptedFlatModifier
        }
    }
    for (std::size_t i = 0; i < 10; ++i)// 7 -> 10
    {
        data >> Power[i];
        data >> MaxPower[i];
        data >> ModPowerRegen[i];//ModPowerRegen
        update.OnUnitPower(0, Power[i], i);
    }
    data >> Level._value;
    update.OnUnitLevel(0, Level);
    data >> EffectiveLevel._value;
    data >> ContentTuningID._value;
    data >> ScalingLevelMin._value;
    data >> ScalingLevelMax._value;
    data >> ScalingLevelDelta._value;
    data >> ScalingFactionGroup._value;
    //data >> ScalingHealthItemLevelCurveID._value;
    //data >> ScalingDamageItemLevelCurveID._value;
    data >> FactionTemplate._value;
    for (std::size_t i = 0; i < 3; ++i)
    {
        VirtualItems[i].ReadCreate(data, fieldVisibilityFlags);
    }
    data >> Flags._value;
    update.OnUnitFlags(0, Flags);
    data >> Flags2._value;
    data >> Flags3._value;
    data >> AuraState._value;
    for (std::size_t i = 0; i < 2; ++i)
    {
        data >> AttackRoundBaseTime[i];
    }
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> RangedAttackRoundBaseTime._value;
    }
    data >> BoundingRadius._value;
    data >> CombatReach._value;
    data >> DisplayScale._value;
    data >> NativeDisplayID._value;
    data >> NativeXDisplayScale._value;
    data >> MountDisplayID._value;
    update.OnUnitDisplayId(0, MountDisplayID);
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner | UpdateFieldFlag::Empath))
    {
        data >> MinDamage._value;
        data >> MaxDamage._value;
        data >> MinOffHandDamage._value;
        data >> MaxOffHandDamage._value;
    }
    data >> StandState._value;
    data >> PetTalentPoints._value;
    data >> VisFlags._value;
    data >> AnimTier._value;
    data >> PetNumber._value;
    data >> PetNameTimestamp._value;
    data >> PetExperience._value;
    data >> PetNextLevelExperience._value;
    data >> ModCastingSpeed._value;
    data >> ModSpellHaste._value;
    data >> ModHaste._value;
    data >> ModRangedHaste._value;
    data >> ModHasteRegen._value;
    data >> ModTimeRate._value;
    data >> CreatedBySpell._value;
    data >> EmoteState._value;
    data >> TrainingPointsUsed._value;
    data >> TrainingPointsTotal._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        for (std::size_t i = 0; i < 5; ++i)
        {
            data >> Stats[i];
            data >> StatPosBuff[i];
            data >> StatNegBuff[i];
        }
    }
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner | UpdateFieldFlag::Empath))
    {
        for (std::size_t i = 0; i < 7; ++i)
        {
            data >> Resistances[i];
        }
    }
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        for (std::size_t i = 0; i < 7; ++i)
        {
            data >> PowerCostModifier[i];
            data >> PowerCostMultiplier[i];
        }
    }
    for (std::size_t i = 0; i < 7; ++i)
    {
        data >> ResistanceBuffModsPositive[i];
        data >> ResistanceBuffModsNegative[i];
    }
    data >> BaseMana._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> BaseHealth._value;
    }
    data >> SheatheState._value;
    data >> PvpFlags._value;
    data >> PetFlags._value;
    data >> ShapeshiftForm._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> AttackPower._value;
        data >> AttackPowerModPos._value;
        data >> AttackPowerModNeg._value;
        data >> AttackPowerMultiplier._value;
        data >> RangedAttackPower._value;
        data >> RangedAttackPowerModPos._value;
        data >> RangedAttackPowerModNeg._value;
        data >> RangedAttackPowerMultiplier._value;
        data >> SetAttackSpeedAura._value;
        data >> Lifesteal._value;
        data >> MinRangedDamage._value;
        data >> MaxRangedDamage._value;
    }
    data >> MaxHealthModifier._value;
    data >> HoverHeight._value;
    data >> MinItemLevelCutoff._value;
    data >> MinItemLevel._value;
    data >> MaxItemLevel._value;
    data >> WildBattlePetLevel._value;
    data >> BattlePetCompanionNameTimestamp._value;
    data >> InteractSpellID._value;
    data >> ScaleDuration._value;
    data >> LooksLikeMountID._value;
    data >> LooksLikeCreatureID._value;
    data >> LookAtControllerID._value;
    uint32 PerksVendorItemID;
    data >> PerksVendorItemID;
    data >> GuildGUID._value;
    uint32 ps = data.read<uint32>();
    uint32 we = data.read<uint32>();
    uint32 co = data.read<uint32>();
    data >> SkinningOwnerGUID._value;
    uint32 FlightCapabilityID;
    data >> FlightCapabilityID;
    float GlideEventSpeedDivisor;
    data >> GlideEventSpeedDivisor;
    uint32 SilencedSchoolMask;
    data >> SilencedSchoolMask;
    data >> CurrentAreaID._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::Owner))
    {
        data >> ComboTarget._value;
    }
    float Field_2F0, Field_2F4;
    data >> Field_2F0 >> Field_2F4;
    for (std::size_t i = 0; i < ps; ++i)
    {
        PassiveSpells[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < we; ++i)
    {
        data >> WorldEffects[i];
    }
    for (std::size_t i = 0; i < co; ++i)
    {
        data >> ChannelObjects[i];
    }
}

void UnitData::ReadUpdate(ByteBuffer& data, IStatUpdate &update)
{
    UpdateMask<8> mask(data.ReadBits(8));//changed 3.4.2 guess
    uint32 m[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    for (std::size_t i = 0; i < 8; ++i)
        if (mask[i])
            m[i] = data.ReadBits(32);

    UpdateMask<32 * 8> changesMask(m, sizeof(m)/sizeof(uint32));

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            uint32 size = data.ReadBits(32);
            if (size)
            {
                data >> EnsureCapasity(StateWorldEffectIDs._value, size);
                for (std::size_t i = 0; i < size; ++i)
                {
                    data >> StateWorldEffectIDs._value[i];
                }
            }
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
                PassiveSpells.ReadUpdateMask(data);
        }
        if (changesMask[3])
        {
                WorldEffects.ReadUpdateMask(data);
        }
        if (changesMask[4])
        {
                ChannelObjects.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            for (uint32 i = 0; i < PassiveSpells.UpdatedSize(); i ++)
            {
                if (PassiveSpells.HasChanged(i))
                {
                    PassiveSpells[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[3])
        {
            for (std::size_t i = 0; i < WorldEffects.UpdatedSize(); ++i)
            {
                if (WorldEffects.HasChanged(i))
                {
                    data >> WorldEffects[i];
                }
            }
        }
        if (changesMask[4])
        {
            for (std::size_t i = 0; i < ChannelObjects.UpdatedSize(); ++i)
            {
                if (ChannelObjects.HasChanged(i))
                {
                    data >> ChannelObjects[i];
                }
            }
        }
        if (changesMask[5])
        {
            uint32 old = Health;
            data >> Health._value;
            update.OnUnitHealth(old, Health);
        }
        if (changesMask[6])
        {
            data >> MaxHealth._value;
        }
        if (changesMask[7])
        {
            data >> DisplayID._value;
            update.OnUnitDisplayId(0, DisplayID._value);
        }
        for (std::size_t i = 0; i < 2; ++i)
        {
            if (changesMask[8 + i])
            {
                data >> NpcFlags[i];
            }
        }

        if (changesMask[10])
        {
            data >> StateSpellVisualID._value;
        }
        if (changesMask[11])
        {
            data >> StateAnimID._value;
        }
        if (changesMask[12])
        {
            data >> StateAnimKitID._value;
        }
        if (changesMask[13])
        {
            data >> Charm._value;
        }
        if (changesMask[14])
        {
            data >> Summon._value;
        }
        if (changesMask[15])
        {
            data >> Critter._value;
        }
        if (changesMask[16])
        {
            data >> CharmedBy._value;
        }
        if (changesMask[17])
        {
            data >> SummonedBy._value;
        }
        if (changesMask[18])
        {
            data >> CreatedBy._value;
        }
        if (changesMask[19])
        {
            data >> DemonCreator._value;
        }
        if (changesMask[20])
        {
            data >> LookAtControllerTarget._value;
        }
        if (changesMask[21])
        {
            WoWGUID old = Target._value;
            data >> Target._value;
            update.OnUnitTarget(old, Target._value);
        }
        if (changesMask[22])
        {
            data >> BattlePetCompanionGUID._value;
        }
        if (changesMask[23])
        {
            data >> BattlePetDBID._value;
        }
        if (changesMask[24])
        {
            ChannelData._value.ReadUpdate(data);
        }
        if (changesMask[25])
        {
            data >> SummonedByHomeRealm._value;
        }
        if (changesMask[26])
        {
            data >> Race._value;
        }
        if (changesMask[27])
        {
            data >> ClassId._value;
        }
        if (changesMask[28])
        {
            data >> PlayerClassId._value;
        }
        if (changesMask[29])
        {
            data >> Sex._value;
        }
        if (changesMask[30])
        {
            data >> DisplayPower._value;
        }
        if (changesMask[31])
        {
            data >> OverrideDisplayPowerID._value;
        }
    }
    if (changesMask[32])
    {
        if (changesMask[33])
        {
            uint32 old = Level;
            data >> Level._value;
            update.OnUnitLevel(old, Level);
        }
        if (changesMask[34])
        {
            data >> EffectiveLevel._value;
        }
        if (changesMask[35])
        {
            data >> ContentTuningID._value;
        }
        if (changesMask[36])
        {
            data >> ScalingLevelMin._value;
        }
        if (changesMask[37])
        {
            data >> ScalingLevelMax._value;
        }
        if (changesMask[38])
        {
            data >> ScalingLevelDelta._value;
        }
        if (changesMask[39])
        {
            data >> ScalingFactionGroup._value;
        }
        /*if (changesMask[38])
        {
            data >> ScalingHealthItemLevelCurveID._value;
        }
        if (changesMask[39])
        {
            data >> ScalingDamageItemLevelCurveID._value;
        }*/
        if (changesMask[40])
        {
            uint32 old = FactionTemplate._value;
            data >> FactionTemplate._value;
            update.OnFactionTemplate(old, FactionTemplate._value);
        }
        if (changesMask[41])
        {
            uint32 old = Flags;
            data >> Flags._value;
            update.OnUnitFlags(old, Flags);
        }
        if (changesMask[42])
        {
            data >> Flags2._value;
        }
        if (changesMask[43])
        {
            data >> Flags3._value;
        }
        if (changesMask[44])
        {
            data >> AuraState._value;
        }
        if (changesMask[45])
        {
            data >> RangedAttackRoundBaseTime._value;
        }
        if (changesMask[46])
        {
            data >> BoundingRadius._value;
        }
        if (changesMask[47])
        {
            data >> CombatReach._value;
        }
        if (changesMask[48])
        {
            data >> DisplayScale._value;
            update.OnUnitDisplayId(0, 0);
        }
        if (changesMask[49])
        {
            data >> NativeDisplayID._value;
        }
        if (changesMask[50])
        {
            data >> NativeXDisplayScale._value;
        }
        if (changesMask[51])
        {
            data >> MountDisplayID._value;
            update.OnUnitDisplayId(0, 0);
        }
        if (changesMask[52])
        {
            data >> MinDamage._value;
        }
        if (changesMask[53])
        {
            data >> MaxDamage._value;
        }
        if (changesMask[54])
        {
            data >> MinOffHandDamage._value;
        }
        if (changesMask[55])
        {
            data >> MaxOffHandDamage._value;
        }
        if (changesMask[56])
        {
            data >> StandState._value;
        }
        if (changesMask[57])
        {
            data >> PetTalentPoints._value;
        }
        if (changesMask[58])
        {
            data >> VisFlags._value;
        }
        if (changesMask[59])
        {
            data >> AnimTier._value;
        }
        if (changesMask[60])
        {
            data >> PetNumber._value;
        }
        if (changesMask[61])
        {
            data >> PetNameTimestamp._value;
        }
        if (changesMask[62])
        {
            data >> PetExperience._value;
        }
        if (changesMask[63])
        {
            data >> PetNextLevelExperience._value;
        }    
    }
    if (changesMask[64])
    {
        if (changesMask[65])
        {
            data >> ModCastingSpeed._value;
        }
        if (changesMask[66])
        {
            data >> ModSpellHaste._value;
        }
        if (changesMask[67])
        {
            data >> ModHaste._value;
        }
        if (changesMask[68])
        {
            data >> ModRangedHaste._value;
        }
        if (changesMask[69])
        {
            data >> ModHasteRegen._value;
        }
        if (changesMask[70])
        {
            data >> ModTimeRate._value;
        }
        if (changesMask[71])
        {
            data >> CreatedBySpell._value;
        }
        if (changesMask[72])
        {
            data >> EmoteState._value;
        }
        if (changesMask[73])
        {
            data >> TrainingPointsUsed._value;
        }
        if (changesMask[74])
        {
            data >> TrainingPointsTotal._value;
        }
        if (changesMask[75])
        {
            data >> BaseMana._value;
        }
        if (changesMask[76])
        {
            data >> BaseHealth._value;
        }
        if (changesMask[77])
        {
            uint8 old = SheatheState._value;
            data >> SheatheState._value;
            if (old != SheatheState._value)
                update.OnUnitSheatheState(old, SheatheState._value);
        }
        if (changesMask[78])
        {
            data >> PvpFlags._value;
        }
        if (changesMask[79])
        {
            data >> PetFlags._value;
        }
        if (changesMask[80])
        {
            data >> ShapeshiftForm._value;
        }
        if (changesMask[81])
        {
            data >> AttackPower._value;
        }
        if (changesMask[82])
        {
            data >> AttackPowerModPos._value;
        }
        if (changesMask[83])
        {
            data >> AttackPowerModNeg._value;
        }
        if (changesMask[84])
        {
            data >> AttackPowerMultiplier._value;
        }
        if (changesMask[85])
        {
            data >> RangedAttackPower._value;
        }
        if (changesMask[86])
        {
            data >> RangedAttackPowerModPos._value;
        }
        if (changesMask[87])
        {
            data >> RangedAttackPowerModNeg._value;
        }
        if (changesMask[88])
        {
            data >> RangedAttackPowerMultiplier._value;
        }
        if (changesMask[89])
        {
            data >> SetAttackSpeedAura._value;
        }
        if (changesMask[90])
        {
            data >> Lifesteal._value;
        }
        if (changesMask[91])
        {
            data >> MinRangedDamage._value;
        }
        if (changesMask[92])
        {
            data >> MaxRangedDamage._value;
        }
        if (changesMask[93])
        {
            data >> MaxHealthModifier._value;
        }
        if (changesMask[94])
        {
            data >> HoverHeight._value;
        }
        if (changesMask[95])
        {
            data >> MinItemLevelCutoff._value;
        }
    }
    if (changesMask[96])
    {
        if (changesMask[97])
        {
            data >> MinItemLevel._value;
        }
        if (changesMask[98])
        {
            data >> MaxItemLevel._value;
        }
        if (changesMask[99])
        {
            data >> WildBattlePetLevel._value;
        }
        if (changesMask[100])
        {
            data >> BattlePetCompanionNameTimestamp._value;
        }
        if (changesMask[101])
        {
            data >> InteractSpellID._value;
        }
        if (changesMask[102])
        {
            data >> ScaleDuration._value;
        }
        if (changesMask[103])
        {
            data >> LooksLikeMountID._value;
        }
        if (changesMask[104])
        {
            data >> LooksLikeCreatureID._value;
        }
        if (changesMask[105])
        {
            data >> LookAtControllerID._value;
        }
        /////////////////////////////////
        if (changesMask[106])//guess, order maybe different below
        {
            uint32 PerksVendorItemID;
            data >> PerksVendorItemID;
        }
        if (changesMask[107])
        {
            data >> GuildGUID._value;
        }
        if (changesMask[108])
        {
            data >> SkinningOwnerGUID._value;
        }
        if (changesMask[109])
        {
            uint32 FlightCapabilityID;
            data >> FlightCapabilityID;
        }
        if (changesMask[110])
        {
            float GlideEventSpeedDivisor;
            data >> GlideEventSpeedDivisor;//
        }
        if (changesMask[111])
        {
            uint32 SilencedSchoolMask;
            data >> SilencedSchoolMask;
        }
        if (changesMask[112])
        {
            uint32 value;
            data >> value;//verfied @3.4.2
            update.OnUnitAreaId(CurrentAreaID._value, value);
            CurrentAreaID._value = value;
        }
        if (changesMask[113])
        {
            data >> ComboTarget._value;//verfied @3.4.2
        }
        if (changesMask[114])
        {
            uint32 Field_2F0;
            data >> Field_2F0;
        }
        if (changesMask[115])
        {
            uint32 Field_2F4;
            data >> Field_2F4;
        }
     }
    if (changesMask[116])
    {
        for (std::size_t i = 0; i < 10; ++i)
        {
            if (changesMask[117 + i])//verified @3.4.2
            {
                data >> Unk340[i];
            }
            if (changesMask[127 + i])
            {
                data >> Unk340_2[i];
            }
            if (changesMask[137 + i])
            {
                uint32 old = Power[i]; //position verifyed @3.4.2
                data >> Power[i];
                update.OnUnitPower(old, Power[i], i);
            }
            if (changesMask[147 + i])
            {
                data >> MaxPower[i];
            }
            if (changesMask[157 + i])
            {
                data >> ModPowerRegen[i];
            }
        }
    }
    if (changesMask[167])
    {
        for (std::size_t i = 0; i < 3; ++i)
        {
            if (changesMask[168 + i])
            {
                VirtualItems[i].ReadUpdate(data);
            }
        }
    }
    if (changesMask[171])
    {
        for (std::size_t i = 0; i < 2; ++i)
        {
            if (changesMask[172 + i])
            {
                data >> AttackRoundBaseTime[i];
            }
        }
    }
    if (changesMask[174])
    {
        for (std::size_t i = 0; i < 5; ++i)
        {
            if (changesMask[175 + i])//verified @3.4.2
            {
                data >> Stats[i];
            }
            if (changesMask[180 + i])
            {
                data >> StatPosBuff[i];
            }
            if (changesMask[185 + i])
            {
                data >> StatNegBuff[i];
            }
        }
    }
    if (changesMask[190])
    {
        for (std::size_t i = 0; i < 7; ++i)
        {
            if (changesMask[191 + i])//verified @3.4.2
            {
                data >> Resistances[i];
            }
            if (changesMask[198 + i])
            {
                data >> PowerCostModifier[i];
            }
            if (changesMask[205 + i])
            {
                data >> PowerCostMultiplier[i];
            }
            if (changesMask[212 + i])
            {
                data >> ResistanceBuffModsPositive[i];
            }
            if (changesMask[219 + i])
            {
                data >> ResistanceBuffModsNegative[i];
            }
        }
    }
}

void ChrCustomizationChoice::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ChrCustomizationOptionID;
    data >> ChrCustomizationChoiceID;
}

void ChrCustomizationChoice::ReadUpdate(ByteBuffer& data)
{
    data >> ChrCustomizationOptionID;
    data >> ChrCustomizationChoiceID;
}

void QuestLog::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, uint32 index, IStatUpdate& update)
{
    data >> EndTime._value;

    uint32 old = QuestID;
    data >> QuestID._value;
    bool same = (old == QuestID);
    if (!same)
        update.OnPlayerQuestLogId(old, QuestID, index);

    data >> StateFlags._value;
    //data >> AcceptTime._value;
    for (std::size_t i = 0; i < 24; ++i)
    {
        uint16 progress = same ? ObjectiveProgress[i] : 0;
        data >> ObjectiveProgress[i];
        if (ObjectiveProgress[i])
            update.OnPlayerQuestLogCount(progress, ObjectiveProgress[i], index, i);
    }
}

void QuestLog::ReadUpdate(ByteBuffer& data, uint32 index, IStatUpdate& update)
{
    uint32 mask = 0;
    if (data.ReadBit())
        mask = data.ReadBits(32);
    UpdateMask<32> changesMask(mask);
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> EndTime._value;
        }
        if (changesMask[2])
        {
            uint32 old = QuestID;
            data >> QuestID._value;
            if (old != QuestID)
                update.OnPlayerQuestLogId(old, QuestID, index);
            if (QuestID == 0)
                Reset();
        }
        if (changesMask[3])
        {
            data >> StateFlags._value;
        }
        /*if (changesMask[4])
        {
            data >> AcceptTime._value;
        }*/
    }
    if (changesMask[4])
    {
        for (std::size_t i = 0; i < 24; ++i)
        {
            if (changesMask[5 + i])
            {
                uint32 old = ObjectiveProgress[i];
                data >> ObjectiveProgress[i];
                update.OnPlayerQuestLogCount(old, ObjectiveProgress[i], index, i);
            }
        }
    }
}

void ArenaCooldown::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> SpellID._value;
    data >> ItemID._value;
    data >> Charges._value;
    data >> Flags._value;
    data >> StartTime._value;
    data >> EndTime._value;
    data >> NextChargeTime._value;
    data >> MaxCharges._value;
}

void ArenaCooldown::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<9> changesMask(data.ReadBits(9));
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> SpellID._value;
        }
        if (changesMask[2])
        {
            data >> ItemID._value;
        }
        if (changesMask[3])
        {
            data >> Charges._value;
        }
        if (changesMask[4])
        {
            data >> Flags._value;
        }
        if (changesMask[5])
        {
            data >> StartTime._value;
        }
        if (changesMask[6])
        {
            data >> EndTime._value;
        }
        if (changesMask[7])
        {
            data >> NextChargeTime._value;
        }
        if (changesMask[8])
        {
            data >> MaxCharges._value;
        }
    }
}
void DeclinedNames::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    int length[5] = { 0 };
    for (int i = 0; i < 5; i++)
    {
        length[i] = data.ReadBits(10);
    }
    data.ResetBits();
    for (int i = 0; i < 5; i++)
    {
        data.read_string(names[i], length[i]);
    }
}

void DeclinedNames::ReadUpdate(ByteBuffer& data)
{
    uint32 mask = 0;
    if (data.ReadBit())
        mask = data.ReadBits(32);
    UpdateMask<32> changesMask(mask);
    data.ResetBits();

    int length[5] = { 0 };
    if (changesMask[0])
    {
        for (int i = 0; i < 5; i++)
        {
            if (changesMask[1 + i])
                length [i] = data.ReadBits(10);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        for (int i = 0; i < 5; i++)
        {
            if (changesMask[1 + i])
                data.read_string(names[i], length[i]);
        }
    }
}


void CustomTabardInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> EmblemStyle._value;
    data >> EmblemColor._value;
    data >> BorderStyle._value;
    data >> BorderColor._value;
    data >> BackgroundColor._value;
}

void CustomTabardInfo::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<9> changesMask(data.ReadBits(6));
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> EmblemStyle._value;
        }
        if (changesMask[2])
        {
            data >> EmblemColor._value;
        }
        if (changesMask[3])
        {
            data >> BorderStyle._value;
        }
        if (changesMask[4])
        {
            data >> BorderColor._value;
        }
        if (changesMask[5])
        {
            data >> BackgroundColor._value;
        }
    }
}

void PlayerData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update)
{
    data >> DuelArbiter._value;
    data >> WowAccount._value;
    WoWGUID BnetAccount;
    data >> BnetAccount;
    uint64 GuildClubMemberID;
    data >> GuildClubMemberID;
    data >> LootTargetGUID._value;
    data >> PlayerFlags._value;
    data >> PlayerFlagsEx._value;
    data >> GuildRankID._value;
    data >> GuildDeleteDate._value;
    data >> GuildLevel._value;
    uint32 csize = data.read<uint32>();
    for (int i = 0; i < 2; i++)
    {
        data >> PartyType._value;
    }
    uint8 NumBankSlots;
    data >> NumBankSlots;
    data >> NativeSex._value;
    data >> Inebriation._value;
    data >> PvpTitle._value;
    data >> ArenaFaction._value;
    data >> PvpRank._value;
    data >> Unk254._value;
    data >> DuelTeam._value;
    data >> GuildTimeStamp._value;
    if (fieldVisibilityFlags.HasFlag(UpdateFieldFlag::PartyMember))
    {
        for (std::size_t i = 0; i < 25; ++i)
        {
            QuestLog[i].ReadCreate(data, fieldVisibilityFlags, i, update);
        }
    }
    for (std::size_t i = 0; i < 19; ++i)
    {
        VisibleItems[i].ReadCreate(data, fieldVisibilityFlags);
    }
    data >> PlayerTitle._value;
    data >> FakeInebriation._value;
    data >> VirtualPlayerRealm._value;
    data >> CurrentSpecID._value;
    data >> TaxiMountAnimKitID._value;
    for (std::size_t i = 0; i < 6; ++i)
    {
        data >> AvgItemLevel[i];
    }
    data >> CurrentBattlePetBreedQuality._value;
    data >> HonorLevel._value;
    uint64 LogoutTime;
    data >> LogoutTime;
    uint32 acsize = data.read<uint32>();//position verified @3.4.2

    for (std::size_t i = 0; i < 32; ++i)
    {
        int32 FactionID, Reaction;
        data >> FactionID >> Reaction;
    }

    uint32 Field_13C, Field_140, CurrentBattlePetSpeciesID;//guess
    data >> Field_13C >> Field_140 >> CurrentBattlePetSpeciesID;
    uint32 VisualItemReplacementsSize;
    data >> VisualItemReplacementsSize;
    for (std::size_t i = 0; i < 19; ++i)//guess @3.4.2
    {
        uint32 Field_3120;
        data >> Field_3120;
    }
    CustomTabardInfo tabardInfo;
    tabardInfo.ReadCreate(data, fieldVisibilityFlags);
    for (std::size_t i = 0; i < csize; ++i)
    {
        Customizations[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < acsize; ++i)
    {
        ArenaCooldowns[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < VisualItemReplacementsSize; i++)
    {
        data >> VisualItemReplacements[i];
    }
    int nameLength = data.ReadBits(6);
    bool hasDeclinedNames = data.ReadBit();
    data.ResetBits();
    uint32 OverallScoreCurrentSeason, LadderScoreCurrentSeason, RunCount;
    data >> OverallScoreCurrentSeason >> LadderScoreCurrentSeason >> RunCount;
    for (std::size_t i = 0; i < RunCount; i++)
    {
        uint32 ChallengeModeID, MapScore, BestRunLevel, BestRunDurationMS;
        bool FinishedSuccess;
        data >> ChallengeModeID >> MapScore >> BestRunLevel >> BestRunDurationMS;
        FinishedSuccess = data.ReadBit();
        data.ResetBits();
    }
    std::string name;
    data.read_string(name, nameLength);
    if (hasDeclinedNames)
    {
        DeclinedNames dn;
        dn.ReadCreate(data, fieldVisibilityFlags);
    }
}

void PlayerData::ReadUpdate(ByteBuffer& data, IStatUpdate& update)
{
    UpdateMask<5> mask(data.ReadBits(5));
    uint32 m[5] = { 0, 0, 0, 0, 0 };
    for (std::size_t i = 0; i < 5; ++i)
        if (mask[i])
            m[i] = data.ReadBits(32);

    UpdateMask<32 * 5> changesMask(m, sizeof(m)/sizeof(uint32));
    bool noQuestLogChangesMask = data.ReadBit();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            Customizations.ReadUpdateMask(data);
        }
        if (changesMask[2])
        {
            ArenaCooldowns.ReadUpdateMask(data);
        }
        if (changesMask[3])
        {
            VisualItemReplacements.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            for (std::size_t i = 0; i < Customizations.UpdatedSize(); ++i)
            {
                if (Customizations.HasChanged(i))
                {
                    Customizations[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[2])
        {
            for (std::size_t i = 0; i < ArenaCooldowns.UpdatedSize(); ++i)
            {
                if (ArenaCooldowns.HasChanged(i))
                {
                    ArenaCooldowns[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[3])
        {
            for (std::size_t i = 0; i < VisualItemReplacements.UpdatedSize(); ++i)
            {
                if (VisualItemReplacements.HasChanged(i))
                {
                    data >> VisualItemReplacements[i];
                }
            }
        }

        if (changesMask[4])
        {
            data >> DuelArbiter._value;
        }
        if (changesMask[5])
        {
            data >> WowAccount._value;
        }
        if (changesMask[6])
        {
            WoWGUID BnetAccount;
            data >> BnetAccount;
        }
        if (changesMask[7])
        {
            uint64 GuildClubMemberID;
            data >> GuildClubMemberID;
        }
        if (changesMask[8])
        {
            data >> LootTargetGUID._value;
        }
        if (changesMask[9])
        {
            data >> PlayerFlags._value;
        }
        if (changesMask[10])
        {
            data >> PlayerFlagsEx._value;
        }
        if (changesMask[11])
        {
            data >> GuildRankID._value;
        }
        if (changesMask[12])
        {
            data >> GuildDeleteDate._value;
        }
        if (changesMask[13])
        {
            data >> GuildLevel._value;
        }
        if (changesMask[14])
        {
            uint8 NumBankSlots;
            data >> NumBankSlots;
        }
        if (changesMask[15])
        {
            data >> NativeSex._value;
        }
        if (changesMask[16])
        {
            data >> Inebriation._value;
        }
        if (changesMask[17])
        {
            data >> PvpTitle._value;
        }
        if (changesMask[18])
        {
            data >> ArenaFaction._value;
        }
        if (changesMask[19])
        {
            data >> PvpRank._value;
        }
        if (changesMask[20])
        {
            data >> Unk254._value;
        }
        if (changesMask[21])
        {
            data >> DuelTeam._value;
        }
        if (changesMask[22])
        {
            data >> GuildTimeStamp._value;
        }
        if (changesMask[23])
        {
            data >> PlayerTitle._value;
        }
        if (changesMask[24])
        {
            data >> FakeInebriation._value;
        }
        if (changesMask[25])
        {
            data >> VirtualPlayerRealm._value;
        }
        if (changesMask[26])
        {
            data >> CurrentSpecID._value;
        }
        if (changesMask[27])
        {
            data >> TaxiMountAnimKitID._value;
        }
        if (changesMask[28])
        {
            data >> CurrentBattlePetBreedQuality._value;
        }
        if (changesMask[29])
        {
            data >> HonorLevel._value;
        }
        /////////////////////
        if (changesMask[30])
        {
            uint64 LogoutTime;
            data >> LogoutTime;
        }
    }
    if (changesMask[32])
    {
        if (changesMask[33])
        {
            int32 Field_13C;
            data >> Field_13C;
        }
        if (changesMask[34])
        {
            int32 Field_140;
            data >> Field_140;
        }
        if (changesMask[35])
        {
            uint32 CurrentBattlePetSpeciesID;
            data >> CurrentBattlePetSpeciesID;
        }
        if (changesMask[38])
        {
            CustomTabardInfo tabardInfo;
            tabardInfo.ReadUpdate(data);
        }
    }
    int nameLength = 0;
    if (changesMask[0])
    {
        if (changesMask[31])
        {
            nameLength = data.ReadBits(6);
        }
    }
    bool hasDeclinedNames = false;
    if (changesMask[32])
    {
        hasDeclinedNames = data.ReadBit();//move here because i dont sure...
        if (changesMask[37])
        {
            //hasDeclinedNames = data.ReadBit();
        }
    }
    data.ResetBits();
    if (changesMask[32])
    {
        if (changesMask[36])
        {
            uint32 OverallScoreCurrentSeason, LadderScoreCurrentSeason, RunCount;
            data >> OverallScoreCurrentSeason >> LadderScoreCurrentSeason >> RunCount;
            for (std::size_t i = 0; i < RunCount; i++)
            {
                uint32 ChallengeModeID, MapScore, BestRunLevel, BestRunDurationMS;
                bool FinishedSuccess;
                data >> ChallengeModeID >> MapScore >> BestRunLevel >> BestRunDurationMS;
                FinishedSuccess = data.ReadBit();
                data.ResetBits();
            }
        }
    }
    if (changesMask[0])
    {
        if (changesMask[31])
        {
            std::string name;
            data.read_string(name, nameLength);
        }
    }
    if (changesMask[32])
    {
        if (changesMask[37])
        {
            if (hasDeclinedNames)
            {
                DeclinedNames dn;
                dn.ReadUpdate(data);
            }
        }
    }

    if (changesMask[39])
    {
        for (std::size_t i = 0; i < 2; ++i )
        {
            if (changesMask[40 + i])
            {
                data >> PartyType._value;
            }
        }
    }

    if (changesMask[42])
    {
        EnumFlag<UF::UpdateFieldFlag> f((UF::UpdateFieldFlag)0);
        for (std::size_t i = 0; i < 25; ++i)
        {
            if (changesMask[43 + i])
            {
                if (noQuestLogChangesMask)
                    QuestLog[i].ReadCreate(data, f, i, update);
                else
                    QuestLog[i].ReadUpdate(data, i, update);
            }
        }
    }
    if (changesMask[68])
    {
        for (std::size_t i = 0; i < 19; ++i)
        {
            if (changesMask[69 + i])
            {
                VisibleItems[i].ReadUpdate(data);
            }
        }
    }
    if (changesMask[88])
    {
        for (std::size_t i = 0; i < 6; ++i)
        {
            if (changesMask[89 + i])
            {
                data >> AvgItemLevel[i];
            }
        }
    }
    if (changesMask[95])
    {
        for (std::size_t i = 0; i < 32; ++i)
        {
            if (changesMask[96 + i])
            {
                UpdateMask<3> mask(data.ReadBits(3));
                data.ResetBits();
                if (mask[0])
                {
                    if (mask[1])
                    {
                        int32 FactionID;
                        data >> FactionID;
                    }
                    if (mask[2])
                    {
                        int32 Reaction;
                        data >> Reaction;
                    }
                }
            }
        }
    }

    if (changesMask[128])//
    {
        for (std::size_t i = 0; i < 19; ++i)
        {
            if (changesMask[129 + i])
            {
                uint32 Field_3120;
                data >> Field_3120;
            }
        }

    }
}

void SkillInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update)
{
    for (std::size_t i = 0; i < 256; ++i)
    {
        data >> SkillLineID[i];
        data >> SkillStep[i];
        data >> SkillRank[i];
        data >> SkillStartingRank[i];
        data >> SkillMaxRank[i];
        data >> SkillTempBonus[i];
        data >> SkillPermBonus[i];
        if (SkillLineID[i])
            update.OnActivePlayerSkillLineId(0, SkillLineID[i], i);
    }
}

void SkillInfo::ReadUpdate(ByteBuffer& data, IStatUpdate& update)
{
    uint32 m[2] = { data.read<uint32>(), data.ReadBits(25) };
    UpdateMask<57> msk(m, sizeof(m)/sizeof(uint32));
    uint32 v[57] = { 0 };
    memset(v, 0, sizeof(v));
    for (std::size_t i = 0; i < 57; ++i)
        if (msk[i])
            v[i] = data.ReadBits(32);
    UpdateMask<1793> changesMask(v, sizeof(v)/sizeof(uint32));

    data.ResetBits();
    if (changesMask[0])
    {
        for (std::size_t i = 0; i < 256; ++i)
        {
            if (changesMask[1 + i])
            {
                uint32 old = SkillLineID[i];
                data >> SkillLineID[i];
                update.OnActivePlayerSkillLineId(old, SkillLineID[i], i);
            }
            if (changesMask[257 + i])
            {
                data >> SkillStep[i];
            }
            if (changesMask[513 + i])
            {
                data >> SkillRank[i];
            }
            if (changesMask[769 + i])
            {
                data >> SkillStartingRank[i];
            }
            if (changesMask[1025 + i])
            {
                data >> SkillMaxRank[i];
            }
            if (changesMask[1281 + i])
            {
                data >> SkillTempBonus[i];
            }
            if (changesMask[1537 + i])
            {
                data >> SkillPermBonus[i];
            }
        }
    }
}

void RestInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> Threshold._value;
    data >> StateID._value;
}

void RestInfo::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<3> changesMask(data.ReadBits(3));
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> Threshold._value;
        }
        if (changesMask[2])
        {
            data >> StateID._value;
        }
    }
}

void PVPInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> Bracket._value;
    data >> PvpRatingID._value;
    data >> WeeklyPlayed._value;
    data >> WeeklyWon._value;
    data >> SeasonPlayed._value;
    data >> SeasonWon._value;
    data >> Rating._value;
    data >> WeeklyBestRating._value;
    data >> SeasonBestRating._value;
    data >> PvpTierID._value;
    data >> WeeklyBestWinPvpTierID._value;
    data >> Field_28._value;
    data >> Field_2C._value;
    data >> WeeklyRoundsPlayed._value;
    data >> WeeklyRoundsWon._value;
    data >> SeasonRoundsPlayed._value;
    data >> SeasonRoundsWon._value;
    Disqualified._value = data.ReadBit();
    data.ResetBits();
}

void PVPInfo::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<19> changesMask(data.ReadBits(19));
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            Disqualified._value = data.ReadBit();
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            data >> Bracket._value;
        }
        if (changesMask[3])
        {
            data >> PvpRatingID._value;
        }
        if (changesMask[4])
        {
            data >> WeeklyPlayed._value;
        }
        if (changesMask[5])
        {
            data >> WeeklyWon._value;
        }
        if (changesMask[6])
        {
            data >> SeasonPlayed._value;
        }
        if (changesMask[7])
        {
            data >> SeasonWon._value;
        }
        if (changesMask[8])
        {
            data >> Rating._value;
        }
        if (changesMask[9])
        {
            data >> WeeklyBestRating._value;
        }
        if (changesMask[10])
        {
            data >> SeasonBestRating._value;
        }
        if (changesMask[11])
        {
            data >> PvpTierID._value;
        }
        if (changesMask[12])
        {
            data >> WeeklyBestWinPvpTierID._value;
        }
        if (changesMask[13])
        {
            data >> Field_28._value;
        }
        if (changesMask[14])
        {
            data >> Field_2C._value;
        }
        if (changesMask[15])
        {
            data >> WeeklyRoundsPlayed._value;
        }
        if (changesMask[16])
        {
            data >> WeeklyRoundsWon._value;
        }
        if (changesMask[17])
        {
            data >> SeasonRoundsPlayed._value;
        }
        if (changesMask[18])
        {
            data >> SeasonRoundsWon._value;
        }
    }
    data.ResetBits();
}


void CharacterRestriction::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> Field_0;
    data >> Field_4;
    data >> Field_8;
    Type = data.ReadBits(5);
    data.ResetBits();
}

void CharacterRestriction::ReadUpdate(ByteBuffer& data)
{
    data >> Field_0;
    data >> Field_4;
    data >> Field_8;
    Type = data.ReadBits(5);
    data.ResetBits();
}

void SpellPctModByLabel::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ModIndex;
    data >> ModifierValue;
    data >> LabelID;
}

void SpellPctModByLabel::ReadUpdate(ByteBuffer& data)
{
    data >> ModIndex;
    data >> ModifierValue;
    data >> LabelID;
}

void SpellFlatModByLabel::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ModIndex;
    data >> ModifierValue;
    data >> LabelID;
}

void SpellFlatModByLabel::ReadUpdate(ByteBuffer& data)
{
    data >> ModIndex;
    data >> ModifierValue;
    data >> LabelID;
}

void Research::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ResearchProjectID;
}

void Research::ReadUpdate(ByteBuffer& data)
{
    data >> ResearchProjectID;
}

void GlyphInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> GlyphSlot._value;
    data >> Glyph._value;
}

void GlyphInfo::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<3> changesMask(data.ReadBits(3));
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> GlyphSlot._value;
        }
        if (changesMask[2])
        {
            data >> Glyph._value;
        }
    }
}

void TraitEntry::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> TraitNodeID._value;
    data >> TraitNodeEntryID._value;
    data >> Rank._value;
    data >> GrantedRanks._value;
}

void TraitEntry::ReadUpdate(ByteBuffer& data)
{
    data >> TraitNodeID._value;
    data >> TraitNodeEntryID._value;
    data >> Rank._value;
    data >> GrantedRanks._value;
}
void TraitConfig::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ID._value;
    data >> Type._value;
    uint32 size;
    data >> size;
    if (Type == 2)
    {
        data >> SkillLineID._value;
    }
    if (Type == 1)
    {
        data >> ChrSpecializationID._value;
        data >> CombatConfigFlags._value;
        data >> LocalIdentifier._value;
    }
    if (Type == 3)
    {
        data >> TraitSystemID._value;
    }
    for (std::size_t i = 0; i < size; ++i) 
    {
        Entries[i].ReadCreate(data, fieldVisibilityFlags);
    }
    uint32 length = data.ReadBits(9);
    data.ResetBits();
    data.read_string(name._value, length);
}

void TraitConfig::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<12> changesMask(data.ReadBits(12));

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            Entries.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            for (std::size_t i = 0; i < Entries.UpdatedSize(); ++i)
            {
                if (Entries.HasChanged(i))
                {
                    Entries[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[2])
        {
            data >> ID._value;
        }
    }
    if (changesMask[4])
    {
        if (changesMask[5])
        {
            data >> Type._value;
        }
        if (changesMask[6])
        {
            data >> SkillLineID._value;
        }
        if (changesMask[7])
        {
            data >> ChrSpecializationID._value;
        }
    }
    if (changesMask[8])
    {
        if (changesMask[9])
        {
            data >> CombatConfigFlags._value;
        }
        if (changesMask[10])
        {
            data >> LocalIdentifier._value;
        }
        if (changesMask[11])
        {
            data >> TraitSystemID._value;
        }
    }
    if (changesMask[0])
    {
        if (changesMask[3])
        {
            int length = data.ReadBits(9);
            data.ResetBits();
            data.read_string(name._value, length);
        }
    }
}


void StablePetInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> PetSlot._value;
    data >> PetNumber._value;
    data >> CreatureID._value;
    data >> DisplayID._value;
    data >> ExperienceLevel._value;
    data >> PetFlags._value;
    uint32 length = data.ReadBits(8);
    data.read_string(Name._value, length);
    data.ResetBits();

}

void StablePetInfo::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<3> changesMask(data.ReadBits(8));
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> PetSlot._value;
        }
        if (changesMask[2])
        {
            data >> PetNumber._value;
        }
        if (changesMask[3])
        {
            data >> CreatureID._value;
        }
        if (changesMask[4])
        {
            data >> DisplayID._value;
        }
        if (changesMask[5])
        {
            data >> ExperienceLevel._value;
        }
        if (changesMask[6])
        {
            uint32 length = data.ReadBits(8);
            data.read_string(Name._value, length);
            data.ResetBits();
        }
        if (changesMask[7])
        {
            data >> PetFlags._value;
        }
    }
}
void StableInfo::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    uint32 size;
    data >> size;
    data >> StableMaster._value;
    for (std::size_t i = 0; i < size; ++i)
    {
        Pets[i].ReadCreate(data, fieldVisibilityFlags);
    }
}

void StableInfo::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<3> changesMask(data.ReadBits(3));

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            Pets.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            for (std::size_t i = 0; i < Pets.UpdatedSize(); ++i)
            {
                if (Pets.HasChanged(i))
                {
                    Pets[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[2])
        {
            data >> StableMaster._value;
        }
    }
}

void ResearchHistory::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    uint32 size;
    data >> size;
    for (std::size_t i = 0; i < size; ++i)
    {
        CompletedProjects[i].ReadCreate(data, fieldVisibilityFlags);
    }
}

void ResearchHistory::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<4> changesMask(data.ReadBits(2));
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            CompletedProjects.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            for (std::size_t i = 0; i < CompletedProjects.UpdatedSize(); ++i)
            {
                if (CompletedProjects.HasChanged(i))
                {
                    CompletedProjects[i].ReadUpdate(data);
                }
            }
        }
    }
}
void CompletedProject::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ProjectID._value;
    data >> FirstCompleted._value;
    data >> CompletionCount._value;
}

void CompletedProject::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<4> changesMask(data.ReadBits(4));
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> ProjectID._value;
        }
        if (changesMask[2])
        {
            data >> FirstCompleted._value;
        }
        if (changesMask[3])
        {
            data >> CompletionCount._value;
        }
    }
}
void CategoryCooldownMod::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> SpellCategoryID._value;
    data >> ModCooldown._value;
}
void CategoryCooldownMod::ReadUpdate(ByteBuffer& data)
{
    data >> SpellCategoryID._value;
    data >> ModCooldown._value;
}

void WeeklySpellUse::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> SpellCategoryID._value;
    data >> Uses._value;
}
void WeeklySpellUse::ReadUpdate(ByteBuffer& data)
{
    data >> SpellCategoryID._value;
    data >> Uses._value;
}
void ReadPerksVendorItem(ByteBuffer& data)
{
    uint32 VendorItemID, MountID, BattlePetSpeciesID, TransmogSetID, ItemModifiedAppearanceID, Field_14, Field_18, Price;
    uint64 AvailableUntil;
    data >> VendorItemID >> MountID >> BattlePetSpeciesID >> TransmogSetID >> ItemModifiedAppearanceID >> Field_14 >> Field_18 >> Price;
    data >> AvailableUntil;
    bool Disabled = data.ReadBit();
    data.ResetBits();
}

void PlayerDataElement::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    ReadUpdate(data);
}
void PlayerDataElement::ReadUpdate(ByteBuffer& data)
{
    bool type = data.ReadBit();
    data.ResetBits();
    if (type)
    {
        float value;
        data >> value;
    }
    else
    {
        int64 value;
        data >> value;
    }
}
void BankTabSettings::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    uint32 namelength = data.ReadBits(7);
    uint32 iconlength = data.ReadBits(9);
    uint32 descriptionlength = data.ReadBits(14);
    data.ResetBits();
    uint32 DepositFlags;
    data >> DepositFlags;
    std::string name, icon, description;
    data.read_string(name, namelength);
    data.read_string(icon, iconlength);
    data.read_string(description, descriptionlength);
}
void BankTabSettings::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<4> changesMask(data.ReadBits(4));
    data.ResetBits();
    uint32 namelength = 0;
    uint32 iconlength = 0;
    uint32 descriptionlength = 0;

    if (changesMask[0])
    {
        namelength = data.ReadBits(7);
    }
    if (changesMask[1])
    {
        iconlength = data.ReadBits(9);
    }
    if (changesMask[2])
    {
        descriptionlength = data.ReadBits(14);
    }
    data.ResetBits();
    if (changesMask[3])
    {
        uint32 DepositFlags;
        data >> DepositFlags;
    }
    if (changesMask[0])
    {
        std::string name;
        data.read_string(name, namelength);
    }
    if (changesMask[1])
    {
        std::string Icon;
        data.read_string(Icon, iconlength);
    }
    if (changesMask[2])
    {
        std::string Description;
        data.read_string(Description, descriptionlength);
    }
}

void ActivePlayerData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags, IStatUpdate& update)
{
    uint32 pos = data.rpos();
    for (std::size_t i = 0; i < 146; ++i)
    {
        data >> InvSlots[i];
    }
    data >> FarsightObject._value;
    data >> SummonedBattlePetGUID._value;
    uint32 titlesize = data.read<uint32>();
    data >> Coinage._value;
    update.OnActivePlayerCoinage(0, Coinage);
    uint64 AccountBankCoinage;
    data >> AccountBankCoinage;
    data >> XP._value;
    data >> NextLevelXP._value;
    data >> TrialXP._value;
    Skill._value.ReadCreate(data, fieldVisibilityFlags, update);
    data >> CharacterPoints._value;
    data >> MaxTalentTiers._value;
    data >> TrackCreatureMask._value;
    for (std::size_t i = 0; i < 2; ++i)
    {
        data >> TrackResourceMask[i];
    }
    data >> MainhandExpertise._value;
    data >> OffhandExpertise._value;
    data >> RangedExpertise._value;
    data >> CombatRatingExpertise._value;
    data >> BlockPercentage._value;
    data >> DodgePercentage._value;
    data >> DodgePercentageFromAttribute._value;
    data >> ParryPercentage._value;
    data >> ParryPercentageFromAttribute._value;
    data >> CritPercentage._value;
    data >> RangedCritPercentage._value;
    data >> OffhandCritPercentage._value;
    for (std::size_t i = 0; i < 7; ++i)
    {
        data >> SpellCritPercentage[i];
        data >> ModDamageDonePos[i];
        data >> ModDamageDoneNeg[i];
        data >> ModDamageDonePercent[i];
    }
    data >> ShieldBlock._value;
    float ShieldBlockCritPercentage;
    data >> ShieldBlockCritPercentage;
    data >> Mastery._value;
    data >> Speed._value;
    data >> Avoidance._value;
    data >> Sturdiness._value;
    //data >> Unk340_3._value;
    data >> Versatility._value;
    data >> VersatilityBonus._value;
    data >> PvpPowerDamage._value;
    data >> PvpPowerHealing._value;
    for (std::size_t i = 0; i < 11; ++i)
    {
        uint32 size;
        data >> size;
        for (int j = 0; j < size; j++)
        {
            data >> DataFlags[i][j];
        }
    }
    uint32 CharacterDataElementsSize, AccountDataElementsSize;
    data >> CharacterDataElementsSize >> AccountDataElementsSize;
    for (std::size_t i = 0; i < 2; ++i)
    {
        RestInfo[i].ReadCreate(data, fieldVisibilityFlags);
    }
    data >> ModHealingDonePos._value;
    data >> ModHealingPercent._value;
    data >> ModHealingDonePercent._value;
    data >> ModPeriodicHealingDonePercent._value;
    for (std::size_t i = 0; i < 3; ++i)
    {
        data >> WeaponDmgMultipliers[i];
        data >> WeaponAtkSpeedMultipliers[i];
    }
    data >> ModSpellPowerPercent._value;
    data >> ModResiliencePercent._value;
    data >> OverrideSpellPowerByAPPercent._value;
    data >> OverrideAPBySpellPowerPercent._value;
    data >> ModTargetResistance._value;
    data >> ModTargetPhysicalResistance._value;
    data >> LocalFlags._value;
    data >> GrantableLevels._value;
    data >> MultiActionBars._value;
    data >> LifetimeMaxRank._value;
    data >> NumRespecs._value;
    data >> AmmoID._value;
    data >> PvpMedals._value;
    for (std::size_t i = 0; i < 12; ++i)
    {
        data >> BuybackPrice[i];
        data >> BuybackTimestamp[i];
    }
    data >> TodayHonorableKills._value;
    data >> TodayDishonorableKills._value;
    data >> YesterdayHonorableKills._value;
    data >> YesterdayDishonorableKills._value;
    data >> LastWeekHonorableKills._value;
    data >> LastWeekDishonorableKills._value;
    data >> ThisWeekHonorableKills._value;
    data >> ThisWeekDishonorableKills._value;
    data >> ThisWeekContribution._value;
    data >> LifetimeHonorableKills._value;
    data >> LifetimeDishonorableKills._value;
    uint32 Field_F24;
    data >> Field_F24;
    data >> YesterdayContribution._value;
    data >> LastWeekContribution._value;
    data >> LastWeekRank._value;
    data >> WatchedFactionIndex._value;
    for (std::size_t i = 0; i < 32; ++i)
    {
        data >> CombatRatings[i];
    }
    data >> MaxLevel._value;//60, 70, 80 ....
    data >> ScalingPlayerLevelDelta._value;
    data >> MaxCreatureScalingLevel._value;
    for (std::size_t i = 0; i < 4; ++i)
    {
        data >> NoReagentCostMask[i];
    }
    data >> PetSpellPower._value;
    for (std::size_t i = 0; i < 2; ++i)
    {
        data >> ProfessionSkillLine[i];//pos verified @3.4.2
    }
    data >> UiHitModifier._value;
    data >> UiSpellHitModifier._value;
    data >> HomeRealmTimeOffset._value;
    data >> ModPetHaste._value;
    //JailersTowerLevelMax, JailersTowerLevel
    data >> LocalRegenFlags._value;
    data >> AuraVision._value;
    data >> NumBackpackSlots._value;
    data >> OverrideSpellsID._value;
    data >> LfgBonusFactionID._value;
    data >> LootSpecID._value;
    data >> OverrideZonePVPType._value;
    for (std::size_t i = 0; i < 4; ++i)
    {
        data >> BagSlotFlags[i];
    }
    for (std::size_t i = 0; i < 6; ++i)
    {
        data >> BankBagSlotFlags[i];
    }
    for (std::size_t i = 0; i < 960; ++i)
    {
        data >> QuestCompleted[i];
    }
    data >> Honor._value;
    data >> HonorNextLevel._value;//5500
    uint32 Field_F74;
    uint8 Field_1261;
    data >> Field_F74 >> Field_1261;
    data >> PvpTierMaxFromWins._value;
    data >> PvpLastWeeksTierMaxFromWins._value;
    uint8 PvpRankProgress;
    uint32 PerksProgramCurrency;
    data >> PvpRankProgress >> PerksProgramCurrency;
    //data >> NumBankSlots._value;
    uint32 rsSize = data.read<uint32>();
    uint32 rspsize = data.read<uint32>();
    uint32 size = data.read<uint32>();
    for (std::size_t i = 0; i < rsSize; ++i)
    {
        data >> ResearchSites[i];
    }
    for (std::size_t i = 0; i < rspsize; ++i)
    {
        data >> ResearchSiteProgress[i];
    }
    for (std::size_t j = 0; j < size; ++j)
    {
        Research[0][j].ReadCreate(data, fieldVisibilityFlags);
    }

    uint32 dqcsize = data.read<uint32>();
    uint32 aqlxqsize = data.read<uint32>();

    uint32 Unk254size = data.read<uint32>();//not exist in 10.1.5

    uint32 hsize = data.read<uint32>();
    uint32 hfsize = data.read<uint32>();

    uint32 tsize = data.read<uint32>();
    //ToyFlags
    uint32 tmsize = data.read<uint32>();
    uint32 ctmsize = data.read<uint32>();

    uint32 srssize = data.read<uint32>();
    //RuneforgePowers
    //TransmogIllusions
    uint32 crsize = data.read<uint32>();
    uint32 spmlsize = data.read<uint32>();
    uint32 sfmlsize = data.read<uint32>();
    uint32 tqsize, tcsize, ActiveCombatTraitConfigID = 0, Field_15BC;
    data >> tqsize;
    data >> TransportServerTime._value;//position verifyed
    data >> Field_15BC;
    data >> tcsize >> ActiveCombatTraitConfigID;
    for (std::size_t i = 0; i < 6; ++i)//position verifyed  0x15 00 00 00 00 00 00 00 0x16 00 00 00 00 00 00 00 0x17 00 ....
    {
        GlyphInfos[i].ReadCreate(data, fieldVisibilityFlags);
    }
    data >> GlyphsEnabled._value;
    data >> LfgRoles._value;

    uint32 ccmsize, wsusize;
    uint8 NumStableSlots;
    data >> ccmsize >> wsusize >> NumStableSlots;

    for (std::size_t i = 0; i < 13; ++i)
    {
        uint64 Field_4348;
        data >> Field_4348;
    }
    for (std::size_t i = 0; i < titlesize; ++i)
    {
        data >> KnownTitles[i];
    }
    for (std::size_t i = 0; i < dqcsize; ++i)
    {
        data >> DailyQuestsCompleted[i];
    }
    for (std::size_t i = 0; i < aqlxqsize; ++i)
    {
        data >> AvailableQuestLineXQuestIDs[i];
    }
    for (std::size_t i = 0; i < Unk254size; ++i)
    {
        data >> Unk254[i];
    }
    for (std::size_t i = 0; i < hsize; ++i)
    {
        data >> Heirlooms[i];
    }
    for (std::size_t i = 0; i < hfsize; ++i)
    {
        data >> HeirloomFlags[i];
    }
    for (std::size_t i = 0; i < tsize; ++i)
    {
        data >> Toys[i];
    }
    for (std::size_t i = 0; i < tmsize; ++i)
    {
        data >> Transmog[i];
    }
    for (std::size_t i = 0; i < ctmsize; ++i)
    {
        data >> ConditionalTransmog[i];
    }
    for (std::size_t i = 0; i < srssize; ++i)
    {
        data >> SelfResSpells[i];
    }
    for (std::size_t i = 0; i < spmlsize; ++i)
    {
        SpellPctModByLabel[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < sfmlsize; ++i)
    {
        SpellFlatModByLabel[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < tqsize; ++i)
    {
        TaskQuests[i].ReadCreate(data, fieldVisibilityFlags, i, update);
    }
    for (std::size_t i = 0; i < ccmsize; ++i)
    {
        uint32 SpellCategoryID;
        uint32 ModCooldown;
        data >> SpellCategoryID >> ModCooldown;
    }
    for (std::size_t i = 0; i < wsusize; ++i)
    {
        uint32 SpellCategoryID;
        uint8 Uses;
        data >> SpellCategoryID >> Uses;
    }

    for (std::size_t i = 0; i < 9; ++i)
    {
        PvpInfo[i].ReadCreate(data, fieldVisibilityFlags);
    }
    bool SortBagsRightToLeft = data.ReadBit();
    (bool&)InsertItemsLeftToRight = data.ReadBit();
    bool HasPetStable = data.ReadBit();
    data.ResetBits();
    ResearchHistory._value.ReadCreate(data, fieldVisibilityFlags);
    ReadPerksVendorItem(data);
    for (std::size_t i = 0; i < CharacterDataElementsSize; ++i)
    {
        CharacterDataElements[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t  i = 0; i < AccountDataElementsSize; ++i)
    {
        AccountDataElements[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < crsize; ++i)
    {
        CharacterRestrictions[i].ReadCreate(data, fieldVisibilityFlags);
    }
    for (std::size_t i = 0; i < tcsize; ++i)
    {
        TraitConfigs[i].ReadCreate(data, fieldVisibilityFlags);
    }
    if (HasPetStable)
    {
        StableInfo._value.ReadCreate(data, fieldVisibilityFlags);
    }
    /*for (std::size_t i = 0; i < AccountBankTabSettingsSize; ++i)
    {
        AccountBankTabSettings[i].ReadCreate(data, fieldVisibilityFlags);
    }*/

}

void ActivePlayerData::ReadUpdate(ByteBuffer& data, IStatUpdate& update)
{
    uint32 m[2] = { data.read<uint32>(), data.ReadBits(12) };
    UpdateMask<48> msk(m, sizeof(m)/sizeof(uint32));
    uint32 v[48];
    memset(v, 0, sizeof(v));
    for (std::size_t i = 0; i < 44; ++i)
        if (msk[i])
            v[i] = data.ReadBits(32);
    UpdateMask<32 * 44> changesMask(v, sizeof(v)/sizeof(uint32));

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            bool SortBagsRightToLeft = data.ReadBit();
        }
        if (changesMask[2])
        {
            (bool&)InsertItemsLeftToRight = data.ReadBit();
        }
        if (changesMask[3])
        {
            KnownTitles.ReadUpdateMask(data);
        }
        if (changesMask[4])
        {
            CharacterDataElements.ReadUpdateMask(data);
        }
        if (changesMask[5])
        {
            AccountDataElements.ReadUpdateMask(data);
        }

    }
    /*if (changesMask[20])
    {
        for (int i = 0; i < 8; ++i)
        {
            if (changesMask[21])
            {
                DataFlags[i].ReadUpdateMask(data);
            }
        }
    }
    if (changesMask[20])
    {
        for (int i = 0; i < 8; ++i)
        {
            if (changesMask[21])
            {
                for (int j = 0; j < DataFlags[i].UpdatedSize(); j++)
                {
                    if (DataFlags[i].HasChanged(j))
                    {
                        data >> DataFlags[i][j];
                    }
                }
            }
        }
    }*/

    if (changesMask[23])
    {
        for (std::size_t i = 0; i < 1; ++i)
        {
            if (changesMask[24 + i])
            {
                ResearchSites.ReadUpdateMask(data);
            }
        }
    }
    if (changesMask[25])
    {
        for (std::size_t i = 0; i < 1; ++i)
        {
            if (changesMask[26 + i])
            {
                ResearchSiteProgress.ReadUpdateMask(data);
            }
        }
    }
    if (changesMask[27])
    {
        for (std::size_t i = 0; i < 1; ++i)
        {
            if (changesMask[28 + i])
            {
                Research[i].ReadUpdateMask(data);
            }
        }
    }
    if (changesMask[23])
    {
        for (std::size_t i = 0; i < 1; ++i)
        {
            if (changesMask[24 + i])
            {
                for (std::size_t j = 0; j < ResearchSites.UpdatedSize(); ++j)
                {
                    if (ResearchSites.HasChanged(j))
                    {
                        data >> ResearchSites[j];
                    }
                }
            }
        }
    }
    if (changesMask[25])
    {
        for (std::size_t i = 0; i < 1; ++i)
        {
            if (changesMask[26 + i])
            {
                for (std::size_t j = 0; j < ResearchSiteProgress.UpdatedSize(); ++j)
                {
                    if (ResearchSiteProgress.HasChanged(j))
                    {
                        data >> ResearchSiteProgress[j];
                    }
                }
            }
        }
    }
    if (changesMask[27])
    {
        for (std::size_t i = 0; i < 1; ++i)
        {
            if (changesMask[28 + i])
            {
                for (std::size_t j = 0; j < Research[i].UpdatedSize(); ++j)
                {
                    if (Research[i].HasChanged(j))
                    {
                        Research[i][j].ReadUpdate(data);
                    }
                }
            }
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[6])
        {
            DailyQuestsCompleted.ReadUpdateMask(data);
        }
        if (changesMask[7])
        {
            AvailableQuestLineXQuestIDs.ReadUpdateMask(data);
        }
        if (changesMask[8])
        {
            Unk254.ReadUpdateMask(data);
        }
        if (changesMask[9])
        {
            Heirlooms.ReadUpdateMask(data);
        }
        if (changesMask[10])
        {
            HeirloomFlags.ReadUpdateMask(data);
        }
        if (changesMask[11])
        {
            Toys.ReadUpdateMask(data);
        }
        if (changesMask[12])
        {
            Transmog.ReadUpdateMask(data);
        }
        if (changesMask[13])
        {
            ConditionalTransmog.ReadUpdateMask(data);
        }
        if (changesMask[14])
        {
            SelfResSpells.ReadUpdateMask(data);
        }
        if (changesMask[15])
        {
            CharacterRestrictions.ReadUpdateMask(data);
        }
        if (changesMask[16])
        {
            SpellPctModByLabel.ReadUpdateMask(data);
        }
        if (changesMask[17])
        {
            SpellFlatModByLabel.ReadUpdateMask(data);
        }
        if (changesMask[18])
        {
            TaskQuests.ReadUpdateMask(data);
        }
        if (changesMask[19])
        {
            TraitConfigs.ReadUpdateMask(data);
        }
        if (changesMask[20])
        {
            CategoryCooldownMods.ReadUpdateMask(data);
        }
        if (changesMask[21])
        {
            WeeklySpellUses.ReadUpdateMask(data);
        }
    }
    data.ResetBits();

    if (changesMask[0])
    {
        if (changesMask[3])
        {
            for (std::size_t i = 0; i < KnownTitles.UpdatedSize(); ++i)
            {
                if (KnownTitles.HasChanged(i))
                {
                    data >> KnownTitles[i];
                }
            }
        }
        if (changesMask[6])
        {
            for (std::size_t i = 0; i < DailyQuestsCompleted.UpdatedSize(); ++i)
            {
                if (DailyQuestsCompleted.HasChanged(i))
                {
                    data >> DailyQuestsCompleted[i];
                }
            }
        }
        if (changesMask[7])
        {
            for (std::size_t i = 0; i < AvailableQuestLineXQuestIDs.UpdatedSize(); ++i)
            {
                if (AvailableQuestLineXQuestIDs.HasChanged(i))
                {
                    data >> AvailableQuestLineXQuestIDs[i];
                }
            }
        }
        if (changesMask[8])
        {
            for (std::size_t i = 0; i < Unk254.UpdatedSize(); ++i)
            {
                if (Unk254.HasChanged(i))
                {
                    data >> Unk254[i];
                }
            }
        }
        if (changesMask[9])
        {
            for (std::size_t i = 0; i < Heirlooms.UpdatedSize(); ++i)
            {
                if (Heirlooms.HasChanged(i))
                {
                    data >> Heirlooms[i];
                }
            }
        }
        if (changesMask[10])
        {
            for (std::size_t i = 0; i < HeirloomFlags.UpdatedSize(); ++i)
            {
                if (HeirloomFlags.HasChanged(i))
                {
                    data >> HeirloomFlags[i];
                }
            }
        }
        if (changesMask[11])
        {
            for (std::size_t i = 0; i < Toys.UpdatedSize(); ++i)
            {
                if (Toys.HasChanged(i))
                {
                    data >> Toys[i];
                }
            }
        }
        if (changesMask[12])
        {
            for (std::size_t i = 0; i < Transmog.UpdatedSize(); ++i)
            {
                if (Transmog.HasChanged(i))
                {
                    data >> Transmog[i];
                }
            }
        }
        if (changesMask[13])
        {
            for (std::size_t i = 0; i < ConditionalTransmog.UpdatedSize(); ++i)
            {
                if (ConditionalTransmog.HasChanged(i))
                {
                    data >> ConditionalTransmog[i];
                }
            }
        }
        if (changesMask[14])
        {
            for (std::size_t i = 0; i < SelfResSpells.UpdatedSize(); ++i)
            {
                if (SelfResSpells.HasChanged(i))
                {
                    data >> SelfResSpells[i];
                }
            }
        }
        if (changesMask[16])
        {
            for (std::size_t i = 0; i < SpellPctModByLabel.UpdatedSize(); ++i)
            {
                if (SpellPctModByLabel.HasChanged(i))
                {
                    SpellPctModByLabel[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[17])
        {
            for (std::size_t i = 0; i < SpellFlatModByLabel.UpdatedSize(); ++i)
            {
                if (SpellFlatModByLabel.HasChanged(i))
                {
                    SpellFlatModByLabel[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[18])
        {
            for (std::size_t i = 0; i < TaskQuests.UpdatedSize(); ++i)
            {
                if (TaskQuests.HasChanged(i))
                {
                    TaskQuests[i].ReadUpdate(data, i, update);
                }
            }
        }
        if (changesMask[19])
        {
            for (std::size_t i = 0; i < TraitConfigs.UpdatedSize(); ++i)
            {
                if (TraitConfigs.HasChanged(i))
                {
                    TraitConfigs[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[20])
        {
            for (std::size_t i = 0; i < CategoryCooldownMods.UpdatedSize(); ++i)
            {
                if (CategoryCooldownMods.HasChanged(i))
                {
                    CategoryCooldownMods[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[21])
        {
            for (std::size_t i = 0; i < WeeklySpellUses.UpdatedSize(); ++i)
            {
                if (WeeklySpellUses.HasChanged(i))
                {
                    WeeklySpellUses[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[22])
        {
            AccountBankTabSettings.ReadUpdateMask(data);
        }
        if (changesMask[4])
        {
            for (std::size_t i = 0; i < CharacterDataElements.UpdatedSize(); ++i)
            {
                if (CharacterDataElements.HasChanged(i))
                {
                    CharacterDataElements[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[5])
        {
            for (std::size_t i = 0; i < AccountDataElements.UpdatedSize(); ++i)
            {
                if (AccountDataElements.HasChanged(i))
                {
                    AccountDataElements[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[15])
        {
            for (std::size_t i = 0; i < CharacterRestrictions.UpdatedSize(); ++i)
            {
                if (CharacterRestrictions.HasChanged(i))
                {
                    CharacterRestrictions[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[19])
        {
            for (std::size_t i = 0; i < TraitConfigs.UpdatedSize(); ++i)
            {
                if (TraitConfigs.HasChanged(i))
                {
                    TraitConfigs[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[22])
        {
            for (std::size_t i = 0; i < AccountBankTabSettings.UpdatedSize(); ++i)
            {
                if (AccountBankTabSettings.HasChanged(i))
                {
                    AccountBankTabSettings[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[29])
        {
            data >> FarsightObject._value;
        }
        if (changesMask[30])
        {
            data >> SummonedBattlePetGUID._value;
        }
        if (changesMask[31])
        {
            uint32 old = Coinage;
            data >> Coinage._value;
            update.OnActivePlayerCoinage(old, Coinage);
        }
        if (changesMask[32])//verified @3.4.2
        {
            uint64 AccountBankCoinage;
            data >> AccountBankCoinage;
        }
        if (changesMask[33])//verified @3.4.2
        {
            data >> XP._value;
        }
        if (changesMask[34])
        {
            data >> NextLevelXP._value;
        }
        if (changesMask[35])
        {
            data >> TrialXP._value;
        }
        if (changesMask[36])
        {
            Skill._value.ReadUpdate(data, update);
        }
        if (changesMask[37])
        {
            data >> CharacterPoints._value;
        }
    }
    if (changesMask[38])
    {
        /////////////////////////
        if (changesMask[39])
        {
            data >> MaxTalentTiers._value;
        }
        if (changesMask[40])
        {
            data >> TrackCreatureMask._value;
        }
        if (changesMask[41])
        {
            data >> MainhandExpertise._value;
        }
        if (changesMask[42])
        {
            data >> OffhandExpertise._value;
        }
        if (changesMask[43])
        {
            data >> RangedExpertise._value;
        }
        if (changesMask[44])
        {
            data >> CombatRatingExpertise._value;
        }
        if (changesMask[45])
        {
            data >> BlockPercentage._value;
        }
        ////////////////////////
        if (changesMask[46])
        {
            data >> DodgePercentage._value;
        }
        if (changesMask[47])
        {
            data >> DodgePercentageFromAttribute._value;
        }
        if (changesMask[48])
        {
            data >> ParryPercentage._value;
        }
        if (changesMask[49])
        {
            data >> ParryPercentageFromAttribute._value;
        }
        if (changesMask[50])
        {
            data >> CritPercentage._value;
        }
        if (changesMask[51])
        {
            data >> RangedCritPercentage._value;
        }
        if (changesMask[52])
        {
            data >> OffhandCritPercentage._value;
        }
        if (changesMask[53])
        {
            data >> ShieldBlock._value;
        }
        if (changesMask[54])
        {
            float ShieldBlockCritPercentage;
            data >> ShieldBlockCritPercentage;
        }
        if (changesMask[55])
        {
            data >> Mastery._value;
        }
        if (changesMask[56])
        {
            data >> Speed._value;
        }
        if (changesMask[57])
        {
            data >> Avoidance._value;
        }
        if (changesMask[58])
        {
            data >> Sturdiness._value;
        }
        if (changesMask[59])
        {
            data >> Versatility._value;
        }
        if (changesMask[60])
        {
            data >> VersatilityBonus._value;
        }
        if (changesMask[61])
        {
            data >> PvpPowerDamage._value;
        }
        if (changesMask[62])
        {
            data >> PvpPowerHealing._value;
        }
        if (changesMask[63])
        {
            bool changed = data.ReadBit();
            UpdateFieldArray<DynamicUpdateFieldBase<uint64>, 11, 0, 0> Values;
            if (changed)
            {
                for (int i = 0; i < 11; ++i)
                {
                    Values[i].ReadUpdateMask(data);
                }
            }
            if (changed)
            {
                for (int i = 0; i < 11; ++i)
                {
                    for (int j = 0; j < Values[i].UpdatedSize(); ++j)
                    {
                        if (Values[i].HasChanged(j))
                        {
                            data >> Values[i][j];
                        }
                    }
                }
            }
            data.ResetBits();

        }
        if (changesMask[64])
        {
            data >> ModHealingDonePos._value;
        }
        if (changesMask[65])
        {
            data >> ModHealingPercent._value;
        }
        if (changesMask[66])
        {
            data >> ModHealingDonePercent._value;
        }
        if (changesMask[67])
        {
            data >> ModPeriodicHealingDonePercent._value;
        }
        if (changesMask[68])
        {
            data >> ModSpellPowerPercent._value;
        }
        if (changesMask[69])
        {
            data >> ModResiliencePercent._value;
        }

    }
    if (changesMask[70])
    {
        if (changesMask[71])
        {
            data >> OverrideSpellPowerByAPPercent._value;
        }
        if (changesMask[72])
        {
            data >> OverrideAPBySpellPowerPercent._value;
        }
        if (changesMask[73])
        {
            data >> ModTargetResistance._value;
        }
        if (changesMask[74])
        {
            data >> ModTargetPhysicalResistance._value;
        }
        if (changesMask[75])
        {
            data >> LocalFlags._value;
        }
        if (changesMask[76])
        {
            data >> GrantableLevels._value;
        }
        if (changesMask[77])
        {
            data >> MultiActionBars._value;
        }
        if (changesMask[78])
        {
            data >> LifetimeMaxRank._value;
        }
        if (changesMask[79])
        {
            data >> NumRespecs._value;
        }
        if (changesMask[80])
        {
            data >> AmmoID._value;
        }
        if (changesMask[81])
        {
            data >> PvpMedals._value;
        }
        if (changesMask[82])
        {
            data >> TodayHonorableKills._value;
        }
        if (changesMask[83])
        {
            data >> TodayDishonorableKills._value;
        }
        if (changesMask[84])
        {
            data >> YesterdayHonorableKills._value;
        }
        if (changesMask[85])
        {
            data >> YesterdayDishonorableKills._value;
        }
        if (changesMask[86])
        {
            data >> LastWeekHonorableKills._value;
        }
        if (changesMask[87])
        {
            data >> LastWeekDishonorableKills._value;
        }
        if (changesMask[88])
        {
            data >> ThisWeekHonorableKills._value;
        }
        if (changesMask[89])
        {
            data >> ThisWeekDishonorableKills._value;
        }
        if (changesMask[90])
        {
            data >> ThisWeekContribution._value;
        }
        if (changesMask[91])
        {
            data >> LifetimeHonorableKills._value;
        }
        if (changesMask[92])
        {
            data >> LifetimeDishonorableKills._value;
        }
        if (changesMask[93])
        {
            uint32 Field_F24;
            data >> Field_F24;
        }
        if (changesMask[94])
        {
            data >> YesterdayContribution._value;
        }
        if (changesMask[95])
        {
            data >> LastWeekContribution._value;
        }
        if (changesMask[96])
        {
            data >> LastWeekRank._value;
        }
        if (changesMask[97])
        {
            data >> WatchedFactionIndex._value;
        }
        if (changesMask[98])
        {
            data >> MaxLevel._value;
        }
        if (changesMask[99])
        {
            data >> ScalingPlayerLevelDelta._value;
        }
        if (changesMask[100])
        {
            data >> MaxCreatureScalingLevel._value;
        }
        if (changesMask[101])
        {
            data >> PetSpellPower._value;
        }

    }
    if (changesMask[102])
    {
        /////////////////// my guess
        if (changesMask[103])
        {
            data >> UiHitModifier._value;
        }
        if (changesMask[104])
        {
            data >> UiSpellHitModifier._value;
        }
        if (changesMask[105])
        {
            data >> HomeRealmTimeOffset._value;
        }
        if (changesMask[106])
        {
            data >> ModPetHaste._value;
        }
        if (changesMask[107])
        {
            data >> LocalRegenFlags._value;
        }
        if (changesMask[108])
        {
            data >> AuraVision._value;
        }
        if (changesMask[109])
        {
            data >> NumBackpackSlots._value;
        }
        if (changesMask[110])
        {
            data >> OverrideSpellsID._value;
        }
        if (changesMask[111])
        {
            data >> LfgBonusFactionID._value;
        }
        ///////////////////////
        if (changesMask[112])
        {
            data >> LootSpecID._value;
        }
        if (changesMask[113])
        {
            data >> OverrideZonePVPType._value;
        }
        if (changesMask[114])
        {
            data >> Honor._value;
        }
        if (changesMask[115])
        {
            data >> HonorNextLevel._value;
        }
        if (changesMask[116])
        {
            uint32 Field_F74;
            data >> Field_F74;
        }
        if (changesMask[117])
        {
            uint8 Field_1261;
            data >> Field_1261;
        }
        if (changesMask[118])
        {
            data >> PvpTierMaxFromWins._value;
        }
        if (changesMask[119])
        {
            data >> PvpLastWeeksTierMaxFromWins._value;
        }
        if (changesMask[120])
        {
            uint8 PvpRankProgress;
            data >> PvpRankProgress;
        }
        if (changesMask[121])
        {
            uint32 PerksProgramCurrency;
            data >> PerksProgramCurrency;
        }

        if (changesMask[124])
        {
            data >> TransportServerTime._value;
        }
        if (changesMask[125])
        {
            int32 Field_15BC;
            data >> Field_15BC;
        }
        if (changesMask[126])
        {
            uint32 ActiveCombatTraitConfigID;
            data >> ActiveCombatTraitConfigID;
        }
        if (changesMask[127])
        {
            data >> GlyphsEnabled._value;
        }
        if (changesMask[128])
        {
            data >> LfgRoles._value;
        }
        if (changesMask[130])
        {
            uint8 NumStableSlots;
            data >> NumStableSlots;
        }
    }
    data.ResetBits();
    if (changesMask[102])
    {
        bool hasPetStable = data.ReadBit();
        data.ResetBits();
        if (changesMask[122])
        {
            ResearchHistory._value.ReadUpdate(data);
        }
        if (changesMask[123])
        {
            ReadPerksVendorItem(data);
        }
        if (changesMask[129])
        {
            if (hasPetStable)
            {
                StableInfo._value.ReadUpdate(data);
            }
        }
    }
    if (changesMask[131]) 
    {
        for (std::size_t i = 0; i < 146; ++i)
        {
            if (changesMask[132 + i])
            {
                uint32 old = InvSlots[i]._low;
                data >> InvSlots[i];
                update.OnActivePlayerInvSlot(old, InvSlots[i]._low, i);
            }
        }
    }
    if (changesMask[278])
    {
        for (std::size_t i = 0; i < 2; ++i)
        {
            if (changesMask[279 + i])
            {
                data >> TrackResourceMask[i];
            }
        }
    }
    //249->261 
    if (changesMask[281])
    {
        for (std::size_t i = 0; i < 7; ++i)
        {
            if (changesMask[282 + i])
            {
                data >> SpellCritPercentage[i];
            }
            if (changesMask[289 + i])
            {
                data >> ModDamageDonePos[i];
            }
            if (changesMask[296 + i])
            {
                data >> ModDamageDoneNeg[i];
            }
            if (changesMask[303 + i])
            {
                data >> ModDamageDonePercent[i];
            }
        }
    }
    /*if (changesMask[300])
    {
        for (std::size_t i = 0; i < 240; ++i)
        {
            if (changesMask[299 + i])
            {
                data >> ExploredZones[i];
            }
        }
    }*/
    if (changesMask[310])
    {
        for (std::size_t i = 0; i < 2; ++i)
        {
            if (changesMask[311 + i])
            {
                RestInfo[i].ReadUpdate(data);
            }
        }
    }
    if (changesMask[313])
    {
        for (std::size_t i = 0; i < 3; ++i)
        {
            if (changesMask[314 + i])
            {
                data >> WeaponDmgMultipliers[i];
            }
            if (changesMask[317 + i])
            {
                data >> WeaponAtkSpeedMultipliers[i];
            }
        }
    }
    if (changesMask[320])
    {
        for (std::size_t i = 0; i < 12; ++i)
        {
            if (changesMask[321 + i])
            {
                data >> BuybackPrice[i];
            }
            if (changesMask[333 + i])
            {
                data >> BuybackTimestamp[i];
            }
        }
    }
    if (changesMask[345])
    {
        for (std::size_t i = 0; i < 32; ++i)
        {
            if (changesMask[346 + i])
            {
                data >> CombatRatings[i];
            }
        }
    }

    if (changesMask[388])
    {
        for (std::size_t i = 0; i < 4; ++i)
        {
            if (changesMask[389 + i])
            {
                data >> NoReagentCostMask[i];
            }
        }
    }
    if (changesMask[393])
    {
        for (std::size_t i = 0; i < 2; ++i)
        {
            if (changesMask[394 + i])
            {
                data >> ProfessionSkillLine[i];
            }
        }
    }
    if (changesMask[396])
    {
        for (std::size_t i = 0; i < 4; ++i)
        {
            if (changesMask[397 + i])
            {
                data >> BagSlotFlags[i];
            }
        }
    }
    if (changesMask[401])
    {
        for (std::size_t i = 0; i < 6; ++i)
        {
            if (changesMask[402 + i])
            {
                data >> BankBagSlotFlags[i];
            }
        }
    }
    if (changesMask[408])//@596 3.4.2
    {
        for (std::size_t i = 0; i < 960; ++i)
        {
            if (changesMask[409 + i])
            {
                data >> QuestCompleted[i];
                if (QuestCompleted[i])
                    update.OnActivePlayerQuestCompleted(0, QuestCompleted[i], i);
            }
        }
    }
    if (changesMask[1369])
    {
        for (std::size_t i = 0; i < 6; ++i)
        {
            if (changesMask[1370 + i])
            {
                //GlyphInfos[i].ReadUpdate(data);
                data >> GlyphInfos[i].GlyphSlot._value;
            }
            if (changesMask[1376 + i])
            {
                //GlyphInfos[i].ReadUpdate(data);
                data >> GlyphInfos[i].Glyph._value;
            }
        }
    }
    if (changesMask[1382])
    {
        for (std::size_t i = 0; i < 13; ++i)
        {
            if (changesMask[1383 + i])
            {
                uint64 Field_4348;
                data >> Field_4348;
            }
        }
    }

    if (changesMask[378])
    {
        for (std::size_t i = 0; i < 9; ++i)
        {
            if (changesMask[379 + i])
            {
                PvpInfo[i].ReadUpdate(data);
            }
        }
    }
    data.ResetBits();
}

void GameObjectData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> DisplayID._value;
    data >> SpellVisualID._value;
    data >> StateSpellVisualID._value;
    data >> SpawnTrackingStateAnimID._value;
    data >> SpawnTrackingStateAnimKitID._value;
    uint32 swesize = data.read<uint32>();
    for (std::size_t i = 0; i < swesize; ++i)
    {
        data >> EnsureCapasity(StateWorldEffectIDs._value, i);
    }
    data >> CreatedBy._value;
    data >> GuildGUID._value;
    data >> Flags._value;
    data >> ParentRotation._value.x;
    data >> ParentRotation._value.y;
    data >> ParentRotation._value.z;
    data >> ParentRotation._value.w;
    data >> FactionTemplate._value;
    data >> Level._value;
    data >> (uint8&)State._value;
    data >> (uint8&)TypeID._value;
    data >> PercentHealth._value;
    data >> ArtKit._value;
    uint32 edssize = data.read<uint32>();
    data >> CustomParam._value;
    uint32 wesize = data.read<uint32>();
    for (std::size_t i = 0; i < edssize; ++i)
    {
        data >> EnableDoodadSets[i];
    }
    for (std::size_t i = 0; i < wesize; ++i)
    {
        data >> WorldEffects[i];
    }
}

void GameObjectData::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<20> changesMask(data.ReadBits(20));

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            uint32 size = data.ReadBits(32);
            for (std::size_t i = 0; i < size; ++i)
            {
                data >> EnsureCapasity(StateWorldEffectIDs._value, i);
            }
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            EnableDoodadSets.ReadUpdateMask(data);
        }
        if (changesMask[3])
        {
            WorldEffects.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            for (std::size_t i = 0; i < EnableDoodadSets.UpdatedSize(); ++i)
            {
                if (EnableDoodadSets.HasChanged(i))
                {
                    data >> EnableDoodadSets[i];
                }
            }
        }
        if (changesMask[3])
        {
            for (std::size_t i = 0; i < WorldEffects.UpdatedSize(); ++i)
            {
                if (WorldEffects.HasChanged(i))
                {
                    data >> WorldEffects[i];
                }
            }
        }
        if (changesMask[4])
        {
            data >> DisplayID._value;
        }
        if (changesMask[5])
        {
            data >> SpellVisualID._value;
        }
        if (changesMask[6])
        {
            data >> StateSpellVisualID._value;
        }
        if (changesMask[7])
        {
            data >> SpawnTrackingStateAnimID._value;
        }
        if (changesMask[8])
        {
            data >> SpawnTrackingStateAnimKitID._value;
        }
        if (changesMask[9])
        {
            data >> CreatedBy._value;
        }
        if (changesMask[10])
        {
            data >> GuildGUID._value;
        }
        if (changesMask[11])
        {
            data >> Flags._value;
        }
        if (changesMask[12])
        {
            data >> ParentRotation._value.x;
            data >> ParentRotation._value.y;
            data >> ParentRotation._value.z;
            data >> ParentRotation._value.w;
        }
        if (changesMask[13])
        {
            data >> FactionTemplate._value;
        }
        if (changesMask[14])
        {
            data >> Level._value;
        }
        if (changesMask[15])
        {
            data >> (uint8&)State._value;
        }
        if (changesMask[16])
        {
            data >> (uint8&)TypeID._value;
        }
        if (changesMask[17])
        {
            data >> PercentHealth._value;
        }
        if (changesMask[18])
        {
            data >> ArtKit._value;
        }
        if (changesMask[19])
        {
            data >> CustomParam._value;
        }
    }
}

void DynamicObjectData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> Caster._value;
    data >> Type._value;
    data >> SpellXSpellVisualID._value;
    data >> SpellID._value;
    data >> Radius._value;
    data >> CastTime._value;
}

void DynamicObjectData::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<7> changesMask(data.ReadBits(7));

    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> Caster._value;
        }
        if (changesMask[2])
        {
            data >> Type._value;
        }
        if (changesMask[3])
        {
            data >> SpellXSpellVisualID._value;
        }
        if (changesMask[4])
        {
            data >> SpellID._value;
        }
        if (changesMask[5])
        {
            data >> Radius._value;
        }
        if (changesMask[6])
        {
            data >> CastTime._value;
        }
    }
}

void CorpseData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> DynamicFlags._value;
    data >> Owner._value;
    data >> PartyGUID._value;
    data >> GuildGUID._value;
    data >> DisplayID._value;
    for (std::size_t i = 0; i < 19; ++i)
    {
        data >> Items[i];
    }
    data >> RaceID._value;
    data >> Sex._value;
    data >> Class._value;
    uint32 size = data.read<uint32>();
    data >> Flags._value;
    data >> FactionTemplate._value;
    for (std::size_t i = 0; i < size; ++i)
    {
        Customizations[i].ReadCreate(data, fieldVisibilityFlags);
    }
}

void CorpseData::ReadUpdate(ByteBuffer& data)
{
    if (!data.ReadBit())
        return;
    UpdateMask<32> changesMask(data.ReadBits(32));
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            Customizations.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            for (std::size_t i = 0; i < Customizations.UpdatedSize(); ++i)
            {
                if (Customizations.HasChanged(i))
                {
                    Customizations[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[2])
        {
            data >> DynamicFlags._value;
        }
        if (changesMask[3])
        {
            data >> Owner._value;
        }
        if (changesMask[4])
        {
            data >> PartyGUID._value;
        }
        if (changesMask[5])
        {
            data >> GuildGUID._value;
        }
        if (changesMask[6])
        {
            data >> DisplayID._value;
        }
        if (changesMask[7])
        {
            data >> RaceID._value;
        }
        if (changesMask[8])
        {
            data >> Sex._value;
        }
        if (changesMask[9])
        {
            data >> Class._value;
        }
        if (changesMask[10])
        {
            data >> Flags._value;
        }
        if (changesMask[11])
        {
            data >> FactionTemplate._value;
        }
    }
    if (changesMask[12])
    {
        for (std::size_t i = 0; i < 19; ++i)
        {
            if (changesMask[13 + i])
            {
                data >> Items[i];
            }
        }
    }
}

void ScaleCurve::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> StartTimeOffset._value;
    for (std::size_t i = 0; i < 2; ++i)
    {
        data >> Points[i].Pos.m_positionX;
        data >> Points[i].Pos.m_positionY;
    }
    data >> ParameterCurve._value;
    (bool&)OverrideActive = data.ReadBit();
    data.ResetBits();
}

void ScaleCurve::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<7> changesMask(data.ReadBits(7));
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            (bool&)OverrideActive = data.ReadBit();
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            data >> StartTimeOffset._value;
        }
        if (changesMask[3])
        {
            data >> ParameterCurve._value;
        }
    }
    if (changesMask[4])
    {
        for (std::size_t i = 0; i < 2; ++i)
        {
            if (changesMask[5 + i])
            {
                data >> Points[i];
            }
        }
    }
    data.ResetBits();
}

void VisualAnim::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> AnimationDataID._value;
    data >> AnimKitID._value;
    data >> AnimProgress._value;
    data >> Field_C._value;
}
void VisualAnim::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<5> changesMask(data.ReadBits(5));
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> Field_C._value;
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            data >> AnimationDataID._value;
        }
        if (changesMask[3])
        {
            data >> AnimKitID._value;
        }
        if (changesMask[4])
        {
            data >> AnimProgress._value;
        }
    }
}

void AreaTriggerData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    OverrideScaleCurve._value.ReadCreate(data, fieldVisibilityFlags);
    data >> Caster._value;
    data >> Duration._value;
    data >> TimeToTarget._value;
    data >> TimeToTargetScale._value;
    data >> TimeToTargetExtraScale._value;
    data >> TimeToTargetPos._value;
    data >> SpellID._value;
    data >> SpellForVisuals._value;
    data >> SpellXSpellVisualID._value;
    data >> BoundsRadius2D._value;
    data >> DecalPropertiesID._value;
    data >> CreatingEffectGUID._value;
    data >> Field_80._value;
    ExtraScaleCurve._value.ReadCreate(data, fieldVisibilityFlags);
    OverrideMoveCurveX._value.ReadCreate(data, fieldVisibilityFlags);
    OverrideMoveCurveY._value.ReadCreate(data, fieldVisibilityFlags);
    OverrideMoveCurveZ._value.ReadCreate(data, fieldVisibilityFlags);
    VisualAnim._value.ReadCreate(data, fieldVisibilityFlags);
}

void AreaTriggerData::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<16> changesMask(data.ReadBits(16));
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            OverrideScaleCurve._value.ReadUpdate(data);
        }
        if (changesMask[6])
        {
            data >> Caster._value;
        }
        if (changesMask[7])
        {
            data >> Duration._value;
        }
        if (changesMask[8])
        {
            data >> TimeToTarget._value;
        }
        if (changesMask[9])
        {
            data >> TimeToTargetScale._value;
        }
        if (changesMask[10])
        {
            data >> TimeToTargetExtraScale._value;
        }
        if (changesMask[11])
        {
            data >> TimeToTargetPos._value;
        }
        if (changesMask[12])
        {
            data >> SpellID._value;
        }
        if (changesMask[13])
        {
            data >> SpellForVisuals._value;
        }
        if (changesMask[14])
        {
            data >> SpellXSpellVisualID._value;
        }
        if (changesMask[15])
        {
            data >> BoundsRadius2D._value;
        }
        if (changesMask[16])
        {
            data >> DecalPropertiesID._value;
        }
        if (changesMask[17])
        {
            data >> CreatingEffectGUID._value;
        }
        if (changesMask[18])
        {
            data >> Field_80._value;
        }
        if (changesMask[2])
        {
            ExtraScaleCurve._value.ReadUpdate(data);
        }
        if (changesMask[3])
        {
            OverrideMoveCurveX._value.ReadUpdate(data);
        }
        if (changesMask[4])
        {
            OverrideMoveCurveY._value.ReadUpdate(data);
        }
        if (changesMask[5])
        {
            OverrideMoveCurveZ._value.ReadUpdate(data);
        }
        if (changesMask[19])
        {
            VisualAnim._value.ReadUpdate(data);
        }
    }
}

void SceneObjectData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ScriptPackageID._value;
    data >> RndSeedVal._value;
    data >> CreatedBy._value;
    data >> SceneType._value;
}

void SceneObjectData::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<5> changesMask(data.ReadBits(5));
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[1])
        {
            data >> ScriptPackageID._value;
        }
        if (changesMask[2])
        {
            data >> RndSeedVal._value;
        }
        if (changesMask[3])
        {
            data >> CreatedBy._value;
        }
        if (changesMask[4])
        {
            data >> SceneType._value;
        }
    }
}

void ConversationLine::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    data >> ConversationLineID;
    data >> StartTime;
    data >> UiCameraID;
    data >> ActorIndex;
    data >> Flags;
}

void ConversationLine::ReadUpdate(ByteBuffer& data)
{
    data >> ConversationLineID;
    data >> StartTime;
    data >> UiCameraID;
    data >> ActorIndex;
    data >> Flags;
}

void ConversationActor::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    Type = data.ReadBit();
    data.ReadBit();
    data >> Id;
    data >> ActorGUID;
    data >> CreatureID;
    data >> CreatureDisplayInfoID;
}

void ConversationActor::ReadUpdate(ByteBuffer& data)
{
    Type = data.ReadBit();
    data.ReadBit();
    data >> Id;
    data >> ActorGUID;
    data >> CreatureID;
    data >> CreatureDisplayInfoID;
}

void ConversationData::ReadCreate(ByteBuffer& data, EnumFlag<UpdateFieldFlag> fieldVisibilityFlags)
{
    uint32 size = data.read<uint32>();
    data >> LastLineEndTime._value;
    for (std::size_t i = 0; i < size; ++i)
    {
        EnsureCapasity(Lines._value, i).ReadCreate(data, fieldVisibilityFlags);
    }
    data >> Progress._value;
    data >> size;
    for (std::size_t i = 0; i < size; ++i)
    {
        Actors[i].ReadCreate(data, fieldVisibilityFlags);
    }
}


void ConversationData::ReadUpdate(ByteBuffer& data)
{
    UpdateMask<5> changesMask(data.ReadBits(5));

    if (changesMask[0])
    {
        if (changesMask[1])
        {
            uint32 size = data.ReadBits(32);
            for (std::size_t i = 0; i < size; ++i)
            {
                EnsureCapasity(Lines._value, i).ReadUpdate(data);
            }
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
                Actors.ReadUpdateMask(data);
        }
    }
    data.ResetBits();
    if (changesMask[0])
    {
        if (changesMask[2])
        {
            for (std::size_t i = 0; i < Actors.UpdatedSize(); ++i)
            {
                if (Actors.HasChanged(i))
                {
                    Actors[i].ReadUpdate(data);
                }
            }
        }
        if (changesMask[3])
        {
            data >> LastLineEndTime._value;
        }
        if (changesMask[4])
        {
            data >> Progress._value;
        }
    }
}

}
