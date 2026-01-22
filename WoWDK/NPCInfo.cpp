#include "NPCInfo.h"
#include "DataStores/DBStore.h"

#define TILESIZE (533.33333f)
#define SMALL_GRID_SIZE TILESIZE / MAX_SMALL_GRIDS;
#define MAX_SEARCH_DEPTH 1

inline uint32 GetGridCoord(float f)
{
	return (uint32)((ZEROPOINT - f) / TILESIZE);
}

void NPCInfoMgr::Initialize(LPCTSTR path, LPCTSTR locale)
{
	//all.resize(DBStore::g_instance.m_dbMap.GetNumRows(), NULL);
}


void NPCInfoMgr::Load(uint16 map, uint16 gridx, uint16 gridy)
{
	EnterCriticalSection(&m_cs);
	NPCContinent* continent = all[map];
	if (!continent)
	{
		continent = new NPCContinent();
		all[map] = continent;
	}
	for (uint32 v = gridy - 1; v <= gridy + 1; v++)
	{
		for (uint32 h = gridx - 1; h <= gridx + 1; h++)
		{
			if (continent->grids[v][h])
				continue;
			continent->grids[v][h] = _Load(map, h, v);
		}
	}
	LeaveCriticalSection(&m_cs);
}

NPCGrid* NPCInfoMgr::_Load(uint16 map, uint16 gridx, uint16 gridy)
{
	return NULL;
}

void NPCInfoMgr::Save(uint16 map, uint16 gridx, uint16 gridy)
{

}
bool NPCInfoMgr::Add(uint16 map, uint8 camp, uint32 flags, uint32 type, uint32 subtype, float x, float y, float z, vector<uint32>* sells)
{
	float X = ZEROPOINT - x;
	float Y = ZEROPOINT - y;
	uint32 gridx = X / TILESIZE;
	uint32 gridy = Y / TILESIZE;

	bool result = false;
	//EnterCriticalSection(&m_cs);
	NPCContinent* continent = NULL;
	std::map<uint16, NPCContinent*>::iterator i = all.find(map);
	if (i == all.end())
	{
		continent = new NPCContinent();
		all[map] = continent;
	}
	else
		continent = i->second;
	if (!continent->grids[gridy][gridx])
		continent->grids[gridy][gridx] = new NPCGrid();
	if (result = continent->grids[gridy][gridx]->Add(camp, flags, type, subtype, x, y, z, sells))
		Save(map, gridx, gridy);

	//LeaveCriticalSection(&m_cs);
	return result;
}


NPCInfo* NPCInfoMgr::Find(uint16 map, uint8 camp, uint32 flags, uint32 type, uint32 subtype, float x, float y, float z)
{
	//counterclockwise
	static int8 bias[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
	static int8 bouns[4][4] = { {0, 1, 0, -1}, {1, 0, -1, 0}, {0, 1, 0, -1}, {1, 0, -1, 0} };
	static int8 cornor[4][2] = { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };

	NPCContinent* continent = all[map];
	if (!continent)
		return NULL;
	x = ZEROPOINT - x;
	y = ZEROPOINT - y;
	uint32 gridx = x / TILESIZE;
	uint32 gridy = y / TILESIZE;
	//uint16 smallgridx = (x - gridx * TILESIZE) / SMALL_GRID_SIZE;
	//uint16 smallgridy = (y - gridy * TILESIZE) / SMALL_GRID_SIZE;
	NPCInfo* result = NULL;
	uint32 depth = 0;
	for (; depth < MAX_SEARCH_DEPTH; depth++)
	{
		for (int i = 0; i < 4; i++)
		{
			uint32 newx = gridx + bias[i][0] * depth;
			uint32 newy = gridy + bias[i][1] * depth;
			if (newx >= 0 && newy < MAX_NUMBER_OF_GRIDS && newy >= 0 && newy < MAX_NUMBER_OF_GRIDS)
			{
				if (continent->grids[newy][newx] && (result = continent->grids[newy][newx]->Find(camp, flags, type, subtype)))
					return result;
			}
			if (depth == 0)
				break;
			for (int j = 1; j < depth; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					uint32 dx = newx + bouns[i * 2 + k * 2][0] * j;
					uint32 dy = newy + bouns[i * 2 + k * 2][1] * j;
					if (newx >= 0 && newy < MAX_NUMBER_OF_GRIDS && newy >= 0 && newy < MAX_NUMBER_OF_GRIDS)
					{
						if (continent->grids[newy][newx] && (result = continent->grids[newy][newx]->Find(camp, flags, type, subtype)))
							return result;
					}
				}
			}
		}
		if (depth == 0)
			continue;
		//cornors
		for (int i = 0; i < 4; i++)
		{
			uint32 newx = gridx + cornor[i][0] * depth;
			uint32 newy = gridy + cornor[i][1] * depth;
			if (newx >= 0 && newy < MAX_NUMBER_OF_GRIDS && newy >= 0 && newy < MAX_NUMBER_OF_GRIDS)
			{
				if (continent->grids[newy][newx] && (result = continent->grids[newy][newx]->Find(camp, flags, type, subtype)))
					return result;
			}
		}
	}
	return NULL;
}
 