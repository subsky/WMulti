#ifndef _DEFINE_H
#define _DEFINE_H

#  include <unordered_map>
#  include <unordered_set>
#include "Define.h"

#  define UNORDERED_MAP std::tr1::unordered_map
#  define UNORDERED_SET std::tr1::unordered_set
#  define HASH_NAMESPACE_START namespace std {
#  define HASH_NAMESPACE_END }


namespace VMAP
{
    enum MopyFlags
    {
        WMO_MATERIAL_UNK01 = 0x01,
        WMO_MATERIAL_NOCAMCOLLIDE = 0x02,
        WMO_MATERIAL_DETAIL = 0x04,
        WMO_MATERIAL_COLLISION = 0x08,
        WMO_MATERIAL_HINT = 0x10,
        WMO_MATERIAL_RENDER = 0x20,
        WMO_MATERIAL_WALL_SURFACE = 0x40, // Guessed
        WMO_MATERIAL_COLLIDE_HIT = 0x80
    };

    struct HeightInfo
    {
        HeightInfo() : height(0.f), inBounds(0), flags(0), MogpFlags(0), rootWMOID(0), SlopeAngle(0.f), maxz(0.f), mopy(0){};
        HeightInfo(float h) : height(h), inBounds(0), flags(0), MogpFlags(0), rootWMOID(0), SlopeAngle(0.f), maxz(0.f), mopy(0) {};
        float height;
        bool inBounds;
        uint32 flags;
        uint32 MogpFlags;
        uint32 rootWMOID;
        float SlopeAngle;
        float maxz;
        short mopy;
        static bool HeightCompare(const HeightInfo& first, const HeightInfo& second)
        {
            return first.height < second.height;
        }
        static HeightInfo* GetMinHeight(HeightInfo* heights, int length)
        {
            HeightInfo* result = heights;
            for (int i = 1; i < length; i++)
            {
                if (heights[i].height < result->height)
                    result = heights + i;
            }
            return result;
        }
        static void Sort(HeightInfo* heights, int length)
        {
            HeightInfo tmp;
            for (int i = 0; i < length; i++)
            {
                for (int j = i + 1; j < length; j++)
                {
                    if (heights[j].height < heights[i].height)
                    {
                        tmp = heights[i];
                        heights[i] = heights[j];
                        heights[j] = tmp;
                    }
                }
            }
        }

    };
    #define HEIGHT_ARRAY_LENGTH 100

}

//g3dlite.lib need zlib.lib
#pragma comment(lib, "zlib.lib")
#pragma comment(lib, "g3dlite.lib")

#endif