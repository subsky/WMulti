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

#ifndef DB2Metadata_h__
#define DB2Metadata_h__

#include "DB2Meta.h"


struct AchievementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(3, 15, 15, 0xD5F6F3F9, fields, 11);
        return &instance;
    }
};

struct Achievement_CategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(1, 4, 3, 0xC3562871, fields, 3);
        return &instance;
    }
};

struct AdventureJournalMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 2, false },
            { FT_BYTE, 2, false }
        };
        static DB2Meta instance(-1, 22, 22, 0xD04C194C, fields, -1);
        return &instance;
    }
};

struct AdventureMapPOIMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_FLOAT, 2, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 12, 12, 0x347D1163, fields, -1);
        return &instance;
    }
};

struct AlliedRaceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 8, 8, 0xF8D004E8, fields, -1);
        return &instance;
    }
};

struct AlliedRaceRacialAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x5DBE9639, fields, 4);
        return &instance;
    }
};

struct AnimaCableMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 35, 35, 0x1F19EFC8, fields, -1);
        return &instance;
    }
};

struct AnimaCylinderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0xA8314AE6, fields, -1);
        return &instance;
    }
};

struct AnimaMaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 31, 31, 0xEA8F56B4, fields, -1);
        return &instance;
    }
};

struct AnimationDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xE4D647E7, fields, -1);
        return &instance;
    }
};

struct AnimKitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x6287EB21, fields, -1);
        return &instance;
    }
};

struct AnimKitBoneSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x3ACB272E, fields, -1);
        return &instance;
    }
};

struct AnimKitBoneSetAliasMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x8DA67A60, fields, -1);
        return &instance;
    }
};

struct AnimKitConfigMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xA3858D19, fields, -1);
        return &instance;
    }
};

struct AnimKitConfigBoneSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x2D94E68E, fields, 2);
        return &instance;
    }
};

struct AnimKitPriorityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x9CF0DCAA, fields, -1);
        return &instance;
    }
};

struct AnimKitReplacementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 5, 4, 0xCC7EFF2A, fields, 4);
        return &instance;
    }
};

struct AnimKitSegmentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 18, 18, 0x57F8D2EE, fields, 0);
        return &instance;
    }
};

struct AnimReplacementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 5, 4, 0x1A7DFDFA, fields, 4);
        return &instance;
    }
};

struct AnimReplacementSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x54CC07B7, fields, -1);
        return &instance;
    }
};

struct AoiBoxMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 6, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xDD0613DF, fields, 4);
        return &instance;
    }
};

struct AreaConditionalDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 5, 4, 0xE7DA5527, fields, 4);
        return &instance;
    }
};

struct AreaFarClipOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xA9F91574, fields, -1);
        return &instance;
    }
};

struct AreaGroupMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x93C93492, fields, 1);
        return &instance;
    }
};

struct AreaPOIMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(2, 17, 17, 0xD6365704, fields, 11);
        return &instance;
    }
};

struct AreaPOIStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xC236B11E, fields, 4);
        return &instance;
    }
};

struct AreaTableMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, true },
            { FT_SHORT, 4, false }
        };
        static DB2Meta instance(-1, 23, 23, 0x19CA1DC6, fields, -1);
        return &instance;
    }
};

struct AreaTriggerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(2, 16, 16, 0x3845397A, fields, 2);
        return &instance;
    }
};

struct AreaTriggerActionSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xA5807748, fields, -1);
        return &instance;
    }
};

struct AreaTriggerBoxMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x0D4BC031, fields, -1);
        return &instance;
    }
};

struct AreaTriggerCreatePropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x0345EC9C, fields, -1);
        return &instance;
    }
};

struct AreaTriggerCylinderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xAF2720AC, fields, -1);
        return &instance;
    }
};

struct AreaTriggerSphereMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xAE82194A, fields, -1);
        return &instance;
    }
};

struct ArenaCcItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x9BFC449E, fields, 2);
        return &instance;
    }
};

struct ArmorLocationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x6FA608FB, fields, -1);
        return &instance;
    }
};

struct ArtifactMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 11, 11, 0x727E7DFA, fields, -1);
        return &instance;
    }
};

struct ArtifactAppearanceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(1, 15, 15, 0xAF622182, fields, 2);
        return &instance;
    }
};

struct ArtifactAppearanceSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 9, 8, 0x14519E02, fields, 8);
        return &instance;
    }
};

struct ArtifactCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xAA92CE1F, fields, -1);
        return &instance;
    }
};

struct ArtifactPowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 7, 7, 0x421879C5, fields, 2);
        return &instance;
    }
};

struct ArtifactPowerLinkMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xD2E6E484, fields, -1);
        return &instance;
    }
};

struct ArtifactPowerPickerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xAA18FF1B, fields, -1);
        return &instance;
    }
};

struct ArtifactPowerRankMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xD1061B77, fields, 4);
        return &instance;
    }
};

struct ArtifactQuestXPMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 10, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xBFB6413C, fields, -1);
        return &instance;
    }
};

struct ArtifactTierMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x91AD7570, fields, -1);
        return &instance;
    }
};

struct ArtifactUnlockMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xAED3BBEA, fields, 4);
        return &instance;
    }
};

struct AuctionHouseMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x8925F061, fields, -1);
        return &instance;
    }
};

struct AuctionHouseCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 9, 8, 0xB60740F7, fields, 8);
        return &instance;
    }
};

struct AzeriteEmpoweredItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xA33729C4, fields, -1);
        return &instance;
    }
};

struct AzeriteEssenceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x78739DBC, fields, -1);
        return &instance;
    }
};

struct AzeriteEssencePowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0x054DFF02, fields, -1);
        return &instance;
    }
};

struct AzeriteItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x358673DD, fields, -1);
        return &instance;
    }
};

struct AzeriteItemMilestonePowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x82DD9DC4, fields, -1);
        return &instance;
    }
};

struct AzeriteKnowledgeMultiplierMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x9DCCF58B, fields, -1);
        return &instance;
    }
};

struct AzeriteLevelInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, false },
            { FT_LONG, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xFB87ABE1, fields, -1);
        return &instance;
    }
};

struct AzeritePowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x20D09908, fields, -1);
        return &instance;
    }
};

struct AzeritePowerSetMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xDD075CEB, fields, 0);
        return &instance;
    }
};

struct AzeriteTierUnlockMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x63D128C5, fields, 3);
        return &instance;
    }
};

struct AzeriteTierUnlockSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x0E377BCA, fields, -1);
        return &instance;
    }
};

struct BankBagSlotPricesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x972171FF, fields, -1);
        return &instance;
    }
};

struct BannedAddonsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x3BE3470D, fields, -1);
        return &instance;
    }
};

struct BarberShopStyleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(2, 8, 8, 0x465D901C, fields, -1);
        return &instance;
    }
};

struct BattlemasterListMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 16, true }
        };
        static DB2Meta instance(-1, 17, 17, 0xFF326044, fields, -1);
        return &instance;
    }
};

struct BattlePetAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xF9548A5A, fields, -1);
        return &instance;
    }
};

struct BattlePetAbilityEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 6, true }
        };
        static DB2Meta instance(0, 7, 7, 0x6E6DF628, fields, 1);
        return &instance;
    }
};

struct BattlePetAbilityStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xBA9C2E9B, fields, 2);
        return &instance;
    }
};

struct BattlePetAbilityTurnMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(0, 6, 6, 0x23EE1864, fields, 1);
        return &instance;
    }
};

struct BattlePetBreedQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x15F18463, fields, -1);
        return &instance;
    }
};

struct BattlePetBreedStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xFACA6D44, fields, 2);
        return &instance;
    }
};

struct BattlePetDisplayOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x34CDCEE8, fields, -1);
        return &instance;
    }
};

struct BattlePetEffectPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 6, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 6, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x830F4FD2, fields, -1);
        return &instance;
    }
};

struct BattlePetNPCTeamMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB0DD8F60, fields, -1);
        return &instance;
    }
};

struct BattlePetSpeciesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 11, 11, 0xA8750D81, fields, -1);
        return &instance;
    }
};

struct BattlePetSpeciesStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x474FCD33, fields, 2);
        return &instance;
    }
};

struct BattlePetSpeciesXAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x98E73E87, fields, 3);
        return &instance;
    }
};

struct BattlePetStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x59238591, fields, -1);
        return &instance;
    }
};

struct BattlePetVisualMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x55227F53, fields, -1);
        return &instance;
    }
};

struct BeamEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 10, 10, 0xF1E61217, fields, -1);
        return &instance;
    }
};

struct BoneWindModifierModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x1487387B, fields, 0);
        return &instance;
    }
};

struct BoneWindModifiersMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x9FEA042E, fields, -1);
        return &instance;
    }
};

struct BonusRollMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xDEC02884, fields, -1);
        return &instance;
    }
};

struct BountyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x234EEB13, fields, 4);
        return &instance;
    }
};

struct BountySetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xA7F21AAB, fields, -1);
        return &instance;
    }
};

struct BroadcastTextMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 2, false },
            { FT_SHORT, 3, false },
            { FT_SHORT, 3, false }
        };
        static DB2Meta instance(2, 12, 12, 0x4CCDE707, fields, -1);
        return &instance;
    }
};

struct CameraEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x8E37DA6F, fields, -1);
        return &instance;
    }
};

struct CameraEffectEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 16, 15, 0x9F59F6DD, fields, 15);
        return &instance;
    }
};

struct CameraModeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 11, 11, 0xC26A74A9, fields, -1);
        return &instance;
    }
};

struct CampaignMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(3, 7, 7, 0x73164DED, fields, -1);
        return &instance;
    }
};

struct CampaignXConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x22508FD4, fields, 2);
        return &instance;
    }
};

struct CampaignXQuestLineMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x10BF2FCD, fields, 0);
        return &instance;
    }
};

struct CastableRaidBuffsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xBEB03EF2, fields, 1);
        return &instance;
    }
};

struct CelestialBodyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true },
            { FT_FLOAT, 2, false },
            { FT_INT, 2, true },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false }
        };
        static DB2Meta instance(1, 15, 15, 0xCCC000EC, fields, -1);
        return &instance;
    }
};

struct Cfg_CategoriesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0x37159FFC, fields, -1);
        return &instance;
    }
};

struct Cfg_ConfigsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xF7B1322B, fields, -1);
        return &instance;
    }
};

struct Cfg_RegionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0xFC93C56C, fields, -1);
        return &instance;
    }
};

struct CharacterFacialHairStylesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 5, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x4ED873D6, fields, -1);
        return &instance;
    }
};

struct CharacterLoadoutMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(1, 5, 5, 0xCA30C801, fields, -1);
        return &instance;
    }
};

struct CharacterLoadoutItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x24843CD8, fields, 0);
        return &instance;
    }
};

struct CharacterServiceInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 12, 12, 0x7C1EF738, fields, -1);
        return &instance;
    }
};

struct CharBaseInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xFE79090E, fields, -1);
        return &instance;
    }
};

struct CharBaseSectionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xC0783DC4, fields, -1);
        return &instance;
    }
};

struct CharComponentTextureLayoutsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xB4407510, fields, -1);
        return &instance;
    }
};

struct CharComponentTextureSectionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x945BF163, fields, 0);
        return &instance;
    }
};

struct CharHairGeosetsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 10, 10, 0x641ADC4E, fields, 0);
        return &instance;
    }
};

struct CharSectionConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x5E6E8D02, fields, 5);
        return &instance;
    }
};

struct CharShipmentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x8992C4F9, fields, 0);
        return &instance;
    }
};

struct CharShipmentContainerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 16, 16, 0xCF9B1E26, fields, -1);
        return &instance;
    }
};

struct CharStartOutfitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 24, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 6, 0x3CF88584, fields, 6);
        return &instance;
    }
};

struct CharTitlesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xD7398A05, fields, -1);
        return &instance;
    }
};

struct ChatChannelsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 6, 6, 0x4C5CD922, fields, -1);
        return &instance;
    }
};

struct ChatProfanityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xF05E7E22, fields, -1);
        return &instance;
    }
};

struct ChrClassesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(5, 25, 25, 0xD117207F, fields, -1);
        return &instance;
    }
};

struct ChrClassesXPowerTypesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x71C99BFD, fields, 1);
        return &instance;
    }
};

struct ChrClassRaceSexMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xCE5A498A, fields, -1);
        return &instance;
    }
};

struct ChrClassTitleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x7F14E4E9, fields, -1);
        return &instance;
    }
};

struct ChrClassUIDisplayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x89E07C1C, fields, -1);
        return &instance;
    }
};

struct ChrClassVillainMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x24AF0FFD, fields, -1);
        return &instance;
    }
};

struct ChrCustClientChoiceConversionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 4, 3, 0x9DA8C109, fields, 3);
        return &instance;
    }
};

struct ChrCustItemGeoModifyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x09A78C46, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 3, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 6, 0x3E81F9D4, fields, 6);
        return &instance;
    }
};

struct ChrCustomizationBoneSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xF45B8890, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(1, 9, 9, 0xDE552A6A, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationChoiceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(1, 10, 10, 0x03A6DCB1, fields, 2);
        return &instance;
    }
};

struct ChrCustomizationCondModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x90F7861A, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationConversionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0x685C2AB5, fields, 4);
        return &instance;
    }
};

struct ChrCustomizationDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 5, 5, 0x6C319AFC, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationElementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 11, 11, 0xABD9B76D, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationGeosetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x9D95412A, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationMaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x328DEA6B, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationOptionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 12, 12, 0x26DBFCD5, fields, 4);
        return &instance;
    }
};

struct ChrCustomizationReqMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 8, 8, 0xD776559A, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationReqChoiceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x52D624D9, fields, 1);
        return &instance;
    }
};

struct ChrCustomizationSkinnedModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xB02FB5F3, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationVisReqMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xF5C3ABD9, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationVoiceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x647E0FF4, fields, -1);
        return &instance;
    }
};

struct ChrModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(2, 17, 17, 0x79F06E99, fields, 4);
        return &instance;
    }
};

struct ChrModelMaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 7, 7, 0xB4AB9DAB, fields, 1);
        return &instance;
    }
};

struct ChrModelTextureLayerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 3, true },
            { FT_INT, 2, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 10, 9, 0xCB9100A6, fields, 9);
        return &instance;
    }
};

struct ChrRacesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 3, false },
            { FT_INT, 3, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 57, 57, 0x756C30D6, fields, -1);
        return &instance;
    }
};

struct ChrRaceXChrModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xE0B5AE0D, fields, 0);
        return &instance;
    }
};

struct ChrSpecializationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(3, 13, 13, 0x1F1A9A8F, fields, 4);
        return &instance;
    }
};

struct ChrUpgradeBucketMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x5DD8D93F, fields, 2);
        return &instance;
    }
};

struct ChrUpgradeBucketSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xD5209FCF, fields, 1);
        return &instance;
    }
};

struct ChrUpgradeTierMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 4, 4, 0xC4B6C048, fields, -1);
        return &instance;
    }
};

struct CinematicCameraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x744B99BC, fields, -1);
        return &instance;
    }
};

struct CinematicSequencesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 8, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x32B8FB41, fields, -1);
        return &instance;
    }
};

struct ClientSceneEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x8C4BEE67, fields, -1);
        return &instance;
    }
};

struct CloakDampeningMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 5, false },
            { FT_FLOAT, 5, false },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x1C66DB37, fields, -1);
        return &instance;
    }
};

struct CloneEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0xC045A5E8, fields, -1);
        return &instance;
    }
};

struct CombatConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 2, false },
            { FT_BYTE, 2, false },
            { FT_BYTE, 2, false },
            { FT_SHORT, 2, false },
            { FT_BYTE, 2, false },
            { FT_BYTE, 2, false }
        };
        static DB2Meta instance(-1, 11, 11, 0x5CA63D01, fields, -1);
        return &instance;
    }
};

struct CommentatorIndirectSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xA73B926A, fields, 2);
        return &instance;
    }
};

struct CommentatorStartLocationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x36EDE137, fields, -1);
        return &instance;
    }
};

struct CommentatorTrackedCooldownMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xFD5BC625, fields, 3);
        return &instance;
    }
};

struct CommunityIconMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x6737B398, fields, -1);
        return &instance;
    }
};

struct ComponentModelFileDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x34E0ADCF, fields, -1);
        return &instance;
    }
};

struct ComponentTextureFileDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x2DD855B4, fields, -1);
        return &instance;
    }
};

struct ConfigurationWarningMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x6E7F031C, fields, -1);
        return &instance;
    }
};

struct ContentTuningMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0x7BE7E4B1, fields, -1);
        return &instance;
    }
};

struct ContributionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(2, 7, 7, 0x71B61AEC, fields, 3);
        return &instance;
    }
};

struct ContributionStyleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0x001E87C8, fields, -1);
        return &instance;
    }
};

struct ContributionStyleContainerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 5, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xBCE21C5E, fields, -1);
        return &instance;
    }
};

struct ConversationLineMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 8, 8, 0x9EE67C1B, fields, -1);
        return &instance;
    }
};

struct CreatureMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 4, true },
            { FT_FLOAT, 4, false },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 11, 11, 0x8246E41C, fields, -1);
        return &instance;
    }
};

struct CreatureDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 8, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 6, 0xA58F838B, fields, 6);
        return &instance;
    }
};

struct CreatureDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(0, 25, 25, 0xC99CB5F9, fields, -1);
        return &instance;
    }
};

struct CreatureDisplayInfoCondMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 4, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 8, 7, 0x5EAC4BFD, fields, 7);
        return &instance;
    }
};

struct CreatureDisplayInfoCondXChoiceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x3B360250, fields, 0);
        return &instance;
    }
};

struct CreatureDisplayInfoEvtMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xFD7C9FA8, fields, 3);
        return &instance;
    }
};

struct CreatureDisplayInfoExtraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 3, false }
        };
        static DB2Meta instance(0, 13, 13, 0x03BFCF96, fields, -1);
        return &instance;
    }
};

struct CreatureDisplayInfoGeosetDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x6A7C8343, fields, 2);
        return &instance;
    }
};

struct CreatureDisplayInfoOptionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xDBD77820, fields, 2);
        return &instance;
    }
};

struct CreatureDisplayInfoTrnMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x7B61A667, fields, 5);
        return &instance;
    }
};

struct CreatureDispXUiCameraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xA8582ED5, fields, -1);
        return &instance;
    }
};

struct CreatureFamilyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 2, true }
        };
        static DB2Meta instance(-1, 10, 10, 0x67175047, fields, -1);
        return &instance;
    }
};

struct CreatureImmunitiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, true },
            { FT_INT, 10, false },
            { FT_INT, 20, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x1B605529, fields, -1);
        return &instance;
    }
};

struct CreatureModelDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 6, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 28, 28, 0x925EA78B, fields, -1);
        return &instance;
    }
};

struct CreatureMovementInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x4A558056, fields, -1);
        return &instance;
    }
};

struct CreatureSoundDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 5, false },
            { FT_INT, 4, false }
        };
        static DB2Meta instance(0, 38, 38, 0x0FE7B1EC, fields, -1);
        return &instance;
    }
};

struct CreatureSoundFidgetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xECFBE76A, fields, 2);
        return &instance;
    }
};

struct CreatureSpellDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 4, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xC3A09A3D, fields, -1);
        return &instance;
    }
};

struct CreatureTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xBDB743EB, fields, -1);
        return &instance;
    }
};

struct CreatureXContributionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x5CAD3660, fields, 2);
        return &instance;
    }
};

struct CreatureXDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xF5C33B70, fields, 4);
        return &instance;
    }
};

struct CriteriaMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 11, 11, 0x1C237366, fields, -1);
        return &instance;
    }
};

struct CriteriaTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0x791D626E, fields, -1);
        return &instance;
    }
};

struct CriteriaTreeXEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xD09A14A8, fields, 1);
        return &instance;
    }
};

struct CurrencyCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xDEE5E915, fields, -1);
        return &instance;
    }
};

struct CurrencyContainerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 8, 7, 0x43B60080, fields, 7);
        return &instance;
    }
};

struct CurrencyTypesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 11, 11, 0x24526C25, fields, -1);
        return &instance;
    }
};

struct CurveMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 3, 3, 0x58B43CA3, fields, -1);
        return &instance;
    }
};

struct CurvePointMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(2, 5, 5, 0x32694505, fields, 3);
        return &instance;
    }
};

struct DeathThudLookupsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xEA2448BE, fields, -1);
        return &instance;
    }
};

struct DecalPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 18, 18, 0xDE20B910, fields, -1);
        return &instance;
    }
};

struct DeclinedWordMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 2, 2, 0xD648129D, fields, -1);
        return &instance;
    }
};

struct DeclinedWordCasesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x626BC51A, fields, 2);
        return &instance;
    }
};

struct DestructibleModelDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 22, 22, 0xA4261431, fields, -1);
        return &instance;
    }
};

struct DeviceBlacklistMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x1458ACA1, fields, -1);
        return &instance;
    }
};

struct DifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 13, 13, 0x3FE0C298, fields, -1);
        return &instance;
    }
};

struct DissolveEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 21, 21, 0xE41A3D3D, fields, -1);
        return &instance;
    }
};

struct DriverBlacklistMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x3FDF91BC, fields, -1);
        return &instance;
    }
};

struct DungeonEncounterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 8, 8, 0x737936D8, fields, 2);
        return &instance;
    }
};

struct DurabilityCostsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 21, false },
            { FT_SHORT, 8, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x3DBDFDD1, fields, -1);
        return &instance;
    }
};

struct DurabilityQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xD4F6FFC8, fields, -1);
        return &instance;
    }
};

struct EdgeGlowEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 13, 13, 0x1589CA63, fields, -1);
        return &instance;
    }
};

struct EmotesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 9, 9, 0xC2B2FDD1, fields, -1);
        return &instance;
    }
};

struct EmotesTextMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x8C749D28, fields, -1);
        return &instance;
    }
};

struct EmotesTextDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x3E78FC97, fields, 2);
        return &instance;
    }
};

struct EmotesTextSoundMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xF058B2EF, fields, 4);
        return &instance;
    }
};

struct EnvironmentalDamageMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x0D289832, fields, -1);
        return &instance;
    }
};

struct ExhaustionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(2, 8, 8, 0xCCAADB90, fields, -1);
        return &instance;
    }
};

struct ExpectedStatMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 11, 10, 0xD0570787, fields, 10);
        return &instance;
    }
};

struct ExpectedStatModMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x462D65F2, fields, -1);
        return &instance;
    }
};

struct FactionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 4, true },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 4, true },
            { FT_SHORT, 4, false },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_FLOAT, 2, false },
            { FT_BYTE, 2, false }
        };
        static DB2Meta instance(3, 18, 18, 0x767B5394, fields, -1);
        return &instance;
    }
};

struct FactionGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 6, 6, 0x4A40A16E, fields, -1);
        return &instance;
    }
};

struct FactionTemplateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 8, false },
            { FT_SHORT, 8, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x207C5E80, fields, -1);
        return &instance;
    }
};

struct FootprintTexturesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x6E56D772, fields, -1);
        return &instance;
    }
};

struct FootstepTerrainLookupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xC8B9FDAC, fields, -1);
        return &instance;
    }
};

struct FriendshipRepReactionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x511B0C62, fields, 1);
        return &instance;
    }
};

struct FriendshipReputationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 4, 4, 0x25F91756, fields, -1);
        return &instance;
    }
};

struct FullScreenEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 28, 28, 0x6D545850, fields, -1);
        return &instance;
    }
};

struct GameClockDebugMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 2, 2, 0x6F2F4D3B, fields, -1);
        return &instance;
    }
};

struct GameObjectArtKitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x520690EF, fields, -1);
        return &instance;
    }
};

struct GameObjectDiffAnimMapMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x20B3B031, fields, 3);
        return &instance;
    }
};

struct GameObjectDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_FLOAT, 6, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xB59CF0B2, fields, -1);
        return &instance;
    }
};

struct GameObjectDisplayInfoXSoundKitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x16B43E1B, fields, 2);
        return &instance;
    }
};

struct GameObjectsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 4, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 8, true }
        };
        static DB2Meta instance(3, 12, 12, 0xB7A6B6A4, fields, 4);
        return &instance;
    }
};

struct GameTipsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x9A01E238, fields, -1);
        return &instance;
    }
};

struct GarrAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(2, 8, 8, 0x3F8D9F51, fields, -1);
        return &instance;
    }
};

struct GarrAbilityCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB0DD8F60, fields, -1);
        return &instance;
    }
};

struct GarrAbilityEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 12, 12, 0x05C17E2A, fields, 1);
        return &instance;
    }
};

struct GarrBuildingMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 24, 24, 0xDFE31A36, fields, -1);
        return &instance;
    }
};

struct GarrBuildingDoodadSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x398E9742, fields, -1);
        return &instance;
    }
};

struct GarrBuildingPlotInstMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(1, 5, 5, 0xDEF48812, fields, 2);
        return &instance;
    }
};

struct GarrClassSpecMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(3, 8, 8, 0x77F0D8C1, fields, -1);
        return &instance;
    }
};

struct GarrClassSpecPlayerCondMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x1F048C5D, fields, -1);
        return &instance;
    }
};

struct GarrEncounterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(1, 7, 7, 0xB264780D, fields, -1);
        return &instance;
    }
};

struct GarrEncounterSetXEncounterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x0C38FD7C, fields, 2);
        return &instance;
    }
};

struct GarrEncounterXMechanicMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xDA76EC26, fields, 2);
        return &instance;
    }
};

struct GarrFollItemSetMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x01FD0F5B, fields, 3);
        return &instance;
    }
};

struct GarrFollowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(3, 32, 32, 0x4041380E, fields, -1);
        return &instance;
    }
};

struct GarrFollowerLevelXPMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x0FD039D8, fields, -1);
        return &instance;
    }
};

struct GarrFollowerQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xEB047C01, fields, -1);
        return &instance;
    }
};

struct GarrFollowerSetXFollowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x0E5F4858, fields, 1);
        return &instance;
    }
};

struct GarrFollowerTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x41011281, fields, -1);
        return &instance;
    }
};

struct GarrFollowerUICreatureMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x48A9C93E, fields, 5);
        return &instance;
    }
};

struct GarrFollowerXAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xDC1338B5, fields, 3);
        return &instance;
    }
};

struct GarrFollSupportSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xDCED652F, fields, 3);
        return &instance;
    }
};

struct GarrItemLevelUpgradeDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0xBB59F126, fields, -1);
        return &instance;
    }
};

struct GarrMechanicMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x755DA660, fields, -1);
        return &instance;
    }
};

struct GarrMechanicSetXMechanicMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0xBEF6FEFA, fields, 2);
        return &instance;
    }
};

struct GarrMechanicTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(2, 5, 5, 0x51D19412, fields, -1);
        return &instance;
    }
};

struct GarrMissionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(5, 29, 28, 0x6A1F7660, fields, 28);
        return &instance;
    }
};

struct GarrMissionTextureMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x17FF9F33, fields, -1);
        return &instance;
    }
};

struct GarrMissionTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xEE85FBAD, fields, -1);
        return &instance;
    }
};

struct GarrMissionXEncounterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 5, 4, 0xFBEB9A41, fields, 4);
        return &instance;
    }
};

struct GarrMissionXFollowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x117BF99B, fields, 2);
        return &instance;
    }
};

struct GarrMssnBonusAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x607D4E83, fields, -1);
        return &instance;
    }
};

struct GarrPlotMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x47067617, fields, -1);
        return &instance;
    }
};

struct GarrPlotBuildingMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x9C6539B2, fields, -1);
        return &instance;
    }
};

struct GarrPlotInstanceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xC5609120, fields, -1);
        return &instance;
    }
};

struct GarrPlotUICategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xD6167CD7, fields, -1);
        return &instance;
    }
};

struct GarrSiteLevelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x41BF2E0A, fields, -1);
        return &instance;
    }
};

struct GarrSiteLevelPlotInstMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x1CAD597B, fields, 1);
        return &instance;
    }
};

struct GarrSpecializationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 2, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x7983E7D9, fields, -1);
        return &instance;
    }
};

struct GarrStringMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x9588F8C8, fields, -1);
        return &instance;
    }
};

struct GarrTalentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(2, 20, 20, 0x3273A5C3, fields, 3);
        return &instance;
    }
};

struct GarrTalentTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xC3477D19, fields, -1);
        return &instance;
    }
};

struct GarrTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xBC0C747F, fields, -1);
        return &instance;
    }
};

struct GarrUiAnimClassInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xD9F77F3D, fields, -1);
        return &instance;
    }
};

struct GarrUiAnimRaceInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 13, 13, 0x225F0657, fields, -1);
        return &instance;
    }
};

struct GemPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x20BDE912, fields, -1);
        return &instance;
    }
};

struct GlobalColorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x2566517B, fields, -1);
        return &instance;
    }
};

struct GlobalStringsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x9D50610A, fields, -1);
        return &instance;
    }
};

struct GlyphBindableSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x7F8BAF7B, fields, 1);
        return &instance;
    }
};

struct GlyphExclusiveCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x283BBF49, fields, -1);
        return &instance;
    }
};

struct GlyphPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x768B120C, fields, -1);
        return &instance;
    }
};

struct GlyphRequiredSpecMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xCC301712, fields, 1);
        return &instance;
    }
};

struct GlyphSlotMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xCCC77A3D, fields, -1);
        return &instance;
    }
};

struct GMSurveyAnswersMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x8C4F9BE3, fields, 2);
        return &instance;
    }
};

struct GMSurveyCurrentSurveyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x29F86C92, fields, -1);
        return &instance;
    }
};

struct GMSurveyQuestionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x10770511, fields, -1);
        return &instance;
    }
};

struct GMSurveySurveysMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 15, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x808736D1, fields, -1);
        return &instance;
    }
};

struct GossipNPCOptionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 12, 12, 0x30CA59EB, fields, -1);
        return &instance;
    }
};

struct GossipNPCOptionDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x243CF578, fields, -1);
        return &instance;
    }
};

struct GradientEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 16, 16, 0x1E246107, fields, -1);
        return &instance;
    }
};

struct GroundEffectDoodadMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x81558202, fields, -1);
        return &instance;
    }
};

struct GroundEffectTextureMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 4, false },
            { FT_BYTE, 4, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xF3C0A296, fields, -1);
        return &instance;
    }
};

struct GroupFinderActivityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 16, 16, 0x60F16569, fields, -1);
        return &instance;
    }
};

struct GroupFinderActivityGrpMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x89256FF7, fields, -1);
        return &instance;
    }
};

struct GroupFinderCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x2D258C3C, fields, -1);
        return &instance;
    }
};

struct GuildColorBackgroundMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x1364EF78, fields, -1);
        return &instance;
    }
};

struct GuildColorBorderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x1364EF78, fields, -1);
        return &instance;
    }
};

struct GuildColorEmblemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x1364EF78, fields, -1);
        return &instance;
    }
};

struct GuildEmblemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xFA4DFEEA, fields, -1);
        return &instance;
    }
};

struct GuildPerkSpellsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x465F6F2A, fields, -1);
        return &instance;
    }
};

struct GuildShirtBackgroundMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xF7862CB0, fields, 3);
        return &instance;
    }
};

struct GuildShirtBorderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x67FA04AE, fields, 4);
        return &instance;
    }
};

struct GuildTabardBackgroundMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xB5B6CD95, fields, 3);
        return &instance;
    }
};

struct GuildTabardBorderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x6C616EAA, fields, 4);
        return &instance;
    }
};

struct GuildTabardEmblemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xB8CF8F15, fields, 3);
        return &instance;
    }
};

struct HeirloomMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 6, true },
            { FT_SHORT, 6, false }
        };
        static DB2Meta instance(1, 10, 10, 0xFD204E4C, fields, -1);
        return &instance;
    }
};

struct HelmetAnimScalingMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x2152D6E4, fields, 2);
        return &instance;
    }
};

struct HelmetGeosetDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x78C6B857, fields, 4);
        return &instance;
    }
};

struct HighlightColorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x5F6F32BA, fields, -1);
        return &instance;
    }
};

struct HolidayDescriptionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xD981411C, fields, -1);
        return &instance;
    }
};

struct HolidayNamesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x31516347, fields, -1);
        return &instance;
    }
};

struct HolidaysMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 10, false },
            { FT_INT, 16, false },
            { FT_BYTE, 10, false },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(0, 13, 13, 0xF07BB5AA, fields, -1);
        return &instance;
    }
};

struct HotfixesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xC02BA201, fields, -1);
        return &instance;
    }
};

struct ImportPriceArmorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x7979D30F, fields, -1);
        return &instance;
    }
};

struct ImportPriceQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xD4F6FFC8, fields, -1);
        return &instance;
    }
};

struct ImportPriceShieldMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xD4F6FFC8, fields, -1);
        return &instance;
    }
};

struct ImportPriceWeaponMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xD4F6FFC8, fields, -1);
        return &instance;
    }
};

struct InvasionClientDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 10, 9, 0xC66039FC, fields, 9);
        return &instance;
    }
};

struct ItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 5, false },
            { FT_SHORT, 7, true },
            { FT_SHORT, 5, false },
            { FT_SHORT, 5, false }
        };
        static DB2Meta instance(-1, 20, 20, 0x72A6F1C2, fields, -1);
        return &instance;
    }
};

struct ItemAppearanceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xB7D37BC9, fields, -1);
        return &instance;
    }
};

struct ItemAppearanceXUiCameraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x7E42B0D5, fields, -1);
        return &instance;
    }
};

struct ItemArmorQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x5DAB3131, fields, -1);
        return &instance;
    }
};

struct ItemArmorShieldMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 7, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x4E03E769, fields, -1);
        return &instance;
    }
};

struct ItemArmorTotalMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0xC1DD3156, fields, -1);
        return &instance;
    }
};

struct ItemBagFamilyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB0DD8F60, fields, -1);
        return &instance;
    }
};

struct ItemBonusMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 4, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x7864A3E0, fields, 1);
        return &instance;
    }
};

struct ItemBonusListLevelDeltaMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 2, 2, 0xC6EA2151, fields, -1);
        return &instance;
    }
};

struct ItemBonusTreeNodeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xB396FA9A, fields, 4);
        return &instance;
    }
};

struct ItemChildEquipmentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x1360F4BC, fields, 2);
        return &instance;
    }
};

struct ItemClassMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xC21C5BEA, fields, -1);
        return &instance;
    }
};

struct ItemContextPickerEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0xA71A3E17, fields, 5);
        return &instance;
    }
};

struct ItemCurrencyCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 0, 0x711019C0, fields, 0);
        return &instance;
    }
};

struct ItemDamageAmmoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xBD540229, fields, -1);
        return &instance;
    }
};

struct ItemDamageOneHandMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xBD540229, fields, -1);
        return &instance;
    }
};

struct ItemDamageOneHandCasterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xBD540229, fields, -1);
        return &instance;
    }
};

struct ItemDamageTwoHandMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xBD540229, fields, -1);
        return &instance;
    }
};

struct ItemDamageTwoHandCasterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xBD540229, fields, -1);
        return &instance;
    }
};

struct ItemDisenchantLootMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 6, 0xB1D813A9, fields, 6);
        return &instance;
    }
};

struct ItemDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 2, false },
            { FT_INT, 2, true },
            { FT_INT, 2, true },
            { FT_INT, 6, true },
            { FT_INT, 6, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 16, 16, 0xD922B51F, fields, -1);
        return &instance;
    }
};

struct ItemDisplayInfoMaterialResMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x83420BDB, fields, 2);
        return &instance;
    }
};

struct ItemDisplayInfoModelMatResMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x9601DF6B, fields, 3);
        return &instance;
    }
};

struct ItemEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 9, 8, 0xF2A2E644, fields, 8);
        return &instance;
    }
};

struct ItemExtendedCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 5, true },
            { FT_SHORT, 5, false },
            { FT_SHORT, 5, false },
            { FT_INT, 5, false }
        };
        static DB2Meta instance(-1, 10, 10, 0xF4D91D1F, fields, -1);
        return &instance;
    }
};

struct ItemGroupSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 4, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xBFD29A96, fields, -1);
        return &instance;
    }
};

struct ItemLevelSelectorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xDAC5C754, fields, -1);
        return &instance;
    }
};

struct ItemLevelSelectorQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xBAF7EC29, fields, 2);
        return &instance;
    }
};

struct ItemLevelSelectorQualitySetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x4080CC90, fields, -1);
        return &instance;
    }
};

struct ItemLimitCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x403BC7B2, fields, -1);
        return &instance;
    }
};

struct ItemLimitCategoryConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x9E37B423, fields, 2);
        return &instance;
    }
};

struct ItemModifiedAppearanceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0xF6BAD95D, fields, 1);
        return &instance;
    }
};

struct ItemModifiedAppearanceExtraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x08968F49, fields, -1);
        return &instance;
    }
};

struct ItemNameDescriptionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xB60E60BD, fields, -1);
        return &instance;
    }
};

struct ItemPetFoodMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x332FA55B, fields, -1);
        return &instance;
    }
};

struct ItemPriceBaseMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xAA32653C, fields, -1);
        return &instance;
    }
};

struct ItemRandomPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 5, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xA74D16F8, fields, -1);
        return &instance;
    }
};

struct ItemRandomSuffixMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 5, false },
            { FT_SHORT, 5, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x0FF4E63B, fields, -1);
        return &instance;
    }
};

struct ItemRangedDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x08C2EB5B, fields, -1);
        return &instance;
    }
};

struct ItemSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 17, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x4F7008BF, fields, -1);
        return &instance;
    }
};

struct ItemSetSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xBF92BB46, fields, 3);
        return &instance;
    }
};

struct ItemSparseMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 10, false },
            { FT_INT, 10, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 4, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 2, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 5, false },
            { FT_SHORT, 5, false },
            { FT_SHORT, 7, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 10, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 3, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 10, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 73, 73, 0xD532973D, fields, -1);
        return &instance;
    }
};

struct ItemSpecMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x72013ECD, fields, 2);
        return &instance;
    }
};

struct ItemSpecOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xD621A05B, fields, 1);
        return &instance;
    }
};

struct ItemSubClassMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 10, 10, 0xD3EC5442, fields, 2);
        return &instance;
    }
};

struct ItemSubClassMaskMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x42DC1188, fields, -1);
        return &instance;
    }
};

struct ItemUpgradeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x6654AC08, fields, -1);
        return &instance;
    }
};

struct ItemVisualsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 5, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xB1112D93, fields, -1);
        return &instance;
    }
};

struct ItemVisualsXEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0xE011E7C1, fields, 5);
        return &instance;
    }
};

struct ItemXBonusTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xB088DCDC, fields, 1);
        return &instance;
    }
};

struct JournalEncounterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_FLOAT, 2, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 10, 10, 0x6C77939B, fields, -1);
        return &instance;
    }
};

struct JournalEncounterCreatureMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 8, 8, 0x8D6F8786, fields, 3);
        return &instance;
    }
};

struct JournalEncounterItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0x13C68F9B, fields, 1);
        return &instance;
    }
};

struct JournalEncounterSectionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 15, 15, 0xF617A4B5, fields, -1);
        return &instance;
    }
};

struct JournalEncounterXDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xF103C808, fields, 1);
        return &instance;
    }
};

struct JournalEncounterXMapLocMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xF9E973F0, fields, 4);
        return &instance;
    }
};

struct JournalInstanceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(2, 10, 10, 0xF4F48AF6, fields, -1);
        return &instance;
    }
};

struct JournalItemXDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x19DEDAA3, fields, 1);
        return &instance;
    }
};

struct JournalSectionXDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x13D3283F, fields, 1);
        return &instance;
    }
};

struct JournalTierMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x7C81683B, fields, -1);
        return &instance;
    }
};

struct JournalTierXInstanceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x003E6589, fields, 0);
        return &instance;
    }
};

struct KeychainMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 32, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x683DDBCE, fields, -1);
        return &instance;
    }
};

struct KeystoneAffixMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 4, 4, 0x264D2A97, fields, -1);
        return &instance;
    }
};

struct LanguagesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 5, 5, 0x19E26EE9, fields, -1);
        return &instance;
    }
};

struct LanguageWordsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x3FD82B89, fields, -1);
        return &instance;
    }
};

struct LFGDungeonExpansionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 7, 6, 0x6EA3052A, fields, 6);
        return &instance;
    }
};

struct LFGDungeonGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xFCCAFEFD, fields, -1);
        return &instance;
    }
};

struct LFGDungeonsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 33, 33, 0x42F904E6, fields, -1);
        return &instance;
    }
};

struct LfgDungeonsGroupingMapMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x3538AE33, fields, 2);
        return &instance;
    }
};

struct LFGRoleRequirementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x6112092C, fields, 2);
        return &instance;
    }
};

struct LightMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 8, false }
        };
        static DB2Meta instance(-1, 5, 5, 0xAD1B2253, fields, -1);
        return &instance;
    }
};

struct LightDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 4, false },
            { FT_FLOAT, 4, false },
            { FT_FLOAT, 4, false }
        };
        static DB2Meta instance(-1, 46, 46, 0x5A08CEBB, fields, 0);
        return &instance;
    }
};

struct LightningMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_INT, 3, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 34, 34, 0x09AF7B51, fields, -1);
        return &instance;
    }
};

struct LightParamsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 12, 12, 0xFA62F9B6, fields, -1);
        return &instance;
    }
};

struct LightSkyboxMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xF2269F12, fields, -1);
        return &instance;
    }
};

struct LiquidMaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x2CFFEA40, fields, -1);
        return &instance;
    }
};

struct LiquidObjectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x6CAEB8A1, fields, -1);
        return &instance;
    }
};

struct LiquidTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 6, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 6, false },
            { FT_INT, 2, true },
            { FT_FLOAT, 18, false },
            { FT_INT, 4, false },
            { FT_FLOAT, 4, false }
        };
        static DB2Meta instance(-1, 21, 21, 0xAFFFC9E0, fields, -1);
        return &instance;
    }
};

struct LoadingScreensMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x2F4F6F9D, fields, -1);
        return &instance;
    }
};

struct LoadingScreenTaxiSplinesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 10, false },
            { FT_FLOAT, 10, false }
        };
        static DB2Meta instance(-1, 5, 5, 0xD9F03CBC, fields, -1);
        return &instance;
    }
};

struct LocaleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xD7B62A14, fields, -1);
        return &instance;
    }
};

struct LocationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xB0561808, fields, -1);
        return &instance;
    }
};

struct LockMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 8, true },
            { FT_SHORT, 8, false },
            { FT_BYTE, 8, false },
            { FT_BYTE, 8, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x82DBCD97, fields, -1);
        return &instance;
    }
};

struct LockTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(4, 5, 5, 0x2C772BE0, fields, -1);
        return &instance;
    }
};

struct LookAtControllerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 18, 18, 0x01B2684C, fields, -1);
        return &instance;
    }
};

struct MailTemplateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x7C454945, fields, -1);
        return &instance;
    }
};

struct ManagedWorldStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(0, 10, 10, 0x2191EBA2, fields, -1);
        return &instance;
    }
};

struct ManagedWorldStateBuffMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xBA39FD6A, fields, 3);
        return &instance;
    }
};

struct ManagedWorldStateInputMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x271DEDDF, fields, -1);
        return &instance;
    }
};

struct ManifestInterfaceActionIconMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 1, 1, 0x6657BD0A, fields, -1);
        return &instance;
    }
};

struct ManifestInterfaceDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x13274651, fields, -1);
        return &instance;
    }
};

struct ManifestInterfaceItemIconMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 1, 1, 0x6657BD0A, fields, -1);
        return &instance;
    }
};

struct ManifestInterfaceTOCDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x1FBF8808, fields, -1);
        return &instance;
    }
};

struct MapMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 22, 22, 0xBFC078A9, fields, -1);
        return &instance;
    }
};

struct MapCelestialBodyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x3B420F88, fields, 2);
        return &instance;
    }
};

struct MapChallengeModeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 3, true }
        };
        static DB2Meta instance(1, 7, 7, 0xAAA9EAD7, fields, 2);
        return &instance;
    }
};

struct MapDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 10, 9, 0x0387F43D, fields, 9);
        return &instance;
    }
};

struct MapDifficultyRedirectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xA53BD63B, fields, -1);
        return &instance;
    }
};

struct MapDifficultyXConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x08E872DB, fields, 3);
        return &instance;
    }
};

struct MapLoadingScreenMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x2769A380, fields, 4);
        return &instance;
    }
};

struct MarketingPromotionsXLocaleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0x71B7DCCF, fields, -1);
        return &instance;
    }
};

struct MaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x3D758F88, fields, -1);
        return &instance;
    }
};

struct MinorTalentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x5ACB3BD8, fields, 2);
        return &instance;
    }
};

struct MissileTargetingMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 2, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 12, 12, 0x057C9AA8, fields, -1);
        return &instance;
    }
};

struct ModelAnimCloakDampeningMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x070144A6, fields, 2);
        return &instance;
    }
};

struct ModelFileDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 4, 3, 0xDFBC2A88, fields, 3);
        return &instance;
    }
};

struct ModelRibbonQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x682023A4, fields, 1);
        return &instance;
    }
};

struct ModifierTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0xCE6C3A86, fields, -1);
        return &instance;
    }
};

struct MountMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(3, 11, 11, 0xE1D74D32, fields, -1);
        return &instance;
    }
};

struct MountCapabilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(0, 8, 8, 0x997ECC24, fields, -1);
        return &instance;
    }
};

struct MountTypeXCapabilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xF438693D, fields, 0);
        return &instance;
    }
};

struct MountXDisplayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xC9D09486, fields, 2);
        return &instance;
    }
};

struct MovieMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xA3A2FAF5, fields, -1);
        return &instance;
    }
};

struct MovieFileDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x1A7EB62A, fields, -1);
        return &instance;
    }
};

struct MovieVariationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xC0C6C93B, fields, 2);
        return &instance;
    }
};

struct MultiStatePropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 11, 10, 0xBE0AE1EA, fields, 10);
        return &instance;
    }
};

struct MultiTransitionPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x20221E9D, fields, -1);
        return &instance;
    }
};

struct MythicPlusSeasonRewardLevelsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x0725CCB8, fields, 3);
        return &instance;
    }
};

struct MythicPlusSeasonTrackedMapMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x5B26E537, fields, 1);
        return &instance;
    }
};

struct NameGenMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xE43165A8, fields, -1);
        return &instance;
    }
};

struct NamesProfanityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xA3B1057A, fields, -1);
        return &instance;
    }
};

struct NamesReservedMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xA90C78EA, fields, -1);
        return &instance;
    }
};

struct NamesReservedLocaleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x4FC995DF, fields, -1);
        return &instance;
    }
};

struct NPCModelItemSlotDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x6345189C, fields, 2);
        return &instance;
    }
};

struct NPCSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 4, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x775B157B, fields, -1);
        return &instance;
    }
};

struct NumTalentsAtLevelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xE0B7F151, fields, -1);
        return &instance;
    }
};

struct ObjectEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 8, 8, 0xB551B7D3, fields, -1);
        return &instance;
    }
};

struct ObjectEffectModifierMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 4, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xBCDA92E8, fields, -1);
        return &instance;
    }
};

struct ObjectEffectPackageElemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x4136FE8E, fields, -1);
        return &instance;
    }
};

struct OccluderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 9, 9, 0x2C56A558, fields, -1);
        return &instance;
    }
};

struct OccluderCurtainMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0x4F3781D9, fields, -1);
        return &instance;
    }
};

struct OccluderLocationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 4, 4, 0xCDD9AA68, fields, -1);
        return &instance;
    }
};

struct OccluderNodeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0x21B91AA8, fields, -1);
        return &instance;
    }
};

struct OutlineEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 2, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xB94FB0E3, fields, -1);
        return &instance;
    }
};

struct OverrideSpellDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 10, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xDC04AC20, fields, -1);
        return &instance;
    }
};

struct PageTextMaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xA0F05238, fields, -1);
        return &instance;
    }
};

struct PaperDollItemFrameMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xA5067654, fields, -1);
        return &instance;
    }
};

struct ParagonReputationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xA78A1B30, fields, -1);
        return &instance;
    }
};

struct ParticleColorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 3, true },
            { FT_INT, 3, true },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xBD3FBADC, fields, -1);
        return &instance;
    }
};

struct ParticulateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x2203AD67, fields, -1);
        return &instance;
    }
};

struct ParticulateSoundMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x01C167D7, fields, 0);
        return &instance;
    }
};

struct PathMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xAB4D8ED6, fields, -1);
        return &instance;
    }
};

struct PathNodeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0x21B91AA8, fields, -1);
        return &instance;
    }
};

struct PathNodePropertyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0x4C02E642, fields, -1);
        return &instance;
    }
};

struct PathPropertyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xC4C11DF6, fields, -1);
        return &instance;
    }
};

struct PetLoyaltyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x25D58CFB, fields, -1);
        return &instance;
    }
};

struct PetPersonalityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 3, true },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 8, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xA6AC5A8A, fields, -1);
        return &instance;
    }
};

struct PhaseMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x2BE7B349, fields, -1);
        return &instance;
    }
};

struct PhaseShiftZoneSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 13, 13, 0x48F50F33, fields, -1);
        return &instance;
    }
};

struct PhaseXPhaseGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xEC8D5E98, fields, 1);
        return &instance;
    }
};

struct PlayerConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 4, false },
            { FT_SHORT, 4, false },
            { FT_SHORT, 4, false },
            { FT_INT, 3, false },
            { FT_BYTE, 3, false },
            { FT_INT, 4, false },
            { FT_INT, 4, false },
            { FT_INT, 4, false },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, false },
            { FT_SHORT, 2, false },
            { FT_INT, 2, false },
            { FT_INT, 4, true },
            { FT_BYTE, 4, false },
            { FT_SHORT, 4, false },
            { FT_SHORT, 4, false },
            { FT_BYTE, 4, false },
            { FT_BYTE, 4, false },
            { FT_INT, 4, false },
            { FT_INT, 4, false },
            { FT_INT, 4, false },
            { FT_INT, 6, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(2, 81, 81, 0xEFCD230E, fields, -1);
        return &instance;
    }
};

struct PositionerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xCBBBBD15, fields, -1);
        return &instance;
    }
};

struct PositionerStateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 8, 8, 0x0276AAB6, fields, -1);
        return &instance;
    }
};

struct PositionerStateEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 11, 11, 0x10BB0190, fields, -1);
        return &instance;
    }
};

struct PowerDisplayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0xE9B4E78C, fields, -1);
        return &instance;
    }
};

struct PowerTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 12, 12, 0xA1F55F15, fields, -1);
        return &instance;
    }
};

struct PrestigeLevelInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xB4AE6313, fields, -1);
        return &instance;
    }
};

struct PVPBracketTypesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 4, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x66C16B48, fields, -1);
        return &instance;
    }
};

struct PVPDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x6CAB5565, fields, 3);
        return &instance;
    }
};

struct PVPItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x95A06BE9, fields, -1);
        return &instance;
    }
};

struct PvpRatingMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x4855B7DE, fields, -1);
        return &instance;
    }
};

struct PvpScalingEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x63F0BE5D, fields, 1);
        return &instance;
    }
};

struct PvpScalingEffectTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB21E02AE, fields, -1);
        return &instance;
    }
};

struct PvpTalentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 9, 9, 0x13ABD6C8, fields, 2);
        return &instance;
    }
};

struct PvpTalentCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x93410D30, fields, -1);
        return &instance;
    }
};

struct PvpTalentSlotUnlockMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xA08CCB66, fields, -1);
        return &instance;
    }
};

struct PvpTierMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0xF5A42A7C, fields, 5);
        return &instance;
    }
};

struct QuestFactionRewardMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 10, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xE6DC889F, fields, -1);
        return &instance;
    }
};

struct QuestFeedbackEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x96F7DC0F, fields, -1);
        return &instance;
    }
};

struct QuestInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x8CE69EF5, fields, -1);
        return &instance;
    }
};

struct QuestLineMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x4B1C4A54, fields, -1);
        return &instance;
    }
};

struct QuestLineXQuestMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x83C5B32B, fields, 0);
        return &instance;
    }
};

struct QuestMoneyRewardMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 10, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xBFB6413C, fields, -1);
        return &instance;
    }
};

struct QuestObjectiveMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 8, 7, 0x0CF5606A, fields, 7);
        return &instance;
    }
};

struct QuestPackageItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xA2C252CF, fields, -1);
        return &instance;
    }
};

struct QuestSortMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x1DDCABD9, fields, -1);
        return &instance;
    }
};

struct QuestV2Meta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xBB71B2AE, fields, -1);
        return &instance;
    }
};

struct QuestV2CliTaskMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 3, false }
        };
        static DB2Meta instance(3, 24, 24, 0x2C9FD7F0, fields, -1);
        return &instance;
    }
};

struct QuestXGroupActivityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x6642C715, fields, -1);
        return &instance;
    }
};

struct QuestXPMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 10, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xCC84B93E, fields, -1);
        return &instance;
    }
};

struct RandPropPointsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 5, false },
            { FT_INT, 5, false },
            { FT_INT, 5, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x16C5E260, fields, -1);
        return &instance;
    }
};

struct RelicSlotTierRequirementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xB83E9EBE, fields, -1);
        return &instance;
    }
};

struct RelicTalentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xE2CB2DDC, fields, -1);
        return &instance;
    }
};

struct RenownRewardsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 18, 18, 0xB1FF79CA, fields, 3);
        return &instance;
    }
};

struct ResearchBranchMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0xAD4D7AD8, fields, -1);
        return &instance;
    }
};

struct ResearchFieldMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 3, 3, 0xE0BBD6D8, fields, -1);
        return &instance;
    }
};

struct ResearchProjectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 9, 9, 0x4B169F6A, fields, -1);
        return &instance;
    }
};

struct ResearchSiteMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x7906CEDE, fields, -1);
        return &instance;
    }
};

struct ResistancesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xCE78DB9B, fields, -1);
        return &instance;
    }
};

struct RewardPackMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x214B9595, fields, -1);
        return &instance;
    }
};

struct RewardPackXCurrencyTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x5692D477, fields, 2);
        return &instance;
    }
};

struct RewardPackXItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x219E3F5D, fields, 2);
        return &instance;
    }
};

struct RibbonQualityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x8B3DD1B3, fields, -1);
        return &instance;
    }
};

struct RulesetItemUpgradeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x6C34B5E6, fields, -1);
        return &instance;
    }
};

struct ScalingStatDistributionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 10, true },
            { FT_INT, 10, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x2F06EE49, fields, -1);
        return &instance;
    }
};

struct ScalingStatValuesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 23, 23, 0x7037AEF9, fields, -1);
        return &instance;
    }
};

struct ScenarioMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x6CEEC7F6, fields, -1);
        return &instance;
    }
};

struct ScenarioEventEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x8643ED17, fields, -1);
        return &instance;
    }
};

struct ScenarioStepMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 11, 11, 0xFAB5BD3A, fields, 2);
        return &instance;
    }
};

struct SceneScriptMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xF24D5AEA, fields, -1);
        return &instance;
    }
};

struct SceneScriptGlobalTextMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x8239EFCD, fields, -1);
        return &instance;
    }
};

struct SceneScriptPackageMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x490A170A, fields, -1);
        return &instance;
    }
};

struct SceneScriptPackageMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xD2EA425C, fields, 0);
        return &instance;
    }
};

struct SceneScriptTextMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x8239EFCD, fields, -1);
        return &instance;
    }
};

struct ScheduledIntervalMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xBD3FEB04, fields, -1);
        return &instance;
    }
};

struct ScreenEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 4, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 12, 12, 0x49CD4814, fields, -1);
        return &instance;
    }
};

struct ScreenEffectTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x807C06A3, fields, -1);
        return &instance;
    }
};

struct ScreenLocationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x8730B3B5, fields, -1);
        return &instance;
    }
};

struct SDReplacementModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x9415B157, fields, -1);
        return &instance;
    }
};

struct SeamlessSiteMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 0, 0x60B3CFFF, fields, 0);
        return &instance;
    }
};

struct ServerMessagesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xBF527CAF, fields, -1);
        return &instance;
    }
};

struct ShadowyEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 13, 13, 0x65EF6B87, fields, -1);
        return &instance;
    }
};

struct SharedStringMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 3, 3, 0x31B665AF, fields, -1);
        return &instance;
    }
};

struct SiegeablePropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xD237D615, fields, -1);
        return &instance;
    }
};

struct SkillLineMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(5, 13, 13, 0x5CB7F941, fields, -1);
        return &instance;
    }
};

struct SkillLineAbilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(1, 16, 16, 0x5DEA6909, fields, 2);
        return &instance;
    }
};

struct SkillLineCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x5807D28B, fields, -1);
        return &instance;
    }
};

struct SkillLineXTraitTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xB2E9968F, fields, 0);
        return &instance;
    }
};

struct SkillRaceClassInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0x0271228C, fields, 1);
        return &instance;
    }
};

struct SkySceneXPlayerConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x62B60407, fields, 1);
        return &instance;
    }
};

struct SoundAmbienceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 2, false },
            { FT_INT, 2, false },
            { FT_INT, 2, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x69BCDC3F, fields, -1);
        return &instance;
    }
};

struct SoundAmbienceFlavorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x36D1007C, fields, 2);
        return &instance;
    }
};

struct SoundBusMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 8, 7, 0x7854CF39, fields, 7);
        return &instance;
    }
};

struct SoundBusOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 7, 7, 0x484FEC66, fields, 1);
        return &instance;
    }
};

struct SoundEmitterPillPointsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xFB1F432A, fields, 1);
        return &instance;
    }
};

struct SoundEmittersMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(3, 12, 11, 0xA4A5BBC4, fields, 11);
        return &instance;
    }
};

struct SoundEnvelopeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x7C68FF4A, fields, 0);
        return &instance;
    }
};

struct SoundFilterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB21E02AE, fields, -1);
        return &instance;
    }
};

struct SoundFilterElemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 9, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xA934E155, fields, 2);
        return &instance;
    }
};

struct SoundKitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 17, 17, 0x69EC2D22, fields, -1);
        return &instance;
    }
};

struct SoundKitAdvancedMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 43, 43, 0x9E67FFA7, fields, -1);
        return &instance;
    }
};

struct SoundKitChildMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x102526D8, fields, 1);
        return &instance;
    }
};

struct SoundKitEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x962B1DCC, fields, 0);
        return &instance;
    }
};

struct SoundKitFallbackMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x006A5AA3, fields, -1);
        return &instance;
    }
};

struct SoundMixGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x25A56C20, fields, -1);
        return &instance;
    }
};

struct SoundOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x61F508F8, fields, -1);
        return &instance;
    }
};

struct SoundProviderPreferencesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 23, 23, 0x06599A4D, fields, -1);
        return &instance;
    }
};

struct SoundWaterfallEmitterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xF82CAB0A, fields, -1);
        return &instance;
    }
};

struct SourceInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x15B725A7, fields, 3);
        return &instance;
    }
};

struct SpamMessagesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xEF771036, fields, -1);
        return &instance;
    }
};

struct SpecializationSpellsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 6, 6, 0xA524AD21, fields, 2);
        return &instance;
    }
};

struct SpecializationSpellsDisplayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 6, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x2E79E9B0, fields, 0);
        return &instance;
    }
};

struct SpecSetMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x48C154DC, fields, 1);
        return &instance;
    }
};

struct SpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xE2395468, fields, -1);
        return &instance;
    }
};

struct SpellActionBarPrefMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x5CB6468B, fields, -1);
        return &instance;
    }
};

struct SpellActivationOverlayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 4, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0x55B33B2E, fields, -1);
        return &instance;
    }
};

struct SpellAuraOptionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 2, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 8, 7, 0xB247D703, fields, 7);
        return &instance;
    }
};

struct SpellAuraRestrictionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 10, 9, 0x98916922, fields, 9);
        return &instance;
    }
};

struct SpellAuraVisibilityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 4, 3, 0x398764D3, fields, 3);
        return &instance;
    }
};

struct SpellAuraVisXChrSpecMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x6402EE2B, fields, 1);
        return &instance;
    }
};

struct SpellCastingRequirementsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x76B9E4FB, fields, -1);
        return &instance;
    }
};

struct SpellCastTimesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x11B57305, fields, -1);
        return &instance;
    }
};

struct SpellCategoriesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 9, 8, 0xE1D0C5AC, fields, 8);
        return &instance;
    }
};

struct SpellCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0xF7647E24, fields, -1);
        return &instance;
    }
};

struct SpellChainEffectsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 11, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 60, 60, 0xD76BE290, fields, -1);
        return &instance;
    }
};

struct SpellClassOptionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x427E17F9, fields, -1);
        return &instance;
    }
};

struct SpellCooldownsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xDD35D72E, fields, 4);
        return &instance;
    }
};

struct SpellCraftUIMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xC232367A, fields, -1);
        return &instance;
    }
};

struct SpellDescriptionVariablesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x3846B8C4, fields, -1);
        return &instance;
    }
};

struct SpellDispelTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xD31E57F3, fields, -1);
        return &instance;
    }
};

struct SpellDurationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x5ECABAFD, fields, -1);
        return &instance;
    }
};

struct SpellEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 2, true },
            { FT_INT, 2, false },
            { FT_INT, 4, true },
            { FT_SHORT, 2, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 29, 28, 0x6B64DD7A, fields, 28);
        return &instance;
    }
};

struct SpellEffectAutoDescriptionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 9, 9, 0x6DCEA74D, fields, -1);
        return &instance;
    }
};

struct SpellEffectEmissionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x55D6415D, fields, -1);
        return &instance;
    }
};

struct SpellEquippedItemsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x9E98F8F8, fields, -1);
        return &instance;
    }
};

struct SpellFlyoutMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0x0F34BE71, fields, -1);
        return &instance;
    }
};

struct SpellFlyoutItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x5977DEAC, fields, 2);
        return &instance;
    }
};

struct SpellFocusObjectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB0DD8F60, fields, -1);
        return &instance;
    }
};

struct SpellInterruptsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 2, true },
            { FT_INT, 2, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x15BFA3E0, fields, 4);
        return &instance;
    }
};

struct SpellItemEnchantmentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 3, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 3, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 21, 21, 0xA7B31604, fields, -1);
        return &instance;
    }
};

struct SpellItemEnchantmentConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 5, false },
            { FT_INT, 5, false },
            { FT_BYTE, 5, false },
            { FT_BYTE, 5, false },
            { FT_BYTE, 5, false },
            { FT_BYTE, 5, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xC1340327, fields, -1);
        return &instance;
    }
};

struct SpellKeyboundOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x3E33E322, fields, -1);
        return &instance;
    }
};

struct SpellLabelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x8FB85089, fields, 1);
        return &instance;
    }
};

struct SpellLearnSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x6E612037, fields, -1);
        return &instance;
    }
};

struct SpellLevelsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x1045DB60, fields, 5);
        return &instance;
    }
};

struct SpellMechanicMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x4E0C4A43, fields, -1);
        return &instance;
    }
};

struct SpellMiscMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 15, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 14, 13, 0x316AB86A, fields, 13);
        return &instance;
    }
};

struct SpellMissileMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 15, 15, 0x8BE6A845, fields, -1);
        return &instance;
    }
};

struct SpellMissileMotionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xE98CFA44, fields, -1);
        return &instance;
    }
};

struct SpellNameMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB0DD8F60, fields, -1);
        return &instance;
    }
};

struct SpellPowerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 14, 13, 0xD61F566E, fields, 13);
        return &instance;
    }
};

struct SpellPowerDifficultyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 3, 3, 0x8CDFB01A, fields, -1);
        return &instance;
    }
};

struct SpellProceduralEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 4, false }
        };
        static DB2Meta instance(0, 3, 3, 0x443F1831, fields, -1);
        return &instance;
    }
};

struct SpellProcsPerMinuteMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x8398D285, fields, -1);
        return &instance;
    }
};

struct SpellProcsPerMinuteModMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x4BFCB147, fields, 3);
        return &instance;
    }
};

struct SpellRadiusMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x84246EAE, fields, -1);
        return &instance;
    }
};

struct SpellRangeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x1A9D89B3, fields, -1);
        return &instance;
    }
};

struct SpellReagentsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 8, true },
            { FT_SHORT, 8, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xF0E58683, fields, -1);
        return &instance;
    }
};

struct SpellReagentsCurrencyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xA7C3638C, fields, 0);
        return &instance;
    }
};

struct SpellScalingMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xF28716CC, fields, -1);
        return &instance;
    }
};

struct SpellShapeshiftMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 2, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xCBF64431, fields, -1);
        return &instance;
    }
};

struct SpellShapeshiftFormMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 4, false },
            { FT_INT, 8, false }
        };
        static DB2Meta instance(-1, 10, 10, 0xBFE8FFA1, fields, -1);
        return &instance;
    }
};

struct SpellSpecialUnitEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x7739B9C5, fields, -1);
        return &instance;
    }
};

struct SpellTargetRestrictionsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 8, 7, 0xAC82CF4B, fields, 7);
        return &instance;
    }
};

struct SpellTotemsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 2, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x230DD39D, fields, -1);
        return &instance;
    }
};

struct SpellVisualMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 18, 18, 0xBAA2E3FD, fields, -1);
        return &instance;
    }
};

struct SpellVisualAnimMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x0D10BE24, fields, -1);
        return &instance;
    }
};

struct SpellVisualColorEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 11, 11, 0x83A4A24B, fields, -1);
        return &instance;
    }
};

struct SpellVisualEffectNameMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 14, 14, 0x6F64D3DD, fields, -1);
        return &instance;
    }
};

struct SpellVisualEventMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 9, 8, 0x54DB405C, fields, 8);
        return &instance;
    }
};

struct SpellVisualKitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xB08DAE10, fields, -1);
        return &instance;
    }
};

struct SpellVisualKitAreaModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xFBA6277D, fields, -1);
        return &instance;
    }
};

struct SpellVisualKitEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x5D2E222A, fields, 2);
        return &instance;
    }
};

struct SpellVisualKitModelAttachMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 22, 21, 0x7025F954, fields, 21);
        return &instance;
    }
};

struct SpellVisualMissileMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(2, 16, 15, 0xC15741C9, fields, 15);
        return &instance;
    }
};

struct SpellXDescriptionVariablesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x9A9D6850, fields, -1);
        return &instance;
    }
};

struct SpellXSpellVisualMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 13, 12, 0x83B098CF, fields, 12);
        return &instance;
    }
};

struct SSAOSettingsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 5, 5, 0xC35ECCDC, fields, -1);
        return &instance;
    }
};

struct StableSlotPricesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x032886D2, fields, -1);
        return &instance;
    }
};

struct StartupFilesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x0DB4CD60, fields, -1);
        return &instance;
    }
};

struct Startup_StringsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xD81204F9, fields, -1);
        return &instance;
    }
};

struct StationeryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xC47D5B55, fields, -1);
        return &instance;
    }
};

struct SummonPropertiesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x927C6DBA, fields, -1);
        return &instance;
    }
};

struct TactKeyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 16, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xD3F61A9E, fields, -1);
        return &instance;
    }
};

struct TactKeyLookupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 8, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xB9312C4E, fields, -1);
        return &instance;
    }
};

struct TalentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true },
            { FT_INT, 9, true },
            { FT_INT, 3, true },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 14, 14, 0x8384964D, fields, -1);
        return &instance;
    }
};

struct TalentTabMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0x8F29D056, fields, -1);
        return &instance;
    }
};

struct TaxiNodesMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(4, 14, 14, 0x609F20BF, fields, 5);
        return &instance;
    }
};

struct TaxiPathMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 4, 4, 0x9B67699C, fields, 1);
        return &instance;
    }
};

struct TaxiPathNodeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 9, 9, 0xC38748B1, fields, 2);
        return &instance;
    }
};

struct TerrainMaterialMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x499A04BC, fields, -1);
        return &instance;
    }
};

struct TerrainTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0xA0C11CA4, fields, -1);
        return &instance;
    }
};

struct TerrainTypeSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x5462668A, fields, -1);
        return &instance;
    }
};

struct TextureBlendSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 3, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 4, false }
        };
        static DB2Meta instance(-1, 11, 11, 0x420979A8, fields, -1);
        return &instance;
    }
};

struct TextureFileDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 2, 0x1C9A021C, fields, 2);
        return &instance;
    }
};

struct TierTransitionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xE71F230A, fields, -1);
        return &instance;
    }
};

struct TotemCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x81755C9C, fields, -1);
        return &instance;
    }
};

struct ToyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(1, 5, 5, 0xED0030EE, fields, -1);
        return &instance;
    }
};

struct TradeSkillCategoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(2, 7, 7, 0xDF09A044, fields, -1);
        return &instance;
    }
};

struct TraitCondMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 15, 15, 0x91F4174C, fields, 2);
        return &instance;
    }
};

struct TraitCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 4, 4, 0xCECF8496, fields, -1);
        return &instance;
    }
};

struct TraitCurrencyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0x5BF919EC, fields, -1);
        return &instance;
    }
};

struct TraitCurrencySourceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 9, 9, 0xD42C05FC, fields, 2);
        return &instance;
    }
};

struct TraitDefinitionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(3, 8, 8, 0x05675F68, fields, -1);
        return &instance;
    }
};

struct TraitDefinitionEffectPointsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0x5C22E1DB, fields, 1);
        return &instance;
    }
};

struct TraitEdgeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0x32F9DD9A, fields, 2);
        return &instance;
    }
};

struct TraitNodeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0x839579A1, fields, 1);
        return &instance;
    }
};

struct TraitNodeEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 4, 4, 0x81B195E8, fields, -1);
        return &instance;
    }
};

struct TraitNodeEntryXTraitCondMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 2, 0x53ACC501, fields, 2);
        return &instance;
    }
};

struct TraitNodeEntryXTraitCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x4178D9E2, fields, 1);
        return &instance;
    }
};

struct TraitNodeGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xF4E2E579, fields, 1);
        return &instance;
    }
};

struct TraitNodeGroupXTraitCondMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 2, 0x28117816, fields, 2);
        return &instance;
    }
};

struct TraitNodeGroupXTraitCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x97B85B29, fields, 1);
        return &instance;
    }
};

struct TraitNodeGroupXTraitNodeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xD91D6CFE, fields, 1);
        return &instance;
    }
};

struct TraitNodeXTraitCondMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 2, 0xFEFA16A7, fields, 2);
        return &instance;
    }
};

struct TraitNodeXTraitCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x883FDE7A, fields, 1);
        return &instance;
    }
};

struct TraitNodeXTraitNodeEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xCED10275, fields, 1);
        return &instance;
    }
};

struct TraitSystemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xD92E8FE4, fields, -1);
        return &instance;
    }
};

struct TraitTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 8, 8, 0xCA7B3D57, fields, 1);
        return &instance;
    }
};

struct TraitTreeLoadoutMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xDE3BFB35, fields, 1);
        return &instance;
    }
};

struct TraitTreeLoadoutEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0x3B3D126A, fields, 1);
        return &instance;
    }
};

struct TraitTreeXTraitCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x823738BA, fields, 1);
        return &instance;
    }
};

struct TraitTreeXTraitCurrencyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0x298B67E6, fields, 2);
        return &instance;
    }
};

struct TransformMatrixMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x92BCCC4C, fields, -1);
        return &instance;
    }
};

struct TransmogHolidayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 2, 2, 0xB1AA7BE2, fields, -1);
        return &instance;
    }
};

struct TransmogSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(1, 10, 10, 0x12BC4D7F, fields, 7);
        return &instance;
    }
};

struct TransmogSetGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 2, 2, 0x0FBA68B8, fields, -1);
        return &instance;
    }
};

struct TransmogSetItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xEF36A899, fields, 1);
        return &instance;
    }
};

struct TransportAnimationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x5C89E4E6, fields, 3);
        return &instance;
    }
};

struct TransportPhysicsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 10, 10, 0x3BE86156, fields, -1);
        return &instance;
    }
};

struct TransportRotationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 4, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xC1124B6A, fields, 2);
        return &instance;
    }
};

struct TrophyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xF5E431DA, fields, -1);
        return &instance;
    }
};

struct UiCameraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x2F44A4B5, fields, -1);
        return &instance;
    }
};

struct UiCameraTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xB158BEC0, fields, -1);
        return &instance;
    }
};

struct UiCamFbackTransmogChrRaceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x7C47244B, fields, -1);
        return &instance;
    }
};

struct UiCamFbackTransmogWeaponMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xB6F384A3, fields, -1);
        return &instance;
    }
};

struct UiCanvasMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x880425D9, fields, -1);
        return &instance;
    }
};

struct UIExpansionDisplayInfoMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x85273A08, fields, -1);
        return &instance;
    }
};

struct UIExpansionDisplayInfoIconMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xB5FB76BF, fields, -1);
        return &instance;
    }
};

struct UIGenericWidgetDisplayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 6, 6, 0xDE7C26FF, fields, -1);
        return &instance;
    }
};

struct UiMapMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 13, 13, 0x335363B7, fields, 2);
        return &instance;
    }
};

struct UiMapArtMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xED57CAFB, fields, -1);
        return &instance;
    }
};

struct UiMapArtStyleLayerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 9, 8, 0x7D2E349A, fields, 8);
        return &instance;
    }
};

struct UiMapArtTileMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xB262E4E9, fields, 4);
        return &instance;
    }
};

struct UiMapAssignmentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 6, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(3, 10, 10, 0xFA228778, fields, 4);
        return &instance;
    }
};

struct UiMapFogOfWarMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0x437EAE73, fields, 1);
        return &instance;
    }
};

struct UiMapFogOfWarVisualizationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x6337502A, fields, -1);
        return &instance;
    }
};

struct UiMapGroupMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xBD83EBDC, fields, 1);
        return &instance;
    }
};

struct UiMapLinkMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 2, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 9, 9, 0xAB3E538F, fields, 3);
        return &instance;
    }
};

struct UiMapXMapArtMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x517CED19, fields, 2);
        return &instance;
    }
};

struct UiModelSceneMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xB25F82C0, fields, -1);
        return &instance;
    }
};

struct UiModelSceneActorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 10, 9, 0xA3270DEE, fields, 9);
        return &instance;
    }
};

struct UiModelSceneActorDisplayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xF4A979A2, fields, -1);
        return &instance;
    }
};

struct UiModelSceneCameraMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(3, 16, 15, 0x10F8A956, fields, 15);
        return &instance;
    }
};

struct UiPartyPoseMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0xCE023AA8, fields, 5);
        return &instance;
    }
};

struct UIScriptedAnimationEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 27, 27, 0xC7E169C1, fields, -1);
        return &instance;
    }
};

struct UiTextureAtlasMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xA63B3475, fields, -1);
        return &instance;
    }
};

struct UiTextureAtlasElementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 2, 2, 0x402AB955, fields, -1);
        return &instance;
    }
};

struct UiTextureAtlasMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 12, 12, 0x2BD64311, fields, 7);
        return &instance;
    }
};

struct UiTextureKitMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x5B96D427, fields, -1);
        return &instance;
    }
};

struct UiWidgetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x0E1DE233, fields, -1);
        return &instance;
    }
};

struct UiWidgetConstantSourceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x4960D0A0, fields, 2);
        return &instance;
    }
};

struct UiWidgetDataSourceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x7664767F, fields, 3);
        return &instance;
    }
};

struct UiWidgetStringSourceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xA23E18E8, fields, 2);
        return &instance;
    }
};

struct UiWidgetVisualizationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x59CF6C63, fields, -1);
        return &instance;
    }
};

struct UnitBloodMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 2, false },
            { FT_INT, 2, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x6CC62733, fields, -1);
        return &instance;
    }
};

struct UnitBloodLevelsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 3, false }
        };
        static DB2Meta instance(-1, 1, 1, 0xCF406CD7, fields, -1);
        return &instance;
    }
};

struct UnitConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 8, false },
            { FT_BYTE, 8, true },
            { FT_INT, 8, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x383D75FD, fields, -1);
        return &instance;
    }
};

struct UnitPowerBarMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 6, true },
            { FT_INT, 6, true }
        };
        static DB2Meta instance(-1, 16, 16, 0x6D90F2FD, fields, -1);
        return &instance;
    }
};

struct VehicleMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 8, false },
            { FT_SHORT, 3, false }
        };
        static DB2Meta instance(-1, 19, 19, 0x9B9B3D27, fields, -1);
        return &instance;
    }
};

struct VehiclePOITypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xC5DB21A0, fields, -1);
        return &instance;
    }
};

struct VehicleSeatMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 62, 62, 0x9F1B7D5E, fields, -1);
        return &instance;
    }
};

struct VehicleUIIndicatorMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xB127675D, fields, -1);
        return &instance;
    }
};

struct VehicleUIIndSeatMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xB64B1BD8, fields, 3);
        return &instance;
    }
};

struct VignetteMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 9, 9, 0x329D6DFF, fields, -1);
        return &instance;
    }
};

struct VirtualAttachmentMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x96EE7037, fields, -1);
        return &instance;
    }
};

struct VirtualAttachmentCustomizationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xE7753F5C, fields, -1);
        return &instance;
    }
};

struct VocalUISoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x38987A6C, fields, -1);
        return &instance;
    }
};

struct VoiceOverPriorityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xA54084F0, fields, -1);
        return &instance;
    }
};

struct VolumeFogConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xA8C126ED, fields, 3);
        return &instance;
    }
};

struct WbAccessControlListMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0xF9DAF847, fields, -1);
        return &instance;
    }
};

struct WeaponImpactSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 11, false },
            { FT_INT, 11, false },
            { FT_INT, 11, false },
            { FT_INT, 11, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xCC11734B, fields, -1);
        return &instance;
    }
};

struct WeaponSwingSounds2Meta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x7F3FBC0A, fields, -1);
        return &instance;
    }
};

struct WeaponTrailMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 3, true },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false }
        };
        static DB2Meta instance(-1, 9, 9, 0xCD83E5F9, fields, -1);
        return &instance;
    }
};

struct WeaponTrailModelDefMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x71C02291, fields, 2);
        return &instance;
    }
};

struct WeaponTrailParamMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 10, 9, 0xDC6EF9B4, fields, 9);
        return &instance;
    }
};

struct WeatherMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 2, false },
            { FT_FLOAT, 3, false }
        };
        static DB2Meta instance(-1, 22, 22, 0x64BAFAAB, fields, -1);
        return &instance;
    }
};

struct WeatherXParticulateMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xD6E739FE, fields, 1);
        return &instance;
    }
};

struct WindSettingsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 10, 10, 0xE359B6F6, fields, -1);
        return &instance;
    }
};

struct WMOAreaTableMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 15, 15, 0xCD7AF6E0, fields, 2);
        return &instance;
    }
};

struct WMOMinimapTextureMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x2A1E430A, fields, 4);
        return &instance;
    }
};

struct WorldBossLockoutMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x7C32D58B, fields, -1);
        return &instance;
    }
};

struct WorldChunkSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x967E93B7, fields, -1);
        return &instance;
    }
};

struct WorldEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0x6732C81D, fields, -1);
        return &instance;
    }
};

struct WorldElapsedTimerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x30FF7138, fields, -1);
        return &instance;
    }
};

struct WorldMapOverlayMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 4, false }
        };
        static DB2Meta instance(0, 13, 13, 0xD73DE991, fields, 1);
        return &instance;
    }
};

struct WorldMapOverlayTileMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x341D6DB6, fields, 4);
        return &instance;
    }
};

struct WorldStateExpressionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false }
        };
        static DB2Meta instance(-1, 1, 1, 0x6695F131, fields, -1);
        return &instance;
    }
};

struct WorldStateUIMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 3, false }
        };
        static DB2Meta instance(5, 17, 17, 0x067774DF, fields, 6);
        return &instance;
    }
};

struct WorldStateZoneSoundsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 8, 8, 0x91F574B9, fields, -1);
        return &instance;
    }
};

struct World_PVP_AreaMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0xDB4FFDE0, fields, -1);
        return &instance;
    }
};

struct ZoneIntroMusicTableMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xBEB0D6B9, fields, -1);
        return &instance;
    }
};

struct ZoneLightMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x1C1C0231, fields, -1);
        return &instance;
    }
};

struct ZoneLightPointMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x99D8C676, fields, 2);
        return &instance;
    }
};

struct ZoneMusicMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 2, false },
            { FT_INT, 2, false },
            { FT_INT, 2, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x7894E43E, fields, -1);
        return &instance;
    }
};

struct ZoneStoryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x4C6C5CD7, fields, 3);
        return &instance;
    }
};





#endif // DB2Metadata_h__
