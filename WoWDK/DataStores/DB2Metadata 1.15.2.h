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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, true }
        };
        static DB2Meta instance(3, 15, 15, 0x7B166E4B, fields, 11);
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
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 4, 3, 0x67B2B4BD, fields, 3);
        return &instance;
    }
};

struct ActionBarGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xBBBE80CE, fields, -1);
        return &instance;
    }
};

struct ActionBarGroupEntryMeta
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
        static DB2Meta instance(-1, 5, 4, 0xF28AF796, fields, 4);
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
        static DB2Meta instance(-1, 22, 22, 0xDE04598C, fields, -1);
        return &instance;
    }
};

struct AdventureJournalItemMeta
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
        static DB2Meta instance(-1, 5, 4, 0x2A065EC6, fields, 4);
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
        static DB2Meta instance(-1, 12, 12, 0x8672E9D5, fields, -1);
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
        static DB2Meta instance(0, 8, 8, 0xD60FC8BF, fields, -1);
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
        static DB2Meta instance(-1, 5, 4, 0x0F2AA8B5, fields, 4);
        return &instance;
    }
};

struct AltMinimapMeta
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
        static DB2Meta instance(0, 4, 4, 0xDDEF5F2D, fields, -1);
        return &instance;
    }
};

struct AltMinimapFiledataMeta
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
        static DB2Meta instance(-1, 4, 4, 0xBF516172, fields, -1);
        return &instance;
    }
};

struct AltMinimapWMOMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xC6594274, fields, -1);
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
        static DB2Meta instance(-1, 35, 35, 0xC7843A94, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x351564A7, fields, -1);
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
        static DB2Meta instance(-1, 31, 31, 0xEE2975D2, fields, -1);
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
            { FT_SHORT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x18A959FC, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xDA4C91AF, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x94F5DA04, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x19A6986C, fields, -1);
        return &instance;
    }
};

struct AnimKitConfigMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x140718EF, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x482E3ED3, fields, 2);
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
        static DB2Meta instance(-1, 1, 1, 0xCCF889D8, fields, -1);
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
        static DB2Meta instance(0, 5, 4, 0xD9A65034, fields, 4);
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
            { FT_SHORT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 18, 18, 0x748C966C, fields, 0);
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
        static DB2Meta instance(0, 5, 4, 0x61B149CC, fields, 4);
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
        static DB2Meta instance(-1, 1, 1, 0x7C047695, fields, -1);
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
        static DB2Meta instance(-1, 5, 4, 0xBDA8526F, fields, 4);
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
        static DB2Meta instance(1, 5, 4, 0xFFC38678, fields, 4);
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
        static DB2Meta instance(-1, 4, 4, 0x56BEE3FC, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x6746D145, fields, 1);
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
            { FT_INT, 1, true },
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
        static DB2Meta instance(2, 17, 17, 0xB03CC0D5, fields, 11);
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
        static DB2Meta instance(-1, 5, 4, 0x60943110, fields, 4);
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
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 2, true },
            { FT_SHORT, 4, false }
        };
        static DB2Meta instance(-1, 23, 23, 0x0A6204DD, fields, -1);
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
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(2, 16, 16, 0xB4ACA6C2, fields, 2);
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
        static DB2Meta instance(-1, 1, 1, 0x6942F9DD, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xC934FE5D, fields, -1);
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
            { FT_SHORT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xAEDFD657, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xC54F3688, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xB851EBF6, fields, -1);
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
        static DB2Meta instance(0, 3, 2, 0x4C5721FD, fields, 2);
        return &instance;
    }
};

struct ArenaTrackedItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xFB956EB0, fields, 1);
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
        static DB2Meta instance(-1, 5, 5, 0xFB67352F, fields, -1);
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
        static DB2Meta instance(1, 11, 11, 0x9284635D, fields, -1);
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
        static DB2Meta instance(1, 15, 15, 0xFC032ED7, fields, 2);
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
        static DB2Meta instance(2, 9, 8, 0x0F103A17, fields, 8);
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
        static DB2Meta instance(-1, 2, 2, 0xEE30ED65, fields, -1);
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
        static DB2Meta instance(1, 7, 7, 0xEAA59D67, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x6929FE1C, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x39566E31, fields, -1);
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
        static DB2Meta instance(-1, 5, 4, 0x39F69979, fields, 4);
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
        static DB2Meta instance(-1, 1, 1, 0x01D6219A, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xA9FC62B2, fields, -1);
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
        static DB2Meta instance(-1, 5, 4, 0xA71AB31F, fields, 4);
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
        static DB2Meta instance(-1, 4, 4, 0x9D007DB2, fields, -1);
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
        static DB2Meta instance(2, 9, 8, 0x034AADE3, fields, 8);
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
        static DB2Meta instance(-1, 3, 3, 0x48AC4E05, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xCCE26295, fields, -1);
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
        static DB2Meta instance(-1, 8, 8, 0x2EB43EDD, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x3923C31A, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x4B01B39E, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x47546927, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x22722A9A, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xEC6B5E70, fields, -1);
        return &instance;
    }
};

struct AzeritePowerSetMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x91D7F535, fields, 0);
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
        static DB2Meta instance(-1, 4, 3, 0xFE36FA5C, fields, 3);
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
        static DB2Meta instance(-1, 1, 1, 0x65273FFD, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xDBCA3459, fields, -1);
        return &instance;
    }
};

struct BankTabMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xD47B62CA, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xC7F734D9, fields, -1);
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
        static DB2Meta instance(2, 8, 8, 0xEDF37179, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 18, 18, 0x757BE902, fields, -1);
        return &instance;
    }
};

struct BattlemasterListXMapMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x449D9C1C, fields, 1);
        return &instance;
    }
};

struct BattlepayCurrencyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(4, 8, 8, 0x38F48A2E, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0xAAD491D2, fields, -1);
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
        static DB2Meta instance(0, 7, 7, 0x221D1FE6, fields, 1);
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
        static DB2Meta instance(-1, 3, 2, 0x6994570D, fields, 2);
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
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(0, 6, 6, 0x20C3BE16, fields, 1);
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
        static DB2Meta instance(-1, 2, 2, 0x77560795, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x0DA4A2A5, fields, 2);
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
        static DB2Meta instance(-1, 4, 4, 0x8F75CC44, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xED4FBC95, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x782EE721, fields, -1);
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
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 11, 11, 0xE306EEEA, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x5999BD05, fields, 2);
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
        static DB2Meta instance(-1, 4, 3, 0x69104208, fields, 3);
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
        static DB2Meta instance(-1, 3, 3, 0x489B22AD, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x257B890E, fields, -1);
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
        static DB2Meta instance(-1, 10, 10, 0xC4C53E61, fields, -1);
        return &instance;
    }
};

struct BoneWindModifierModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xF84A16EF, fields, 0);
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
        static DB2Meta instance(-1, 2, 2, 0x2CD1770E, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x567FCB5C, fields, -1);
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
        static DB2Meta instance(-1, 5, 4, 0x218C9656, fields, 4);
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
        static DB2Meta instance(-1, 2, 2, 0xE32AA927, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 2, false },
            { FT_SHORT, 3, false },
            { FT_SHORT, 3, false }
        };
        static DB2Meta instance(2, 12, 12, 0x0DD39BE3, fields, -1);
        return &instance;
    }
};

struct CameraEffectMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x1B09C75D, fields, -1);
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
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 16, 15, 0x2B6832AA, fields, 15);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 12, 12, 0x2AD4ECDE, fields, -1);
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
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 6, 6, 0x3ABB9FCC, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x59F4979F, fields, 2);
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
        static DB2Meta instance(-1, 3, 3, 0x703CADAB, fields, 0);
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
        static DB2Meta instance(-1, 2, 1, 0x63E1AEB7, fields, 1);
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
        static DB2Meta instance(1, 15, 15, 0x9A9DA61C, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x5ED75B84, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xE7594137, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x8CDAAC27, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xEC412D3B, fields, -1);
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
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 5, 5, 0xD040DB31, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x0C7A1862, fields, 0);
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
        static DB2Meta instance(-1, 12, 12, 0x6C7A7648, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xCF7B9440, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xCCB98D5E, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x9CA2CFB4, fields, -1);
        return &instance;
    }
};

struct CharComponentTextureSectionsMeta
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
        static DB2Meta instance(-1, 7, 7, 0x2173BA71, fields, 0);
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
        static DB2Meta instance(-1, 10, 10, 0x80105E60, fields, 0);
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
        static DB2Meta instance(-1, 6, 5, 0x0EC8D97C, fields, 5);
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
        static DB2Meta instance(-1, 9, 9, 0xFF41E21A, fields, 0);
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
        static DB2Meta instance(-1, 16, 16, 0xC5BCDA8C, fields, -1);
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
        static DB2Meta instance(-1, 7, 6, 0xEF63572A, fields, 6);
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
        static DB2Meta instance(-1, 4, 4, 0x1EEF17FF, fields, -1);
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
        static DB2Meta instance(2, 6, 6, 0x396374C8, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x7EACA150, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(5, 25, 25, 0xEC50880B, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0xD625E75C, fields, 1);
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
        static DB2Meta instance(-1, 6, 6, 0xA2F2B211, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x9771B69D, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xE6877A46, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x449C6890, fields, -1);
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
        static DB2Meta instance(0, 4, 3, 0x8ED0FBED, fields, 3);
        return &instance;
    }
};

struct ChrCustGeoComponentLinkMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x892316B4, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xFE865CC3, fields, -1);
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
        static DB2Meta instance(-1, 7, 6, 0xB5F3C6B5, fields, 6);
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
        static DB2Meta instance(-1, 2, 2, 0xCC2CFF6E, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationCategoryMeta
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
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x7617515B, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(1, 11, 11, 0x9559C358, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x601A4522, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0xA31CB58D, fields, 4);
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
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 6, 6, 0x9BA35F7B, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 14, 14, 0xD68DCDEA, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x44C80DEB, fields, -1);
        return &instance;
    }
};

struct ChrCustomizationGlyphPetMeta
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
        static DB2Meta instance(-1, 6, 6, 0xE9159047, fields, -1);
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
        static DB2Meta instance(0, 3, 3, 0xE61F7A35, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 12, 12, 0x6714C155, fields, 4);
        return &instance;
    }
};

struct ChrCustomizationReqMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 9, 9, 0xCD8FE1D1, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0xF925BC6F, fields, 1);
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
        static DB2Meta instance(-1, 5, 5, 0xE447963A, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x52C27B83, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x03684BD2, fields, -1);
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
            { FT_INT, 1, false },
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
        static DB2Meta instance(2, 17, 17, 0x03FAB755, fields, 4);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 7, 7, 0x22469480, fields, 1);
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
        static DB2Meta instance(0, 10, 9, 0x31F57E28, fields, 9);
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
        static DB2Meta instance(-1, 57, 57, 0xE8A71CAF, fields, -1);
        return &instance;
    }
};

struct ChrRacesPingMeta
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
        static DB2Meta instance(-1, 4, 4, 0x4A9D37A3, fields, -1);
        return &instance;
    }
};

struct ChrRaceXChrModelMeta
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
        static DB2Meta instance(-1, 4, 4, 0x6D1E51C9, fields, 0);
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
        static DB2Meta instance(3, 13, 13, 0xE5FCCC5B, fields, 4);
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
        static DB2Meta instance(0, 3, 2, 0x0FFDE299, fields, 2);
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
        static DB2Meta instance(-1, 2, 1, 0x666AF1D3, fields, 1);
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
        static DB2Meta instance(1, 4, 4, 0xA0CEF7CA, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xF96842A0, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x07D874FF, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xF3B2D340, fields, -1);
        return &instance;
    }
};

struct ClientSettingsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 5, 5, 0x0ACED075, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x4D53C04B, fields, -1);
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
        static DB2Meta instance(-1, 8, 8, 0x65C255A4, fields, -1);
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
        static DB2Meta instance(-1, 11, 11, 0xE4823C69, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x37C7ABA7, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x8EA27BA8, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x1EA5D83E, fields, 3);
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
        static DB2Meta instance(0, 3, 3, 0x9E7BAA93, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x070B9B9A, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x6B7CDBEA, fields, -1);
        return &instance;
    }
};

struct ConditionalChrModelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0x8236CAE9, fields, 1);
        return &instance;
    }
};

struct ConditionalContentTuningMeta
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
        static DB2Meta instance(-1, 4, 3, 0x15616FBC, fields, 3);
        return &instance;
    }
};

struct ConditionalCreatureModelDataMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xC974B48B, fields, -1);
        return &instance;
    }
};

struct ConditionalItemAppearanceMeta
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
        static DB2Meta instance(-1, 6, 5, 0x5303936C, fields, 5);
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
        static DB2Meta instance(-1, 2, 2, 0xE476B573, fields, -1);
        return &instance;
    }
};

struct ContentPushMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 9, 9, 0xE12AA1EF, fields, -1);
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
        static DB2Meta instance(0, 6, 6, 0x1FB45111, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(2, 7, 7, 0x167173C3, fields, 3);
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
        static DB2Meta instance(-1, 7, 7, 0x88C22204, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x8879F685, fields, -1);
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
        static DB2Meta instance(-1, 8, 8, 0x0F1FE894, fields, -1);
        return &instance;
    }
};

struct CraftingOrderXLabelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x4AA53C3A, fields, 1);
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
        static DB2Meta instance(-1, 11, 11, 0x0F1A4E20, fields, -1);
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
        static DB2Meta instance(-1, 7, 6, 0x43F263AF, fields, 6);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(0, 26, 26, 0xD89C751C, fields, -1);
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
        static DB2Meta instance(1, 8, 7, 0x4A85E6DE, fields, 7);
        return &instance;
    }
};

struct CreatureDisplayInfoCondXChoiceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x8AB1D7E8, fields, 0);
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
        static DB2Meta instance(-1, 4, 3, 0xF2A5FCAA, fields, 3);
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
        static DB2Meta instance(0, 13, 13, 0x4C6F7221, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x5E539080, fields, 2);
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
        static DB2Meta instance(-1, 3, 2, 0x2F331C33, fields, 2);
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
        static DB2Meta instance(-1, 6, 5, 0xD3A7F438, fields, 5);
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
        static DB2Meta instance(-1, 2, 2, 0xA5E810E7, fields, -1);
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
        static DB2Meta instance(-1, 10, 10, 0x71DA07B7, fields, -1);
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
            { FT_INT, 11, false },
            { FT_INT, 20, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x3CE6BCF7, fields, -1);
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
            { FT_INT, 1, true },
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
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 29, 29, 0x4A4CF256, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x30A3C9CA, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 5, false },
            { FT_INT, 4, false }
        };
        static DB2Meta instance(0, 39, 39, 0x2AFA921B, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x9BDF9BD7, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x9189AF29, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xFE55D4D2, fields, -1);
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
        static DB2Meta instance(0, 3, 2, 0x8EAB9EE3, fields, 2);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x2EA19FCF, fields, 5);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 11, 11, 0x531EB93F, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 7, 7, 0xFF97AE12, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0xA95C5FCA, fields, 1);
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
        static DB2Meta instance(-1, 3, 3, 0x12EB5F37, fields, -1);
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
        static DB2Meta instance(-1, 8, 7, 0x4A649F1A, fields, 7);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 14, 14, 0xA0DA38E0, fields, -1);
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
        static DB2Meta instance(0, 3, 3, 0x48AE7F4A, fields, -1);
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
            { FT_INT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(2, 5, 5, 0x8DB83C21, fields, 3);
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
        static DB2Meta instance(-1, 4, 4, 0xDDC6DB32, fields, -1);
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
        static DB2Meta instance(0, 18, 18, 0xF39349FF, fields, -1);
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
        static DB2Meta instance(1, 2, 2, 0x104E18EF, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x24277AA1, fields, 2);
        return &instance;
    }
};

struct DelvesSeasonMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0xDB8CA312, fields, -1);
        return &instance;
    }
};

struct DelvesSeasonXSpellMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x13DB27BC, fields, 1);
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
        static DB2Meta instance(-1, 22, 22, 0xC0CB9712, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x29FEDBB1, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 14, 14, 0xB338FF51, fields, -1);
        return &instance;
    }
};

struct DisplaySeasonMeta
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
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 7, 7, 0x95C01F30, fields, -1);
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
        static DB2Meta instance(-1, 21, 21, 0x1E2060A7, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x5A336370, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 10, 10, 0x7B6AC42A, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x917714A1, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x08763C54, fields, -1);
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
        static DB2Meta instance(-1, 13, 13, 0x9B3C5463, fields, -1);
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
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 9, 9, 0x590311E0, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xCCDBFBAF, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x4BF58EA9, fields, 2);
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
        static DB2Meta instance(-1, 5, 4, 0x4244D600, fields, 4);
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
        static DB2Meta instance(-1, 2, 2, 0x4B8F9058, fields, -1);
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
        static DB2Meta instance(2, 8, 8, 0x9FAD46FA, fields, -1);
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
        static DB2Meta instance(-1, 11, 10, 0xFD4F2D39, fields, 10);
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
        static DB2Meta instance(-1, 9, 9, 0x8C41CCCE, fields, -1);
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
        static DB2Meta instance(3, 18, 18, 0xE3A94265, fields, -1);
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
        static DB2Meta instance(2, 6, 6, 0x62684017, fields, -1);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 8, false },
            { FT_SHORT, 8, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x47624A42, fields, -1);
        return &instance;
    }
};

struct FlightCapabilityMeta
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
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 25, 25, 0x5CF8CAA8, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xA762B817, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x747D783F, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xDA471F1D, fields, 1);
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
        static DB2Meta instance(1, 4, 4, 0x7E69A97F, fields, -1);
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
        static DB2Meta instance(-1, 28, 28, 0xC0799EA5, fields, -1);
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
        static DB2Meta instance(0, 2, 2, 0x08DEAF7F, fields, -1);
        return &instance;
    }
};

struct GameModeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0x02DC84DD, fields, -1);
        return &instance;
    }
};

struct GameObjectAnimGroupMemberMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xD36FC187, fields, 0);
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
        static DB2Meta instance(-1, 2, 2, 0xF1996F13, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0x41A0ED3A, fields, 3);
        return &instance;
    }
};

struct GameObjectDisplayConditionMeta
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
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 6, 5, 0x52044F17, fields, 5);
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
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x7C5F0B90, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x70E1497B, fields, 2);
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
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 8, true }
        };
        static DB2Meta instance(3, 13, 13, 0x9E707394, fields, 4);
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
        static DB2Meta instance(-1, 4, 4, 0xF70DB051, fields, -1);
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
        static DB2Meta instance(2, 8, 8, 0x1297C851, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x782EE721, fields, -1);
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
        static DB2Meta instance(0, 12, 12, 0xCEA59782, fields, 1);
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
        static DB2Meta instance(-1, 4, 3, 0x11D80996, fields, 3);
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
        static DB2Meta instance(0, 5, 5, 0x3E6B889F, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xED9C4A65, fields, -1);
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
        static DB2Meta instance(0, 3, 2, 0xE3B55DDA, fields, 2);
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
        static DB2Meta instance(2, 5, 5, 0x84BA4276, fields, -1);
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
        static DB2Meta instance(5, 29, 28, 0x1452FB94, fields, 28);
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
        static DB2Meta instance(-1, 2, 2, 0x3151B2BB, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xC10BF76C, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x68ADF6E0, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x760E0516, fields, -1);
        return &instance;
    }
};

struct GlobalPlayerConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0x6C3B89B7, fields, 2);
        return &instance;
    }
};

struct GlobalPlayerConditionSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 2, 2, 0xF00A7AB4, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x62707826, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x8AB55EA9, fields, 1);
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
        static DB2Meta instance(-1, 1, 1, 0xEB3B0B94, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x73F1D2B7, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x7FA14D85, fields, 1);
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
        static DB2Meta instance(-1, 2, 2, 0x36A4E8D8, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xA8167E67, fields, 2);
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
        static DB2Meta instance(-1, 1, 1, 0x42C33040, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xA07C5F5C, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x986268B3, fields, -1);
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
        static DB2Meta instance(-1, 12, 12, 0xA92751B6, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x10CC2F94, fields, -1);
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
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 18, 18, 0xAFB2AC4C, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x99BE0B89, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xE77A386D, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 19, 19, 0x1EE9C586, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xB3F025D8, fields, -1);
        return &instance;
    }
};

struct GroupFinderActivityXPvpBracketMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x0E3530F0, fields, -1);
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
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x039D6BF9, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x1C82913E, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x1C82913E, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x1C82913E, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x2532676C, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xC933095D, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x1DC85F62, fields, 3);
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
        static DB2Meta instance(-1, 5, 4, 0x5363EE75, fields, 4);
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
        static DB2Meta instance(-1, 4, 3, 0xFA17E913, fields, 3);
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
        static DB2Meta instance(-1, 5, 4, 0x4A8DDE7F, fields, 4);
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
        static DB2Meta instance(-1, 4, 3, 0x9A3366EF, fields, 3);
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
        static DB2Meta instance(1, 10, 10, 0x2F8299AE, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xFF7E3A8A, fields, 2);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0x103B3B37, fields, 4);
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
        static DB2Meta instance(-1, 5, 5, 0x6A5296CF, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xA7B94A81, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xD76CBBD2, fields, -1);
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
        static DB2Meta instance(0, 13, 13, 0xC53840D5, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xA2CB2E77, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xC9501AE7, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x08763C54, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x08763C54, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x08763C54, fields, -1);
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
        static DB2Meta instance(2, 10, 9, 0x2B0F31F8, fields, 9);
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
            { FT_INT, 7, true },
            { FT_INT, 5, true },
            { FT_INT, 5, true }
        };
        static DB2Meta instance(-1, 20, 20, 0x62FE3B1A, fields, -1);
        return &instance;
    }
};

struct ItemAppearanceMeta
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
        static DB2Meta instance(-1, 4, 4, 0x33E7B546, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x4BEBE0CD, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x2935AA9D, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x7E6C94F9, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xEB155D51, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x782EE721, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x79CD4525, fields, 1);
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
        static DB2Meta instance(1, 2, 2, 0x52DF470F, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 9, 8, 0x6304AE19, fields, 8);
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
        static DB2Meta instance(-1, 3, 2, 0x97EA02AE, fields, 2);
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
        static DB2Meta instance(-1, 4, 4, 0xA2EB4A48, fields, -1);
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
        static DB2Meta instance(-1, 6, 5, 0x70D08611, fields, 5);
        return &instance;
    }
};

struct ItemCurrencyCostMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 1, 0, 0xA1F65D6B, fields, 0);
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
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
        return &instance;
    }
};

struct ItemDamageRangedMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
        return &instance;
    }
};

struct ItemDamageThrownMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
        return &instance;
    }
};

struct ItemDamageWandMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_FLOAT, 7, false }
        };
        static DB2Meta instance(-1, 2, 2, 0x56F30531, fields, -1);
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
        static DB2Meta instance(-1, 7, 6, 0x5845A4AA, fields, 6);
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
        static DB2Meta instance(-1, 16, 16, 0x45C2F619, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xAA462C0E, fields, 2);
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
        static DB2Meta instance(-1, 4, 3, 0x52510D63, fields, 3);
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
        static DB2Meta instance(-1, 9, 8, 0xEB717848, fields, 8);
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
        static DB2Meta instance(-1, 10, 10, 0xD2894EC8, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xA7CEF530, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x3FC77064, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x3016B2C0, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x6EF696F8, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x22467A2D, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x8DC9459D, fields, 2);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 6, 6, 0x9433A6B1, fields, 1);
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
        static DB2Meta instance(-1, 5, 5, 0x5F7C0B7F, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xB616608D, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xDAD218A6, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x9AD504F0, fields, -1);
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
            { FT_INT, 5, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x3FB9ECA3, fields, -1);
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
            { FT_INT, 5, true },
            { FT_INT, 5, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x4C5DE61E, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x16D5D0A7, fields, -1);
        return &instance;
    }
};

struct ItemReforgeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(0, 6, 6, 0xF56D7AF0, fields, -1);
        return &instance;
    }
};

struct ItemSearchNameMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 5, true }
        };
        static DB2Meta instance(2, 14, 14, 0x43F60F2E, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xEEB090F4, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0xCDEF234D, fields, 3);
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
            { FT_INT, 10, true },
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
            { FT_INT, 5, true },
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
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 74, 74, 0xDF925D47, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x83F3D113, fields, 2);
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
        static DB2Meta instance(-1, 2, 1, 0xB292998C, fields, 1);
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
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 10, 10, 0x02E77143, fields, 2);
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
        static DB2Meta instance(-1, 3, 3, 0xD1A996F3, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xC034A392, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x4E9F1674, fields, -1);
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
        static DB2Meta instance(-1, 6, 5, 0x62F4C094, fields, 5);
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
        static DB2Meta instance(-1, 2, 1, 0x5A99E55B, fields, 1);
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
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(3, 12, 12, 0xB88D11CC, fields, -1);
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
        static DB2Meta instance(2, 8, 8, 0x81A3C769, fields, 3);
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
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 7, 7, 0xBEA0FECD, fields, 1);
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
        static DB2Meta instance(-1, 15, 15, 0xCB88312B, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x1E14364D, fields, 1);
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
        static DB2Meta instance(-1, 5, 4, 0x330EE16F, fields, 4);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 9, 9, 0x811ABB6A, fields, -1);
        return &instance;
    }
};

struct JournalInstanceEntranceMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 5, 4, 0xC6E4ECB2, fields, 4);
        return &instance;
    }
};

struct JournalInstanceQueueLocMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x7005598D, fields, 5);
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
        static DB2Meta instance(-1, 2, 1, 0x6F46EEA2, fields, 1);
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
        static DB2Meta instance(-1, 2, 1, 0x6CF791BA, fields, 1);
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
        static DB2Meta instance(-1, 1, 1, 0xCA44F886, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0xBFCBF1F0, fields, 0);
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
        static DB2Meta instance(-1, 1, 1, 0x019E306C, fields, -1);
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
        static DB2Meta instance(2, 4, 4, 0x63C870B5, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 6, 6, 0xD259DA42, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x07F670AA, fields, -1);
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
        static DB2Meta instance(-1, 7, 6, 0x5040432F, fields, 6);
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
        static DB2Meta instance(-1, 4, 4, 0x920DFF98, fields, -1);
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
        static DB2Meta instance(-1, 33, 33, 0x35344C90, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x105EA15A, fields, 2);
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
        static DB2Meta instance(-1, 3, 2, 0x8D26EA6B, fields, 2);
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
        static DB2Meta instance(-1, 5, 5, 0x5F16BC84, fields, -1);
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
        static DB2Meta instance(-1, 46, 46, 0x70C6CD80, fields, 0);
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
        static DB2Meta instance(-1, 34, 34, 0x645F11FD, fields, -1);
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
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(2, 17, 17, 0x51C96BAD, fields, -1);
        return &instance;
    }
};

struct LightParamsLightShaftMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xFBB113FA, fields, 2);
        return &instance;
    }
};

struct LightShaftMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xC22F4FD9, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x407FEBCF, fields, -1);
        return &instance;
    }
};

struct LightWorldShadowMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xA909CB00, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x01033D2A, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xCB0D39E8, fields, -1);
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
        static DB2Meta instance(-1, 21, 21, 0x95DB15B6, fields, -1);
        return &instance;
    }
};

struct LiquidTypeXTextureMeta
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
        static DB2Meta instance(-1, 4, 3, 0x7BEECC7F, fields, 3);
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
        static DB2Meta instance(-1, 3, 3, 0xA28F3422, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x7B0D052E, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xD82F8985, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xD18A3880, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x377BDA0A, fields, -1);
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
        static DB2Meta instance(4, 5, 5, 0x9687001F, fields, -1);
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
        static DB2Meta instance(-1, 18, 18, 0x92FF222C, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xB436C1C8, fields, -1);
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
        static DB2Meta instance(0, 10, 10, 0xFD996676, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0xB8C3D344, fields, 3);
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
        static DB2Meta instance(-1, 3, 3, 0x16683306, fields, -1);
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
        static DB2Meta instance(0, 1, 1, 0xF2103A31, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x618AD009, fields, -1);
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
        static DB2Meta instance(0, 1, 1, 0xF2103A31, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x4AB64495, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 23, 23, 0x32401DC5, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xA320FA08, fields, 2);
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
        static DB2Meta instance(1, 7, 7, 0xC31A3CC1, fields, 2);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 12, 11, 0xCF621FA3, fields, 11);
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
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 3, 2, 0xD5D43631, fields, 2);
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
        static DB2Meta instance(-1, 4, 3, 0xD514B4CA, fields, 3);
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
        static DB2Meta instance(-1, 5, 4, 0xB7151FA7, fields, 4);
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
        static DB2Meta instance(-1, 7, 7, 0xA76A6607, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x72533C7C, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x6EF747EB, fields, 2);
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
        static DB2Meta instance(-1, 12, 12, 0x9492D27D, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xF2AE9C79, fields, 2);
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
        static DB2Meta instance(0, 4, 3, 0x66E0BE4F, fields, 3);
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
        static DB2Meta instance(-1, 2, 1, 0x6444FDE5, fields, 1);
        return &instance;
    }
};

struct ModelSoundMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xB38E4BBC, fields, -1);
        return &instance;
    }
};

struct ModelSoundAnimEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x324E0B06, fields, 0);
        return &instance;
    }
};

struct ModelSoundEntryMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 1, 0, 0x4A95649C, fields, 0);
        return &instance;
    }
};

struct ModelSoundOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x1B5019C8, fields, 0);
        return &instance;
    }
};

struct ModelSoundSettingsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0xDB67A4DC, fields, 1);
        return &instance;
    }
};

struct ModelSoundTagEntryMeta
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
        static DB2Meta instance(-1, 6, 5, 0x2DAEAE9D, fields, 5);
        return &instance;
    }
};

struct ModifiedCraftingSpellSlotMeta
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
        static DB2Meta instance(-1, 6, 6, 0x00739B08, fields, 0);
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
        static DB2Meta instance(-1, 7, 7, 0xE0CCCA58, fields, -1);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(3, 11, 11, 0xDB77F653, fields, -1);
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
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 10, 10, 0x6B7A5ED2, fields, -1);
        return &instance;
    }
};

struct MountTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 24, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xD7BB0C67, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x218BBE7F, fields, 0);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 4, 3, 0xC05B05EF, fields, 3);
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
        static DB2Meta instance(-1, 4, 4, 0x32E3E5C1, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xA80F88DE, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xB5C17F58, fields, 2);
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
        static DB2Meta instance(-1, 11, 10, 0x63E1D6FB, fields, 10);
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
        static DB2Meta instance(-1, 5, 5, 0xA20DA38D, fields, -1);
        return &instance;
    }
};

struct MusicOverrideMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xD33F9337, fields, -1);
        return &instance;
    }
};

struct MythicPlusSeasonMeta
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
        static DB2Meta instance(0, 5, 5, 0xDC94262F, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x83142F7A, fields, 3);
        return &instance;
    }
};

struct MythicPlusSeasonTrackedAffixMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 5, 4, 0xEFDAF463, fields, 4);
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
        static DB2Meta instance(-1, 2, 1, 0x03958F0D, fields, 1);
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
        static DB2Meta instance(-1, 3, 3, 0x4AA46133, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xF227E638, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x2B2D5D97, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x7B9823D4, fields, -1);
        return &instance;
    }
};

struct NPCCraftingOrderCustomerMeta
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
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0x4A3AC30B, fields, -1);
        return &instance;
    }
};

struct NPCCraftingOrderCustomerXLabelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xA5267D1B, fields, 1);
        return &instance;
    }
};

struct NPCCraftingOrderSetMeta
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
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 11, 11, 0xF05BCCBD, fields, -1);
        return &instance;
    }
};

struct NPCCraftingOrderSetXCraftOrderMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0x8CB4AEB8, fields, 1);
        return &instance;
    }
};

struct NPCCraftingOrderSetXCustomerMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0x3464F1DD, fields, 2);
        return &instance;
    }
};

struct NPCCraftingOrderSetXTreasureMeta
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
        static DB2Meta instance(-1, 4, 3, 0xCC093D65, fields, 3);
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
        static DB2Meta instance(-1, 3, 2, 0xC2057F5B, fields, 2);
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
        static DB2Meta instance(-1, 1, 1, 0x020BE1ED, fields, -1);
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
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 5, 5, 0x1B85660E, fields, -1);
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
        static DB2Meta instance(-1, 8, 8, 0x3471C362, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x764AE63A, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x8AF314FA, fields, -1);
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
        static DB2Meta instance(0, 9, 9, 0x5B0B4934, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0xEA29F303, fields, -1);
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
        static DB2Meta instance(2, 4, 4, 0xDE4869EE, fields, -1);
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
        static DB2Meta instance(0, 4, 4, 0x042B9E79, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0xD720BC0B, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x96FFF958, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x728678A5, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xD45CB1FC, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xD4AF2D4F, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xD58506F1, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x458CF691, fields, -1);
        return &instance;
    }
};

struct ParticulateSoundMeta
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
        static DB2Meta instance(-1, 5, 5, 0x2EE2C1E4, fields, 0);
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
        static DB2Meta instance(-1, 7, 7, 0xBB621A50, fields, -1);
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
        static DB2Meta instance(0, 4, 4, 0x042B9E79, fields, -1);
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
        static DB2Meta instance(0, 5, 5, 0x2B340168, fields, -1);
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
        static DB2Meta instance(0, 4, 4, 0x8F9C7C98, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xAD6104C6, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x4736D6E1, fields, -1);
        return &instance;
    }
};

struct PhaseMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x6D5EB3BD, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 13, 13, 0x3DC135AF, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0xF3FF427F, fields, 1);
        return &instance;
    }
};

struct PingTypeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0xE7C4153F, fields, -1);
        return &instance;
    }
};

struct PlayerCompanionInfoMeta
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
        static DB2Meta instance(-1, 8, 8, 0x4EF4C3DB, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_SHORT, 4, false },
            { FT_SHORT, 4, false },
            { FT_SHORT, 4, false },
            { FT_INT, 3, false },
            { FT_BYTE, 3, false },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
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
            { FT_INT, 2, true },
            { FT_INT, 4, true },
            { FT_SHORT, 4, false },
            { FT_SHORT, 4, false }
        };
        static DB2Meta instance(-1, 86, 86, 0x395C1D28, fields, -1);
        return &instance;
    }
};

struct PlayerDataElementAccountMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x7F54ED49, fields, -1);
        return &instance;
    }
};

struct PlayerDataElementCharacterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x7F54ED49, fields, -1);
        return &instance;
    }
};

struct PlayerDataFlagAccountMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x2A4C0DDD, fields, -1);
        return &instance;
    }
};

struct PlayerDataFlagCharacterMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x2A4C0DDD, fields, -1);
        return &instance;
    }
};

struct PlayerInteractionInfoMeta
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
        static DB2Meta instance(0, 4, 4, 0xD40A8C49, fields, -1);
        return &instance;
    }
};

struct PointLightConditionMapMeta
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
        static DB2Meta instance(-1, 5, 5, 0x57294411, fields, 0);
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
        static DB2Meta instance(-1, 4, 4, 0xE0D4FD55, fields, -1);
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
        static DB2Meta instance(-1, 8, 8, 0x9CDFBF30, fields, -1);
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
        static DB2Meta instance(-1, 11, 11, 0x855AA6BC, fields, -1);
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
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 5, 5, 0x613FAAFD, fields, -1);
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
            { FT_INT, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 13, 13, 0x14BBEEA1, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x6582638F, fields, -1);
        return &instance;
    }
};

struct ProfessionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xC2D5BEB1, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xA3A33123, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x583BCBE4, fields, 3);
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
        static DB2Meta instance(-1, 2, 2, 0xF812933C, fields, -1);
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
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x8B89647A, fields, -1);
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
            { FT_INT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0x295E05C1, fields, 1);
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
        static DB2Meta instance(-1, 1, 1, 0x21188F13, fields, -1);
        return &instance;
    }
};

struct PvpSeasonMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xC2D9E52E, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 9, 9, 0x37611B53, fields, 2);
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
        static DB2Meta instance(-1, 1, 1, 0xECB2C5C2, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x9685CBCC, fields, -1);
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
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0x8F30CD7C, fields, 5);
        return &instance;
    }
};

struct QuestDrivenScenarioMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x408DD33F, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x221FFDAA, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x7ACCDB6D, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xE505C927, fields, -1);
        return &instance;
    }
};

struct QuestLabelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x357F8064, fields, 1);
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
        static DB2Meta instance(-1, 3, 3, 0x5675F41C, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x74023255, fields, 0);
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
        static DB2Meta instance(-1, 1, 1, 0x01D6219A, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 8, 7, 0x0262E5DB, fields, 7);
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
        static DB2Meta instance(-1, 4, 4, 0xD54BB6BA, fields, -1);
        return &instance;
    }
};

struct QuestPOIBlobMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 10, 10, 0xFDC814CF, fields, 1);
        return &instance;
    }
};

struct QuestPOIPointMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 5, 4, 0x5CBBEFE7, fields, 4);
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
        static DB2Meta instance(-1, 2, 2, 0xADCB489B, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x282AB79A, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 3, true },
            { FT_INT, 3, false }
        };
        static DB2Meta instance(3, 26, 26, 0xCB1396DA, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xD85CBF41, fields, -1);
        return &instance;
    }
};

struct QuestXPMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 10, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x7790D0EA, fields, -1);
        return &instance;
    }
};

struct RafActivityMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0x99D8A8BB, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x5DAD011D, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xA6DB0949, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x56CB54B7, fields, -1);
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
        static DB2Meta instance(-1, 18, 18, 0xBB3B0072, fields, 3);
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
        static DB2Meta instance(-1, 6, 6, 0x6BB8E374, fields, -1);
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
        static DB2Meta instance(1, 3, 3, 0x75B20B30, fields, -1);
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
        static DB2Meta instance(2, 9, 9, 0x5702F5FF, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xBD957EAB, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xF7AC4E26, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x5FABA92D, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x160ED195, fields, 2);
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
        static DB2Meta instance(-1, 3, 2, 0x8BE182DE, fields, 2);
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
        static DB2Meta instance(-1, 5, 5, 0xA3E01F13, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xFD873767, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x68031639, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true },
            { FT_INT, 4, true }
        };
        static DB2Meta instance(-1, 38, 38, 0x8EDC6F8F, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x1D56A4D5, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xC6F833BF, fields, -1);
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
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(2, 12, 12, 0x00430C03, fields, 3);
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
        static DB2Meta instance(-1, 3, 3, 0x48BF6E91, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x4A2C4981, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xFDBC49B7, fields, -1);
        return &instance;
    }
};

struct SceneScriptPackageMemberMeta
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
        static DB2Meta instance(-1, 4, 4, 0x0A4D9E92, fields, 0);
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
        static DB2Meta instance(-1, 2, 2, 0x4A2C4981, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xEA2984EC, fields, -1);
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
        static DB2Meta instance(-1, 12, 12, 0x8FAECE44, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x5F754E48, fields, -1);
        return &instance;
    }
};

struct ScreenLocationMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 2, 2, 0xB5DB4956, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xA051D530, fields, -1);
        return &instance;
    }
};

struct SeamlessSiteMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 1, 0, 0x5F662944, fields, 0);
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
        static DB2Meta instance(-1, 1, 1, 0x022C43AA, fields, -1);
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
        static DB2Meta instance(-1, 13, 13, 0xCDD57428, fields, -1);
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
        static DB2Meta instance(1, 3, 3, 0x02A60C13, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x444C6957, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(5, 13, 13, 0x1123150E, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(1, 16, 16, 0x738BFEE1, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0xF61608B2, fields, -1);
        return &instance;
    }
};

struct SkillLineXTraitTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x853B88D6, fields, 0);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_SHORT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0x78AC2343, fields, 1);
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
        static DB2Meta instance(-1, 2, 1, 0xB57B5277, fields, 1);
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
        static DB2Meta instance(-1, 6, 6, 0x3FBF2710, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x34C96927, fields, 2);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 8, 7, 0xA591AA63, fields, 7);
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
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_FLOAT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(0, 7, 7, 0x8D9C5CFE, fields, 1);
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
        static DB2Meta instance(-1, 2, 1, 0xC937A96A, fields, 1);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(3, 12, 11, 0xB09CDD89, fields, 11);
        return &instance;
    }
};

struct SoundEnvelopeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0xFA91357A, fields, 0);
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
        static DB2Meta instance(-1, 1, 1, 0x21188F13, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x7F024953, fields, 2);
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
            { FT_INT, 1, true },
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
        static DB2Meta instance(0, 17, 17, 0x2EB0F915, fields, -1);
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
        static DB2Meta instance(0, 43, 43, 0xE61A9EE0, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x2927CB50, fields, 1);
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
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x8F82FF7D, fields, 0);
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
        static DB2Meta instance(-1, 2, 2, 0x6EE7A367, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x06BC7A80, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x72095100, fields, -1);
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
        static DB2Meta instance(-1, 23, 23, 0x8FF22D98, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xA0FC976E, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0xB0BD8AE3, fields, 3);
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
        static DB2Meta instance(-1, 1, 1, 0x5F2CCE2B, fields, -1);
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
        static DB2Meta instance(1, 6, 6, 0xFA4367B5, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0x60F7EE9A, fields, 0);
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
        static DB2Meta instance(-1, 2, 1, 0x504CA82E, fields, 1);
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
        static DB2Meta instance(-1, 3, 3, 0xE3D134FB, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x45039384, fields, -1);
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
        static DB2Meta instance(-1, 8, 8, 0x66EFB31A, fields, -1);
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
        static DB2Meta instance(-1, 8, 7, 0x2760D1A1, fields, 7);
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
        static DB2Meta instance(-1, 10, 9, 0x6E11DD41, fields, 9);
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
        static DB2Meta instance(0, 4, 3, 0xAA4D3429, fields, 3);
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
        static DB2Meta instance(-1, 2, 1, 0x893DE38B, fields, 1);
        return &instance;
    }
};

struct SpellAuraVisXTalentTabMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 2, 1, 0x0AD72CC2, fields, 1);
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
        static DB2Meta instance(-1, 7, 7, 0xEB5F42A0, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x5786BD00, fields, -1);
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
        static DB2Meta instance(-1, 9, 8, 0x56C7533E, fields, 8);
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
        static DB2Meta instance(-1, 6, 6, 0x1691EA31, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_SHORT, 11, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_FLOAT, 3, false },
            { FT_INT, 3, true }
        };
        static DB2Meta instance(-1, 61, 61, 0x3E3B28F5, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xDFE6B427, fields, -1);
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
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(-1, 6, 5, 0x1CD8296C, fields, 5);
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
        static DB2Meta instance(-1, 1, 1, 0x5190ECA9, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x33868CFD, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x47AA7AEB, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xBE65BD35, fields, -1);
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
        static DB2Meta instance(-1, 29, 28, 0xA02CDD57, fields, 28);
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
        static DB2Meta instance(-1, 9, 9, 0xA42E28EC, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x164F4941, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xEB6AC546, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x380879DE, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xCBAF7BE8, fields, 2);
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
        static DB2Meta instance(-1, 1, 1, 0x782EE721, fields, -1);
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
        static DB2Meta instance(-1, 5, 4, 0x9C916E46, fields, 4);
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
            { FT_INT, 1, true },
            { FT_INT, 3, true },
            { FT_INT, 3, true },
            { FT_INT, 3, true },
            { FT_INT, 3, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 3, false },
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
        static DB2Meta instance(-1, 22, 22, 0x876C6732, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x8A436D37, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xFA067CB2, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x2B9F0138, fields, 1);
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
        static DB2Meta instance(-1, 3, 3, 0x00CA7CE8, fields, -1);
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
        static DB2Meta instance(-1, 6, 5, 0x98A2247E, fields, 5);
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
        static DB2Meta instance(-1, 1, 1, 0x636442CA, fields, -1);
        return &instance;
    }
};

struct SpellMiscMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 16, true },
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
        static DB2Meta instance(-1, 14, 13, 0x7902DF8B, fields, 13);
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
        static DB2Meta instance(-1, 15, 15, 0xEA25F580, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x0200AB02, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x782EE721, fields, -1);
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
        static DB2Meta instance(0, 14, 13, 0xDFC24E8B, fields, 13);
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
        static DB2Meta instance(0, 3, 3, 0x5AA22CF5, fields, -1);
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
        static DB2Meta instance(0, 3, 3, 0x6BA7487D, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x93C5F6BB, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x0DD2CE07, fields, 3);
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
        static DB2Meta instance(-1, 4, 4, 0xF9A913EE, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xF2B48795, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xC65EBB84, fields, -1);
        return &instance;
    }
};

struct SpellReagentsCurrencyMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xF02FA4EB, fields, 0);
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
            { FT_SHORT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 10, 10, 0x695DA5D3, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xE9111399, fields, -1);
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
            { FT_INT, 1, false },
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
        static DB2Meta instance(-1, 11, 11, 0x4424D0DE, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xDA6DFF4B, fields, -1);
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
        static DB2Meta instance(-1, 8, 7, 0x6CBAAD1E, fields, 7);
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
        static DB2Meta instance(-1, 3, 3, 0x03B23619, fields, -1);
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
        static DB2Meta instance(-1, 18, 18, 0x224A9435, fields, -1);
        return &instance;
    }
};

struct SpellVisualAnimMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 3, 3, 0xEE416568, fields, -1);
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
        static DB2Meta instance(-1, 11, 11, 0xDE73DDC8, fields, -1);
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
            { FT_INT, 1, true },
            { FT_SHORT, 1, false }
        };
        static DB2Meta instance(-1, 15, 15, 0xE273C4B7, fields, -1);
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
        static DB2Meta instance(-1, 9, 8, 0x89263837, fields, 8);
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
        static DB2Meta instance(-1, 5, 5, 0xB4A308CD, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x0B45E5D4, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xE3206CA2, fields, 2);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 23, 22, 0xE0FF7EAF, fields, 22);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 17, 16, 0x8130FDC9, fields, 16);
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
        static DB2Meta instance(-1, 2, 2, 0x23F4E51E, fields, -1);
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
        static DB2Meta instance(0, 13, 12, 0x01147920, fields, 12);
        return &instance;
    }
};

struct SpotLightConditionMapMeta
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
        static DB2Meta instance(-1, 5, 5, 0x04E3CAA3, fields, 0);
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
        static DB2Meta instance(0, 5, 5, 0xFD35E147, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x31ADFC89, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x3E639C9F, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xD758674F, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xF075ED96, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0xA4CA5ECF, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xCBA490FC, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x4983962C, fields, -1);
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
        static DB2Meta instance(-1, 14, 14, 0x1EF14415, fields, -1);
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
            { FT_STRING, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 2, true }
        };
        static DB2Meta instance(-1, 10, 10, 0xB436F3C7, fields, -1);
        return &instance;
    }
};

struct TalentTreePrimarySpellsMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0x0C4D9DD6, fields, -1);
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
        static DB2Meta instance(4, 14, 14, 0xA8EF6D9C, fields, 5);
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
        static DB2Meta instance(0, 4, 4, 0xA303DE51, fields, 1);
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
        static DB2Meta instance(1, 9, 9, 0xD086E620, fields, 2);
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
        static DB2Meta instance(-1, 3, 3, 0xE1D9583A, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0x980DBE0A, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xB99F5777, fields, -1);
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
        static DB2Meta instance(-1, 11, 11, 0x4A955778, fields, -1);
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
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x50299C02, fields, 2);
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
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0x2591A17F, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x86C8149C, fields, -1);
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
        static DB2Meta instance(1, 5, 5, 0xC55DB9B0, fields, -1);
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
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 7, 7, 0x2FFC30A4, fields, -1);
        return &instance;
    }
};

struct TradeSkillItemMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xD2CEC727, fields, -1);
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
        static DB2Meta instance(0, 17, 17, 0xBFDD1994, fields, 2);
        return &instance;
    }
};

struct TraitCondAccountElementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_LONG, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 3, 2, 0xD753B438, fields, 2);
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
        static DB2Meta instance(1, 4, 4, 0x35853DF0, fields, -1);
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
        static DB2Meta instance(0, 5, 5, 0x59214AB9, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(1, 9, 9, 0x3FE6D68D, fields, 2);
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
        static DB2Meta instance(3, 8, 8, 0x060A9F4C, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0x01AE39C2, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0xD4EA9447, fields, 2);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 7, 7, 0xA01A518A, fields, 1);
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
            { FT_BYTE, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 5, 5, 0x733B015D, fields, -1);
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
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x59B38176, fields, 2);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xE87DE277, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xECA626BE, fields, 1);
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
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0x3F06B639, fields, 2);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0xFD4B937C, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xB9288EB8, fields, 1);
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
            { FT_INT, 1, false }
        };
        static DB2Meta instance(0, 3, 2, 0xE2160AA8, fields, 2);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x4D8C0D05, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0x802ED455, fields, 1);
        return &instance;
    }
};

struct TraitSubTreeMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 5, 4, 0x716FF6FB, fields, 4);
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
        static DB2Meta instance(0, 3, 3, 0x46225291, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(0, 8, 8, 0xE0C67577, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x963A2972, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 6, 6, 0xF17F8192, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 3, 3, 0x19EEFE95, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xE093CD62, fields, 2);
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
        static DB2Meta instance(-1, 5, 5, 0x45999148, fields, -1);
        return &instance;
    }
};

struct TransmogDefaultLevelMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_BYTE, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 2, 2, 0xF003EFFC, fields, -1);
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
        static DB2Meta instance(0, 2, 2, 0x1CF0A074, fields, -1);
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
        static DB2Meta instance(1, 10, 10, 0x54EA6CA4, fields, 7);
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
        static DB2Meta instance(1, 2, 2, 0xEBA8ED0E, fields, -1);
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
        static DB2Meta instance(0, 4, 4, 0x1330B84D, fields, 1);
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
        static DB2Meta instance(-1, 4, 3, 0xE622B105, fields, 3);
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
        static DB2Meta instance(-1, 10, 10, 0xE05919AE, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xD92B0C43, fields, 2);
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
        static DB2Meta instance(-1, 4, 4, 0x45761395, fields, -1);
        return &instance;
    }
};

struct UIArrowCalloutMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 9, 9, 0x11F1EB32, fields, -1);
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
        static DB2Meta instance(-1, 9, 9, 0x2FD2C951, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xF315BDCB, fields, -1);
        return &instance;
    }
};

struct UiCamFbackTalkingHeadChrRaceMeta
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
        static DB2Meta instance(-1, 4, 3, 0xC1702F9E, fields, 3);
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
        static DB2Meta instance(-1, 5, 5, 0x73A05FC7, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xBDAFC2E9, fields, -1);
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
        static DB2Meta instance(0, 3, 3, 0xC115A578, fields, -1);
        return &instance;
    }
};

struct UICinematicIntroInfoMeta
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 8, 8, 0x44820FD5, fields, -1);
        return &instance;
    }
};

struct UIEventToastMeta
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
            { FT_STRING, 1, false },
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
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(6, 22, 22, 0xEF224D81, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x0A72AD12, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x54B6542E, fields, -1);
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
            { FT_STRING, 1, false },
            { FT_STRING, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(3, 10, 10, 0x712E00ED, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 14, 14, 0x27E926D0, fields, 2);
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
        static DB2Meta instance(-1, 3, 3, 0x3AE7D144, fields, -1);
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
        static DB2Meta instance(-1, 9, 8, 0x3F597F5A, fields, 8);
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
        static DB2Meta instance(-1, 5, 4, 0x2DA5B77B, fields, 4);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(3, 10, 10, 0xF9899D73, fields, 4);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(0, 4, 4, 0xC42F6D05, fields, 1);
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
        static DB2Meta instance(-1, 3, 3, 0xD0E714A2, fields, -1);
        return &instance;
    }
};

struct UiMapGroupMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 1, 1, 0x6D5EB3BD, fields, -1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, true }
        };
        static DB2Meta instance(-1, 5, 5, 0x0FF75B01, fields, 1);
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
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 9, 9, 0x767439DE, fields, 3);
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
        static DB2Meta instance(-1, 3, 2, 0xEAE7DA2A, fields, 2);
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
        static DB2Meta instance(-1, 2, 2, 0xD35977BB, fields, -1);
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
        static DB2Meta instance(2, 10, 9, 0xF1E78B36, fields, 9);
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
        static DB2Meta instance(-1, 7, 7, 0x7BD2B582, fields, -1);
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
        static DB2Meta instance(3, 16, 15, 0xEA151443, fields, 15);
        return &instance;
    }
};

struct UiPartyPoseMeta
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
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(2, 12, 11, 0x1AE713AB, fields, 11);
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
        static DB2Meta instance(0, 27, 27, 0x796691DB, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0x1D9B7D22, fields, -1);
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
        static DB2Meta instance(1, 2, 2, 0x7CCBD18F, fields, -1);
        return &instance;
    }
};

struct UiTextureAtlasElementSliceDataMeta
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
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 6, 6, 0xBB5710C0, fields, -1);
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
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, true },
            { FT_SHORT, 1, true },
            { FT_BYTE, 1, true },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(1, 14, 14, 0x75E12F73, fields, 9);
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
        static DB2Meta instance(-1, 1, 1, 0x4740638A, fields, -1);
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
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 6, 6, 0xD100F6B5, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0x689BD038, fields, 2);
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
        static DB2Meta instance(-1, 4, 3, 0xD581563B, fields, 3);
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
        static DB2Meta instance(-1, 3, 2, 0x0E572854, fields, 2);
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
        static DB2Meta instance(-1, 4, 4, 0x8F0ACA66, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0x324585EB, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x13B47815, fields, -1);
        return &instance;
    }
};

struct UnitConditionMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_BYTE, 8, false },
            { FT_BYTE, 8, false },
            { FT_INT, 8, true }
        };
        static DB2Meta instance(-1, 4, 4, 0x215FAF83, fields, -1);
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
        static DB2Meta instance(-1, 16, 16, 0xF11126D1, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 8, false },
            { FT_SHORT, 3, false }
        };
        static DB2Meta instance(-1, 19, 19, 0x7CC3210B, fields, -1);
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
        static DB2Meta instance(-1, 5, 5, 0x55F18A29, fields, -1);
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
            { FT_INT, 1, true },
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
        static DB2Meta instance(-1, 62, 62, 0x239D9941, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0x13526596, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x1A05C81D, fields, 3);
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
        static DB2Meta instance(-1, 9, 9, 0x429A3D94, fields, -1);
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
        static DB2Meta instance(-1, 2, 2, 0xECAB5C57, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0xD7602227, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xA68C221C, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x11177BA9, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x00F4D6A5, fields, 3);
        return &instance;
    }
};

struct WarbandScenePlacementMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 3, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false },
            { FT_FLOAT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, false }
        };
        static DB2Meta instance(1, 8, 7, 0x92B0F0A8, fields, 7);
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
        static DB2Meta instance(-1, 5, 5, 0x814E6C18, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x21DD049D, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x8CC18B68, fields, -1);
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
        static DB2Meta instance(-1, 9, 9, 0x334DF54B, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xFF75FD57, fields, 2);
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
        static DB2Meta instance(-1, 10, 9, 0xD0867913, fields, 9);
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
        static DB2Meta instance(-1, 22, 22, 0x5CF35EA0, fields, -1);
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
        static DB2Meta instance(-1, 2, 1, 0x568F5BC4, fields, 1);
        return &instance;
    }
};

struct WeeklyRewardChestThresholdMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(-1, 3, 3, 0xD70784C5, fields, -1);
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
        static DB2Meta instance(-1, 10, 10, 0x5DE91550, fields, -1);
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
        static DB2Meta instance(1, 15, 15, 0x58247DE7, fields, 2);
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
        static DB2Meta instance(-1, 5, 4, 0x01230A50, fields, 4);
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
        static DB2Meta instance(-1, 2, 2, 0x63019FFE, fields, -1);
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
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false },
            { FT_BYTE, 1, false }
        };
        static DB2Meta instance(-1, 7, 7, 0x01DC06CF, fields, -1);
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
        static DB2Meta instance(-1, 6, 6, 0xE8D95F3E, fields, -1);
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
        static DB2Meta instance(-1, 3, 3, 0x057E7307, fields, -1);
        return &instance;
    }
};

struct WorldLayerMapSetMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_STRING_NOT_LOCALIZED, 1, false },
            { FT_INT, 1, false },
            { FT_INT, 1, true }
        };
        static DB2Meta instance(2, 4, 4, 0x416E01AD, fields, -1);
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
        static DB2Meta instance(0, 13, 13, 0x7E893204, fields, 1);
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
        static DB2Meta instance(-1, 5, 4, 0x2C843422, fields, 4);
        return &instance;
    }
};

struct WorldShadowMeta
{
    static DB2Meta const* Instance()
    {
        static DB2MetaField const fields[] =
        {
            { FT_FLOAT, 2, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_FLOAT, 1, false }
        };
        static DB2Meta instance(-1, 4, 4, 0xFAF1FC05, fields, -1);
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
        static DB2Meta instance(-1, 1, 1, 0xCA33F540, fields, -1);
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
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_INT, 1, true },
            { FT_BYTE, 1, false },
            { FT_INT, 1, true },
            { FT_SHORT, 1, false },
            { FT_SHORT, 1, false },
            { FT_SHORT, 3, false }
        };
        static DB2Meta instance(5, 17, 17, 0x1C87F1EC, fields, 6);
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
        static DB2Meta instance(-1, 8, 8, 0x8CC049D9, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x06AB7E95, fields, -1);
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
        static DB2Meta instance(-1, 4, 4, 0xE1F93744, fields, -1);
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
        static DB2Meta instance(-1, 7, 7, 0x92275F42, fields, -1);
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
        static DB2Meta instance(-1, 3, 2, 0xDE2377FB, fields, 2);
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
        static DB2Meta instance(-1, 4, 4, 0x72572D05, fields, -1);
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
        static DB2Meta instance(-1, 4, 3, 0x3D386FF2, fields, 3);
        return &instance;
    }
};





#endif // DB2Metadata_h__
