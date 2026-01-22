#include "../stdafx.h"
#include "FleePathGenerator.h"
#include "Detour/DetourCommon.h"

inline float FleeQueryFilter::getCost(const float* pa, const float* pb,
	const dtPolyRef /*prevRef*/, const dtMeshTile* /*prevTile*/, const dtPoly* /*prevPoly*/,
	const dtPolyRef /*curRef*/, const dtMeshTile* /*curTile*/, const dtPoly* curPoly,
	const dtPolyRef /*nextRef*/, const dtMeshTile* /*nextTile*/, const dtPoly* /*nextPoly*/) const
{
	float d = dtVdist(pa, pb);
	float score = 0.f;
	uint32 health = gridMgr.GetHealth();
	if (health)
	{
		uint32 o = gridMgr.GetScore(pa, pb, d, DEFAULT_DANGER_RADIUS);
		score = MONSTER_PENALTY_D * o / health;
		if (Unit::IsDangerous(o, health))
			score *= 2;
	}

	return d * m_areaCost[curPoly->getArea()] + score;
}
/*float FleeQueryFilter::getPathCost(const float* from_a, const float* from_b, const float* pa, const float* pb, const dtPoly* curPoly) const
{
	ASSERT(FALSE);
	return 0.f;
}
float FleeQueryFilter::getPathCost(const float* from_c, const float* from_s, const float* pa, const float* pb, float* out_c, float* out_s, const dtPoly* curPoly) const
{
	ASSERT(FALSE);
	return 0.f;
}*/

float FleeQueryFilter::getFleeCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, float distFromStart) const
{ 
	/*float score = 0.f;
	uint32 health = gridMgr.GetHealth();
	uint32 o = gridMgr.GetMaxPosition(from_c, from_s, pa, pb, out_c, out_s, radius);
	float distance = dtVdist2D(from_c, out_c);
	if (health)
	{
		//uint32 o = gridMgr.GetScore(from, out, distance, radius);
		score = o == 0 ? 0.f : FLEE_PENALTY_D * dtVdist2D(start, out_c) * o / health;
		//if (Unit::IsDangerous(o, health))
		//	score *= 2;
	}
	return distance * m_areaCost[curPoly->getArea()] + score;*/

	int idx = nodePool->getNodeIdx(pb);
	uint32 health = gridMgr.GetHealth();

	uint32 score = 0;
	float dist = dtVdist2D(pa->pos, pc) * m_areaCost[curPoly->getArea()];

	if (!cache->HasCache(idx))
	{
		score = gridMgr.GetPolyScore(curPoly->verts, curPoly->vertCount, verts, 3, *cache, idx);
		cache->Add(0, score == 0 ? -1 : score, idx);
	}
	int dest[DEFAULT_PATH_DEPTH] = { 0 };
	int i = 0;
	int pidx = nodePool->getNodeIdx(pa);
	dest[i++] = pidx;
	const dtNode* curNode = pa;
	for (; i < DEFAULT_PATH_DEPTH && curNode && curNode->pidx; i++)
	{
		dest[i] = curNode->pidx;
		curNode = nodePool->getNodeAtIdx(curNode->pidx);
	}
	score = cache->calulate(idx, dest, i);

	if (score == 0)
		return dist;
	float penalty = 100;
	if (distFromStart < 25.f)
		penalty = 10.f;
	else if (distFromStart < 100.f)
		penalty = 20.f;
	else if (distFromStart < 225.f)
		penalty = 30.f;
	else if (distFromStart < 400.f)
		penalty = 50.f;
	else if (distFromStart < 625.f)
		penalty = 75.f;

	return 	dist + penalty * score / health;;
}
float FleeQueryFilter::getPullCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, unsigned int& score) const
{
	int idx = nodePool->getNodeIdx(pb);
	uint32 health = gridMgr.GetHealth();

	float dist = dtVdist2D(pa->pos, pc) * m_areaCost[curPoly->getArea()];

	if (!cache->HasCache(idx))
	{
		score = gridMgr.GetPolyScore(curPoly->verts, curPoly->vertCount, verts, 3, *cache, idx);
		cache->Add(0, score == 0 ? -1 : score, idx);
	}
	else
		score = cache->Get(idx);
	score = score * 100 / health;

	return 	dist;
}

bool dtPointInPolygon(const float* pt, const dtMeshTile* tile, const dtPoly* curPoly)
{
	int i, j;
	bool c = false;
	for (i = 0, j = curPoly->vertCount - 1; i < curPoly->vertCount; j = i++)
	{
		const float* vi = &tile->verts[curPoly->verts[i] * 3];
		const float* vj = &tile->verts[curPoly->verts[j] * 3];
		if (((vi[2] > pt[2]) != (vj[2] > pt[2])) &&
			(pt[0] < (vj[0] - vi[0]) * (pt[2] - vi[2]) / (vj[2] - vi[2]) + vi[0]))
			c = !c;
	}
	return c;
}
struct SafeObjectCallback1
{
	SafeObjectCallback1(std::set<WoWGUID>& v, std::map<WoWGUID, uint64>* e, std::map<uint32, uint32>* u, std::map<uint32, uint32>* o)
		: visited(v), excludes(e), utypes(u), otypes(o) { }
	bool operator()(const WoWGUID &guid, uint32 entry, const WorldPosition &upos, bool gameObject)
	{
		if (excludes && excludes->find(guid) != excludes->end())
			return false;
		if (gameObject)
		{
			if (!otypes || otypes->find(entry) == otypes->end())
				return false;
		}
		else if (!utypes || utypes->find(entry) == utypes->end())
			return false;
		if (visited.find(guid) != visited.end())
			return false;
		visited.insert(guid);
		return true;
	}
	std::set<WoWGUID> &visited;
	std::map<uint32, uint32>* utypes;
	std::map<uint32, uint32>* otypes;
	std::map<WoWGUID, uint64>* excludes;
};
struct SafeObjectCallback2
{
	SafeObjectCallback2(std::set<WoWGUID>& v, std::map<WoWGUID, uint64>* e, std::map<uint32, uint32>* u, std::map<uint32, uint32>* o, const dtMeshTile* t, const dtPoly* p)
		: visited(v), excludes(e), utypes(u), otypes(o), tile(t), poly(p) { }
	bool operator()(const WoWGUID& guid, uint32 entry, const WorldPosition& upos, bool gameObject)
	{
		if (excludes && excludes->find(guid) != excludes->end())
			return false;
		if (gameObject)
		{
			if (!otypes || otypes->find(entry) == otypes->end())
				return false;
		}
		else if (!utypes || utypes->find(entry) == utypes->end())
			return false;

		if (visited.find(guid) != visited.end())
			return false;
		float pos[3] = { upos.y, upos.z, upos.x };
		if (!dtPointInPolygon(pos, tile, poly))
			return false;
		visited.insert(guid);
		return true;
	}

	std::set<WoWGUID>& visited;
	std::map<uint32, uint32>* utypes;
	std::map<uint32, uint32>* otypes;
	std::map<WoWGUID, uint64>* excludes;

	const dtMeshTile* tile;
	const dtPoly* poly;
};
float FleeQueryFilter::getSafeObjectCost(const float* center, const dtMeshTile* tile, const dtPoly* curPoly, unsigned int* result)
{
	uint32 health = gridMgr.GetHealth();
	obj = 0;
	if (health)
	{
		SafeObjectCallback2 callback(visited, excludes, utypes, otypes, tile, curPoly);
		float objpos[3] = { 0.f };
		uint32 score = gridMgr.GetGridInfo(center, curPoly->getArea() & NAV_AREA_WATER, &obj, objpos, callback, radius);
		if (Unit::IsDangerous(score, health))
			*result = 2;
		else if (!obj.IsEmpty())
		{
			if (radius * MONSTER_GRID_SIZE < 20.f && Unit::IsDangerous(gridMgr.IsDangerAround(objpos[2], objpos[0], objpos[1], obj.IsGameObject() ? MONSTER_GRID_SIZE + 10.f : MONSTER_GRID_SIZE), health))
				*result = 1;
			else
				*result = 0;
		}
		else
			*result = 1;
	}
	return 0.f;
}
float FleeQueryFilter::getSafeObjectCost(const float* from, const float* pa, const float* pb, float* out, const dtPoly* curPoly, unsigned int* result)
{
	float distance = 0.f;
	float score = 0.f;
	uint32 health = gridMgr.GetHealth();
	obj = 0;
	if (health)
	{
		SafeObjectCallback1 callback(visited, excludes, utypes, otypes);
		float objpos[3] = { 0.f };
		score = gridMgr.GetGridInfo(from, pa, pb, out, &distance, &obj, objpos, callback, radius);
		if (Unit::IsDangerous(score, health))
			*result = 2;
		else if (!obj.IsEmpty())
		{
			if (radius * MONSTER_GRID_SIZE < 20.f && Unit::IsDangerous(gridMgr.IsDangerAround(objpos[2], objpos[0], objpos[1], obj.IsGameObject() ? MONSTER_GRID_SIZE + 10.f : MONSTER_GRID_SIZE), health))
				*result = 1;
			else
				*result = 0;
		}
		else
			*result = 1;
		score = MONSTER_PENALTY_D * score / health;
	}

	return distance * m_areaCost[curPoly->getArea()] + score;
}
float FleeQueryFilter::getCost(const float* pa) const
{
	return gridMgr.GetScore(pa, radius);
}

/// //////////////////////////////////////////////////////////////////////////////////
/// 
/// //////////////////////////////////////////////////////////////////////////////////
FleePathGenerator::FleePathGenerator(CCriticalSection& cs, CMapMgr &map) : StepPathGenerator(cs, map)
{
	lastStart[0] = lastStart[1] = lastStart[2] = 0.f;
}
FleePathGenerator::FleePathGenerator(FleePathGenerator&from) : StepPathGenerator(from.m_cs, from.m_map)
{
	dtVcopy(lastStart, from.lastStart);
}
FleePathGenerator& FleePathGenerator::operator=(FleePathGenerator&from)
{
	StepPathGenerator::operator=(from);
	dtVcopy(lastStart, from.lastStart);
	return *this;
}

FleePathGenerator::~FleePathGenerator(void)
{
}

void FleePathGenerator::BuildFleePolyPath(G3D::Vector3 const& startPos, G3D::Vector3& end, float radius)
{
	_buildPathTick = GetWoWTickCount();

	float startPoint[VERTEX_SIZE] = { startPos.y, startPos.z, startPos.x };
	float endPoint[VERTEX_SIZE] = { 0.f };

	//_filter->gridMgr.SetDestPos(NULL);
	((FleeQueryFilter*)_filter)->radius = FLEE_DANGER_RADIUS;

	// *** getting start/end poly logic ***
	float distToStartPoly;

	dtPolyRef startPoly = GetPolyByLocation(startPoint, false, &distToStartPoly, NULL);
	if (startPoly == INVALID_POLYREF)
	{
		m_map.m_log->Log(5, _T("++ BuildFleePolyPath :: (startPoly == 0)"));
		_type = PathType(PATHFIND_NORMAL | PATHFIND_NOT_USING_PATH);
		return;
	}
	dtPolyRef resultParent[MAX_PATH_LENGTH];
	float resultCost[MAX_PATH_LENGTH];
	int resultCount = 0;
	m_cs.Lock();
	dtStatus dtResult = _navMeshQuery->findFleePolysAroundCircle(
		startPoly,          // start polygon
		startPoint,         // start position
		lastStart[0] == 0.f ? NULL : lastStart,
		radius,
		_filter,           // polygon search filter
		_pathPolyRefs,     // [out] path
		(int*)&_polyLength,
		MAX_PATH_LENGTH,
		endPoint);   // max number of polygons in output path
	m_cs.Unlock();

	if (!_polyLength || dtStatusFailed(dtResult))
	{
		// only happens if we passed bad data to findPath(), or navmesh is messed up
		m_map.m_log->Log(1, _T("Flee Path Build failed: 0 length path"));
		_type = PATHFIND_NOPATH;
		return;
	}
	end.x = endPoint[2];
	end.y = endPoint[0];
	end.z = endPoint[1];

	if (lastStart[0] == 0.f)
		dtVcopy(lastStart, startPoint);

	_type = PATHFIND_NORMAL;
}


/// //////////////////////////////////////////////////////////////////////////////////
/// 
/// //////////////////////////////////////////////////////////////////////////////////
PullPathGenerator::PullPathGenerator(CCriticalSection& cs, CMapMgr& map) : StepPathGenerator(cs, map)
{
}
PullPathGenerator::PullPathGenerator(PullPathGenerator& from) : StepPathGenerator(from.m_cs, from.m_map)
{
}
PullPathGenerator& PullPathGenerator::operator=(PullPathGenerator& from)
{
	StepPathGenerator::operator=(from);
	return *this;
}

void PullPathGenerator::BuildPullPolyPath(G3D::Vector3 const& startPos, G3D::Vector3& end, G3D::Vector3 const& targetPos, float maxradius, float minradius)
{
	_buildPathTick = GetWoWTickCount();

	float startPoint[VERTEX_SIZE] = { startPos.y, startPos.z, startPos.x };
	float endPoint[VERTEX_SIZE] = { 0.f };
	float targetPoint[VERTEX_SIZE] = { targetPos.y, targetPos.z, targetPos.x };

	//_filter->gridMgr.SetDestPos(NULL);
	((FleeQueryFilter*)_filter)->radius = FLEE_DANGER_RADIUS;

	// *** getting start/end poly logic ***
	float distToStartPoly;

	dtPolyRef startPoly = GetPolyByLocation(startPoint, false, &distToStartPoly, NULL);
	if (startPoly == INVALID_POLYREF)
	{
		m_map.m_log->Log(5, _T("++ BuildFleePolyPath :: (startPoly == 0)"));
		_type = PathType(PATHFIND_NORMAL | PATHFIND_NOT_USING_PATH);
		return;
	}
	dtPolyRef resultParent[MAX_PATH_LENGTH];
	float resultCost[MAX_PATH_LENGTH];
	int resultCount = 0;
	m_cs.Lock();
	dtStatus dtResult = _navMeshQuery->findPullPolysAroundCircle(
		startPoly,          // start polygon
		startPoint,         // start position
		targetPoint,
		maxradius,
		minradius,
		_filter,           // polygon search filter
		_pathPolyRefs,     // [out] path
		(int*)&_polyLength,
		MAX_PATH_LENGTH,
		endPoint);   // max number of polygons in output path
	m_cs.Unlock();

	if (!_polyLength || dtStatusFailed(dtResult))
	{
		// only happens if we passed bad data to findPath(), or navmesh is messed up
		m_map.m_log->Log(1, _T("Pull Path Build failed: 0 length path"));
		_type = PATHFIND_NOPATH;
		return;
	}
	end.x = endPoint[2];
	end.y = endPoint[0];
	end.z = endPoint[1];

	_type = PATHFIND_NORMAL;
}