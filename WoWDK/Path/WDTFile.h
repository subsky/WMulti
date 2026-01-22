#ifndef WDTFILE_H
#define WDTFILE_H

#include "Tools.h"
#include "ByteBuffer.h"
#include "vec3d.h"

#define WDT_MAP_SIZE 64

struct WDT_MVER_Chunk
{
    uint32 ver;
};

struct WDT_MPHD_Chunk
{
    uint32 flags;
    uint32 lgtFileDataID;
    uint32 occFileDataID;
    uint32 fogsFileDataID;
    uint32 mpvFileDataID;
    uint32 texFileDataID;
    uint32 wdlFileDataID;
    uint32 pd4FileDataID;
};

struct WDT_MAIN_Chunk
{
    struct adtData
    {
        uint32 flag;
        uint32 data1;
    } tiles[WDT_MAP_SIZE][WDT_MAP_SIZE];
};

class WDT_MAID_Chunk
{
public:

    struct
    {
        uint32 rootADT;         // FileDataID of mapname_xx_yy.adt
        uint32 obj0ADT;         // FileDataID of mapname_xx_yy_obj0.adt
        uint32 obj1ADT;         // FileDataID of mapname_xx_yy_obj1.adt
        uint32 tex0ADT;         // FileDataID of mapname_xx_yy_tex0.adt
        uint32 lodADT;          // FileDataID of mapname_xx_yy_lod.adt
        uint32 mapTexture;      // FileDataID of mapname_xx_yy.blp
        uint32 mapTextureN;     // FileDataID of mapname_xx_yy_n.blp
        uint32 minimapTexture;  // FileDataID of mapxx_yy.blp
    } adt_files[WDT_MAP_SIZE][WDT_MAP_SIZE];
};

struct MODF
{
    uint32 Id;
    uint32 UniqueId;
    Vec3D Position;
    Vec3D Rotation;
    AaBox3D Bounds;
    uint16 Flags;
    uint16 DoodadSet;   // can be larger than number of doodad sets in WMO
    uint16 NameSet;
    uint16 Scale;
};


class WDTFile
{
public:
    bool Load(ByteBuffer&);
    void _DebugDump(void);
    WDT_MVER_Chunk _mver;
    WDT_MPHD_Chunk _mphd;
    WDT_MAIN_Chunk _main;
    // TODO: implement support for MWMO & MODF chunks (see ADT)
	std::vector<std::string> gWmoInstansName;
	int gnWMO;
};


#endif
