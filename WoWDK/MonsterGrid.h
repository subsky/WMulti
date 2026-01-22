#pragma once
#include "stdafx.h"
#include <afxmt.h>
#include "Object.h"
#include <map>
#include <list>
#include <set>

#define MONSTER_GRID_SIZE  6.66f
#define MONSTER_GRID_HEIGHT_SIZE  6.66f
#define LINK_SIZE			2
#define START_SCORE_LENGTH  2

#define DEFAULT_DANGER_RADIUS		4
#define SAFE_FIGHT_GROUND_RADIUS	4  
#define SAFE_GROUND_RADIUS			4
#define AREA_DANGER_RADIUS			12.f

#define DEFAULT_PATH_DEPTH 10

#define MAX_NODES 4096 * 4


const static float GRID_MID = 0.5f * 64.0f * 533.33333333f;


class GridCache
{
public:

	struct Cache
	{
		uint64 ref;
		int score;
	};
	union CacheIndex
	{
		struct
		{
			int index;
			int count;
		};
		int64 value;
	};
	int index = 1;

	const static int idx_size = MAX_NODES;
	const static int cache_size = idx_size * 4;
	Cache cache[cache_size];
	CacheIndex idxCache[idx_size] = { 0 };
#ifdef _DEBUG
	int max_length = 0;
	int max_idx = 0;
#endif
	void Reset()
	{
		memset(idxCache, 0, sizeof(idxCache));
		index = 1;

#ifdef _DEBUG
		max_length = 0;
		max_idx = 0;
#endif
	}

	bool HasCache(int idx)
	{
		return idx >= idx_size || idxCache[idx].index != 0;
	}
	int Get(int idx)
	{
		if (idx >= idx_size || idxCache[idx].index == 0 || idxCache[idx].index == -1 || idxCache[idx].count == 0)
			return 0;
		return cache[idxCache[idx].index + idxCache[idx].count - 1].score;
	}

	void Add(uint64 ref, int score, int idx)
	{
		if (score == -1)
		{
			if (idx < idx_size)
				idxCache[idx].index = -1;
			return;
		}
		ASSERT(index < cache_size);
		ASSERT(idx < idx_size);
		if (idxCache[idx].index == 0)
			idxCache[idx].index = index;
		cache[index].ref = ref;
		cache[index++].score = score;
		idxCache[idx].count ++;
		//ensure no gap
		ASSERT(idxCache[idx].index + idxCache[idx].count == index);
#ifdef _DEBUG
		if (idxCache[idx].count > max_length)
			max_length = idxCache[idx].count;
		if (idx > max_idx)
			max_idx = idx;
#endif
	}
	inline int correct(int idx, uint32 shift)
	{
		int score = 0;
		if (shift == 0 || shift == 1 || idxCache[idx].index == -1 || idxCache[idx].index == 0 || idxCache[idx].count == 0)
			return 0;
		for (int i = 0; i < idxCache[idx].count; i++)
		{
			if (cache[idxCache[idx].index + i].ref == 0)
				continue;
			if (shift == 4)
				cache[idxCache[idx].index + i].score = cache[idxCache[idx].index + i].score << 2;
			else if (shift == 3)
				cache[idxCache[idx].index + i].score += cache[idxCache[idx].index + i].score << 1;
			else if (shift == 2)
				cache[idxCache[idx].index + i].score += cache[idxCache[idx].index + i].score;
			score += cache[idxCache[idx].index + i].score;
		}
		return score;
	}

	inline uint32 calulate(int from, int *dest, int destSize)
	{
		int score = 0;
		if (from >= idx_size)
			return score;
		if (idxCache[from].index == -1)
			return 0;
		for (int i = 0; i < idxCache[from].count; i++)
		{
			uint64 ref = cache[idxCache[from].index + i].ref;
			if (ref == 0)//the poly score
				continue;
			int max = 0;
			for (int j = 0; j < destSize; j++)
			{
				if (dest[j] >= idx_size)
					continue;
				CacheIndex* d = &idxCache[dest[j]];
				if (d->index == -1)
					continue;
				for (int k = 0; k < d->count; k++)
				{
					if (ref == cache[d->index + k].ref)
					{
						if (max < cache[d->index + k].score)
							max = cache[d->index + k].score;
						break;
					}
				}
			}
			int s = cache[idxCache[from].index + i].score;
			if (max < s)
				score += s - max;
			//else already added in the path
		}
		return score;
	}
};

//2, 3, 4 need more difference
inline uint32 ScoreCalculatePathCheck(uint32 score, int d)
{
	ASSERT(d >= 0 && d <= 13);//max g_dist value
	if (score == 0)
		return score;
	if (d == 0)
		return score + score + score;//3
	if (d == 1)
		return score + score + score;//3
		//return score + score + (score >> 1);//2.5
	if (d == 2)
		return score + score + (score >> 1);//2.5
		//return score + score;//2
	if (d == 3)
		return score + score;//2
		//return score + (score >> 2);//1.25
	if (d == 4)
		return score >> 1;//0.5
	if (d == 5)
		return score >> 2;//0.25
	return score >> (d - START_SCORE_LENGTH);
}
inline uint32 ScoreCalculateDangerCheck(uint32 score, int d)
{
	if (score == 0)
		return score;
	if (d < 3)
		return score;
	if (d == 3 || d == 4)
		return score >> 1;
	return score >> (d - 4);
}
class MonsterGrid
{
public:
	MonsterGrid() 
	{
	}
	inline uint32 size()
	{
		return units.size();
	}

	void Add(Unit* unit, const WorldPosition& pos)
	{
		units.push_back(unit);
		score += unit->threat;
		guids[unit->GetGUID()] = 0;
		ASSERT(units.size() == guids.size());
		if (pos.z < minHeight)
			minHeight = pos.z;
		if (pos.z > maxHeight)
			maxHeight = pos.z;
		if (pos.x < minX)
			minX = pos.x;
		if (pos.x > maxX)
			maxX = pos.x;
		if (pos.y < minY)
			minY = pos.y;
		if (pos.y > maxY)
			maxY = pos.y;

	}
	void Remove(Unit* unit)
	{
		bool removed = false;
		minHeight = 100000.f;
		maxHeight = -100000.f;
		minX = 100000.f;
		maxX = -100000.f;
		minY = 100000.f;
		maxY = -100000.f;

		std::list<Unit*>::iterator i = units.begin();
		for (; i != units.end(); )
		{
			if (!removed && *i == unit)
			{
				i = units.erase(i);
				removed = true;
				score -= unit->threat;
				continue;
			}
			WorldPosition& pos = unit->GetPosition();
			if (pos.z < minHeight)
				minHeight = pos.z;
			if (pos.z > maxHeight)
				maxHeight = pos.z;
			if (pos.x < minX)
				minX = pos.x;
			if (pos.x > maxX)
				maxX = pos.x;
			if (pos.y < minY)
				minY = pos.y;
			if (pos.y > maxY)
				maxY = pos.y;

			i++;
		}
		guids.erase(unit->GetGUID());
		ASSERT(removed);
		ASSERT(units.size() == guids.size());

	}
	bool OnHealthUpdate(Unit* unit, uint32 health)
	{
		std::list<Unit*>::iterator i = units.begin();
		for (; i != units.end(); i++)
		{
			if (*i == unit)
			{
				score = score - unit->threat + health;
				return true;
			}
		}
		ASSERT(FALSE);
		return false;
	}
	inline uint32 GetScore(float x, float y, float z, float sqr, uint32& count);
	inline uint32 GetScore(uint32& count);
	//uint32 GetScore(const float *pos, uint32 level, bool checkDistance);
	WoWGUID GetFirstUnit();
	template<typename GridInfoCallback>
	WoWGUID Get(float *pos, GridInfoCallback& callback)
	{
		for (std::list<Unit*>::iterator i = units.begin(); i != units.end(); i++)
		{
			Unit* unit = *i;
			//const WorldPosition& upos = unit->GetPosition();
			//if (fabs(upos.z - pos[1]) > MONSTER_GRID_SIZE)
			//	continue;
			WoWGUID guid;
			if (unit->IsStateAttackable() && !unit->IsInCombat() && callback(guid = unit->GetGUID(), unit->GetEntry(), unit->GetPosition(), false))
			{
				if (pos)
				{
					const WorldPosition& upos = unit->GetPosition();
					pos[2] = upos.x;
					pos[0] = upos.y;
					pos[1] = upos.z;
				}
				return guid;
			}
		}
		return 0;
	}

	uint32 score = 0;

	uint64 linked = 0;
	uint32 lastUpdate = 0;

	float minHeight = 100000.f;
	float maxHeight = -100000.f;
	float minX = 100000.f;
	float maxX = -100000.f;
	float minY = 100000.f;
	float maxY = -100000.f;

	std::list<Unit*> units;
	std::map<WoWGUID, uint32> guids;


};

class GameObjectGrid
{
public:
	std::list<Unit*> units;

	void Add(GameObject* go)
	{
		gameObjects.push_back(go);
	}
	void Remove(GameObject* go)
	{
		bool removed = false;
		std::list<GameObject*>::iterator i = gameObjects.begin();
		for (; i != gameObjects.end(); i++)
		{
			if (*i == go)
			{
				gameObjects.erase(i);
				removed = true;
				break;
			}
		}
		//ASSERT(removed);
	}
	template<typename GridInfoCallback>
	WoWGUID Get(float* pos, GridInfoCallback& callback)
	{
		for (std::list<GameObject*>::iterator i = gameObjects.begin(); i != gameObjects.end(); i++)
		{
			GameObject* go = *i;
			//const WorldPosition& upos = go->GetPosition();
			//if (fabs(upos.z - pos[1]) > MONSTER_GRID_SIZE)
			//	continue;
			WoWGUID guid;
			if (callback(guid = go->GetGUID(), go->GetEntry(), go->GetPosition(), true))
			{
				if (pos)
				{
					const WorldPosition& upos = go->GetPosition();
					pos[2] = upos.x;
					pos[0] = upos.y;
					pos[1] = upos.z;
				}
				return guid;
			}
		}
		return 0;
	}

	std::list<GameObject*> gameObjects;

};

struct FuturePosition
{
	WoWGUID guid;
	uint32 threat;
	WorldPosition pos;
};

union GridRef
{
	struct
	{
		uint16 x;
		uint16 y;
		uint32 z;
	};
	uint64 ref;
};

#include "IGameLog.h"
class MonsterGridMgr
{
public:
	MonsterGridMgr(CCriticalSection& cs, IGameLog& log) : m_cs(cs), m_log(log) {};
	void Reset() 
	{ 
		grids.clear(); 
		myPos = NULL;
		level = NULL;
		lastMonsterCloseTick = 0;
		allMonsters.clear();
	}

	void Add(Unit* unit);
	void Remove(Unit* unit);
	void Remove(uint64 grid, Unit* unit);
	void OnUnitCreate(Unit* unit);
	void OnHealthUpdate(Unit* unit, uint32 health);
	void OnCombatChanged(Unit* unit, uint32 value);

	void Add(GameObject* go);
	void Remove(GameObject* go);
	void Remove(uint64 grid, GameObject* go);


	void Update(Unit* unit, const WorldPosition& from, const WorldPosition& to);
	void UpdateMonstersPositions(uint32 now = 0);
	void UpdateCloseMonstersPositions(uint32 now = 0);

	void AddLinkInfo(uint64 gid, MonsterGrid& grid);
	void BreakLink(uint64 gid, MonsterGrid& grid);
	uint32 GetMinDistScore(const float* va, const float* vb, uint32 radius, float* out);

	uint32 GetMaxScore(const float* va, const float* vb, uint32 radius, float* out);
	uint32 GetMinScore(const float* va, const float* vb, uint32 radius, float* out);
	uint32 GetScore(const float* to, uint32 radius);
	uint32 GetScore(const float* from, const float *to, float distance, uint32 radius);
	//uint32 GetMaxPosition(const float* from_c, const float * from_s, const float* pa, const float* pb, float* out_c, float* out_s, uint32 radius);
	int GetPolyScore(const unsigned short* idx, int nidx, const float* verts, uint32 radius, GridCache &cache, int ci);
	uint32 IsDangerAround(float x, float y, float z, float radius);
	WoWGUID GetFirstUnit(float x, float y, float z, uint32 radius);
	WoWGUID GetAroundMonsters(float x, float y, float z, uint32 radius, uint32& attackState, std::map<WoWGUID, uint32>& gathered);

	MonsterGrid* FutureMonsterAround(float x, float y, float z, uint32 radius, uint32 miliseconds);
	bool IsFutureMonsterSafe(const WoWGUID& monster, const WorldPosition& mpos, uint32 searchRadius, uint32 miliseconds);

	WoWGUID GetMonsterOnThePath(float fromx, float fromy, float fromz, float tox, float toy, float toz, uint32 targetlevel);

	inline uint32 GetHealth()
	{
		return *health;
	}

	void SetTarget(Unit *unit, Unit *old);
	WoWGUID GetTarget() { return target; }

	uint64 ToGrid(float x, float y, float z)
	{
		const float mid = 0.5f * 64.0f * 533.33333333f;
		x = mid - x;
		y = mid - y;
		z = mid - z;

		return (((uint64)(uint16)(z / MONSTER_GRID_HEIGHT_SIZE)) << 32) | (((uint32)(uint16)(y / MONSTER_GRID_SIZE)) << 16) | ((uint32)(uint16)(x / MONSTER_GRID_SIZE));
	};
	uint64 ToGrid(const WorldPosition &pos)
	{
		return ToGrid(pos.x, pos.y, pos.z);
	};
	void SetLevel(uint32 *lvl)
	{
		level = lvl;
	}
	void SetHealth(uint32* h)
	{
		health = h;
	}
	void SetPosition(const WorldPosition* pos)
	{
		myPos = pos;
	}
	uint32 GetLastMonsterCloseTick()
	{
		return lastMonsterCloseTick;
	}

	template<typename GridInfoCallback>
	uint32 GetGridInfo(const float* from, const float* left, const float* right, float* out, float* distance, WoWGUID* obj, float* objpos, GridInfoCallback& callback, uint32 radius)
	{
		uint32 health = *this->health;
		uint16 xfrom = (GRID_MID - from[2]) / MONSTER_GRID_SIZE;
		uint16 yfrom = (GRID_MID - from[0]) / MONSTER_GRID_SIZE;
		uint16 zfrom = (GRID_MID - from[1]) / MONSTER_GRID_HEIGHT_SIZE;
		uint16 xleft = (GRID_MID - left[2]) / MONSTER_GRID_SIZE;
		uint16 yleft = (GRID_MID - left[0]) / MONSTER_GRID_SIZE;
		uint16 zleft = (GRID_MID - left[1]) / MONSTER_GRID_HEIGHT_SIZE;
		uint16 xright = (GRID_MID - right[2]) / MONSTER_GRID_SIZE;
		uint16 yright = (GRID_MID - right[0]) / MONSTER_GRID_SIZE;
		uint16 zright = (GRID_MID - right[1]) / MONSTER_GRID_HEIGHT_SIZE;

		/*if ((abs(xleft - 0x08a3) < 3 && abs(yleft - 0x6c4) < 3)
			|| (abs(xright - 0x08a3) < 3 && abs(yright - 0x6c4) < 3))
			int i = 0;*/

		*distance = 0;
		uint32 scoreleft = GetObject(xfrom, yfrom, zfrom, xleft, yleft, zleft, from, left, distance, obj, objpos, callback, radius);
		if (!obj->IsEmpty() && (!health || !Unit::IsDangerous(scoreleft, health)))
		{
			if (xright == xleft && yright == yleft)
				dtVlerp(out, left, right, 0.5f);
			else
				dtVcopy(out, left);
			return scoreleft;
		}
		if (xright == xleft && yright == yleft)
		{
			*obj = 0;
			dtVlerp(out, left, right, 0.5f);
			return scoreleft;
		}
		*obj = 0;
		uint32 scoreright = GetObject(xfrom, yfrom, zfrom, xright, yright, zright, from, right, distance, obj, objpos, callback, radius);
		if (!obj->IsEmpty() && (!health || !Unit::IsDangerous(scoreright, health)))
		{
			dtVcopy(out, right);
			return scoreright;
		}
		*obj = 0;
		dtVlerp(out, left, right, 0.5f);
		uint16 xc = (GRID_MID - out[2]) / MONSTER_GRID_SIZE;
		uint16 yc = (GRID_MID - out[0]) / MONSTER_GRID_SIZE;
		uint16 zc = (GRID_MID - out[1]) / MONSTER_GRID_HEIGHT_SIZE;
		uint32 scorec = ((xc == xleft && yc == yleft) ? scoreleft : ((xc == xright && yc == yright) ? scoreright : GetObject(xfrom, yfrom, zfrom, xc, yc, zc, from, out, distance, obj, objpos, callback, radius)));
		if (!obj->IsEmpty() && (!health || !Unit::IsDangerous(scorec, health)))
			return scorec;
		*obj = 0;
		if (scoreleft > scoreright && scoreleft > scorec)
		{
			if (scoreright < scorec)
				dtVcopy(out, right);
			return scoreleft;
		}
		if (scoreright > scoreleft && scoreright > scorec)
		{
			if (scoreleft < scorec)
				dtVcopy(out, left);
			return scoreright;
		}
		return scorec;
	}
	template<typename GridInfoCallback>
	uint32 GetGridInfo(const float* center, bool water, WoWGUID* obj, float* objpos, GridInfoCallback& callback, uint32 radius)
	{
		float minpos[3] = { 0.f };
		uint32 minscore = -1;
		WoWGUID minobj;
		const static uint32 CENTER_SIZE = 1;
		uint32 health = *this->health;
		uint16 xmid = (GRID_MID - center[2]) / MONSTER_GRID_SIZE;
		uint16 ymid = (GRID_MID - center[0]) / MONSTER_GRID_SIZE;
		uint16 zmid = (GRID_MID - center[1]) / MONSTER_GRID_HEIGHT_SIZE;
		uint32 xmin = xmid - CENTER_SIZE;
		if (xmin < 0) xmin = 0;
		uint32 xmax = xmid + CENTER_SIZE;
		uint32 ymin = ymid - CENTER_SIZE;
		if (ymin < 0) ymin = 0;
		uint32 ymax = ymid + CENTER_SIZE;
		for (uint16 x = xmin; x <= xmax; x++)
		{
			for (uint16 y = ymin; y <= ymax; y++)
			{
				uint64 xy = (((uint32)y) << 16) | ((uint32)x);
				//uint64 grid = (((uint64)(zmid)) << 32) | xy;
				//uint64 grid1 = (((((uint64)zmid) + 1)) << 32) | xy;
				//uint64 grid2 = (((((uint64)zmid) - 1)) << 32) | xy;
				uint64 z = zmid + 1;
				if (callback.utypes)
				{
					for (int i = 0; i < (water ? 8 : 3); i++)
					{
						uint64 grid = ((z - i) << 32) | xy;
						*obj = GetUnit(grid, objpos, callback);
						if (!obj->IsEmpty())
						{
							return 0;
						}
					}
					/*
					*obj = GetUnit(grid, objpos, callback);
					if (!obj->IsEmpty())
					{
						uint32 score = GetScore(x, y, zmid, radius);
						if (score < minscore)
						{
							minscore = score;
							dtVcopy(minpos, objpos);
							minobj = *obj;
						}
					}
					*obj = GetUnit(grid1, objpos, callback);
					if (!obj->IsEmpty())
					{
						uint32 score = GetScore(x, y, zmid + 1, radius);
						if (score < minscore)
						{
							minscore = score;
							dtVcopy(minpos, objpos);
							minobj = *obj;
						}
					}
					*obj = GetUnit(grid2, objpos, callback);
					if (!obj->IsEmpty())
					{
						uint32 score = GetScore(x, y, zmid - 1, radius);
						if (score < minscore)
						{
							minscore = score;
							dtVcopy(minpos, objpos);
							minobj = *obj;
						}
					}*/
				}
				if (obj->IsEmpty() && callback.otypes)
				{
					for (int i = 0; i < (water ? 8 : 3); i++)
					{
						uint64 grid = ((z - i) << 32) | xy;
						*obj = GetGameObject(grid, objpos, callback);
						if (!obj->IsEmpty())
						{
							return 0;
						}
					}
					/**obj = GetGameObject(grid, objpos, callback);
					if (!obj->IsEmpty())
					{
						uint32 score = GetScore(x, y, zmid, radius);
						if (score < minscore)
						{
							minscore = score;
							dtVcopy(minpos, objpos);
							minobj = *obj;
						}
					}
					*obj = GetGameObject(grid1, objpos, callback);
					if (!obj->IsEmpty())
					{
						uint32 score = GetScore(x, y, zmid + 1, radius);
						if (score < minscore)
						{
							minscore = score;
							dtVcopy(minpos, objpos);
							minobj = *obj;
						}
					}
					*obj = GetGameObject(grid2, objpos, callback);
					if (!obj->IsEmpty())
					{
						uint32 score = GetScore(x, y, zmid - 1, radius);
						if (score < minscore)
						{
							minscore = score;
							dtVcopy(minpos, objpos);
							minobj = *obj;
						}
					}*/
				}
			}
		}
		/*if (minscore != -1)
		{
			dtVcopy(objpos, minpos);
			*obj = minobj;
			return minscore;
		}*/
		return 0;
	}
private:
	inline void UpdateTickIfCloseToMe(uint64 pos);
	inline MonsterGrid* AddToLink(uint64 from, MonsterGrid& fromgrid, MonsterGrid* lastgrid, uint64 to, std::map<uint64, uint32>& visited);
	template<typename GridInfoCallback>
	inline uint32 GetObject(uint16 xfrom, uint16 yfrom, uint16 zfrom, uint16 xto, uint16 yto, uint16 zto, const float* from, const float* pos, float* distance, WoWGUID* obj, float *objpos, GridInfoCallback &callback, uint32 radius)
	{
		uint64 xy = (((uint32)yto) << 16) | ((uint32)xto);
		uint64 grid = (((uint64)(zto)) << 32) | xy;
		uint64 grid1 = (((((uint64)zto) + 1)) << 32) | xy;
		uint64 grid2 = (((((uint64)zto) - 1)) << 32) | xy;
		if (callback.utypes)
		{
			std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
			if (i != grids.end())
				*obj = i->second.Get(objpos, callback);
			if (obj->IsEmpty())
			{
				std::map<uint64, MonsterGrid>::iterator i = grids.find(grid1);
				if (i != grids.end())
					*obj = i->second.Get(objpos, callback);
				if (obj->IsEmpty())
				{
					std::map<uint64, MonsterGrid>::iterator i = grids.find(grid2);
					if (i != grids.end())
						*obj = i->second.Get(objpos, callback);
				}
			}
		}
		if (obj->IsEmpty() && callback.otypes)
		{
			std::map<uint64, GameObjectGrid>::iterator i = gameobjects.find(grid);
			if (i != gameobjects.end())
				*obj = i->second.Get(objpos, callback);
			if (obj->IsEmpty())
			{
				std::map<uint64, GameObjectGrid>::iterator i = gameobjects.find(grid1);
				if (i != gameobjects.end())
					*obj = i->second.Get(objpos, callback);
				if (obj->IsEmpty())
				{
					std::map<uint64, GameObjectGrid>::iterator i = gameobjects.find(grid2);
					if (i != gameobjects.end())
						*obj = i->second.Get(objpos, callback);
				}
			}
		}
		*distance = dtVdist(from, pos);
		return GetScore(xfrom, yfrom, zfrom, xto, yto, zto, from, pos, *distance, radius);
	}
	inline uint32 GetScore(uint16 x, uint16 y, uint16 z, uint32 radius);
	inline uint32 GetDistScore(uint16 x, uint16 y, uint16 z, const float* pos, uint32 radius);
	inline uint32 GetScore(uint16 xfrom, uint16 yfrom, uint16 zfrom, uint16 xto, uint16 yto, uint16 zto, const float* from, const float* to, float distance, uint32 radius);
	void Add(uint64 grid, Unit* unit);

	template<typename GridInfoCallback>
	inline WoWGUID GetGameObject(uint64 grid, float* objpos, GridInfoCallback& callback)
	{
		std::map<uint64, GameObjectGrid>::iterator i = gameobjects.find(grid);
		if (i != gameobjects.end())
			return i->second.Get(objpos, callback);
		return 0;
	}
	template<typename GridInfoCallback>
	inline WoWGUID GetUnit(uint64 grid, float* objpos, GridInfoCallback& callback)
	{
		std::map<uint64, MonsterGrid>::iterator i = grids.find(grid);
		if (i != grids.end())
			return i->second.Get(objpos, callback);
		return 0;
	}

	inline uint32 GetScore(uint64 gid, std::map<uint64, uint32>* visited, uint32 &counted);
	inline uint32 GetScore(uint64 gid, std::map<uint64, uint32>* visited, float x, float y, float z, float sqr, uint32 &count);

	std::map<uint64, MonsterGrid> grids;
	std::map<uint64, GameObjectGrid> gameobjects;

	std::map<WoWGUID, uint32> allMonsters;

	WoWGUID target = 0;
	const WorldPosition* myPos = NULL;
	uint32 lastMonsterCloseTick = 0;
	uint32 const *level = NULL;
	uint32 const* health = NULL;
	CCriticalSection& m_cs;
	IGameLog& m_log;

};