#include "../stdafx.h"
#include "MapMgr.h"
#include <sstream>
#include "MPQ.h"
#include "VMap/VMapFactory.h"
#include "VMAP/ModelInstance.h"
#include "../DataStores/DBStore.h"
#include "../NPCInfo.h"
#include <stdio.h>


////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////
MapStorageMgr MapStorageMgr::g_instance;
GridMap *MapStorageMgr::GetTile(uint32 map, uint32 x, uint32 y)
{
	GridMap *result = NULL;
    EnterCriticalSection(&m_cs);
    std::map<uint32, MapStorage *>::iterator i;
	if ((i = m_storages.find(map)) == m_storages.end())
		result = NULL;
	else
		result = i->second->GetTile(x, y);
    LeaveCriticalSection(&m_cs);
    return result;
}

u_map_magic MapMagic = { {'M','A','P','S'} };
u_map_magic MapVersionMagic = { {10,0,0,0} };
u_map_magic MapAreaMagic = { {'A','R','E','A'} };
u_map_magic MapHeightMagic = { {'M','H','G','T'} };
u_map_magic MapLiquidMagic = { {'M','L','I','Q'} };

MapStorage *MapStorageMgr::LoadMap(uint32 map)
{
	MapStorage *result = NULL;
    EnterCriticalSection(&m_cs);
    std::map<uint32, MapStorage *>::iterator i;
	if ((i = m_storages.find(map)) == m_storages.end())
		result = NULL;
	else
		result = i->second;
	if(!result )
    {
        TCHAR name[100];
        _stprintf(name, _T("maps\\%04u.tilelist"), map);
        Old_CMPQ* mpq = &Old_CMPQ::g_map;
        HANDLE hfile = mpq->OpenFile(name);
        if(hfile)
		{
            uint8 bits[MAX_NUMBER_OF_GRIDS * MAX_NUMBER_OF_GRIDS];
            uint32 data, build;
            if (mpq->ReadFile(hfile, (uint8*)&data, sizeof(uint32)) == sizeof(uint32) && data == MapMagic.asUInt &&
                mpq->ReadFile(hfile, (uint8*)&data, sizeof(uint32)) == sizeof(uint32) && data == MapVersionMagic.asUInt &&
                mpq->ReadFile(hfile, (uint8*)&build, sizeof(uint32)) == sizeof(uint32) &&
                mpq->ReadFile(hfile, bits, sizeof(bits)) == sizeof(bits))
            {
                result = new MapStorage(map);
                std::bitset<MAX_NUMBER_OF_GRIDS* MAX_NUMBER_OF_GRIDS> tileinfo(bits, sizeof(bits));
                result->ImportTileMap(tileinfo);
                m_storages[map] = result;

            }
			mpq->Close(hfile);
		}
	}
    LeaveCriticalSection(&m_cs);
    return result;
}
bool MapStorageMgr::LoadTile(uint32 map, uint32 x, uint32 y)
{
	MapStorage *storage = LoadMap(map);
	if (!storage)
		return false;
	//if (!storage->TileExists(x, y))
	//	return false;
    EnterCriticalSection(&m_cs);
    GridMap *grid = storage->LoadTile(x, y);
    LeaveCriticalSection(&m_cs);
    return grid != NULL;
}
void MapStorageMgr::UnloadTile(uint32 map, uint32 x, uint32 y)
{
    EnterCriticalSection(&m_cs);
    std::map<uint32, MapStorage *>::iterator i;
	if ((i = m_storages.find(map)) != m_storages.end())
	{
		i->second->UnloadMapTile(x, y);
	}
    LeaveCriticalSection(&m_cs);
}

GridMap *MapStorage::LoadTile(uint32 x, uint32 y)
{
	if (x >= MAX_NUMBER_OF_GRIDS || y >= MAX_NUMBER_OF_GRIDS)
		return NULL;
	if (_tiles[x][y])
		return _tiles[x][y];
	GridMap *grid = new GridMap();
	TCHAR tileName[300];
    _stprintf(tileName, _T("maps/%04u_%02u_%02u.map"), m_map, y, x);
    if (!grid->loadData(tileName))
	{
		delete grid;
		return NULL;
	}
	_tiles[x][y] = grid;
	LoadNavMesh(x, y);
	VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
	vmgr->loadMap(_T("vmaps"), m_map, x, y);
	return grid;
}

uint32 packTileID(int x, int y) { return uint32(x << 16 | y); }
void MapStorage::LoadNavMesh(int gx, int gy)
{
    Old_CMPQ*map = &Old_CMPQ::g_map;
	if (!m_navMesh)
    {
		TCHAR fileName[256];	
        _stprintf(fileName, _T("mmaps/%04i.mmap"), m_map);
		HANDLE hfile = map->OpenFile(fileName);
        if(!hfile)
		{
			MapStorageMgr::g_instance.m_log->Format(1, _T("Error: Could not open mmap file '%s'"), fileName);
            return;
		}
		uint32 size = map->GetFileSize(hfile);
        dtNavMeshParams params;
		map->ReadFile(hfile, (unsigned char *)&params, sizeof(dtNavMeshParams));
		map->Close(hfile);

        m_navMesh = dtAllocNavMesh();
        if (!m_navMesh->init(&params))
        {
            dtFreeNavMesh(m_navMesh);
            m_navMesh = NULL;
            MapStorageMgr::g_instance.m_log->Format(1, _T("Failed to initialize mmap %04u from file %s"), m_map, fileName);
            return;
        }
    }

    // check if we already have this tile loaded
    uint32 packedGridPos = packTileID(gx, gy);
    if (_mmapLoadedTiles.find(packedGridPos) !=_mmapLoadedTiles.end())
    {
        MapStorageMgr::g_instance.m_log->Format(2, _T("Asked to load already loaded navmesh tile. %04u%02i%02i.mmtile"), m_map, gx, gy);
        return;
    }

    // mmaps/0000000.mmtile
	TCHAR fileName[256];	
    //sprintf(fileName, "mmaps/%04i%02i%02i.mmtile", m_map, gx, gy);
    _stprintf(fileName, _T("mmaps/%04i%02i%02i.mmtile"), m_map, gy, gx);

	HANDLE hfile = map->OpenFile(fileName);
    if(!hfile)
	{
        MapStorageMgr::g_instance.m_log->Format(9, _T("Could not open mmtile file '%s'"), fileName);
        return;
	}
	uint32 size = map->GetFileSize(hfile);
	MmapTileHeader fileHeader;
	map->ReadFile(hfile, (unsigned char *)&fileHeader, sizeof(MmapTileHeader));

	if (fileHeader.mmapMagic != MMAP_MAGIC)
	{
		MapStorageMgr::g_instance.m_log->Format(1, _T("MMAP: Bad header in mmap %04u%02i%02i.mmtile"), m_map, gx, gy);
		return;
	}

	if (fileHeader.mmapVersion != MMAP_VERSION)
	{
    	MapStorageMgr::g_instance.m_log->Format(1, _T("MMAP: %04u%02i%02i.mmtile was built with generator v%i, expected v%i"),
                                                m_map, gx, gy, fileHeader.mmapVersion, MMAP_VERSION);
		return;
	}

	unsigned char* data = (unsigned char*)dtAlloc(fileHeader.size, DT_ALLOC_PERM);
	int result = map->ReadFile(hfile, data, fileHeader.size);
	if(result != fileHeader.size)
	{
    	MapStorageMgr::g_instance.m_log->Format(1, _T("MMAP: Bad header or data in mmap %04u%02i%02i.mmtile"), m_map, gx, gy);
		map->Close(hfile);
		return;
	}
	map->Close(hfile);

	dtMeshHeader* header = (dtMeshHeader*)data;
	dtTileRef tileRef = 0;

    // memory allocated for data is now managed by detour, and will be deallocated when the tile is removed
    dtStatus dtResult = m_navMesh->addTile(data, fileHeader.size, DT_TILE_FREE_DATA, 0, &tileRef);
    switch(dtResult)
    {
        case DT_SUCCESS:
        {
            _mmapLoadedTiles.insert(std::pair<uint32, dtTileRef>(packedGridPos, tileRef));
            MapStorageMgr::g_instance.m_log->Format(9, _T("Loaded mmtile %04i[%02i,%02i] into %04i[%02i,%02i]"), m_map, gx, gy, m_map, header->x, header->y);
        }
        break;
        case DT_WRONG_MAGIC:
        {
            MapStorageMgr::g_instance.m_log->Format(1, _T("%04u%02i%02i.mmtile has an invalid header"), m_map, gx, gy);
            dtFree(data);
        }
        break;
        case DT_WRONG_VERSION:
        {
            MapStorageMgr::g_instance.m_log->Format(1, _T("%04u%02i%02i.mmtile was built with Detour v%i, expected v%i"),m_map, gx, gy, header->version, DT_NAVMESH_VERSION);
            dtFree(data);
        }
        break;
        case DT_OUT_OF_MEMORY:
        case DT_FAILURE:
        default:
        {
            MapStorageMgr::g_instance.m_log->Format(1, _T("Could not load %04u%02i%02i.mmtile into navmesh"), m_map, gx, gy);
            dtFree(data);
        }
        break;
    }
}
void MapStorage::UnloadNavMesh(int gx, int gy)
{
    // navMesh was not loaded for this map
    if (!m_navMesh)
        return;

    uint32 packedGridPos = packTileID(gx, gy);
    if (_mmapLoadedTiles.find(packedGridPos) == _mmapLoadedTiles.end())
    {
        MapStorageMgr::g_instance.m_log->Format(1, _T("Asked to unload not loaded navmesh tile. %04u%02i%02i.mmtile"), m_map, gx, gy);
        return;
    }

    dtTileRef tileRef = _mmapLoadedTiles[packedGridPos];

    // unload, and mark as non loaded
    if(DT_SUCCESS != m_navMesh->removeTile(tileRef, NULL, NULL))
    {
        MapStorageMgr::g_instance.m_log->Format(1, _T("Could not unload %04u%02i%02i.mmtile from navmesh"), m_map, gx, gy);
    }
    else
    {
        _mmapLoadedTiles.erase(packedGridPos);
        MapStorageMgr::g_instance.m_log->Format(9, _T("Unloaded mmtile %04i[%02i,%02i] from %04i"), m_map, gx, gy, m_map);
    }
}

int32 CMapMgr::GetAreaFlagByAreaID(uint32 area_id)
{
    //map<uint32,AreaTableEntry *>::iterator i = g_AreaEntryByAreaID.find(area_id);
    //if (i == g_AreaEntryByAreaID.end())
    //    return -1;
	//return i->second->AreaBit;
	if (area_id > DBStore::g_instance.m_dbArea.GetNumRows())
		return -1;
	return DBStore::g_instance.m_dbArea.LookupEntry(area_id)->AreaBit;
}

AreaTableEntry const* CMapMgr::GetAreaEntryByAreaID(uint32 area_id)
{
    //map<uint32,AreaTableEntry *>::iterator i = g_AreaEntryByAreaID.find(area_id);
    //if (i == g_AreaEntryByAreaID.end())
    //    return NULL;
    //return i->second;
	if (area_id > DBStore::g_instance.m_dbArea.GetNumRows())
		return NULL;
	return DBStore::g_instance.m_dbArea.LookupEntry(area_id);

}

AreaTableEntry const* CMapMgr::GetAreaEntryByAreaFlagAndMap(uint32 area_flag, uint32 map_id)
{
    if (area_flag)
	{
		map<uint32,AreaTableEntry *>::iterator i = DBStore::g_instance.m_AreaEntryByAreaFlag.find(area_flag);
		return i != DBStore::g_instance.m_AreaEntryByAreaFlag.end() ? i->second : NULL;
	}
	map<uint32,AreaTableEntry *>::iterator i = DBStore::g_instance.m_AreaEntryByMapID.find(map_id);
    if (i != DBStore::g_instance.m_AreaEntryByMapID.end())
		return i->second;
    return NULL;
}


CMapMgr::CMapMgr(ILog *systemlog, IGameLog *log) : m_systemLog(systemlog), m_log(log)//, m_vmap(*m_log)
{
	if (MapStorageMgr::g_instance.m_log == NULL)
		MapStorageMgr::g_instance.m_log = systemlog;
    _gridx = _gridy = _mapid = (-1);
}

CMapMgr::~CMapMgr()
{
	Reset();
}
void CMapMgr::Reset()
{
    Flush();
}

void CMapMgr::Update(float x, float y, uint32 m)
{
	MapEntry const *entry = DBStore::g_instance.m_dbMap.LookupEntry(m);
	if(m != _mapid && entry)
    {
        Flush(); // we teleported to a new map, drop all loaded maps
		m_prefetchedAreaTriggers.clear();
        _mapid = m;
        _gridx = _gridy = (-1); // must load tiles now
		//this take too much time, if we have bigger map,
		//move this code to _LoadNearTiles
		/*for (int gridx = 0; gridx < 64; gridx ++)
		for (int gridy = 0; gridy < 64; gridy ++)
		{
			LoadNavMesh(gridx, gridy);
		}*/
    }
    GridCoord gcoords = GetTransformGridCoordPair(x,y);
	if(gcoords.x_coord != _gridx || gcoords.y_coord != _gridy)
    {
		_gridx = gcoords.x_coord;
		_gridy = gcoords.y_coord;
		if (entry)
        	_LoadNearTiles(_gridx,_gridy, entry->MapName.Str[0]);
        //NPCInfoMgr::instance.Load(m, _gridx, _gridy);
        _UnloadOldTiles();
		_LoadNearAreaTriggers();
    }
}

void CMapMgr::Flush(void)
{
}

void CMapMgr::_LoadNearTiles(uint32 gx, uint32 gy, LPCSTR m)
{
    m_log->Log(9, _T("MAPMGR: Loading near tiles for (%u, %u) map %u"),gx,gy,m);
    for(uint32 v = gy-1; v <= gy+1; v++)
    {
        for(uint32 h = gx-1; h <= gx+1; h++)
        {
            _LoadTile(h,v,m);
        }
    }
}
void CMapMgr::_LoadNearAreaTriggers()
{
	//x and y are reversed
	float fromx = SIZE_OF_GRIDS * (32 - (int)_gridy - 2);
	float tox = SIZE_OF_GRIDS * (32 - (int)_gridy + 1);
	float fromy = SIZE_OF_GRIDS * (32 - (int)_gridx - 2);
	float toy = SIZE_OF_GRIDS * (32 - (int)_gridx + 1);

	m_prefetchedAreaTriggers.clear();
	map<uint32, list<AreaTriggerEntry *>>::iterator entries = DBStore::g_instance.m_areatriggers.find(_mapid);
	if (entries == DBStore::g_instance.m_areatriggers.end())
		return;
	for (list<AreaTriggerEntry *>::iterator i = entries->second.begin(); i != entries->second.end(); i++)
	{
		//if (entrance && (*i)->Radius > 0.f)//not those ground triggers
		//	continue;
		if ((*i)->Pos.X > tox || (*i)->Pos.X < fromx || (*i)->Pos.Y > toy || (*i)->Pos.Y < fromy)
			continue;
		m_prefetchedAreaTriggers.push_back(*i);
	}
}

void CMapMgr::_LoadTile(uint32 gx, uint32 gy, LPCSTR m)
{
	//USES_CONVERSION;
	//LPCTSTR szMap = A2T(m);

	MapStorageMgr::g_instance.LoadTile(_mapid, gx, gy);
}

void CMapMgr::_UnloadOldTiles(void)
{
    for(int32 gy=0; gy<64; gy++)
    {
        for(int32 gx=0; gx<64; gx++)
        {
            if( (int32(_gridx) < gx-1 || int32(_gridx) > gx+1) && (int32(_gridy) < gy-1 || int32(_gridy) > gy+1) )
            {
				/*
				m_log->Log(9, _T("MAPMGR: Unloading old MapTile (%u, %u) map %u"),gx,gy,_mapid);
				MapStorageMgr::g_instance.UnloadTile(_mapid, gx, gy);
				VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*m_log);
				vmgr->unloadMap(_mapid, gx, gy);*/
            }
        }
    }
}

GridMap *CMapMgr::GetCurrentTile(void)
{
	return MapStorageMgr::g_instance.GetTile(_mapid, _gridx, _gridy);
}

GridMap *CMapMgr::GetNearTile(int32 xoffs, int32 yoffs)
{
	return MapStorageMgr::g_instance.GetTile(_mapid, _gridx+ xoffs, _gridy + yoffs);
}

uint32 CMapMgr::GetGridCoord(double f)
{
    return (uint32)((ZEROPOINT - f) / TILESIZE);
}
GridCoord CMapMgr::GetTransformGridCoordPair(float x, float y)
{
    return GridCoord(GetGridCoord(y), GetGridCoord(x)); // yes, they are reversed. definitely.
}


float CMapMgr::GetGroundHeight(float x, float y) const
{
	GridCoord gcoords = GetTransformGridCoordPair(x,y);
	GridMap *tile = MapStorageMgr::g_instance.GetTile(_mapid, gcoords.x_coord, gcoords.y_coord);
    if(tile)
    {
		return tile->getHeight(x,y);
    }
	else
		m_log->Log(1, _T("MapMgr::GetGroundHeight() called for not loaded MapTile (%u, %u) for (%f, %f)"), gcoords.x_coord, gcoords.y_coord, x, y);
	return 0.f;
}
float CMapMgr::GetVmapHeight(float x, float y, float z, float fromHeight, float maxSearchDist, uint32* flag) const
{
	float vmapHeight = INVALID_HEIGHT;
	VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
	if (vmgr->isHeightCalcEnabled())
	{
		// look from a bit higher pos to find the floor
		Vector3 down = Vector3(0, 0, -1);

        VMAP::HeightInfo heights[HEIGHT_ARRAY_LENGTH];
        int length = 0;

        //float half = maxSearchDist * 0.5f;
		if (vmgr->getHeight(_mapid, x, y, z + fromHeight, heights, HEIGHT_ARRAY_LENGTH, length, down, maxSearchDist))
		{
			//distances.sort();
			//vmapHeight = z + fromHeight - *distances.begin();
			float min_d =  FLT_MAX;
			for (int i = 0; i < length; i++)
			{
				float h = z + fromHeight - heights[i].height;
				float d = fabs(h - z);
				if (d < min_d)
				{
					min_d = d;
					vmapHeight = h;
                    if (flag)
                        *flag = heights[i].flags;
				}
			}
		}
	}
	else
		vmapHeight = INVALID_HEIGHT;
	return vmapHeight;
}
float CMapMgr::CalculateHeight(float z, float mapHeight, float vmapHeight, uint32 flag, float maxSearchDist) const
{
	if (vmapHeight > INVALID_HEIGHT)
	{
		if (mapHeight > INVALID_HEIGHT)
		{
            if ((flag & VMAP::ModelFlags::MOD_M2) && vmapHeight < mapHeight)//simple model, cant beneath the groud
                return mapHeight;

			float absmap = fabs(mapHeight - z);
			float absvmap = fabs(vmapHeight - z);
			if (absmap < maxSearchDist && absvmap < maxSearchDist)
			{
				if (fabs(mapHeight - vmapHeight) < 1.5f)//very close
					return mapHeight > vmapHeight ? mapHeight : vmapHeight;
				return absmap > absvmap ? vmapHeight : mapHeight;
				// we are already under the surface or vmap height above map heigt
				// or if the distance of the vmap height is less the land height distance
				//if( z < mapHeight || vmapHeight > mapHeight || fabs(mapHeight-z) > fabs(vmapHeight-z) )
				//	return vmapHeight;
				//else
				//	return mapHeight;                           // better use .map surface height
			}
			else
			{
				if (absvmap < maxSearchDist)
					return vmapHeight;
				else if (absmap < maxSearchDist)
					return mapHeight;
				if (mapHeight > vmapHeight && mapHeight < (vmapHeight + 3.5f))//only bigger than a little, that means i cant beneath the earth
					return mapHeight;
				return absvmap < absmap ? vmapHeight : mapHeight;
			}
		}
		else
			return vmapHeight;                              // we have only vmapHeight (if have)
	}
	else
	{
		if (mapHeight > INVALID_HEIGHT/* && (z < mapHeight + 2)*/)
			return mapHeight;                               // explicitly use map data if original z < mapHeight but map found (z+2 > mapHeight)
		else
			return INVALID_HEIGHT;               // we not have any height
	}
}

float CMapMgr::GetHeight(float x, float y, float z, float fromHeight, float maxSearchDist, bool log) const
{
    uint32 flag;
    float vmapHeight = GetVmapHeight(x, y, z, fromHeight, maxSearchDist, &flag);
	float mapHeight = GetGroundHeight(x, y);
	if (mapHeight == 0.f)
		mapHeight = INVALID_HEIGHT;
	if (log)
		m_log->Log(5, _T("MapMgr::GetHeight() original z:%f, mapheight:%f, vmapHeight:%f, from_height:%f max_search_dist:%f"),  z, mapHeight, vmapHeight, fromHeight, maxSearchDist);
	return CalculateHeight(z, mapHeight, vmapHeight, flag, maxSearchDist);
}

const static float slopeAngle = cosf(35 / 180.0f * M_PI);
const static float walkableAngle = cosf(50 / 180.0f * M_PI);
const static float flatAngle = cosf(25 / 180.0f * M_PI);
float CMapMgr::GetMyHeight(float x, float y, float z, float top, float bottom, float mapz, float lastZ, HeightStatus& status) const
{
    VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
    if (vmgr->isHeightCalcEnabled())
    {
        // look from a bit higher pos to find the floor
        Vector3 down = Vector3(0, 0, -1);
        VMAP::HeightInfo heights[HEIGHT_ARRAY_LENGTH];
        int length = 0;

        //float half = maxSearchDist * 0.5f;
        float topGap = /*DEFAULT_FROM_HEIGHT*/MAX_HEIGHT - top;
        float bottomGap = MAX_HEIGHT - bottom;
        if (vmgr->getHeight(_mapid, x, y, /*top + topGap*/MAX_HEIGHT, heights, HEIGHT_ARRAY_LENGTH, length, down, MAX_HEIGHT + MAX_HEIGHT))
        {
            //distances.sort();
            //vmapHeight = z + fromHeight - *distances.begin();
            VMAP::HeightInfo::Sort(heights, length);
            //.looking for closed to me and the upper 2.5 height has no obstactls
            float min_d = 2.f;//FLT_MAX;
            VMAP::HeightInfo* heightInfo = NULL;

//
//             gg                                           vvvvvvvvvvvvvvvvvvvvvvv                 ggggggggggggggggggggggg
//               ggg                      vvv               
//                  gggggggg         vvvvv                                 ggg
//                          gg vvvvvv                                   ggg
//                         vvvv                                      ggg                                 vvvvvvvvvv
//                  vvvvvvv                                       ggg                                 
//             vvvvv                                        vvvvvvvvvvvvvvvvvvvvvvvv                   vvvvvvvvvvvvvvvvvvvv
//                                                             ggg 
//
//

            float zMap = MAX_HEIGHT - mapz;
            bool goodMapz = true;
            for (int i = 0; i < length; i++) 
            {
                if (heights[i].mopy && !(heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_COLLISION) && !((heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_RENDER) && !(heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_DETAIL)))
                    continue;
                if (zMap <= heights[i].height)
                    break;
                if (zMap - heights[i].height < DEFAULT_FROM_HEIGHT)
                {
                    goodMapz = false;
                    break;
                }
            }

            float surface = -99999.f;
            int start = 0;
            for (; start < length; start++)
            {
                if (surface == -99999.f && (heights[start].mopy & VMAP::MopyFlags::WMO_MATERIAL_WALL_SURFACE))
                    surface = top + topGap - heights[start].height;
                if (heights[start].height < topGap) // its in cap space
                    continue;
                break;
            }
            for (int i = start; i < length; i++)
            {
                if (surface == -99999.f && (heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_WALL_SURFACE))
                    surface = top + topGap - heights[i].height;
                if (heights[i].height > bottomGap)
                {
                    if (surface != -99999.f)
                        break;
                    continue;
                }
                if (!(heights[i].flags & VMAP::ModelFlags::MOD_M2) && heights[i].SlopeAngle < walkableAngle)
                    continue;
                if (heights[i].mopy && !(heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_COLLISION) && !((heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_RENDER) && !(heights[i].mopy & VMAP::MopyFlags::WMO_MATERIAL_DETAIL)))
                    continue;
                bool noheight = false;
                int ii = i - 1;
                //if ((((unsigned short)heights[i].mopy) >> 8) != 0xff)
                {
                    while (ii >= 0)
                    {
                        if (heights[ii].mopy 
                            && ((!(heights[ii].mopy & VMAP::MopyFlags::WMO_MATERIAL_COLLISION) && (heights[ii].mopy & VMAP::MopyFlags::WMO_MATERIAL_DETAIL))
                                ))//|| ((heights[ii].mopy & VMAP::MopyFlags::WMO_MATERIAL_COLLISION) && (heights[ii].mopy & VMAP::MopyFlags::WMO_MATERIAL_WALL_SURFACE))))
                        {
                            ii = ii - 1;
                            continue;
                        }
                        if (heights[i].height - heights[ii].height < DEFAULT_FROM_HEIGHT)
                            noheight = true; 
                        break;
                    }
                    if (ii == -1)
                    {
                        if (zMap < heights[i].height)//the upper is group and the group is at top
                            noheight = true;
                    }
                }
                if (noheight)
                    continue;
                float fz = MAX_HEIGHT - heights[i].height;
                float dz = fabs(z - fz);
                if (dz < min_d)
                {
                    start = i;
                    heightInfo = heights + i;
                    min_d = dz;
                }
            }
            if (!heightInfo)
            {
                for (int i = start; i < length; i++)
                {
                    if (heights[i].height > bottomGap || heights[i].height < topGap)
                        continue;
                    float fz = MAX_HEIGHT - heights[i].height;
                    float dz = fabs(z - fz);
                    //0x0d19: duskwood grave deep
                    if (dz < min_d && (!heights[i].rootWMOID || heights[i].rootWMOID == 0x0d19 || (dz < 0.5f && (!goodMapz || fabs(mapz - z) > 2.f)) || (dz < 2.f && (!goodMapz || fabs(mapz - z) > 2.f))) && heights[i].inBounds)
                    {
                        start = i;
                        heightInfo = heights + i;
                        min_d = dz;
                    }
                }
            }
            if (heightInfo)
            {
                uint32 flags;
                int32 adtId, rootId, groupId;
                float vz = MAX_HEIGHT - heightInfo->height;
                if (heightInfo->rootWMOID)
                {
                    if (heightInfo->inBounds)
                    {
                        if (mapz > vz && goodMapz)
                        {
                            m_log->Log(5, _T("map:%f is higher than vmap:%f, maxz:%f, SlopeAngle:%f, surface:%f, MogpFlags:%x, mopy:%x, flags:%x"), mapz, vz, heightInfo->maxz, heightInfo->SlopeAngle, surface, heightInfo->MogpFlags, (int)heightInfo->mopy, heightInfo->flags);
                            bool isMapValid = mapz >= bottom && mapz <= top && fabs(mapz - z) < 2.f;
                            bool isVMapValid = vz >= bottom && vz <= top;
                            if (isMapValid != isVMapValid)
                            {
                                if (isMapValid)
                                    return status = HEIGHT_STATUS_MAP, mapz;
                                else
                                    return status = HEIGHT_STATUS_VMAP, vz;
                            }
                            if (z > mapz)
                                return status = HEIGHT_STATUS_MAP, mapz;
                            unsigned char materialId = ((unsigned short)heightInfo->mopy) >> 8;
                            if ((materialId == 0xff && surface != vz) || surface > mapz)
                                return status = HEIGHT_STATUS_VMAP, vz;
                            if (materialId != 5 && materialId != 6 && materialId != 9 && surface == -99999.f)//9 雪人山东周围
                            {
                                //if (surface != -99999.f && mapz > surface)//x=-5528.608886719, y=-652.631164551, z=402.218750000         map:406.290588 is higher than vmap:402.218750, maxz:405.144836, SlopeAngle:0.382506, surface:402.218750, MogpFlags:209, mopy:160, flags:2
                                //    return status = HEIGHT_STATUS_MAP, mapz;
                                //not 100% acuurate, will add some special filters???
                                if (mapz < (vz + 0.5f))
                                    return status = HEIGHT_STATUS_MAP, mapz;
                                float d_mapz = fabs(z - mapz);
                                float d_vz = fabs(z - vz);
                                if (fabs(d_mapz - d_vz) < 0.5f)
                                    return status = HEIGHT_STATUS_MAP, mapz;
                                if (d_vz < d_mapz)
                                    return status = HEIGHT_STATUS_VMAP, vz;
                            }
                            return status = HEIGHT_STATUS_MAP, mapz;
                        }
                        status = HEIGHT_STATUS_VMAP;
                        return vz;
                    }
                }
                else
                {
                    float zz = vz;
                    if (vmgr->getAreaInfo(GetMapId(), x, y, zz, flags, adtId, rootId, groupId))
                    {
                        status = HEIGHT_STATUS_VMAP;
                        return vz;
                    }
                }

                if ((heightInfo->flags & VMAP::ModelFlags::MOD_M2) && heightInfo->rootWMOID == 0 && vz < mapz && goodMapz)//simple model, cant beneath the groud
                {
                    status = HEIGHT_STATUS_MAP;
                    return mapz;
                }

                if (vz > bottom && vz < top)
                {
                    if (mapz > bottom && mapz < top)
                        return (vz >= (lastZ + 1.f) && vz >= (mapz + 1.f)) ? (fabs(z - vz) < fabs(z - mapz) ? (status = HEIGHT_STATUS_VMAP, vz) : (status = HEIGHT_STATUS_MAP, mapz)) // for -5472.288574, -645.490173, 393.159698 under tank
                            : (vz > mapz ? (status = HEIGHT_STATUS_VMAP, vz) : (status = HEIGHT_STATUS_MAP, mapz));
                    status = HEIGHT_STATUS_VMAP;
                    return vz;
                }
                if (mapz > bottom && mapz < top && goodMapz)
                {
                    status = HEIGHT_STATUS_MAP;
                    return mapz;
                }
                if (fabs(z - vz) < fabs(z - mapz))
                    return status = HEIGHT_STATUS_VMAP, vz;
                if (goodMapz)
                    return status = HEIGHT_STATUS_MAP, mapz;
                return status = HEIGHT_STATUS_UNKNONW, MAX_HEIGHT;
            }
        }
    }
    status = HEIGHT_STATUS_MAP;
    return mapz;
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////


inline bool IsOutdoorWMO(uint32 mogpFlags, int32 adtId, int32 rootId, int32 groupId,
                              WMOAreaTableEntry const* wmoEntry, AreaTableEntry const* atEntry)
{
    bool outdoor = true;

    if (wmoEntry && atEntry)
    {
        if (atEntry->Flags[0] & AREA_FLAG_OUTSIDE)
            return true;
        if (atEntry->Flags[0] & AREA_FLAG_INSIDE)
            return false;
    }

    outdoor = (mogpFlags & 0x8) != 0;

    if (wmoEntry)
    {
        if (wmoEntry->Flags & 4)
            return true;
        if (wmoEntry->Flags & 2)
            outdoor = false;
    }
    return outdoor;
}

bool CMapMgr::IsOutdoors(float x, float y, float z) const
{
    uint32 mogpFlags;
    int32 adtId, rootId, groupId;

    // no wmo found? -> outside by default
    if(!GetAreaInfo(x, y, z, mogpFlags, adtId, rootId, groupId))
        return true;

    AreaTableEntry const* atEntry = 0;
	map<WMOAreaTableTripple, WMOAreaTableEntry *>::iterator i = DBStore::g_instance.m_WMOAreaInfo.find(WMOAreaTableTripple(rootId, adtId, groupId));
	if(i != DBStore::g_instance.m_WMOAreaInfo.end())
    {
		m_log->Log(9, _T("Got WMOAreaTableEntry! flag %u, areaid %u"), i->second->Flags, i->second->AreaTableID);

		atEntry = GetAreaEntryByAreaID(i->second->AreaTableID);
    }

	return IsOutdoorWMO(mogpFlags, adtId, rootId, groupId, i->second, atEntry);
}

bool CMapMgr::GetAreaInfo(float x, float y, float z, uint32 &flags, int32 &adtId, int32 &rootId, int32 &groupId) const
{
    float vmap_z = z;
	VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
    if (vmgr->getAreaInfo(GetMapId(), x, y, vmap_z, flags, adtId, rootId, groupId))
    {
        // check if there's terrain between player height and object height
		//float _mapheight = this->GetHeight(x, y, z, DEFAULT_FROM_HEIGHT, DEFAULT_HEIGHT_SEARCH);
            // z + 2.0f condition taken from GetHeight(), not sure if it's such a great choice...
        //if(z + 2.0f > _mapheight &&  _mapheight > vmap_z)
		//	return false;
        return true;
    }
    return false;
}

uint16 CMapMgr::GetAreaFlag(float x, float y, float z, bool *isOutdoors) const
{
    uint32 mogpFlags;
    int32 adtId, rootId, groupId;
    WMOAreaTableEntry const* wmoEntry = 0;
    AreaTableEntry const* atEntry = 0;
    bool haveAreaInfo = false;

    if(GetAreaInfo(x, y, z, mogpFlags, adtId, rootId, groupId))
    {
        haveAreaInfo = true;
		map<WMOAreaTableTripple, WMOAreaTableEntry *>::iterator i = DBStore::g_instance.m_WMOAreaInfo.find(WMOAreaTableTripple(rootId, adtId, groupId));
		if(i != DBStore::g_instance.m_WMOAreaInfo.end())
		{
			atEntry = GetAreaEntryByAreaID(i->second->AreaTableID);
		}
    }

    uint16 areaflag;
    if (atEntry)
		areaflag = atEntry->AreaBit;
    else
    {
        /*if(GridMap *gmap = const_cast<TerrainInfo*>(this)->GetGrid(x, y))
            areaflag = gmap->getArea(x, y);
        // this used while not all *.map files generated (instances)
        else*/
		{
			map<uint32,AreaTableEntry*>::iterator i = DBStore::g_instance.m_AreaEntryByMapID.find(GetMapId());
			if (i != DBStore::g_instance.m_AreaEntryByMapID.end())
				areaflag = i->second->AreaBit;
		}
    }

    if (isOutdoors)
    {
        if (haveAreaInfo)
            *isOutdoors = IsOutdoorWMO(mogpFlags, adtId, rootId, groupId, wmoEntry, atEntry);
        else
            *isOutdoors = true;
    }
    return areaflag;
}
bool CMapMgr::isInLineOfSight(float x1, float y1, float z1, float x2, float y2, float z2)
{
    VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
    return vmgr->isInLineOfSight(_mapid, x1, y1, z1, x2, y2, z2);
}

uint8 CMapMgr::GetTerrainType(float x, float y ) const
{
    //if(GridMap *gmap = const_cast<TerrainInfo*>(this)->GetGrid(x, y))
    //    return gmap->getTerrainType(x, y);
    //else
        return 0;
}

uint32 CMapMgr::GetAreaId(float x, float y, float z) const
{
	uint16 area_flag = GetAreaFlag(x,y,z);
	AreaTableEntry *entry = NULL;
	if(area_flag && (entry = (AreaTableEntry *)DBStore::g_instance.m_dbArea.LookupEntry(area_flag)))
        return entry->ID;
	MapEntry const* mapEntry = NULL;
	if((mapEntry = (MapEntry const*)DBStore::g_instance.m_dbMap.LookupEntry(_mapid)) &&
		(entry = (AreaTableEntry *)DBStore::g_instance.m_dbArea.LookupEntry(mapEntry->AreaTableID)))
		return entry->ID;
    //return TerrainManager::GetAreaIdByAreaFlag(GetAreaFlag(x,y,z),_mapid);
	return 0;
}

uint32 CMapMgr::GetZoneId(float x, float y, float z) const
{
	uint16 area_flag = GetAreaFlag(x,y,z);
	AreaTableEntry *entry = NULL;
    if(area_flag)
		entry = (AreaTableEntry *)DBStore::g_instance.m_dbArea.LookupEntry(area_flag);
	if (!entry)
	{
		MapEntry const* mapEntry = NULL;
		if((mapEntry = DBStore::g_instance.m_dbMap.LookupEntry(_mapid)))
			entry = (AreaTableEntry *)DBStore::g_instance.m_dbArea.LookupEntry(mapEntry->AreaTableID);
	}
    if(entry)
        return ( entry->ParentAreaID != 0 ) ? entry->ParentAreaID : entry->ID;
    //return TerrainManager::GetZoneIdByAreaFlag(GetAreaFlag(x,y,z),_mapid);
	return 0;
}

void CMapMgr::GetZoneAndAreaId(uint32& zoneid, uint32& areaid, float x, float y, float z) const
{
    //TerrainManager::GetZoneAndAreaIdByAreaFlag(zoneid,areaid,GetAreaFlag(x,y,z),_mapid);
	uint16 area_flag = GetAreaFlag(x,y,z);
	AreaTableEntry *entry = NULL;
    if(area_flag)
		entry = (AreaTableEntry *)DBStore::g_instance.m_dbArea.LookupEntry(area_flag);
	if (!entry)
	{
		MapEntry const* mapEntry = NULL;
		if((mapEntry = (MapEntry const*)DBStore::g_instance.m_dbMap.LookupEntry(_mapid)))
			entry = (AreaTableEntry *)DBStore::g_instance.m_dbArea.LookupEntry(mapEntry->AreaTableID);
	}
    areaid = entry ? entry->ID : 0;
    zoneid = entry ? (( entry->ParentAreaID != 0 ) ? entry->ParentAreaID : entry->ID) : 0;
}


ZLiquidStatus CMapMgr::getLiquidStatus(float x, float y, float z, float vz, uint8 ReqLiquidType, float raceHeight, LiquidData *data) const
{
    ZLiquidStatus result = LIQUID_MAP_NO_WATER;
    VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
    float liquid_level, ground_level = INVALID_HEIGHT;
    uint32 liquid_type;
    if (vmgr->GetLiquidLevel(GetMapId(), x, y, vz, ReqLiquidType, liquid_level, ground_level, liquid_type))
    {
        m_log->Log(9, _T("getLiquidStatus(): vmap liquid level: %f ground: %f type: %u"), liquid_level, ground_level, liquid_type);
        // Check water level and ground level
        if (liquid_level > ground_level/* && z > ground_level - 2*/)
        {
            // All ok in water -> store data
            if (data)
            {
                // hardcoded in client like this
                if (GetMapId() == 530 && liquid_type == 2)
                    liquid_type = 15;

                uint32 liquidFlagType = 0;
                if (LiquidTypeEntry const* liq = (LiquidTypeEntry const*)DBStore::g_instance.m_dbLiquidType.LookupEntry(liquid_type))
                    liquidFlagType = liq->SoundBank;

                if (liquid_type && liquid_type < 21)
                {
                    if (AreaTableEntry const* area = GetAreaEntryByAreaFlagAndMap(GetAreaFlag(x, y, z), GetMapId()))
                    {
                        uint32 overrideLiquid = area->LiquidTypeID[liquidFlagType];
                        if (!overrideLiquid && area->ParentAreaID)
                        {
                            area = GetAreaEntryByAreaID(area->ParentAreaID);
                            if (area)
                                overrideLiquid = area->LiquidTypeID[liquidFlagType];
                        }

                        if (LiquidTypeEntry const* liq = (LiquidTypeEntry const*)DBStore::g_instance.m_dbLiquidType.LookupEntry(overrideLiquid))
                        {
                            liquid_type = overrideLiquid;
                            liquidFlagType = liq->SoundBank;
                        }
                    }
                }

                data->level = liquid_level;
                data->depth_level = ground_level;

                data->entry = liquid_type;
                data->type_flags = 1 << liquidFlagType;

                float startSwimHeight = data->level - raceHeight;
                float bottom = std::max(ground_level, data->depth_level);
                if (z <= data->level && startSwimHeight > bottom)
                {
                    result = LIQUID_MAP_UNDER_WATER;
                    if (ground_level > data->depth_level && ground_level < z)
                        data->depth_level = ground_level;
                }
                else if (bottom < data->level && bottom > startSwimHeight)
                {
                    result = LIQUID_MAP_ABOVE_WATER;
                }
                else if (z > startSwimHeight)
                {
                    result = LIQUID_MAP_ABOVE_WATER;
                    if (ground_level > data->depth_level && ground_level < z + 0.5f)
                        data->depth_level = ground_level;
                }
                else if (z > data->depth_level)
                {
                    result = LIQUID_MAP_UNDER_WATER;
                    if (ground_level > data->depth_level && ground_level < z)
                        data->depth_level = ground_level;
                }
            }
            return result;
            /*
            // For speed check as int values
            z = fmax(ground_level, z);
           // int delta = int((liquid_level - z) * 10);

            // Get position delta
            //if (delta > (raceHeight * 10))                   // Under water, gnome is the lowest
            //    return LIQUID_MAP_UNDER_WATER;
            //if ((liquid_level - raceHeight) >= z)  //float 精度问题，必须跟游泳高度计算顺序一样                
            //                                       //有时候水面高度也会不一样
            //                                      // Under water, gnome is lowest
            //    return LIQUID_MAP_UNDER_WATER;
            if ((liquid_level - raceHeight) >= ground_level)   // Under water, gnome is lowest
                return LIQUID_MAP_UNDER_WATER;
            float delta = liquid_level - z;

            if (delta > 0.f )                   // In water
                return LIQUID_MAP_IN_WATER;
            if (delta > -0.1f)                   // Walk on water
                return LIQUID_MAP_WATER_WALK;
            result = LIQUID_MAP_ABOVE_WATER;*/
        }
    }
	else
	{
		GridCoord gcoords = GetTransformGridCoordPair(x, y);
		GridMap *gmap = MapStorageMgr::g_instance.GetTile(_mapid, gcoords.x_coord, gcoords.y_coord);
		if (gmap)
		{
			LiquidData map_data;
			result = gmap->getLiquidStatus(x, y, z, ReqLiquidType, raceHeight, &map_data);
			// Not override LIQUID_MAP_ABOVE_WATER with LIQUID_MAP_NO_WATER:
            if (result != LIQUID_MAP_NO_WATER)
            {
                float startSwimHeight = map_data.level - raceHeight;
                float bottom = std::max(ground_level, map_data.depth_level);
                if (z <= map_data.level && startSwimHeight > bottom)
                {
                    result = LIQUID_MAP_UNDER_WATER;
                    if (ground_level > map_data.depth_level && ground_level < z)
                        map_data.depth_level = ground_level;
                }
                else if (bottom < map_data.level && bottom > startSwimHeight)
                {
                    result = LIQUID_MAP_ABOVE_WATER;
                }
                else if (z > startSwimHeight)
                {
                    result = LIQUID_MAP_ABOVE_WATER;
                    if (ground_level > map_data.depth_level && ground_level < z + 0.5f)
                        map_data.depth_level = ground_level;
                }
                else if (z > map_data.depth_level)
                {
                    result = LIQUID_MAP_UNDER_WATER;
                    if (ground_level > map_data.depth_level && ground_level < z)
                        map_data.depth_level = ground_level;
                }
                //else use map info
                if (data)
                    *data = map_data;
            }
		}
	}
    return result;
}

bool CMapMgr::IsInWater(float x, float y, float pZ, float raceHeight, LiquidData *data) const
{
    // Check surface in x, y point for liquid
    //if (const_cast<TerrainInfo*>(this)->GetGrid(x, y))
    {
        LiquidData liquid_status;
        LiquidData *liquid_ptr = data ? data : &liquid_status;
        if (getLiquidStatus(x, y, pZ, pZ, MAP_ALL_LIQUIDS, raceHeight, liquid_ptr))
        {
            //if (liquid_prt->level - liquid_prt->depth_level > 2) //???
                return true;
        }
    }
    return false;
}

bool CMapMgr::IsUnderWater(float x, float y, float z, float raceHeight) const
{
    //if (const_cast<TerrainInfo*>(this)->GetGrid(x, y))
    {
        if (getLiquidStatus(x, y, z, z, MAP_LIQUID_TYPE_WATER|MAP_LIQUID_TYPE_OCEAN, raceHeight)&LIQUID_MAP_UNDER_WATER)
            return true;
    }
    return false;
}

/**
 * Function find higher form water or ground height for current floor
 *
 * @param x, y, z    Coordinates original point at floor level
 *
 * @param pGround    optional arg for retrun calculated by function work ground height, it let avoid in caller code recalculate height for point if it need
 *
 * @param swim       z coordinate can be calculated for select above/at or under z coordinate (for fly or swim/walking by bottom)
 *                   in last cases for in water returned under water height for avoid client set swimming unit as saty at water.
 *
 * @return           calculated z coordinate
 */
float CMapMgr::GetWaterOrGroundLevel(float x, float y, float z, float raceHeight, float* pGround /*= NULL*/, bool swim /*= false*/) const
{
    //if (const_cast<TerrainInfo*>(this)->GetGrid(x, y))
    {
        // we need ground level (including grid height version) for proper return water level in point
        float ground_z = GetHeight(x, y, z, DEFAULT_FROM_HEIGHT, DEFAULT_WATER_SEARCH);
        if (pGround)
            *pGround = ground_z;

        LiquidData liquid_status;

        ZLiquidStatus res = getLiquidStatus(x, y, ground_z, z, MAP_ALL_LIQUIDS, raceHeight, &liquid_status);
        return res ? ( swim ? liquid_status.level - 2.0f : liquid_status.level) : ground_z;
    }

    return VMAP_INVALID_HEIGHT_VALUE;
}

float CMapMgr::GetWaterLevel(float x, float y, float z, float raceHeight, float* pGround /*= NULL*/) const
{
    //if (const_cast<TerrainInfo*>(this)->GetGrid(x, y))
    {
        // we need ground level (including grid height version) for proper return water level in point
        float ground_z = pGround ? *pGround : GetGroundHeight(x, y);

        LiquidData liquid_status;

        ZLiquidStatus res = getLiquidStatus(x, y, ground_z, z, MAP_ALL_LIQUIDS, raceHeight, &liquid_status);
        if (!res)
            return VMAP_INVALID_HEIGHT_VALUE;

        return liquid_status.level;
    }

    return VMAP_INVALID_HEIGHT_VALUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////
GridMap::GridMap()
{
    _flags = 0;
    // Area data
    _gridArea = 0;
    _areaMap = NULL;
    // Height level data
    _gridHeight = INVALID_HEIGHT;
    _gridGetHeight = &GridMap::getHeightFromFlat;
    _gridIntHeightMultiplier = 0;
    m_V9 = NULL;
    m_V8 = NULL;
    _minHeightPlanes = NULL;
    // Liquid data
    _liquidType    = 0;
    _liquidGlobalFlags = 0;
    _liquidOffX   = 0;
    _liquidOffY   = 0;
    _liquidWidth  = 0;
    _liquidHeight = 0;
    _liquidLevel = INVALID_HEIGHT;
    _liquidEntry = NULL;
    _liquidFlags = NULL;
    _liquidMap  = NULL;
}

GridMap::~GridMap()
{
    unloadData();
}

bool GridMap::loadData(LPCTSTR filename)
{
    // Unload old data if exist
    unloadData();

    map_fileheader header;
    // Not return error if file not found
    Old_CMPQ* map = &Old_CMPQ::g_map;
    HANDLE hfile = map->OpenFile(filename);
    if (!hfile)
        return true;

    if (map->ReadFile(hfile, (unsigned char *)&header, sizeof(header)) != sizeof(header))
    {
		map->Close(hfile);
        return false;
    }

    if (header.mapMagic.asUInt == MapMagic.asUInt && header.versionMagic.asUInt == MapVersionMagic.asUInt)
    {
        // load up area data
        if (header.areaMapOffset && !loadAreaData(map, hfile, header.areaMapOffset, header.areaMapSize))
        {
			//TC_LOG_ERROR("maps", "Error loading map area data\n");
			map->Close(hfile);
            return false;
        }
        // load up height data
        if (header.heightMapOffset && !loadHeightData(map, hfile, header.heightMapOffset, header.heightMapSize))
        {
            //TC_LOG_ERROR("maps", "Error loading map height data\n");
			map->Close(hfile);
            return false;
        }
        // load up liquid data
        if (header.liquidMapOffset && !loadLiquidData(map, hfile, header.liquidMapOffset, header.liquidMapSize))
        {
            //TC_LOG_ERROR("maps", "Error loading map liquids data\n");
			map->Close(hfile);
           return false;
        }
		map->Close(hfile);
        return true;
    }

    //TC_LOG_ERROR("maps", "Map file '%s' is from an incompatible map version (%.*s %.*s), %.*s %.*s is expected. Please recreate using the mapextractor.",
    //    filename, 4, header.mapMagic.asChar, 4, header.versionMagic.asChar, 4, MapMagic.asChar, 4, MapVersionMagic.asChar);
	map->Close(hfile);
    return false;
}

void GridMap::unloadData()
{
    delete[] _areaMap;
    delete[] m_V9;
    delete[] m_V8;
    delete[] _minHeightPlanes;
    delete[] _liquidEntry;
    delete[] _liquidFlags;
    delete[] _liquidMap;
    _areaMap = NULL;
    m_V9 = NULL;
    m_V8 = NULL;
    _minHeightPlanes = NULL;
    _liquidEntry = NULL;
    _liquidFlags = NULL;
    _liquidMap  = NULL;
    _gridGetHeight = &GridMap::getHeightFromFlat;
}

bool GridMap::loadAreaData(CMPQ *map, HANDLE hfile, uint32 offset, uint32 /*size*/)
{
    map_areaHeader header;
	map->Seek(hfile, offset, 0, SEEK_SET);

    if (map->ReadFile(hfile, (unsigned char *)&header, sizeof(header)) != sizeof(header) || header.fourcc != MapAreaMagic.asUInt)
        return false;

    _gridArea = header.gridArea;
    if (!(header.flags & MAP_AREA_NO_AREA))
    {
        _areaMap = new uint16 [16 * 16];
        if (map->ReadFile(hfile, (unsigned char *)_areaMap, sizeof(uint16) * 16 * 16) != sizeof(uint16) * 16 * 16)
            return false;
    }
    return true;
}

bool GridMap::loadHeightData(CMPQ *map, HANDLE hfile, uint32 offset, uint32 /*size*/)
{
    map_heightHeader header;
	map->Seek(hfile, offset, 0, SEEK_SET);

    if (map->ReadFile(hfile, (unsigned char *)&header, sizeof(header)) != sizeof(header) || header.fourcc != MapHeightMagic.asUInt)
        return false;

    _gridHeight = header.gridHeight;
    if (!(header.flags & MAP_HEIGHT_NO_HEIGHT))
    {
        if ((header.flags & MAP_HEIGHT_AS_INT16))
        {
            m_uint16_V9 = new uint16 [129*129];
            m_uint16_V8 = new uint16 [128*128];
            if (map->ReadFile(hfile, (unsigned char *)m_uint16_V9, sizeof(uint16)*129*129) != sizeof(uint16)*129*129 ||
                map->ReadFile(hfile, (unsigned char *)m_uint16_V8, sizeof(uint16)*128*128) != sizeof(uint16)*128*128)
                return false;
            _gridIntHeightMultiplier = (header.gridMaxHeight - header.gridHeight) / 65535;
            _gridGetHeight = &GridMap::getHeightFromUint16;
        }
        else if ((header.flags & MAP_HEIGHT_AS_INT8))
        {
            m_uint8_V9 = new uint8 [129*129];
            m_uint8_V8 = new uint8 [128*128];
            if (map->ReadFile(hfile, (unsigned char *)m_uint8_V9, sizeof(uint8)*129*129) != sizeof(uint8)*129*129 ||
                map->ReadFile(hfile, (unsigned char *)m_uint8_V8, sizeof(uint8)*128*128) != sizeof(uint8)*128*128)
                return false;
            _gridIntHeightMultiplier = (header.gridMaxHeight - header.gridHeight) / 255;
            _gridGetHeight = &GridMap::getHeightFromUint8;
        }
        else
        {
            m_V9 = new float [129*129];
            m_V8 = new float [128*128];
            if (map->ReadFile(hfile, (unsigned char *)m_V9, sizeof(float)*129*129) != sizeof(float)*129*129 ||
                map->ReadFile(hfile, (unsigned char *)m_V8, sizeof(float)*128*128) != sizeof(float)*128*128)
                return false;
            _gridGetHeight = &GridMap::getHeightFromFloat;
        }
    }
    else
        _gridGetHeight = &GridMap::getHeightFromFlat;
    return true;
}

bool GridMap::loadLiquidData(CMPQ *map, HANDLE hfile, uint32 offset, uint32 /*size*/)
{
    map_liquidHeader header;
	map->Seek(hfile, offset, 0, SEEK_SET);

    if (map->ReadFile(hfile, (unsigned char *)&header, sizeof(header)) != sizeof(header) || header.fourcc != MapLiquidMagic.asUInt)
        return false;

    _liquidType   = header.liquidType;
    _liquidGlobalFlags = header.liquidFlags;
    _liquidOffX  = header.offsetX;
    _liquidOffY  = header.offsetY;
    _liquidWidth = header.width;
    _liquidHeight = header.height;
    _liquidLevel  = header.liquidLevel;

    if (!(header.flags & MAP_LIQUID_NO_TYPE))
    {
        _liquidEntry = new uint16[16*16];
        if (map->ReadFile(hfile, (unsigned char *)_liquidEntry, sizeof(uint16)*16*16) != sizeof(uint16)*16*16)
            return false;

        _liquidFlags = new uint8[16*16];
        if (map->ReadFile(hfile, (unsigned char *)_liquidFlags, sizeof(uint8)*16*16) != sizeof(uint8)*16*16)
            return false;
    }
    if (!(header.flags & MAP_LIQUID_NO_HEIGHT))
    {
        _liquidMap = new float[uint32(_liquidWidth) * uint32(_liquidHeight)];
        if (map->ReadFile(hfile, (unsigned char *)_liquidMap, sizeof(float)*_liquidWidth*_liquidHeight) != sizeof(float)*_liquidWidth*_liquidHeight)
            return false;
    }
    return true;
}

uint16 GridMap::getArea(float x, float y) const
{
    if (!_areaMap)
        return _gridArea;

    x = 16 * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    y = 16 * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);
    int lx = (int)x & 15;
    int ly = (int)y & 15;
    return _areaMap[lx*16 + ly];
}

float GridMap::getHeightFromFlat(double /*x*/, double /*y*/) const
{
    return _gridHeight;
}

float GridMap::getHeightFromFloat(double x, double y) const
{
    if (!m_V8 || !m_V9)
        return _gridHeight;

    x = MAP_RESOLUTION * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    y = MAP_RESOLUTION * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);

    int x_int = (int)x;
    int y_int = (int)y;
    x -= x_int;
    y -= y_int;
    x_int&=(MAP_RESOLUTION - 1);
    y_int&=(MAP_RESOLUTION - 1);

    // Height stored as: h5 - its v8 grid, h1-h4 - its v9 grid
    // +--------------> X
    // | h1-------h2     Coordinates is:
    // | | \  1  / |     h1 0, 0
    // | |  \   /  |     h2 0, 1
    // | | 2  h5 3 |     h3 1, 0
    // | |  /   \  |     h4 1, 1
    // | | /  4  \ |     h5 1/2, 1/2
    // | h3-------h4
    // V Y
    // For find height need
    // 1 - detect triangle
    // 2 - solve linear equation from triangle points
    // Calculate coefficients for solve h = a*x + b*y + c

    float a, b, c;
    // Select triangle:
    if (x+y < 1)
    {
        if (x > y)
        {
            // 1 triangle (h1, h2, h5 points)
            float h1 = m_V9[(x_int)*129 + y_int];
            float h2 = m_V9[(x_int+1)*129 + y_int];
            float h5 = 2 * m_V8[x_int*128 + y_int];
            a = h2-h1;
            b = h5-h1-h2;
            c = h1;
        }
        else
        {
            // 2 triangle (h1, h3, h5 points)
            float h1 = m_V9[x_int*129 + y_int  ];
            float h3 = m_V9[x_int*129 + y_int+1];
            float h5 = 2 * m_V8[x_int*128 + y_int];
            a = h5 - h1 - h3;
            b = h3 - h1;
            c = h1;
        }
    }
    else
    {
        if (x > y)
        {
            // 3 triangle (h2, h4, h5 points)
            float h2 = m_V9[(x_int+1)*129 + y_int  ];
            float h4 = m_V9[(x_int+1)*129 + y_int+1];
            float h5 = 2 * m_V8[x_int*128 + y_int];
            a = h2 + h4 - h5;
            b = h4 - h2;
            c = h5 - h4;
        }
        else
        {
            // 4 triangle (h3, h4, h5 points)
            float h3 = m_V9[(x_int)*129 + y_int+1];
            float h4 = m_V9[(x_int+1)*129 + y_int+1];
            float h5 = 2 * m_V8[x_int*128 + y_int];
            a = h4 - h3;
            b = h3 + h4 - h5;
            c = h5 - h4;
        }
    }
    // Calculate height
    return a * x + b * y + c;
}

float GridMap::getHeightFromUint8(double x, double y) const
{
    if (!m_uint8_V8 || !m_uint8_V9)
        return _gridHeight;

    x = MAP_RESOLUTION * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    y = MAP_RESOLUTION * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);

    int x_int = (int)x;
    int y_int = (int)y;
    x -= x_int;
    y -= y_int;
    x_int&=(MAP_RESOLUTION - 1);
    y_int&=(MAP_RESOLUTION - 1);

    int32 a, b, c;
    uint8 *V9_h1_ptr = &m_uint8_V9[x_int*128 + x_int + y_int];
    if (x+y < 1)
    {
        if (x > y)
        {
            // 1 triangle (h1, h2, h5 points)
            int32 h1 = V9_h1_ptr[  0];
            int32 h2 = V9_h1_ptr[129];
            int32 h5 = 2 * m_uint8_V8[x_int*128 + y_int];
            a = h2-h1;
            b = h5-h1-h2;
            c = h1;
        }
        else
        {
            // 2 triangle (h1, h3, h5 points)
            int32 h1 = V9_h1_ptr[0];
            int32 h3 = V9_h1_ptr[1];
            int32 h5 = 2 * m_uint8_V8[x_int*128 + y_int];
            a = h5 - h1 - h3;
            b = h3 - h1;
            c = h1;
        }
    }
    else
    {
        if (x > y)
        {
            // 3 triangle (h2, h4, h5 points)
            int32 h2 = V9_h1_ptr[129];
            int32 h4 = V9_h1_ptr[130];
            int32 h5 = 2 * m_uint8_V8[x_int*128 + y_int];
            a = h2 + h4 - h5;
            b = h4 - h2;
            c = h5 - h4;
        }
        else
        {
            // 4 triangle (h3, h4, h5 points)
            int32 h3 = V9_h1_ptr[  1];
            int32 h4 = V9_h1_ptr[130];
            int32 h5 = 2 * m_uint8_V8[x_int*128 + y_int];
            a = h4 - h3;
            b = h3 + h4 - h5;
            c = h5 - h4;
        }
    }
    // Calculate height
    return (float)((a * x) + (b * y) + c)*_gridIntHeightMultiplier + _gridHeight;
}

float GridMap::getHeightFromUint16(double x, double y) const
{
    if (!m_uint16_V8 || !m_uint16_V9)
        return _gridHeight;

    x = MAP_RESOLUTION * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    y = MAP_RESOLUTION * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);
    ///y = 128 * (32 - 533.333679199f / 533.3333);

    int x_int = (int)x;
    int y_int = (int)y;
    x -= x_int;
    y -= y_int;
    x_int&=(MAP_RESOLUTION - 1);
    y_int&=(MAP_RESOLUTION - 1);

    int32 a, b, c;
    uint16 *V9_h1_ptr = &m_uint16_V9[x_int*128 + x_int + y_int];
    if (x+y < 1)
    {
        if (x > y)
        {
            // 1 triangle (h1, h2, h5 points)
            int32 h1 = V9_h1_ptr[  0];
            int32 h2 = V9_h1_ptr[129];
            int32 h5 = 2 * m_uint16_V8[x_int*128 + y_int];
            a = h2-h1;
            b = h5-h1-h2;
            c = h1;
        }
        else
        {
            // 2 triangle (h1, h3, h5 points)
            int32 h1 = V9_h1_ptr[0];
            int32 h3 = V9_h1_ptr[1];
            int32 h5 = 2 * m_uint16_V8[x_int*128 + y_int];
            a = h5 - h1 - h3;
            b = h3 - h1;
            c = h1;
        }
    }
    else
    {
        if (x > y)
        {
            // 3 triangle (h2, h4, h5 points)
            int32 h2 = V9_h1_ptr[129];
            int32 h4 = V9_h1_ptr[130];
            int32 h5 = 2 * m_uint16_V8[x_int*128 + y_int];
            a = h2 + h4 - h5;
            b = h4 - h2;
            c = h5 - h4;
        }
        else
        {
            // 4 triangle (h3, h4, h5 points)
            int32 h3 = V9_h1_ptr[  1];
            int32 h4 = V9_h1_ptr[130];
            int32 h5 = 2 * m_uint16_V8[x_int*128 + y_int];
            a = h4 - h3;
            b = h3 + h4 - h5;
            c = h5 - h4;
        }
    }
    // Calculate height
    return (float)((a * x) + (b * y) + c)*_gridIntHeightMultiplier + _gridHeight;
}

float GridMap::getLiquidLevel(float x, float y) const
{
    if (!_liquidMap)
        return _liquidLevel;

    x = MAP_RESOLUTION * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    y = MAP_RESOLUTION * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);

    int cx_int = ((int)x & (MAP_RESOLUTION-1)) - _liquidOffY;
    int cy_int = ((int)y & (MAP_RESOLUTION-1)) - _liquidOffX;

    if (cx_int < 0 || cx_int >=_liquidHeight)
        return INVALID_HEIGHT;
    if (cy_int < 0 || cy_int >=_liquidWidth)
        return INVALID_HEIGHT;

    return _liquidMap[cx_int*_liquidWidth + cy_int];
}

// Why does this return LIQUID data?
uint8 GridMap::getTerrainType(float x, float y) const
{
    if (!_liquidFlags)
        return 0;

    x = 16 * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    y = 16 * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);
    int lx = (int)x & 15;
    int ly = (int)y & 15;
    return _liquidFlags[lx*16 + ly];
}

// Get water state on map
inline ZLiquidStatus GridMap::getLiquidStatus(float x, float y, float z, uint8 ReqLiquidType, float raceHeight, LiquidData* data)
{
    // Check water type (if no water return)
    if (!_liquidType && !_liquidFlags)
        return LIQUID_MAP_NO_WATER;

    // Get cell
    float cx = MAP_RESOLUTION * (CENTER_GRID_ID - x/SIZE_OF_GRIDS);
    float cy = MAP_RESOLUTION * (CENTER_GRID_ID - y/SIZE_OF_GRIDS);


    int x_int = (int)cx & (MAP_RESOLUTION-1);
    int y_int = (int)cy & (MAP_RESOLUTION-1);
    cx = cx - (int)cx;
    cy = cy - (int)cy;

    // Check water type in cell
    int idx=(x_int>>3)*16 + (y_int>>3);
    uint8 type = _liquidFlags ? _liquidFlags[idx] : _liquidGlobalFlags;
    uint32 entry = _liquidEntry ? _liquidEntry[idx] : _liquidType;
    //if (_liquidEntry)
    {
		if (LiquidTypeEntry const* liquidEntry = (LiquidTypeEntry const *)DBStore::g_instance.m_dbLiquidType.LookupEntry(entry))
        {
            entry = liquidEntry->ID;
            type &= MAP_LIQUID_TYPE_DARK_WATER;
            uint32 liqTypeIdx = liquidEntry->SoundBank;
            if (entry < 21)
            {
                if (AreaTableEntry const* area = CMapMgr::GetAreaEntryByAreaFlagAndMap(getArea(x, y), MAPID_INVALID))
                {
                    uint32 overrideLiquid = area->LiquidTypeID[liquidEntry->SoundBank];
                    if (!overrideLiquid && area->ParentAreaID)
                    {
                        area = CMapMgr::GetAreaEntryByAreaID(area->ParentAreaID);
                        if (area)
                            overrideLiquid = area->LiquidTypeID[liquidEntry->SoundBank];
                    }

					if (LiquidTypeEntry const* liq = (LiquidTypeEntry const*)DBStore::g_instance.m_dbLiquidType.LookupEntry(overrideLiquid))
                    {
                        entry = overrideLiquid;
                        liqTypeIdx = liq->SoundBank;
                    }
                }
            }

            type |= 1 << liqTypeIdx;
        }
    }

    if (type == 0)
        return LIQUID_MAP_NO_WATER;

    // Check req liquid type mask
    if (ReqLiquidType && !(ReqLiquidType&type))
        return LIQUID_MAP_NO_WATER;

    // Check water level:
    // Check water height map
    int lx_int = x_int - _liquidOffY;
    int ly_int = y_int - _liquidOffX;
    if (lx_int < 0 || lx_int >=_liquidHeight)
        return LIQUID_MAP_NO_WATER;
    if (ly_int < 0 || ly_int >=_liquidWidth)
        return LIQUID_MAP_NO_WATER;

    // Get water level
    float liquid_level = _liquidMap ? _liquidMap[lx_int*_liquidWidth + ly_int] : _liquidLevel;
    if (_liquidMap && lx_int + 1 < _liquidHeight && ly_int + 1 < _liquidWidth)
    {
        //float rigth = _liquidMap[(lx_int + 1) * _liquidWidth + ly_int];
        //float bottom = _liquidMap[(lx_int) * _liquidWidth + ly_int + 1];
        //float bottomright = _liquidMap[(lx_int + 1)*_liquidWidth + ly_int + 1];

        /* Tesselate tile to two triangles (not sure if client does it exactly like this)

            ^ cy
            |
          1 x---------x (1, 1)
            | (b)   / |
            |     /   |
            |   /     |
            | /   (a) |
            x---------x---> cx
          0           1
        */
        if (cx > cy) // case (a)
        {
            float sx = _liquidMap[ly_int + (lx_int + 1) * _liquidWidth] - _liquidMap[ly_int + lx_int * _liquidWidth];
            float sy = _liquidMap[ly_int + 1 + (lx_int + 1) * _liquidWidth] - _liquidMap[ly_int + (lx_int + 1) * _liquidWidth];
            liquid_level = _liquidMap[ly_int + lx_int * _liquidWidth] + cx * sx + cy * sy;
        }
        else // case (b)
        {
            float sx = _liquidMap[ly_int + 1 + (lx_int + 1) * _liquidWidth] - _liquidMap[ly_int + 1 + lx_int * _liquidWidth];
            float sy = _liquidMap[ly_int + 1 + lx_int * _liquidWidth] - _liquidMap[ly_int + lx_int * _liquidWidth];
            liquid_level = _liquidMap[ly_int + lx_int * _liquidWidth] + cx * sx + cy * sy;
        }

    }
    // Get ground level (sub 0.2 for fix some errors)
    float ground_level = getHeight(x, y);

    // Check water level and ground level
    if (liquid_level < ground_level/* || z < ground_level - 2*/)
        return LIQUID_MAP_NO_WATER;

    // All ok in water -> store data
    if (data)
    {
        data->entry = entry;
        data->type_flags  = type;
        data->level = liquid_level;
        data->depth_level = ground_level;
    }

    // For speed check as int values
    z = fmax(ground_level, z);

    //if ((liquid_level - raceHeight) >= z)  //float 精度问题，必须跟游泳高度计算顺序一样                
    //                                        sometimes the liquid level is not same
                                            // // Under water, gnome is lowest
    //    return LIQUID_MAP_UNDER_WATER;
    if ((liquid_level - raceHeight) >= ground_level)
        return  LIQUID_MAP_UNDER_WATER;
    float delta = liquid_level - z;
    if (delta > 0.0f)                   // In water
        return LIQUID_MAP_IN_WATER;
    if (delta > -0.1f)                   // Walk on water
        return LIQUID_MAP_WATER_WALK;
                                      // Above water
    return LIQUID_MAP_ABOVE_WATER;
}
