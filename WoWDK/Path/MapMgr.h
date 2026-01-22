#ifndef MAPMGR_H
#define MAPMGR_H

#pragma once

#include <bitset>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include "ByteBuffer.h"
#include "BNetFactory.h"
#include "MPQ.h"


#include "IGameLog.h"
#include "Detour/DetourNavMesh.h"
#include "DB2Structure.h"
#include "WDTFile.h"
#include "G3D/Plane.h"

using namespace std;

#define MAP_RESOLUTION 128
#define MAX_NUMBER_OF_GRIDS      64
#define SIZE_OF_GRIDS            533.33333333
#define CENTER_GRID_ID           (MAX_NUMBER_OF_GRIDS/2)

#define CENTER_GRID_OFFSET      (SIZE_OF_GRIDS/2)

#define TILESIZE (533.33333333)
#define ZEROPOINT (32.0f * (TILESIZE))

#define INVALID_HEIGHT -99999.0f
#define MAPID_INVALID 0xFFFFFFFF

/// Represents a map magic value of 4 bytes (used in versions)
union u_map_magic
{
    char asChar[4]; ///> Non-null terminated string
    uint32 asUInt;  ///> uint32 representation
};

struct _MapEntry
{
	int id;
	std::string name, description;
};



enum ZLiquidStatus
{
    LIQUID_MAP_NO_WATER     = 0x00000000,
    LIQUID_MAP_ABOVE_WATER  = 0x00000001,
    LIQUID_MAP_WATER_WALK   = 0x00000002,
    LIQUID_MAP_IN_WATER     = 0x00000004,
    LIQUID_MAP_UNDER_WATER  = 0x00000008
};

// ******************************************
// Map file format defines
// ******************************************
struct map_fileheader
{
    u_map_magic mapMagic;
    u_map_magic versionMagic;
    u_map_magic buildMagic;
    uint32 areaMapOffset;
    uint32 areaMapSize;
    uint32 heightMapOffset;
    uint32 heightMapSize;
    uint32 liquidMapOffset;
    uint32 liquidMapSize;
    uint32 holesOffset;
    uint32 holesSize;
};

#define MAP_AREA_NO_AREA      0x0001

struct map_areaHeader
{
    uint32 fourcc;
    uint16 flags;
    uint16 gridArea;
};

#define MAP_HEIGHT_NO_HEIGHT  0x0001
#define MAP_HEIGHT_AS_INT16   0x0002
#define MAP_HEIGHT_AS_INT8    0x0004
#define MAP_HEIGHT_HAS_FLIGHT_BOUNDS    0x0008


struct map_heightHeader
{
    uint32 fourcc;
    uint32 flags;
    float  gridHeight;
    float  gridMaxHeight;
};

#define MAP_LIQUID_NO_TYPE    0x0001
#define MAP_LIQUID_NO_HEIGHT  0x0002


#define MAP_LIQUID_TYPE_NO_WATER    0x00
#define MAP_LIQUID_TYPE_WATER       0x01
#define MAP_LIQUID_TYPE_OCEAN       0x02
#define MAP_LIQUID_TYPE_MAGMA       0x04
#define MAP_LIQUID_TYPE_SLIME       0x08

#define MAP_ALL_LIQUIDS   (MAP_LIQUID_TYPE_WATER | MAP_LIQUID_TYPE_OCEAN | MAP_LIQUID_TYPE_MAGMA | MAP_LIQUID_TYPE_SLIME)

#define MAP_LIQUID_TYPE_DARK_WATER  0x10
#define MAP_LIQUID_TYPE_WMO_WATER   0x20


struct map_liquidHeader
{
    uint32 fourcc;
    uint8 flags;
    uint8 liquidFlags;
    uint16 liquidType;
    uint8  offsetX;
    uint8  offsetY;
    uint8  width;
    uint8  height;
    float  liquidLevel;
};

struct LiquidData
{
    uint32 type_flags;
    uint32 entry;
    float  level;
    float  depth_level;
};

#define MAX_HEIGHT            100000.0f                     // can be use for find ground height at surface
//#define INVALID_HEIGHT       -100000.0f                     // for check, must be equal to VMAP_INVALID_HEIGHT, real value for unknown height is VMAP_INVALID_HEIGHT_VALUE
#define MAX_FALL_DISTANCE     250000.0f                     // "unlimited fall" to find VMap ground if it is available, just larger than MAX_HEIGHT - INVALID_HEIGHT
#define DEFAULT_FROM_HEIGHT     2.5f                     // default search distance to find height at nearby locations
#define DEFAULT_HEIGHT_SEARCH     10.0f                     // default search distance to find height at nearby locations
#define DEFAULT_WATER_SEARCH      50.0f                     // default search distance to case detection water level


#  define UNORDERED_MAP std::tr1::unordered_map
#  define UNORDERED_SET std::tr1::unordered_set

#define MMAP_MAGIC 0x4d4d4150   // 'MMAP'
#define MMAP_VERSION 15

struct MmapTileHeader
{
    uint32 mmapMagic;
    uint32 dtVersion;
    uint32 mmapVersion;
    uint32 size;
    char usesLiquids;
    char padding[3];

    MmapTileHeader() : mmapMagic(MMAP_MAGIC), dtVersion(DT_NAVMESH_VERSION),
        mmapVersion(MMAP_VERSION), size(0), usesLiquids(true) { }
};


template<uint32 LIMIT>
struct CoordPair
{
    CoordPair(uint32 x=0, uint32 y=0)
        : x_coord(x), y_coord(y)
    { }

    CoordPair(const CoordPair<LIMIT> &obj)
        : x_coord(obj.x_coord), y_coord(obj.y_coord)
    { }

    CoordPair<LIMIT> & operator=(const CoordPair<LIMIT> &obj)
    {
        x_coord = obj.x_coord;
        y_coord = obj.y_coord;
        return *this;
    }

    void dec_x(uint32 val)
    {
        if (x_coord > val)
            x_coord -= val;
        else
            x_coord = 0;
    }

    void inc_x(uint32 val)
    {
        if (x_coord + val < LIMIT)
            x_coord += val;
        else
            x_coord = LIMIT - 1;
    }

    void dec_y(uint32 val)
    {
        if (y_coord > val)
            y_coord -= val;
        else
            y_coord = 0;
    }

    void inc_y(uint32 val)
    {
        if (y_coord + val < LIMIT)
            y_coord += val;
        else
            y_coord = LIMIT - 1;
    }

    bool IsCoordValid() const
    {
        return x_coord < LIMIT && y_coord < LIMIT;
    }

    CoordPair& normalize()
    {
        x_coord = std::min(x_coord, LIMIT - 1);
        y_coord = std::min(y_coord, LIMIT - 1);
        return *this;
    }

    uint32 GetId() const
    {
        return y_coord * LIMIT + x_coord;
    }

    uint32 x_coord;
    uint32 y_coord;
};

typedef CoordPair<MAX_NUMBER_OF_GRIDS> GridCoord;


class GridMap
{
    uint32  _flags;
    union{
        float* m_V9;
        uint16* m_uint16_V9;
        uint8* m_uint8_V9;
    };
    union{
        float* m_V8;
        uint16* m_uint16_V8;
        uint8* m_uint8_V8;
    };
    G3D::Plane* _minHeightPlanes;
    // Height level data
    float _gridHeight;
    float _gridIntHeightMultiplier;

    // Area data
    uint16* _areaMap;

    // Liquid data
    float _liquidLevel;
    uint16* _liquidEntry;
    uint8* _liquidFlags;
    float* _liquidMap;
    uint16 _gridArea;
    uint16 _liquidType;
    uint8 _liquidGlobalFlags;
    uint8 _liquidOffX;
    uint8 _liquidOffY;
    uint8 _liquidWidth;
    uint8 _liquidHeight;


    bool loadAreaData(CMPQ *map, HANDLE hfile, uint32 offset, uint32 size);
    bool loadHeightData(CMPQ *map, HANDLE hfile, uint32 offset, uint32 size);
    bool loadLiquidData(CMPQ *map, HANDLE hfile, uint32 offset, uint32 size);

    // Get height functions and pointers
    typedef float (GridMap::*GetHeightPtr) (double x, double y) const;
    GetHeightPtr _gridGetHeight;
    float getHeightFromFloat(double x, double y) const;
    float getHeightFromUint16(double x, double y) const;
    float getHeightFromUint8(double x, double y) const;
    float getHeightFromFlat(double x, double y) const;

public:
    GridMap();
    ~GridMap();
    bool loadData(LPCTSTR filename);
    void unloadData();

    uint16 getArea(float x, float y) const;
    inline float getHeight(float x, float y) const {return (this->*_gridGetHeight)(x, y);}
    float getLiquidLevel(float x, float y) const;
    uint8 getTerrainType(float x, float y) const;
    ZLiquidStatus getLiquidStatus(float x, float y, float z, uint8 ReqLiquidType, float raceHeight, LiquidData* data = 0);
};

class MapStorage
{
public:
    inline MapStorage(uint32 map) : m_map(map), m_navMesh(0)
    {
        memset(_tiles,0,sizeof(GridMap*)*MAX_NUMBER_OF_GRIDS*MAX_NUMBER_OF_GRIDS);
    }
    inline ~MapStorage()
    {
        for(uint32 x=0; x<MAX_NUMBER_OF_GRIDS; x++)
        for(uint32 y=0; y<MAX_NUMBER_OF_GRIDS; y++)
            UnloadMapTile(x, y);
		if (m_navMesh)
		{
			dtFreeNavMesh(m_navMesh);
			m_navMesh = NULL;
		}
    }
    inline void ImportTileMap(std::bitset<MAX_NUMBER_OF_GRIDS* MAX_NUMBER_OF_GRIDS>&bits)
    {
        _hasTile.reset();
        _hasTile = std::move(bits);
    }
    inline void UnloadMapTile(uint32 x, uint32 y) 
	{
		if (x < MAX_NUMBER_OF_GRIDS && y < MAX_NUMBER_OF_GRIDS)
		{
			if ( _tiles[x][y])
			{
				delete  _tiles[x][y];
				 _tiles[x][y] =  NULL;
			}
			UnloadNavMesh(x, y);
		}
	}
    inline bool TileExists(uint32 x, uint32 y) { return TileExists(y*64 + x); }
    inline bool TileExists(uint32 pos)
    {
        return pos < 4096 ? _hasTile[pos] : false;
    }
    GridMap *LoadTile(uint32 x, uint32 y);

	GridMap *GetTile(uint32 x, uint32 y)
	{
		if (x < MAX_NUMBER_OF_GRIDS && y < MAX_NUMBER_OF_GRIDS)
			return _tiles[x][y];
		return NULL;
	};
	dtNavMesh const* GetNavMesh() const
	{
    	return m_navMesh;
	};

private:
    GridMap *_tiles[MAX_NUMBER_OF_GRIDS][MAX_NUMBER_OF_GRIDS]; //64x64
    std::bitset<MAX_NUMBER_OF_GRIDS * MAX_NUMBER_OF_GRIDS> _hasTile;
	uint32 m_map;

	UNORDERED_MAP<uint32, dtTileRef> _mmapLoadedTiles;

    void LoadNavMesh(int gx, int gy);
    void UnloadNavMesh(int gx, int gy);
    dtNavMesh* m_navMesh;
};

class MapStorageMgr
{
public:
	static MapStorageMgr g_instance;
	~MapStorageMgr()
	{
		for (map<uint32, MapStorage *>::iterator i = m_storages.begin(); i != m_storages.end(); i ++)
		{
			delete i->second;
		}
		m_storages.clear();
	};
	GridMap *GetTile(uint32 map, uint32 x, uint32 y);
	MapStorage *LoadMap(uint32 map);
	bool LoadTile(uint32 map, uint32 x, uint32 y);
	void UnloadTile(uint32 map, uint32 x, uint32 y);

	ILog *m_log;
private:
	MapStorageMgr() : m_log(0)
	{
        InitializeCriticalSection(&m_cs);
    };
	map<uint32, MapStorage *> m_storages;
    CRITICAL_SECTION m_cs;
};

enum HeightStatus
{
    HEIGHT_STATUS_UNKNONW = 0,
    HEIGHT_STATUS_MAP = 1,
    HEIGHT_STATUS_VMAP = 2,
    HEIGHT_STATUS_WATER = 3,

};
class CMapMgr
{
public:
    CMapMgr(ILog *systemlog, IGameLog *log);
    ~CMapMgr();
	void Reset();
    void Update(float,float,uint32);
    void Flush(void);
    float GetHeight(float,float,float, float, float maxSearchDist, bool log = true) const;
    float GetMyHeight(float x, float y, float z, float top, float bottom, float mapz, float lastZ, HeightStatus& status) const;
    float CalculateHeight(float z, float mapHeight, float vmap, uint32 flag, float maxSearchDist) const;
	float GetVmapHeight(float, float, float, float, float maxSearchDist, uint32* flag) const;
	float GetGroundHeight(float, float) const;
    static uint32 GetGridCoord(double f);
    static GridCoord GetTransformGridCoordPair(float x, float y);
    //MapTile *GetTile(uint32 xg, uint32 yg, bool forceLoad = false);
    GridMap *GetCurrentTile(void);
    GridMap *GetNearTile(int32, int32);
    inline uint32 GetGridX(void) { return _gridx; }
    inline uint32 GetGridY(void) { return _gridy; }

    uint32 GetMapId() const { return _mapid; }

    //TODO: move all terrain/vmaps data info query functions
    //from 'Map' class into this class
    float GetWaterLevel(float x, float y, float z, float raceHeight, float* pGround = NULL) const;
    float GetWaterOrGroundLevel(float x, float y, float z, float raceHeight, float* pGround = NULL, bool swim = false) const;
    bool IsInWater(float x, float y, float z, float raceHeight, LiquidData *data = 0) const;
    bool IsUnderWater(float x, float y, float z, float raceHeight) const;

    ZLiquidStatus getLiquidStatus(float x, float y, float z, float vz, uint8 ReqLiquidType, float raceHeight, LiquidData *data = 0) const;

    uint16 GetAreaFlag(float x, float y, float z, bool *isOutdoors=0) const;
    uint8 GetTerrainType(float x, float y ) const;

    uint32 GetAreaId(float x, float y, float z) const;
    uint32 GetZoneId(float x, float y, float z) const;
    void GetZoneAndAreaId(uint32& zoneid, uint32& areaid, float x, float y, float z) const;

    bool GetAreaInfo(float x, float y, float z, uint32 &mogpflags, int32 &adtId, int32 &rootId, int32 &groupId) const;
    bool IsOutdoors(float x, float y, float z) const;
    bool isInLineOfSight(float x1, float y1, float z1, float x2, float y2, float z2);

	list<AreaTriggerEntry *>& GetPrefetchAreaTriggers()
	{
		return m_prefetchedAreaTriggers;
	};

	enum
	{
		AREAID = 0,		// uint
		CONTINENT = 1,	// wrong
		REGION = 2,		// uint [AreaID]
		FLAGS = 4,		// bit field
		NAME = 11		// localisation string
	};

	IGameLog *m_log;
	ILog *m_systemLog;

private:
    //MapTileStorage *_tiles;
    void _LoadTile(uint32,uint32,LPCSTR);
	void _LoadNearTiles(uint32,uint32,LPCSTR);
	void _LoadNearAreaTriggers();
	void _UnloadOldTiles(void);
    uint32 _mapid;
    uint32 _gridx,_gridy;
	//VMAP::VMapManager2 m_vmap;
	list<AreaTriggerEntry *> m_prefetchedAreaTriggers;

public:

	static AreaTableEntry const* GetAreaEntryByAreaFlagAndMap(uint32 area_flag, uint32 map_id);
	static AreaTableEntry const* GetAreaEntryByAreaID(uint32 area_id);
	static int32 GetAreaFlagByAreaID(uint32 area_id);
};

#endif
