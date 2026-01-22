#pragma once
#include "StepPathGenerator.h"
#include <set>

#define FLEE_DANGER_RADIUS   1
#define SAFE_DANGER_RADIUS   1

class FleeQueryFilter : public MyQueryFilter
{
public:
	FleeQueryFilter(MonsterGridMgr& mgr, dtNodePool* nodes, std::map<WoWGUID, uint64> *e) : MyQueryFilter(mgr, nodes), excludes(e)
	{
	}

	inline float getCost(const float* pa, const float* pb,
		const dtPolyRef /*prevRef*/, const dtMeshTile* /*prevTile*/, const dtPoly* /*prevPoly*/,
		const dtPolyRef /*curRef*/, const dtMeshTile* /*curTile*/, const dtPoly* curPoly,
		const dtPolyRef /*nextRef*/, const dtMeshTile* /*nextTile*/, const dtPoly* /*nextPoly*/) const;
	float getSafeFightGroundCost(const dtNode* pb, const dtPoly* curPoly, const float* verts) const { return 0; };
	float getFleeCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, float distFromStart) const;
	float getPullCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, unsigned int& score) const;
	float getSafeObjectCost(const float* center, const dtMeshTile* tile, const dtPoly* curPoly, unsigned int* result);
	float getSafeObjectCost(const float* from, const float* pa, const float* pb, float* out, const dtPoly* curPoly, unsigned int* result);
	float getCost(const float* pa) const;
	//float getPathCost(const float* from_a, const float* from_b, const float* pa, const float* pb, const dtPoly* curPoly) const;
	//float getPathCost(const float* from_c, const float* from_s, const float* pa, const float* pb, float* out_c, float* out_s, const dtPoly* curPoly) const;

	uint32 radius = DEFAULT_DANGER_RADIUS;
	WoWGUID obj = 0;
	std::map<uint32, uint32>* utypes = NULL; 
	std::map<uint32, uint32>* otypes = NULL;
	std::set<WoWGUID> visited;
	std::map<WoWGUID, uint64>* excludes;

};

class FleePathGenerator : public StepPathGenerator
{
public:
	FleePathGenerator(CCriticalSection& cs, CMapMgr &mapp);
	FleePathGenerator(FleePathGenerator&from);
	~FleePathGenerator(void);
	void BuildFleePolyPath(G3D::Vector3 const& startPos, G3D::Vector3 &end, float radius);

	G3D::Vector3 BuildPolyPath(float *startPos, float radius)
	{
		_startPosition.x = startPos[2];
		_startPosition.y = startPos[0];
		_startPosition.z = startPos[1];
		BuildFleePolyPath(_startPosition, _endPosition, radius);
		return _endPosition;
		// generate the point-path out of our up-to-date poly-path
	}

	virtual void CreateFilter(MonsterGridMgr& gridMgr)
	{
		_filter = new FleeQueryFilter(gridMgr, _navMeshQuery->getNodePool(), NULL);
		UpdateFilter();
	}

	FleePathGenerator&operator=(FleePathGenerator&from);

	float lastStart[VERTEX_SIZE];
private:
};


class PullPathGenerator : public StepPathGenerator
{
public:
	PullPathGenerator(CCriticalSection& cs, CMapMgr& mapp);
	PullPathGenerator(PullPathGenerator& from);
	~PullPathGenerator(void) {};
	void BuildPullPolyPath(G3D::Vector3 const& startPos, G3D::Vector3& end, G3D::Vector3 const& targetPos, float maxradius, float minradius);

	G3D::Vector3 BuildPolyPath(float* startPos, float* targetPos, float maxradius, float minradius)
	{
		_startPosition.x = startPos[2];
		_startPosition.y = startPos[0];
		_startPosition.z = startPos[1];
		G3D::Vector3 targetPosition;
		targetPosition.x = targetPos[2];
		targetPosition.y = targetPos[0];
		targetPosition.z = targetPos[1];
		BuildPullPolyPath(_startPosition, _endPosition, targetPosition, maxradius, minradius);
		for (int i = 0; i < _polyLength; i++)
		{
			dtNode* node = _filter->nodePool->findNode(_pathPolyRefs[i], 0);
			if (node)
			{
				int score = 0;
				int idx = _filter->nodePool->getNodeIdx(node);
				if (_filter->cache->HasCache(idx))
					score = _filter->cache->Get(idx);
				m_map.m_log->Log(5, _T("++ PullPathGenerator::Poly:%x   Path score %f, %f, %f, %d"), (uint32)node->id, node->pos[2], node->pos[0], node->pos[1], score);
			}
		}
		return _endPosition;
		// generate the point-path out of our up-to-date poly-path
	}

	virtual void CreateFilter(MonsterGridMgr& gridMgr)
	{
		_filter = new FleeQueryFilter(gridMgr, _navMeshQuery->getNodePool(), NULL);
		UpdateFilter();
	}

	PullPathGenerator& operator=(PullPathGenerator& from);

private:
};