#include "MonsterGrid.h"
#include "Path/Detour/DetourCommon.h"

uint32 MonsterGrid::GetScore(float x, float y, float z, float sqr, uint32& counted)
{
	uint32 result = 0;
	for (std::list<Unit*>::iterator i = units.begin(); i != units.end(); i++)
	{
		Unit* unit = *i;
		if (!unit->threat)
			continue;
		const WorldPosition& upos = unit->GetPosition();
		if (fabs(upos.z - z) > MONSTER_GRID_HEIGHT_SIZE)
			continue;
		float dx = upos.x - x;
		float dy = upos.y - y;
		if (dx * dx + dy * dy > sqr)
			continue;
		result += unit->threat * (++counted);
	}
	return result;
}
inline uint32 MonsterGrid::GetScore(uint32& counted)
{
	uint32 result = 0;
	for (std::list<Unit*>::iterator i = units.begin(); i != units.end(); i++)
	{
		Unit* unit = *i;
		if (!unit->threat)
			continue;
		result += unit->threat * (++counted);
	}
	return result;
}


WoWGUID MonsterGrid::GetFirstUnit()
{
	for (std::list<Unit*>::iterator i = units.begin(); i != units.end(); i++)
	{
		//if (fabs((*i)->GetPosition().z - z) > MONSTER_GRID_SIZE)
		//	continue;
		return (*i)->GetGUID();
	}
	return 0;
}

/////////////////////////////////////////////////////
inline void MonsterGridMgr::UpdateTickIfCloseToMe(uint64 pos)
{
	if (!myPos)
		return;
	uint64 my = ToGrid(*myPos);
	//monster is close to me, update the close tick
	if (abs((int)(my & 0x0FFFF) - (int)(pos & 0x0FFFF)) < 8 && abs((uint16)(my >> 16) - (uint16)(pos >> 16)) < 8);
		lastMonsterCloseTick = GetWoWTickCount();
}

void MonsterGridMgr::Add(uint64 grid, Unit* unit)
{
	MonsterGrid* pGrid = NULL;
	std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
	if (i == grids.end())
	{
		pGrid = &grids[grid];
		//i = grids.find(grid);
	}
	else
		pGrid = &i->second;
	uint32 oldScore = pGrid->score;
	pGrid->Add(unit, unit->GetPosition());
	if (oldScore == 0 && pGrid->score > 0)
	{
		ASSERT(pGrid->linked == 0);
		AddLinkInfo(grid, *pGrid);
	}

	ASSERT(allMonsters.find(unit->GetGUID()) == allMonsters.end());
	allMonsters[unit->GetGUID()] = 0;
}

void MonsterGridMgr::Add(Unit* unit)
{
	Add(ToGrid(unit->GetPosition()), unit);
}
void MonsterGridMgr::Remove(uint64 grid, Unit* unit)
{
	std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
	//ASSERT(i != grids.end());
	if (i != grids.end())
	{
		uint32 oldscore = i->second.score;
		i->second.Remove(unit);
		if (oldscore > 0 && i->second.score == 0 && i->second.linked)
			BreakLink(i->first, i->second);
		if (i->second.size() == 0)
		{
			ASSERT(i->second.score == 0 && i->second.linked == 0);
			grids.erase(i);
		}
		allMonsters.erase(unit->GetGUID());
	}
}

void MonsterGridMgr::Remove(Unit* unit)
{
	Remove(ToGrid(unit->GetPosition()), unit);
}

void MonsterGridMgr::OnUnitCreate(Unit* unit)
{
	if (unit->WillAttackMe()/* && !unit->IsInCombat()*//* && unit->GetGUID() != target*/)
		unit->threat = unit->GetThreatHealth(level == NULL ? unit->GetLevel() : *level, 0);
	Add(unit);
	lastMonsterCloseTick = GetWoWTickCount();
}
void MonsterGridMgr::OnHealthUpdate(Unit* unit, uint32 health)
{
	uint32 threat = 0;
	if (unit->WillAttackMe()/* && !unit->IsInCombat()*//* && unit->GetGUID() != target*/)
		threat = unit->GetThreatHealth(*level, 0);
	m_log.Log(2, _T("monster ::%I64x %I64x  threat:%d %s , combat:%d"), unit->GetGUID()._high, unit->GetGUID()._low, threat, unit->threat == threat ? _T("Same AS Last") : _T(""), unit->IsInCombat());
	if (unit->threat == threat)
		return;
	uint64 grid = ToGrid(unit->GetPosition());
	bool updated = false;
	std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
	if (i != grids.end())
	{
		uint32 oldscore = i->second.score;
		updated = i->second.OnHealthUpdate(unit, threat);
		if (oldscore && i->second.score == 0)
			BreakLink(i->first, i->second);
		if (oldscore == 0 && i->second.score)
		{
			ASSERT(i->second.linked == 0);
			AddLinkInfo(grid, i->second);
		}
	}
	ASSERT(updated);
	unit->threat = threat;
}
void MonsterGridMgr::OnCombatChanged(Unit* unit, uint32 value)
{
	OnHealthUpdate(unit, value);
	
}
void MonsterGridMgr::SetTarget(Unit* unit, Unit* old)
{
	target = unit ? unit->GetGUID() : 0;
	if (old)
		OnHealthUpdate(old, 0);
	if (unit)
		OnHealthUpdate(unit, 0);
}

void MonsterGridMgr::Add(GameObject* go)
{
	uint64 grid = ToGrid(go->GetPosition());
	gameobjects[grid].Add(go);
}
void MonsterGridMgr::Remove(uint64 grid, GameObject* go)
{
	std::map<uint64, GameObjectGrid>::iterator i = gameobjects.find(grid);
	//ASSERT(i != grids.end());
	if (i != gameobjects.end())
	{
		i->second.Remove(go);
		if (i->second.gameObjects.size() == 0)
			gameobjects.erase(i);
	}
}
void MonsterGridMgr::Remove(GameObject* go)
{
	Remove(ToGrid(go->GetPosition()), go);
}

void MonsterGridMgr::Update(Unit* unit, const WorldPosition& from, const WorldPosition& to)
{
	uint64 fgrid = ToGrid(from);
	uint64 tgrid = ToGrid(to);
	if (fgrid != tgrid)
	{
		Remove(fgrid, unit);
		Add(tgrid, unit);
		UpdateTickIfCloseToMe(tgrid);
	}
}

void MonsterGridMgr::UpdateMonstersPositions(uint32 now)
{
	m_cs.Lock();
	if (now == 0)
		now = GetWoWTickCount();
	WorldPosition wp;
	bool changed = true;
	while (changed)
	{
		changed = false;
		for (std::map<uint64, MonsterGrid>::iterator i = grids.begin(); i != grids.end();)
		{
			MonsterGrid& grid = i->second;
			if (grid.lastUpdate == now)
			{
				i++;
				continue;
			}
			grid.lastUpdate = now;
			for (std::list<Unit*>::iterator j = grid.units.begin(); j != grid.units.end(); )
			{
				Unit* unit = *j;
				if (unit->UpdateRealPosition(now, wp))
				{
					uint64 newGrid = ToGrid(wp);
					if (newGrid != i->first)
					{
						//remove from the old grid
						uint32 oldscore = i->second.score;
						grid.guids.erase((*j)->GetGUID());
						allMonsters.erase((*j)->GetGUID());
						j = grid.units.erase(j);
						ASSERT(grid.units.size() == grid.guids.size());
						grid.score -= unit->threat;
						if (oldscore > 0 && grid.score == 0 && grid.linked)
							BreakLink(i->first, grid);
						//add to new
						Add(newGrid, unit);
						UpdateTickIfCloseToMe(newGrid);
						changed = true;
						continue;
					}
				}
				j++;
			}
			if (grid.units.size() == 0)
			{
				ASSERT(i->second.score == 0 && i->second.linked == 0);
				i = grids.erase(i);
				continue;
			}
			i++;
		}
	}
	m_cs.Unlock();
}
void MonsterGridMgr::UpdateCloseMonstersPositions(uint32 now)
{
	m_cs.Lock();
	if (now == 0)
		now = GetWoWTickCount();
	WorldPosition wp;
	bool changed = true;
	const static uint32 radius = 8;
	uint32 xx = (GRID_MID - myPos->x) / MONSTER_GRID_SIZE;
	uint32 yy = (GRID_MID - myPos->y) / MONSTER_GRID_SIZE;
	uint32 zz = (GRID_MID - myPos->z) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xmin = xx - radius;
	if (xmin < 0) xmin = 0;
	uint16 xmax = xx + radius;
	uint16 ymin = yy - radius;
	if (ymin < 0) ymin = 0;
	uint16 ymax = yy + radius;

	while (changed)
	{
		changed = false;
		for (std::map<uint64, MonsterGrid>::iterator i = grids.begin(); i != grids.end();)
		{
			MonsterGrid& grid = i->second;
			if (grid.lastUpdate == now)
			{
				i++;
				continue;
			}
			GridRef ref;
			ref.ref = i->first;
			int zzz = zz - ref.z;
			if (zzz > 1 || zzz < -1)
			{
				i++;
				continue;
			}
			if (ref.x < xmin || ref.x > xmax || ref.y < ymin || ref.y > ymax)
			{
				i++;
				continue;
			}
			grid.lastUpdate = now;

			for (std::list<Unit*>::iterator j = grid.units.begin(); j != grid.units.end(); )
			{
				Unit* unit = *j;
				if (unit->UpdateRealPosition(now, wp))
				{
					uint64 newGrid = ToGrid(wp);
					if (newGrid != i->first)
					{
						//remove from the old grid
						uint32 oldscore = i->second.score;
						grid.guids.erase((*j)->GetGUID());
						allMonsters.erase((*j)->GetGUID());
						j = grid.units.erase(j);
						ASSERT(grid.units.size() == grid.guids.size());
						grid.score -= unit->threat;
						if (oldscore > 0 && grid.score == 0 && grid.linked)
							BreakLink(i->first, grid);
						//add to new
						Add(newGrid, unit);
						UpdateTickIfCloseToMe(newGrid);
						changed = true;
						continue;
					}
				}
				j++;
			}
			if (grid.units.size() == 0)
			{
				ASSERT(i->second.score == 0 && i->second.linked == 0);
				i = grids.erase(i);
				continue;
			}
			i++;
		}
	}
	m_cs.Unlock();
}


void MonsterGridMgr::AddLinkInfo(uint64 gid, MonsterGrid& grid)
{
	MonsterGrid* lastgrid = &grid;

	std::map<uint64, uint32> visited;
	uint16 x = gid & 0x0FFFF;
	uint16 y = (gid >> 16) & 0x0FFFF;
	uint16 z = (gid >> 32) & 0x0FFFF;
	uint32 xmin = x - LINK_SIZE;
	if (xmin < 0) xmin = 0;
	uint32 xmax = x + LINK_SIZE;
	uint32 ymin = y - LINK_SIZE;
	if (ymin < 0) ymin = 0;
	uint32 ymax = y + LINK_SIZE;
	for (uint16 xx = xmin; xx <= xmax; xx++)
	{
		for (uint16 yy = ymin; yy <= ymax; yy++)
		{
			uint64 xy = (((uint32)yy) << 16) | ((uint32)xx);
			if (xx != x || yy != y)
				lastgrid = AddToLink(gid, grid, lastgrid, (((uint64)z) << 32) | xy, visited);
			lastgrid = AddToLink(gid, grid, lastgrid, ((((uint64)z) + 1) << 32) | xy, visited);
			lastgrid = AddToLink(gid, grid, lastgrid, (((uint64)(z - 1)) << 32) | xy, visited);
		}
	}
}
MonsterGrid* MonsterGridMgr::AddToLink(uint64 from, MonsterGrid& fromgrid, MonsterGrid* lastgrid, uint64 to, std::map<uint64, uint32>& visited)
{
	if (visited.find(to) != visited.end())
		return lastgrid;
	visited[to] = 0;
	std::map<uint64, MonsterGrid>::iterator i = grids.find(to);
	if (i == grids.end() || i->second.score == 0)
		return lastgrid;
	if (fmin(fabs(i->second.maxHeight - fromgrid.minHeight), fabs(fromgrid.maxHeight - i->second.minHeight)) > MONSTER_GRID_HEIGHT_SIZE)
		return lastgrid;
	if (fmin(fabs(i->second.maxX - fromgrid.minX), fabs(fromgrid.maxX - i->second.minX)) > 6.f)
		return lastgrid;
	if (fmin(fabs(i->second.maxY - fromgrid.minY), fabs(fromgrid.maxY - i->second.minY)) > 6.f)
		return lastgrid;


	MonsterGrid& togrid = i->second;
	
	MonsterGrid* pGrid = &togrid;
	while (pGrid->linked && pGrid->linked != to)
	{
		visited[pGrid->linked] = 0;
		std::map<uint64, MonsterGrid>::iterator i = grids.find(pGrid->linked);
		if (i != grids.end())
			pGrid = &i->second;
		else
			ASSERT(false);
	}
	lastgrid->linked = to;
	pGrid->linked = from;

	return pGrid;
}
void MonsterGridMgr::BreakLink(uint64 gid, MonsterGrid& grid)
{
	std::map<MonsterGrid *, uint64> link;
	MonsterGrid* pGrid = &grid;
	while (pGrid->linked && pGrid->linked != gid)
	{
		std::map<uint64, MonsterGrid>::iterator i = grids.find(pGrid->linked);
		if (i != grids.end())
		{
			link[&i->second] = pGrid->linked;
			pGrid->linked = 0;//we will rebuild later
			pGrid = &i->second;
		}
		else
			ASSERT(false);
	}
	pGrid->linked = 0;
	
	//for (std::map<MonsterGrid*, uint64>::iterator i = link.begin(); i != link.end(); i++)
	while(link.size() > 1)
	{
		pGrid = link.begin()->first;
		MonsterGrid* last = pGrid;

		uint64 gid = link.begin()->second;
		link.erase(link.begin());

		uint32 size = link.size() + 1;
		while (size != link.size())
		{
			size = link.size();
			for (std::map<MonsterGrid*, uint64>::iterator i = link.begin(); i != link.end();)
			{
				MonsterGrid* linked = pGrid;
				uint64 lid = gid;
				uint16 x = i->second & 0x0FFFF;
				uint16 y = (i->second >> 16) & 0x0FFFF;
				uint16 z = (i->second >> 32) & 0x0FFFF;

				while (linked)
				{
					uint16 xx = lid & 0x0FFFF;
					uint16 yy = (lid >> 16) & 0x0FFFF;
					uint16 zz = (lid >> 32) & 0x0FFFF;
					if (abs(xx - x) <= LINK_SIZE && abs(yy - y) <= LINK_SIZE && abs(zz - z) < 2)
					{
						last->linked = i->second;
						last = i->first;
						i = link.erase(i);
						break;
					}
					std::map<uint64, MonsterGrid>::iterator j = grids.end();
					if (linked->linked)
					{
						j = grids.find(linked->linked);
						if (j != grids.end())
						{
							linked = &j->second;
							lid = j->first;
						}
					}
					if (j == grids.end())
						linked = NULL;
				}
				if (!linked)
					i++;
			}
		}
		if (last != pGrid)
			last->linked = gid;
	}
}

uint32 MonsterGridMgr::GetScore(uint64 gid, std::map<uint64, uint32>* visited, uint32& counted)
{
	if (visited && visited->find(gid) != visited->end())
		return 0;
	std::map<uint64, MonsterGrid>::iterator ii = grids.find(gid);
	if (ii == grids.end())
		return 0;
	uint32 result = ii->second.GetScore(counted);
	MonsterGrid* pGrid = &ii->second;
	if (visited)
		(*visited)[gid] = 0;
	while (pGrid->linked && pGrid->linked != gid)
	{
		std::map<uint64, MonsterGrid>::iterator i = grids.find(pGrid->linked);
		if (i != grids.end())
		{
			if (!visited)
				result += i->second.GetScore(counted);
			else if(visited->find(i->first) == visited->end())
			{
				result += i->second.GetScore(counted);
				(*visited)[i->first] = 0;
			}
			pGrid = &i->second;
		}
		else
			break;
	}
	return result;
}
inline uint32 MonsterGridMgr::GetScore(uint64 gid, std::map<uint64, uint32>* visited, float x, float y, float z, float sqr, uint32& count)
{
	if (visited && visited->find(gid) != visited->end())
		return 0;
	std::map<uint64, MonsterGrid>::iterator i = grids.find(gid);
	if (i == grids.end())
		return 0;
	if (visited)
		(*visited)[gid] = 0;
	uint32 result = i->second.GetScore(x, y, z, sqr, count);
	MonsterGrid* pGrid = &i->second;
	while (pGrid->linked && pGrid->linked != gid)
	{
		std::map<uint64, MonsterGrid>::iterator i = grids.find(pGrid->linked);
		if (i != grids.end())
		{
			if (!visited)
				result += i->second.GetScore(x, y, z, sqr, count);
			else if (visited->find(i->first) == visited->end())
			{
				result += i->second.GetScore(x, y, z, sqr, count);
				(*visited)[i->first] = 0;
			}
			pGrid = &i->second;
		}
		else
			break;
	}
	return result;
}

const uint32 g_dist[10][10] = {
	{0, 1, 2, 3, 4,  5,  6,  7,  8,  9},
	{1, 1, 2, 3, 4,  5,  6,  7,  8,  9},
	{2, 2, 3, 4, 4,  5,  6,  7,  8,  9},
	{3, 3, 4, 4, 5,  6,  7,  8,  9,  9},
	{4, 4, 4, 5, 6,  6,  7,  8,  9,  10},
	{5, 5, 5, 6, 6,  7,  8,  9,  9,  10},
	{6, 6, 6, 7, 7,  8,  8,  9,  10, 11},
	{7, 7, 7, 8, 8,  9,  9,  10, 11, 11},
	{8, 8, 8, 9, 9,  9,  10, 11, 11, 12},
	{9, 9, 9, 9, 10, 10, 11, 11, 12, 13}
};

inline uint32 MonsterGridMgr::GetScore(uint16 x, uint16 y, uint16 z, uint32 radius)
{
	std::map<uint64, uint32> visited;
	uint32 score = 0;

	static int8 bias[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
	static int8 bouns[4][4] = { {0, 1, 0, -1}, {1, 0, -1, 0}, {0, 1, 0, -1}, {1, 0, -1, 0} };
	static int8 cornor[4][2] = { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };

	uint32 counted = 0;
	uint32 depth = 0;
	for (; depth <= radius; depth++)
	{
		for (int i = 0; i < 4; i++)
		{
			uint16 newx = x + bias[i][0] * depth;
			uint16 newy = y + bias[i][1] * depth;
			//TRACE("x:%x y:%x\n", newx, newy);
			if (newx >= 0 && newy >= 0)
			{
				uint64 xy = (((uint32)newy) << 16) | ((uint32)newx);
				uint32 d = g_dist[abs(newx - x)][abs(newy - y)];//abs(newx - x) + abs(newy - y);
				score += ScoreCalculateDangerCheck(GetScore(((((uint64)z)) << 32) | xy, &visited, counted), d);
				score += ScoreCalculateDangerCheck(GetScore(((((uint64)z) - 1) << 32) | xy, &visited, counted), d);
				score += ScoreCalculateDangerCheck(GetScore(((((uint64)z) + 1) << 32) | xy, &visited, counted), d);
			}
			if (depth == 0)
				break;
			for (int j = 1; j < depth; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					uint16 dx = newx + bouns[i][(k << 1)] * j;
					uint16 dy = newy + bouns[i][(k << 1) + 1] * j;
					//TRACE("border:x:%x y:%x\n", dx, dy);
					if (dx >= 0 && dy >= 0)
					{
						uint64 xy = (((uint32)dy) << 16) | ((uint32)dx);
						uint32 d = g_dist[abs(dx - x)][abs(dy - y)];// abs(dx - x) + abs(dy - y);
						score += ScoreCalculateDangerCheck(GetScore(((((uint64)z)) << 32) | xy, &visited, counted), d);
						score += ScoreCalculateDangerCheck(GetScore(((((uint64)z) - 1) << 32) | xy, &visited, counted), d);
						score += ScoreCalculateDangerCheck(GetScore(((((uint64)z) + 1) << 32) | xy, &visited, counted), d);
					}
				}
			}
		}
		if (depth == 0)
			continue;
		//cornors
		for (int i = 0; i < 4; i++)
		{
			uint16 newx = x + cornor[i][0] * depth;
			uint16 newy = y + cornor[i][1] * depth;
			//TRACE("cornor x:%x y:%x\n", newx, newy);
			if (newx >= 0 && newy >= 0)
			{
				uint64 xy = (((uint32)newy) << 16) | ((uint32)newx);
				uint32 d = g_dist[abs(newx - x)][abs(newy - y)]; //abs(newx - x) + abs(newy - y);
				score += ScoreCalculateDangerCheck(GetScore(((((uint64)z)) << 32) | xy, &visited, counted), d);
				score += ScoreCalculateDangerCheck(GetScore(((((uint64)z) - 1) << 32) | xy, &visited, counted), d);
				score += ScoreCalculateDangerCheck(GetScore(((((uint64)z) + 1) << 32) | xy, &visited, counted), d);
			}
		}
	}
	return score;
}
inline uint32 MonsterGridMgr::GetDistScore(uint16 x, uint16 y, uint16 z, const float* pos, uint32 radius)
{
	const static float sqr = 25.f * 25.f;

	std::map<uint64, uint32> visited;
	uint32 count = 0;
	uint32 score = 0;

	static int8 bias[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
	static int8 bouns[4][4] = { {0, 1, 0, -1}, {1, 0, -1, 0}, {0, 1, 0, -1}, {1, 0, -1, 0} };
	static int8 cornor[4][2] = { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };

	uint32 depth = 0;
	for (; depth <= radius; depth++)
	{
		for (int i = 0; i < 4; i++)
		{
			uint16 newx = x + bias[i][0] * depth;
			uint16 newy = y + bias[i][1] * depth;
			//TRACE("x:%x y:%x\n", newx, newy);
			if (newx >= 0 && newy >= 0)
			{
				uint64 xy = (((uint32)newy) << 16) | ((uint32)newx);
				score += GetScore(((((uint64)z)) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
				score += GetScore(((((uint64)z) - 1) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
				score += GetScore(((((uint64)z) + 1) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
			}
			if (depth == 0)
				break;
			for (int j = 1; j < depth; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					uint16 dx = newx + bouns[i][(k << 1)] * j;
					uint16 dy = newy + bouns[i][(k << 1) + 1] * j;
					//TRACE("border:x:%x y:%x\n", dx, dy);
					if (dx >= 0 && dy >= 0)
					{
						uint64 xy = (((uint32)dy) << 16) | ((uint32)dx);
						uint32 d = abs(dx - x) + abs(dy - y);
						score += GetScore(((((uint64)z)) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
						score += GetScore(((((uint64)z) - 1) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
						score += GetScore(((((uint64)z) + 1) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
					}
				}
			}
		}
		if (depth == 0)
			continue;
		//cornors
		for (int i = 0; i < 4; i++)
		{
			uint16 newx = x + cornor[i][0] * depth;
			uint16 newy = y + cornor[i][1] * depth;
			//TRACE("cornor x:%x y:%x\n", newx, newy);
			if (newx >= 0 && newy >= 0)
			{
				uint64 xy = (((uint32)newy) << 16) | ((uint32)newx);
				uint32 d = abs(newx - x) + abs(newy - y);
				score += GetScore(((((uint64)z)) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
				score += GetScore(((((uint64)z) - 1) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
				score += GetScore(((((uint64)z) + 1) << 32) | xy, &visited, pos[2], pos[0], pos[1], sqr, count);
			}
		}
	}
	return score;
}

uint32 MonsterGridMgr::GetScore(const float* to, uint32 radius)
{
	uint16 xto = (GRID_MID - to[2]) / MONSTER_GRID_SIZE;
	uint16 yto = (GRID_MID - to[0]) / MONSTER_GRID_SIZE;
	uint16 z = (GRID_MID - to[1]) / MONSTER_GRID_HEIGHT_SIZE;
	return GetScore(xto, yto, z, radius);
}
uint32 MonsterGridMgr::GetMinDistScore(const float* va, const float* vb, uint32 radius, float* out)
{
	uint16 xa = (GRID_MID - va[2]) / MONSTER_GRID_SIZE;
	uint16 ya = (GRID_MID - va[0]) / MONSTER_GRID_SIZE;
	uint16 za = (GRID_MID - va[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xb = (GRID_MID - vb[2]) / MONSTER_GRID_SIZE;
	uint16 yb = (GRID_MID - vb[0]) / MONSTER_GRID_SIZE;
	uint16 zb = (GRID_MID - vb[1]) / MONSTER_GRID_HEIGHT_SIZE;
	if (xa == xb && ya == yb)
	{
		dtVlerp(out, va, vb, 0.5f);
		return GetDistScore(xa, ya, za, out, radius);
	}
	uint32 scorea = GetDistScore(xa, ya, za, va, radius);
	uint32 scoreb = GetDistScore(xb, yb, zb, vb, radius);
	dtVlerp(out, va, vb, 0.5f);
	uint32 xc = (GRID_MID - out[2]) / MONSTER_GRID_SIZE;
	uint32 yc = (GRID_MID - out[0]) / MONSTER_GRID_SIZE;
	uint32 zc = (GRID_MID - out[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint32 scorec = ((xc == xa && yc == ya) ? scorea : ((xc == xb && yc == yb) ? scoreb : GetDistScore(xc, yc, zc, out, radius)));
	if (scorea < scoreb && scorea < scorec)
	{
		//if (scoreb < scorec)//best point
		//	dtVcopy(out, vb);
		dtVcopy(out, va);
		return scorea;
	}
	if (scoreb < scorea && scoreb < scorec)
	{
		//if (scorea < scorec)
		//	dtVcopy(out, va);
		dtVcopy(out, vb);
		return scoreb;
	}
	return scorec;
}

uint32 MonsterGridMgr::GetMaxScore(const float* va, const float* vb, uint32 radius, float* out)
{
	uint16 xa = (GRID_MID - va[2]) / MONSTER_GRID_SIZE;
	uint16 ya = (GRID_MID - va[0]) / MONSTER_GRID_SIZE;
	uint16 za = (GRID_MID - va[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xb = (GRID_MID - vb[2]) / MONSTER_GRID_SIZE;
	uint16 yb = (GRID_MID - vb[0]) / MONSTER_GRID_SIZE;
	uint16 zb = (GRID_MID - vb[1]) / MONSTER_GRID_HEIGHT_SIZE;
	if (xa == xb && ya == yb)
	{
		dtVlerp(out, va, vb, 0.5f);
		return GetScore(xa, ya, za, radius);
	}
	uint32 scorea = GetScore(xa, ya, za, radius);
	uint32 scoreb = GetScore(xb, yb, zb, radius);
	dtVlerp(out, va, vb, 0.5f);
	uint32 xc = (GRID_MID - out[2]) / MONSTER_GRID_SIZE;
	uint32 yc = (GRID_MID - out[0]) / MONSTER_GRID_SIZE;
	uint32 zc = (GRID_MID - out[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint32 scorec = ((xc == xa && yc == ya) ? scorea : ((xc == xb && yc == yb) ? scoreb : GetScore(xc, yc, zc, radius)));
	if (scorea > scoreb && scorea > scorec)
	{
		//if (scoreb < scorec)//best point
		//	dtVcopy(out, vb);
		return scorea;
	}
	if (scoreb > scorea && scoreb > scorec)
	{
		//if (scorea < scorec)
		//	dtVcopy(out, va);
		return scoreb;
	}
	return scorec;
}
uint32 MonsterGridMgr::GetMinScore(const float* va, const float* vb, uint32 radius, float* out)
{
	uint16 xa = (GRID_MID - va[2]) / MONSTER_GRID_SIZE;
	uint16 ya = (GRID_MID - va[0]) / MONSTER_GRID_SIZE;
	uint16 za = (GRID_MID - va[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xb = (GRID_MID - vb[2]) / MONSTER_GRID_SIZE;
	uint16 yb = (GRID_MID - vb[0]) / MONSTER_GRID_SIZE;
	uint16 zb = (GRID_MID - vb[1]) / MONSTER_GRID_HEIGHT_SIZE;
	if (xa == xb && ya == yb)
	{
		dtVlerp(out, va, vb, 0.5f);
		return GetScore(xa, ya, za, radius);
	}
	uint32 scorea = GetScore(xa, ya, za, radius);
	uint32 scoreb = GetScore(xb, yb, zb, radius);
	dtVlerp(out, va, vb, 0.5f);
	uint32 xc = (GRID_MID - out[2]) / MONSTER_GRID_SIZE;
	uint32 yc = (GRID_MID - out[0]) / MONSTER_GRID_SIZE;
	uint32 zc = (GRID_MID - out[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint32 scorec = ((xc == xa && yc == ya) ? scorea : ((xc == xb && yc == yb) ? scoreb : GetScore(xc, yc, zc, radius)));
	if (scorea < scoreb && scorea < scorec)
	{
		dtVcopy(out, va);
		return scorea;
	}
	if (scoreb < scorea && scoreb < scorec)
	{
		dtVcopy(out, vb);
		return scoreb;
	}
	return scorec;
}


inline uint32 MonsterGridMgr::GetScore(uint16 xfrom, uint16 yfrom, uint16 zfrom, uint16 xto, uint16 yto, uint16 zto, const float* from, const float* to, float distance, uint32 radius)
{
	const static float MID_CHECK_DISTANCE = 2 * MONSTER_GRID_SIZE;

	if (xfrom == xto && yfrom == yto)
		return 0;

	std::map<uint64, uint32> visited;
	uint32 len = 0;

	uint16 xmin = xfrom - radius;
	if (xmin < 0) xmin = 0;
	uint16 xmax = xfrom + radius;
	uint16 ymin = yfrom - radius;
	if (ymin < 0) ymin = 0;
	uint16 ymax = yfrom + radius;
	uint32 score = 0;
	uint64 grid = 0;
	/*for (uint16 x = xmin; x <= xmax; x++)
	{
		for (uint16 y = ymin; y <= ymax; y++)
		{
			uint64 xy = (((uint32)y) << 16) | ((uint32)x);
			GetScore(((((uint64)zfrom)) << 32) | xy, &visited);
			GetScore(((((uint64)(zfrom) + 1)) << 32) | xy, &visited);
			GetScore((((uint64)(zfrom - 1)) << 32) | xy, &visited);
		}
	}*/
	xmin = xto - radius;
	if (xmin < 0) xmin = 0;
	xmax = xto + radius;
	ymin = yto - radius;
	if (ymin < 0) ymin = 0;
	ymax = yto + radius;

	uint32 counted = 0;
	for (uint16 x = xmin; x <= xmax; x++)
	{
		for (uint16 y = ymin; y <= ymax; y++)
		{
			uint32 d = abs(xto - x) + abs(yto - y);
			uint64 xy = (((uint32)y) << 16) | ((uint32)x);
			grid = (((uint64)(zto)) << 32) | xy;
			score += ScoreCalculateDangerCheck(GetScore(grid, &visited, counted), d);
			score += ScoreCalculateDangerCheck(GetScore((((((uint64)zto) + 1)) << 32) | xy, &visited, counted), d);
			score += ScoreCalculateDangerCheck(GetScore((((((uint64)zto) - 1)) << 32) | xy, &visited, counted), d);
		}
	}
	if (distance < MID_CHECK_DISTANCE)
		return score;
	uint16 xmid = (GRID_MID - ((from[2] + to[2]) / 2)) / MONSTER_GRID_SIZE;
	uint16 ymid = (GRID_MID - ((from[0] + to[0]) / 2)) / MONSTER_GRID_SIZE;
	uint16 zmid = (GRID_MID - ((from[1] + to[1]) / 2)) / MONSTER_GRID_HEIGHT_SIZE;
	if ((xmid == xfrom && ymid == yfrom) || (xmid == xto && ymid == yto))
		return score;

	xmin = xmid - radius;
	if (xmin < 0) xmin = 0;
	xmax = xmid + radius;
	ymin = ymid - radius;
	if (ymin < 0) ymin = 0;
	ymax = ymid + radius;
	for (uint16 x = xmin; x <= xmax; x++)
	{
		for (uint16 y = ymin; y <= ymax; y++)
		{
			uint32 d = abs(xmid - x) + abs(ymid - y);
			uint64 xy = (((uint32)y) << 16) | ((uint32)x);
			score += ScoreCalculateDangerCheck(GetScore((((uint64)(zmid)) << 32) | xy, &visited, counted), d);
			score += ScoreCalculateDangerCheck(GetScore((((((uint64)zmid) + 1)) << 32) | xy, &visited, counted), d);
			score += ScoreCalculateDangerCheck(GetScore((((((uint64)zmid) - 1)) << 32) | xy, &visited, counted), d);
		}
	}
	return score;
}

uint32 MonsterGridMgr::GetScore(const float* from, const float* to, float distance, uint32 radius)
{
	uint16 xfrom = (GRID_MID - from[2]) / MONSTER_GRID_SIZE;
	uint16 yfrom = (GRID_MID - from[0]) / MONSTER_GRID_SIZE;
	uint16 zfrom = (GRID_MID - from[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xto = (GRID_MID - to[2]) / MONSTER_GRID_SIZE;
	uint16 yto = (GRID_MID - to[0]) / MONSTER_GRID_SIZE;
	uint16 zto = (GRID_MID - to[1]) / MONSTER_GRID_HEIGHT_SIZE;
	if (xfrom == xto && yfrom == yto)
		return 0;
	return GetScore(xfrom, yfrom, zfrom, xto, yto, zto, from, to, distance, radius);
}
/*uint32 MonsterGridMgr::GetMaxPosition(const float* from_c, const float* from_s, const float* pa, const float* pb, float* out_c, float* out_s, uint32 radius)
{
	const static float MID_CHECK_DISTANCE = MONSTER_GRID_SIZE * MONSTER_GRID_SIZE;

	uint16 xfrom = (GRID_MID - from_s[2]) / MONSTER_GRID_SIZE;
	uint16 yfrom = (GRID_MID - from_s[0]) / MONSTER_GRID_SIZE;
	uint16 zfrom = (GRID_MID - from_s[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xa = (GRID_MID - pa[2]) / MONSTER_GRID_SIZE;
	uint16 ya = (GRID_MID - pa[0]) / MONSTER_GRID_SIZE;
	uint16 za = (GRID_MID - pa[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xb = (GRID_MID - pb[2]) / MONSTER_GRID_SIZE;
	uint16 yb = (GRID_MID - pb[0]) / MONSTER_GRID_SIZE;
	uint16 zb = (GRID_MID - pb[1]) / MONSTER_GRID_HEIGHT_SIZE;

	dtVlerp(out_c, pa, pb, 0.5f);
	dtVcopy(out_s, out_c);
	if (xfrom == xa && yfrom == ya && xfrom == xb && yfrom == yb)
	{
		return 0;
	}
	uint16 xc = (GRID_MID - out_c[2]) / MONSTER_GRID_SIZE;
	uint16 yc = (GRID_MID - out_c[0]) / MONSTER_GRID_SIZE;
	uint16 zc = (GRID_MID - out_c[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint32 scorea = GetScore(xa, ya, za, radius);
	uint32 scoreb = (xa == xb && ya == yb) ? scorea : GetScore(xb, yb, zb, radius);
	uint32 scorec = ((xc == xa && yc == ya) ? scorea : ((xc == xb && yc == yb) ? scoreb : GetScore(xc, yc, zc, radius)));
	uint32 score = scorec;
	if (scorea > scoreb && scorea > scorec)
	{
		if (xfrom == xa && yfrom == ya)
		{
			if (scoreb > scorec || (xfrom == xc && yfrom == yc))//because a and b at different grid
			{
				xc = xb;
				yc = yb;
				zc = zb;
				score = scoreb;
				dtVcopy(out_s, pb);
			}
		}
		else
		{
			xc = xa;
			yc = ya;
			zc = za;
			score = scorea;
			dtVcopy(out_s, pa);
		}
	}
	else if (scoreb > scorea && scoreb > scorec)
	{
		if (xfrom == xb && yfrom == yb)
		{
			if (scorea > scorec || (xfrom == xc && yfrom == yc))//because a and b at different grid
			{
				xc = xa;
				yc = ya;
				zc = za;
				score = scorea;
				dtVcopy(out_s, pa);
			}
		}
		else
		{
			xc = xb;
			yc = yb;
			zc = zb;
			score = scoreb;
			dtVcopy(out_s, pb);
		}
	}
	else
	{
		if (xfrom == xc && yfrom == yc)
		{
			if (scorea > scoreb || (xfrom == xb && yfrom == yb))//because a and b at different grid
			{
				xc = xa;
				yc = ya;
				zc = za;
				score = scorea;
				dtVcopy(out_s, pa);
			}
			else
			{
				xc = xb;
				yc = yb;
				zc = zb;
				score = scoreb;
				dtVcopy(out_s, pb);
			}
		}
		else
			dtVcopy(out_s, out_c);
	}
	//dtVcopy(out, pc);
	//return GetScore(from, out, *distance, radius);
	float distance = dtVdist2DSqr(from_s, out_s);

	if (distance < MID_CHECK_DISTANCE)
		return score;
	float pos[3];
	dtVlerp(pos, from_s, out_s, 0.5f);
	uint16 xmid = (GRID_MID - pos[2]) / MONSTER_GRID_SIZE;
	uint16 ymid = (GRID_MID - pos[0]) / MONSTER_GRID_SIZE;
	uint16 zmid = (GRID_MID - pos[1]) / MONSTER_GRID_HEIGHT_SIZE;
	if ((xmid == xfrom && ymid == yfrom) || (xmid == xc && ymid == yc))
		return score;
	return score + GetScore(xmid, ymid, zmid, radius);
}*/

#define MAX_REF_SIZE  32
struct PolyScore
{
	GridRef from;
	uint8 scored;
};
struct GridDist
{
	GridRef ref;
	uint8 dist;
	uint8 scored;
};
int MonsterGridMgr::GetPolyScore(const unsigned short* idx, int nidx, const float* verts, uint32 radius, GridCache& cache, int ci)
{
	uint16 minx = -1, miny = -1, maxx = 0, maxy = 0;
	GridRef refs[MAX_REF_SIZE] = { 0 };
	int32 refSize = 0;
	float tc[3] = { 0.f };
	float bc[3] = { 0.f };


	for (int j = 0; j < nidx; ++j)
	{
		const float* v = &verts[idx[j] * 3];
		tc[0] += v[0];
		tc[1] += v[1];
		tc[2] += v[2];

		uint16 xa = (GRID_MID - v[2]) / MONSTER_GRID_SIZE;
		uint16 ya = (GRID_MID - v[0]) / MONSTER_GRID_SIZE;
		uint16 za = (GRID_MID - v[1]) / MONSTER_GRID_HEIGHT_SIZE;
		if (xa > maxx)
			maxx = xa;
		if (xa < minx)
			minx = xa;
		if (ya > maxy)
			maxy = ya;
		if (ya < miny)
			miny = ya;
		uint64 ref = (((uint64)za) << 32) | (((uint32)ya) << 16) | ((uint32)xa);
		int i = 0;
		for (; i < refSize; i++)
		{
			if (refs[i].ref == ref)
				break;
		}
		if (i == refSize)
		{
			ASSERT(refSize < MAX_REF_SIZE);
			refs[refSize++].ref = ref;
		}
	}
	const float s = 1.0f / nidx;
	tc[0] *= s;
	tc[1] *= s;
	tc[2] *= s;

	const float *last = &verts[idx[0] * 3];
	for (int i = 1; i < nidx; i++)
	{
		const float* v = &verts[idx[i] * 3];
		bc[0] = (last[0] + v[0]) * 0.5;
		bc[1] = (last[1] + v[1]) * 0.5;
		bc[2] = (last[2] + v[2]) * 0.5;
		uint16 xa = (GRID_MID - bc[2]) / MONSTER_GRID_SIZE;
		uint16 ya = (GRID_MID - bc[0]) / MONSTER_GRID_SIZE;
		uint16 za = (GRID_MID - bc[1]) / MONSTER_GRID_HEIGHT_SIZE;
		uint64 ref = (((uint64)za) << 32) | (((uint32)ya) << 16) | ((uint32)xa);
		int j = 0;
		for (; j < refSize; j++)
		{
			if (refs[j].ref == ref)
				break;
		}
		if (j == refSize)
		{
			ASSERT(refSize < MAX_REF_SIZE);
			refs[refSize++].ref = ref;
		}

		bc[0] = (tc[0] + bc[0]) * 0.5;
		bc[1] = (tc[1] + bc[1]) * 0.5;
		bc[2] = (tc[2] + bc[2]) * 0.5;
		xa = (GRID_MID - bc[2]) / MONSTER_GRID_SIZE;
		ya = (GRID_MID - bc[0]) / MONSTER_GRID_SIZE;
		za = (GRID_MID - bc[1]) / MONSTER_GRID_HEIGHT_SIZE;
		ref = (((uint64)za) << 32) | (((uint32)ya) << 16) | ((uint32)xa);
		j = 0;
		for (; j < refSize; j++)
		{
			if (refs[j].ref == ref)
				break;
		}
		if (j == refSize)
		{
			ASSERT(refSize < MAX_REF_SIZE);
			refs[refSize++].ref = ref;
		}

		last = v;
	}
	uint16 xa = (GRID_MID - tc[2]) / MONSTER_GRID_SIZE;
	uint16 ya = (GRID_MID - tc[0]) / MONSTER_GRID_SIZE;
	uint16 za = (GRID_MID - tc[1]) / MONSTER_GRID_HEIGHT_SIZE;
	uint64 ref = (((uint64)za) << 32) | (((uint32)ya) << 16) | ((uint32)xa);
	int j = 0;
	for (; j < refSize; j++)
	{
		if (refs[j].ref == ref)
			break;
	}
	if (j == refSize)
	{
		ASSERT(refSize < MAX_REF_SIZE);
		refs[refSize++].ref = ref;
	}


	if (minx < radius)
		minx = 0;
	else
		minx -= radius;
	if (miny < radius)
		miny = 0;
	else
		miny -= radius;
	maxx += radius;
	maxy += radius;


#define MAX_LENGTH 16
	//get the score
	int score = 0;
	GridDist linked[MAX_LENGTH] = { 0 };
	int distIndex = 0;

	for (std::map<uint64, MonsterGrid>::iterator ite = grids.begin(); ite != grids.end(); ite++)
	{
		if (ite->second.score == 0)
			continue;

		GridRef ref, refIte;
		refIte.ref = ref.ref = ite->first;
		if (refIte.x < minx || refIte.x > maxx || refIte.y < miny || refIte.y > maxy)
			continue;
		uint16 minr = radius + 1;
		for (int i = 0; i < refSize; i++)
		{
			if (refs[i].z > refIte.z ? (refs[i].z - refIte.z) > 1 : (refIte.z - refs[i].z) > 1)//vertical compare
				continue;
			int16 dx = refs[i].x - refIte.x; if (dx < 0) dx = -dx;
			int16 dy = refs[i].y - refIte.y; if (dy < 0) dy = -dy;
			if (dx >= minr || dy >= minr)
				continue;
			uint32 d = g_dist[dx][dy];
			if (d >= minr)
				continue;
			minr = d;
			ref.ref = refs[i].ref;

		}
		if (minr == radius + 1)
			continue;
		if (ite->second.linked)
		{
			linked[distIndex].ref.ref = ite->first;
			linked[distIndex++].dist = minr;
			continue;
		}
		if (ite->second.score > 0)
		{
			uint32 s = ScoreCalculatePathCheck(ite->second.score, minr);
			cache.Add(ite->first, s, ci);
			score += s;
		}
	}
	for (int i = 0; i < distIndex; i++)
	{
		if (linked[i].scored)
			continue;

		std::map<uint64, MonsterGrid>::iterator thisgrid = grids.find(linked[i].ref.ref);
		int mind = linked[i].dist;
		//find the shortest
		MonsterGrid* pGrid = &thisgrid->second;
		while (true)
		{
			for (int j = i + 1; j < distIndex; j++)
			{
				if (pGrid->linked == linked[j].ref.ref)
				{
					if (linked[j].dist < mind)
						mind = linked[j].dist;
					break;
				}
			}
			std::map<uint64, MonsterGrid>::iterator k = grids.find(pGrid->linked);
			pGrid = &k->second;
			if (pGrid->linked == linked[i].ref.ref)
				break;
		}

		int s = ScoreCalculatePathCheck(thisgrid->second.score, mind);
		cache.Add(thisgrid->first, s, ci);
		score += s;
		linked[i].scored = true;

		pGrid = &thisgrid->second;
		while (true)
		{
			for (int j = i + 1; j < distIndex; j++)
			{
				if (pGrid->linked == linked[j].ref.ref)
				{
					linked[j].scored = true;
					break;
				}
			}
			std::map<uint64, MonsterGrid>::iterator k = grids.find(pGrid->linked);
			pGrid = &k->second;

			int s = ScoreCalculatePathCheck(pGrid->score, mind);
			cache.Add(k->first, s, ci);
			score += s;

			if (pGrid->linked == linked[i].ref.ref)
				break;
		}

	}

/*	ASSERT(radius <= 8);
	PolyScore refArray[MAX_LENGTH * 8] = { 0 };
	ASSERT((maxx - minx + 1) * (maxy - miny + 1) <= 256);
	for (uint16 x = minx; x <= maxx; x++) 
	for (uint16 y = miny; y <= maxy; y++)
	{
		uint16 minr = radius + 1;
		GridRef ref = { 0 };
		for (int i = 0; i < refSize; i++)
		{
			int16 dx = refs[i].x - x; if (dx < 0) dx = -dx;
			int16 dy = refs[i].y - y; if (dy < 0) dy = -dy;
			if (dx >= minr || dy >= miny)
				continue;
			uint32 d = g_dist[dx][dy];
			if (d >= minr)
				continue;
			minr = d;
			ref.ref = refs[i].ref;

		}
		if (minr == radius + 1)
			continue;
		int i = 0;
		for (; i < MAX_LENGTH; i++)
		{
			if (refArray[minr * MAX_LENGTH + i].from.ref == 0)
			{
				refArray[minr * MAX_LENGTH + i].from.x = x;
				refArray[minr * MAX_LENGTH + i].from.y = y;
				refArray[minr * MAX_LENGTH + i].from.z = ref.z;
				break;
			}
		}
		ASSERT(i < MAX_LENGTH);
	}

	for (int i = 0; i <= radius; i++)
	for (int j = 0; j < MAX_LENGTH; j++)
	{
		int index = i * MAX_LENGTH + j;
		if (refArray[index].from.ref == 0)
			break;
		if (refArray[index].scored)//linked grids has already calculated
			continue;

		uint32 s = 0;
		MonsterGrid* pGrid = NULL;
		std::map<uint64, MonsterGrid>::iterator ite = grids.find(refArray[index].from.ref);
		if (ite != grids.end())
		{
			s = ite->second.score;
			pGrid = &ite->second;
		}
		refArray[index].from.z++;
		ite = grids.find(refArray[index].from.ref);
		if (ite != grids.end())
		{
			s = ite->second.score;
			if (pGrid != NULL)
				pGrid = &ite->second;
		}
		refArray[index].from.z -= 2;
		ite = grids.find(refArray[index].from.ref);
		if (ite != grids.end())
		{
			s = ite->second.score;
			if (pGrid != NULL)
				pGrid = &ite->second;
		}
		if (s > 0)
		{
			s = ScoreCalculate(s, i);
			cache.Add(ite->first, s, ci);
			score += s;
		}
		while (pGrid->linked && pGrid->linked != refArray[index].from.ref)
		{
			std::map<uint64, MonsterGrid>::iterator k = grids.find(pGrid->linked);
			if (k != grids.end())
			{
				//mark linked grid as scored
				//never do it twice
				bool found = false;
				for (int i = 0; i <= radius; i++)
				{
					for (int j = 0; j < MAX_LENGTH; j++)
					{
						int index = i * MAX_LENGTH + j;
						if (refArray[index].from.ref == 0)
							break;
						if (refArray[index].from.ref == pGrid->linked)//found the linked grid
						{
							found = true;
							refArray[index].scored = true;
							break;
						}
					}
					if (found)
						break;

				}
				s = ScoreCalculate(k->second.score, i);
				cache.Add(k->first, s, ci);
				score += s;
				//s += i->second.score;
				pGrid = &k->second;
			}
			else
				break;
		}
		//score += ScoreCalculate(s, i);

	}*/
	return score;

}

uint32 MonsterGridMgr::IsDangerAround(float x, float y, float z, float fradius)
{
	uint16 xx = (GRID_MID - x) / MONSTER_GRID_SIZE;
	uint16 yy = (GRID_MID - y) / MONSTER_GRID_SIZE;
	uint16 zz = (GRID_MID - z) / MONSTER_GRID_HEIGHT_SIZE;

	uint32 radius = fradius / MONSTER_GRID_SIZE;
	if (fradius > radius * MONSTER_GRID_SIZE)
		radius += 1;
	uint32 result = 0;
	m_cs.Lock();
	result = GetScore(xx, yy, zz, radius);
	m_cs.Unlock();
	return result;
}
static int8 bias[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
static int8 bouns[4][4] = { {0, 1, 0, -1}, {1, 0, -1, 0}, {0, 1, 0, -1}, {1, 0, -1, 0} };
static int8 cornor[4][2] = { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };

WoWGUID MonsterGridMgr::GetFirstUnit(float x, float y, float z, uint32 radius)
{
	uint32 xx = (GRID_MID - x) / MONSTER_GRID_SIZE;
	uint32 yy = (GRID_MID - y) / MONSTER_GRID_SIZE;
	uint32 zz = (GRID_MID - z) / MONSTER_GRID_HEIGHT_SIZE;
	//uint64 grid = (((uint64)(uint16)(z / MONSTER_GRID_SIZE)) << 32);
	uint64 grid = 0;

	WoWGUID result;
	m_cs.Lock();
	uint32 depth = 0;
	for (; depth <= radius; depth++)
	{
		for (int i = 0; i < 4; i++)
		{
			uint32 newx = xx + bias[i][0] * depth;
			uint32 newy = yy + bias[i][1] * depth;
			if (newx >= 0 && newy >= 0)
			{
				uint64 xy = (((uint32)newy) << 16) | ((uint32)newx);
				grid = (((uint64)(zz)) << 32) | xy;
				std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
				if (i != grids.end())
				{
					result = i->second.GetFirstUnit();
					if (!result.IsEmpty())
					{
						m_cs.Unlock();
						return result;
					}
				}
				grid = (((((uint64)zz) + 1)) << 32) | xy;
				i = grids.find(grid);
				if (i != grids.end())
				{
					result = i->second.GetFirstUnit();
					if (!result.IsEmpty())
					{
						m_cs.Unlock();
						return result;
					}
				}
				grid = (((((uint64)zz) - 1)) << 32) | xy;
				i = grids.find(grid);
				if (i != grids.end())
				{
					result = i->second.GetFirstUnit();
					if (!result.IsEmpty())
					{
						m_cs.Unlock();
						return result;
					}
				}
			}
			if (depth == 0)
				break;
			for (int j = 1; j < depth; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					uint32 dx = newx + bouns[i * 2 + k * 2][0] * j;
					uint32 dy = newy + bouns[i * 2 + k * 2][1] * j;
					if (dx >= 0 && dy >= 0)
					{
						uint64 xy = (((uint32)dy) << 16) | ((uint32)dx);
						grid = (((uint64)(zz)) << 32) | xy;
						std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
						if (i != grids.end())
						{
							result = i->second.GetFirstUnit();
							if (!result.IsEmpty())
							{
								m_cs.Unlock();
								return result;
							}
						}
						grid = (((((uint64)zz) + 1)) << 32) | xy;
						i = grids.find(grid);
						if (i != grids.end())
						{
							result = i->second.GetFirstUnit();
							if (!result.IsEmpty())
							{
								m_cs.Unlock();
								return result;
							}
						}
						grid = (((((uint64)zz) - 1)) << 32) | xy;
						i = grids.find(grid);
						if (i != grids.end())
						{
							result = i->second.GetFirstUnit();
							if (!result.IsEmpty())
							{
								m_cs.Unlock();
								return result;
							}
						}
					}
				}
			}
		}
		if (depth == 0)
			continue;
		//cornors
		for (int i = 0; i < 4; i++)
		{
			uint32 newx = xx + cornor[i][0] * depth;
			uint32 newy = yy + cornor[i][1] * depth;
			if (newx >= 0 && newy >= 0)
			{
				uint64 xy = (((uint32)newy) << 16) | ((uint32)newx);
				grid = (((uint64)(zz)) << 32) | xy;
				std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
				if (i != grids.end())
				{
					result = i->second.GetFirstUnit();
					if (!result.IsEmpty())
					{
						m_cs.Unlock();
						return result;
					}
				}
				grid = (((((uint64)zz) + 1)) << 32) | xy;
				i = grids.find(grid);
				if (i != grids.end())
				{
					result = i->second.GetFirstUnit();
					if (!result.IsEmpty())
					{
						m_cs.Unlock();
						return result;
					}
				}
				grid = (((((uint64)zz) - 1)) << 32) | xy;
				i = grids.find(grid);
				if (i != grids.end())
				{
					result = i->second.GetFirstUnit();
					if (!result.IsEmpty())
					{
						m_cs.Unlock();
						return result;
					}
				}
			}
		}
	}
	m_cs.Unlock();
	return result;
}

WoWGUID MonsterGridMgr::GetAroundMonsters(float x, float y, float z, uint32 radius, uint32& attackState, std::map<WoWGUID, uint32>& gathered)
{
	DWORD now = GetWoWTickCount();
	for (std::map<WoWGUID, uint32>::iterator i = gathered.begin(); i != gathered.end();)
	{
		if (now - i->second > 30000)
		{
			i = gathered.erase(i);
		}
		else
			i++;
	}

	uint32 xx = (GRID_MID - x) / MONSTER_GRID_SIZE;
	uint32 yy = (GRID_MID - y) / MONSTER_GRID_SIZE;
	uint32 zz = (GRID_MID - z) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xmin = xx - radius;
	if (xmin < 0) xmin = 0;
	uint16 xmax = xx + radius;
	uint16 ymin = yy - radius;
	if (ymin < 0) ymin = 0;
	uint16 ymax = yy + radius;

	WoWGUID result, result2, result3;
	uint32 d1 = 0x0FFFF;
	uint32 hitTick = -1;
	uint32 d3 = 0x0FFFF;
	uint32 d2 = 0x0FFFF;
	m_cs.Lock();

	uint8 MIN_MONSTERLEVEL = (*level) > 10 ? (*level) - 6 : 4;

	for (std::map<uint64, MonsterGrid>::iterator i = grids.begin(); i != grids.end(); i++)
	{
		GridRef ref;
		ref.ref = i->first;
		int zzz = zz - ref.z;
		if (zzz > 1 || zzz < -1)
			continue;
		if (ref.x < xmin || ref.x > xmax || ref.y < ymin || ref.y > ymax)
			continue;
		for (std::list<Unit*>::iterator j = i->second.units.begin(); j != i->second.units.end(); j++)
		{
			WoWGUID monster = (*j)->GetGUID();
			if (monster == target)
				continue;
			if (uint32 attackme = (*j)->WillAttackMe(*level, x, y, z))
			{
				//if (onlyClose && attackme == 1)
				//	continue;

				std::map<WoWGUID, uint32>::iterator k = gathered.find(monster);

				int16 dx = ref.x - xx; if (dx < 0) dx = -dx;
				int16 dy = ref.y - yy; if (dy < 0) dy = -dy;
				uint32 d = g_dist[dx][dy];

				if (attackme == 3 && (*j)->GetLevel() > MIN_MONSTERLEVEL)
				{
					//use time tick instead
					std::map<WoWGUID, uint32>::iterator ii = gathered.find(monster);
					if (ii != gathered.end())
					{
						if (ii->second < hitTick)
						{
							hitTick = ii->second;
							result3 = monster;
						}
					}
					else if (hitTick == -1)
					{
						if (d < d3)
						{
							result3 = monster;
							d3 = d;
						}
					}
				}

				if (k != gathered.end())
				{
					//cant reset this tick because we use it to check inevitable monsterss
					//k->second = now;
					/*if (d < mindd)
					{
						old = k->first;;
						mindd = d;
					}*/
					continue;
				}
				gathered[monster] = now;
				if (attackme == 2)
				{
					if (d < d2)
					{
						result2 = monster;
						d2 = d;
					}
				}
				if (d < d1)
				{
					result = monster;
					d1 = d;
				}
			}
		}
	}

	m_cs.Unlock();
	if (!result3.IsEmpty())
	{
		attackState = 3;
		return result3;
	}
	if (!result2.IsEmpty())
	{
		attackState = 2;
		return result2;
	}
	if (!result.IsEmpty())
		attackState = 1;
	return result;
}

MonsterGrid* MonsterGridMgr::FutureMonsterAround(float x, float y, float z, uint32 radius, uint32 miliseconds)
{
	m_cs.Lock();
	uint32 future = GetWoWTickCount() + miliseconds;
	WorldPosition wp;
	bool changed = true;
	uint32 xx = (GRID_MID - x) / MONSTER_GRID_SIZE;
	uint32 yy = (GRID_MID - y) / MONSTER_GRID_SIZE;
	uint32 zz = (GRID_MID - z) / MONSTER_GRID_HEIGHT_SIZE;
	uint16 xmin = xx - radius;
	if (xmin < 0) xmin = 0;
	uint16 xmax = xx + radius;
	uint16 ymin = yy - radius;
	if (ymin < 0) ymin = 0;
	uint16 ymax = yy + radius;
	uint16 LENGTH = (radius << 1) + 1;

	MonsterGrid* newgrids = new MonsterGrid[LENGTH * LENGTH]();

		for (std::map<uint64, MonsterGrid>::iterator i = grids.begin(); i != grids.end();)
		{
			MonsterGrid& grid = i->second;
			for (std::list<Unit*>::iterator j = grid.units.begin(); j != grid.units.end(); )
			{
				Unit* unit = *j;
				if (unit->threat == 0)
				{
					j++;
					continue;
				}
				if (unit->IsInCombat())
					wp = unit->GetPosition();
				else
					unit->UpdateFuturePosition(future, wp);
				{
					uint64 newGrid = ToGrid(wp);
					GridRef ref;
					ref.ref = newGrid;
					int zzz = zz - ref.z;
					if (zzz > 1 || zzz < -1)
					{
						j++;
						continue;
					}
					if (ref.x < xmin || ref.x > xmax || ref.y < ymin || ref.y > ymax)
					{
						j++;
						continue;
					}
					int myx = (ref.x - xx + radius);
					int myy = (ref.y - yy + radius);
					MonsterGrid* newgrid = &newgrids[myy * LENGTH + myx];
						//remove from the old grid
					newgrid->Add(unit, wp);
				}
				j++;
			}
			i++;
		}
		//make link
		int maxx = xx + radius;
		int maxy = yy + radius;
		for (int i = 0; i < LENGTH; i ++)
			for (int j = 0; j < LENGTH; j++)
			{
				uint16 myx = xx - radius + i;
				uint16 myy = yy - radius + j;
				uint64 id = (((uint64)myy) << 16) + myx;


				MonsterGrid& fromgrid = newgrids[j * LENGTH + i];
				if (fromgrid.score == 0)
					continue;
				for (int k = 0; k < 3; k++)
				{
					uint64 toid = k == 0 ? (((uint64)myy) << 16) + myx + 1 : (k == 1 ? (((uint64)myy + 1) << 16) + myx : (((uint64)myy + 1) << 16) + myx + 1);
					uint16 tox = toid & 0x0FFFF;
					uint16 toy = (toid >> 16) & 0x0FFFF;
					if (tox > maxx || toy > maxy)
							continue;
					MonsterGrid& togrid = newgrids[(toy + radius - yy) * LENGTH + tox + radius - xx];
					if (togrid.score == 0)
						continue;

					if (fmin(fabs(togrid.maxHeight - fromgrid.minHeight), fabs(fromgrid.maxHeight - togrid.minHeight)) > MONSTER_GRID_HEIGHT_SIZE)
						continue;
					if (fmin(fabs(togrid.maxX - fromgrid.minX), fabs(fromgrid.maxX - togrid.minX)) > 6.f)
						continue;
					if (fmin(fabs(togrid.maxY - fromgrid.minY), fabs(fromgrid.maxY - togrid.minY)) > 6.f)
						continue;

					MonsterGrid* pGrid = &togrid;
					while (pGrid->linked && pGrid->linked != id && pGrid->linked != toid)
					{
						uint16 x = (pGrid->linked & 0x0FFFF) - xx + radius;
						uint16 y = ((pGrid->linked >> 16) & 0x0FFFF) - yy + radius;
						//uint16 z = (pGrid->linked >> 32) & 0x0FFFF;
						pGrid = &newgrids[y * LENGTH + x];
					}
					if (pGrid->linked == id)//already
						continue;
					MonsterGrid* pfrom = &fromgrid;
					//uint64 idfrom = id;
					while (pfrom->linked && pfrom->linked != id)
					{
						//idfrom = pfrom->linked;
						uint16 x = (pfrom->linked & 0x0FFFF) - xx + radius;
						uint16 y = ((pfrom->linked >> 16) & 0x0FFFF) - yy + radius;
						//uint16 z = (pGrid->linked >> 32) & 0x0FFFF;
						pfrom = &newgrids[y * LENGTH + x];
					}
					pGrid->linked = id;//idfrom;
					//uint64 old = togrid.linked;
					//if (old == 0)
					//	old = toid;
					//togrid.linked = id;
					pfrom->linked = toid;
				}
			}
	m_cs.Unlock();
	return newgrids;
}

bool MonsterGridMgr::IsFutureMonsterSafe(const WoWGUID& monster, const WorldPosition& mpos, uint32 searchRadius, uint32 miliseconds)
{
	bool danger = false;
	MonsterGrid* newgrids = FutureMonsterAround(mpos.x, mpos.y, mpos.z, searchRadius, miliseconds);
	uint16 LENGTH = (searchRadius << 1) + 1;
	int xx = (GRID_MID - mpos.x) / MONSTER_GRID_SIZE;
	int yy = (GRID_MID - mpos.y) / MONSTER_GRID_SIZE;
	int zz = (GRID_MID - mpos.z) / MONSTER_GRID_HEIGHT_SIZE;
	int maxx = xx + searchRadius;
	int maxy = yy + searchRadius;
	uint32 score = 0;

	m_cs.Lock();

	uint32 depth = 0;
	for (; depth < DEFAULT_DANGER_RADIUS; depth++)
	{
		for (int i = 0; i < 4; i++)
		{
			uint32 newx = xx + bias[i][0] * depth;
			uint32 newy = yy + bias[i][1] * depth;
			MonsterGrid* grid = &newgrids[(newy + searchRadius - yy) * LENGTH + newx + searchRadius - xx];
			if (grid->score == 0)
				continue;
			uint64 id = (((uint64)newy) << 16) + newx;
			uint32 d = g_dist[abs((int)xx - (int)newx)][abs((int)yy - (int)newy)];
			if (d > DEFAULT_DANGER_RADIUS)
				continue;
			score += ScoreCalculateDangerCheck(grid->score, d);
			grid->score = 0;
			while (grid->linked && grid->linked != id)
			{
				uint16 x = (grid->linked & 0x0FFFF) + searchRadius - xx;
				uint16 y = ((grid->linked >> 16) & 0x0FFFF) + searchRadius - yy;
				grid = &newgrids[y * LENGTH + x];
				score += ScoreCalculateDangerCheck(grid->score, d);
				grid->score = 0;
			}

			if (depth == 0)
				break;
			for (int j = 1; j < depth; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					uint32 dx = newx + bouns[i * 2 + k * 2][0] * j;
					uint32 dy = newy + bouns[i * 2 + k * 2][1] * j;
					MonsterGrid* grid = &newgrids[(dy + searchRadius - yy) * LENGTH + dx + searchRadius - xx];
					if (grid->score == 0)
						continue;
					uint64 id = (((uint64)dy) << 16) + dx;
					uint32 d = g_dist[abs((int)xx - (int)dx)][abs((int)yy - (int)dy)];
					if (d > DEFAULT_DANGER_RADIUS)
						continue;
					score += ScoreCalculateDangerCheck(grid->score, d);
					grid->score = 0;
					while (grid->linked && grid->linked != id)
					{
						uint16 x = (grid->linked & 0x0FFFF) + searchRadius - xx;
						uint16 y = ((grid->linked >> 16) & 0x0FFFF) + searchRadius - yy;
						grid = &newgrids[y * LENGTH + x];
						score += ScoreCalculateDangerCheck(grid->score, d);
						grid->score = 0;
					}
				}
			}
		}
		if (depth == 0)
			continue;
		//cornors
		for (int i = 0; i < 4; i++)
		{
			uint32 newx = xx + cornor[i][0] * depth;
			uint32 newy = yy + cornor[i][1] * depth;
			MonsterGrid* grid = &newgrids[(newy + searchRadius - yy) * LENGTH + newx + searchRadius - xx];
			if (grid->score == 0)
				continue;
			uint64 id = (((uint64)newy) << 16) + newx;
			uint32 d = g_dist[abs((int)xx - (int)newx)][abs((int)yy - (int)newy)];
			if (d > DEFAULT_DANGER_RADIUS)
				continue;
			score += ScoreCalculateDangerCheck(grid->score, d);
			grid->score = 0;

			while (grid->linked && grid->linked != id)
			{
				uint16 x = (grid->linked & 0x0FFFF) + searchRadius - xx;
				uint16 y = ((grid->linked >> 16) & 0x0FFFF) + searchRadius - yy;
				grid = &newgrids[y * LENGTH + x];
				score += ScoreCalculateDangerCheck(grid->score, d);
				grid->score = 0;
			}
		}
	}

	m_cs.Unlock();

	delete[] newgrids;

	if (score && health && *health)
		danger = Unit::IsDangerous(score, *health);

	return !danger;
}
inline float dtDistancePtSegSqr2D(float fromx, float fromy, float fromz, 
							float tox, float toy, float toz,
	const WorldPosition &upos)
{
	float t;
	float pqx = tox - fromx;
	float pqy = toy - fromy;
	float dx = upos.x - fromx;
	float dy = upos.y - fromy;
	float d = pqx * pqx + pqy * pqy;
	t = pqx * dx + pqy * dy;
	if (d > 0) t /= d;
	if (t < 0) return 0.f;//t = 0;
	else if (t > 1) return 0.f;// t = 1;
	dx = fromx + t * pqx - upos.x;
	dy = fromy + t * pqy - upos.y;
	return dx * dx + dy * dy;
}
WoWGUID MonsterGridMgr::GetMonsterOnThePath(float fromx, float fromy, float fromz, float tox, float toy, float toz, uint32 targetlevel)
{
	int x1 = (GRID_MID - fromx) / MONSTER_GRID_SIZE;
	int y1 = (GRID_MID - fromy) / MONSTER_GRID_SIZE;
	int z1 = (GRID_MID - fromz) / MONSTER_GRID_HEIGHT_SIZE;
	int x2 = (GRID_MID - tox) / MONSTER_GRID_SIZE;
	int y2 = (GRID_MID - toy) / MONSTER_GRID_SIZE;
	int z2 = (GRID_MID - toz) / MONSTER_GRID_HEIGHT_SIZE;
	int startx = min(x1, x2) - 1;
	int endx = max(x1, x2) + 1;
	int starty = min(y1, y2) - 1;
	int endy = max(y1, y2) + 1;
	int startz = min(z1, z2) - 1;
	int endz = max(z1, z2) + 1;

	float closed = FLT_MAX;
	WoWGUID result;

	m_cs.Lock();
	for (std::map<uint64, MonsterGrid>::iterator i = grids.begin(); i != grids.end(); i++)
	{
		GridRef ref;
		ref.ref = i->first;
		if (ref.z > endz || ref.z < startz)
			continue;
		if (ref.x < startx || ref.x > endx || ref.y < starty || ref.y > endy)
			continue;
		for (std::list<Unit*>::iterator j = i->second.units.begin(); j != i->second.units.end(); j++)
		{
			WoWGUID monster = (*j)->GetGUID();
			if (monster == target)
				continue;
			if (!(*j)->WillAttackMe())
				continue;
			//if monster close to target, believe they are bond
			WorldPosition upos = (*j)->GetPosition();
			float d = (upos.x - endx) * (upos.x - endx) + (upos.y - endy) * (upos.y - endy);
			const static float BIND_RADIUS = 6.66 * 6.66;
			if (d < BIND_RADIUS)
				continue;

			int maxlevel = max((uint32)(*j)->GetLevel(), targetlevel);
			d = dtDistancePtSegSqr2D(fromx, fromy, fromz, tox, toy, toz, (*j)->GetPosition());
			if (d != 0.f && d < Unit::GetAttackSqr(*level, maxlevel))
			{
				float dd = (upos.x - fromx) * (upos.x - fromx) + (upos.y - fromy) * (upos.y - fromy);
				if (dd < closed)
				{
					closed = dd;
					result = (*j)->GetGUID();
				}
			}
		}
	}
	m_cs.Unlock();
	return result;
}


