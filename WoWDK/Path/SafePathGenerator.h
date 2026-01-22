#pragma once
#include "StepPathGenerator.h"
class SafePathGenerator : public PathGenerator
{
public:
	SafePathGenerator(CCriticalSection& cs, CMapMgr &mapp);
	~SafePathGenerator(void);
	void BuildSafePath(G3D::Vector3 const& startPos, G3D::Vector3 &end, G3D::Vector3 const& curPos, float radius);

	G3D::Vector3 BuildPolyPath(float *startPos, float *curPos, float radius)
	{
		_startPosition.x = startPos[2];
		_startPosition.y = startPos[0];
		_startPosition.z = startPos[1];
		G3D::Vector3 _curPos = { curPos[2], curPos[0], curPos[1] };

		BuildSafePath(_startPosition, _endPosition, _curPos, radius);
		return _endPosition;
		// generate the point-path out of our up-to-date poly-path
	}

private:
};

class SafeFightPathGenerator : public StepPathGenerator
{
public:
	SafeFightPathGenerator(CCriticalSection& cs, CMapMgr& mapp);
	~SafeFightPathGenerator(void);
	void BuildSafePath(G3D::Vector3 const& startPos, G3D::Vector3& end, float radius);

	G3D::Vector3 BuildPolyPath(float* startPos, float radius)
	{
		_startPosition.x = startPos[2];
		_startPosition.y = startPos[0];
		_startPosition.z = startPos[1];
		BuildSafePath(_startPosition, _endPosition, radius);
		for (int i = 0; i < _polyLength; i++)
		{
			dtNode* node = _filter->nodePool->findNode(_pathPolyRefs[i], 0);
			if (node)
			{
				int score = 0;
				int idx = _filter->nodePool->getNodeIdx(node);
				if (_filter->cache->HasCache(idx))
					score = _filter->cache->Get(idx);
				m_map.m_log->Log(5, _T("++ SafeFightPathGenerator::Poly:%x   Path score %f, %f, %f, %d"), (uint32)node->id, node->pos[2], node->pos[0], node->pos[1], score);
			}
		}

		return _endPosition;
		// generate the point-path out of our up-to-date poly-path
	}

private:
};

