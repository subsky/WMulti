#include "../stdafx.h"
#include "SafePathGenerator.h"
#include "Detour/DetourCommon.h"

SafePathGenerator::SafePathGenerator(CCriticalSection& cs, CMapMgr &map) : PathGenerator(cs, map)
{
}

SafePathGenerator::~SafePathGenerator(void)
{
}


void SafePathGenerator::BuildSafePath(G3D::Vector3 const& startPos, G3D::Vector3& end, G3D::Vector3 const& curPos, float radius)
{
	_buildPathTick = GetWoWTickCount();

	// *** getting start/end poly logic ***
	float distToStartPoly;
	float startPoint[VERTEX_SIZE] = { startPos.y, startPos.z, startPos.x };
	float endPoint[VERTEX_SIZE] = { 0.f };
	float curPoint[VERTEX_SIZE] = { curPos.y, curPos.z, curPos.x };
	//_filter->gridMgr.SetDestPos(NULL);

	dtPolyRef curPoly = GetPolyByLocation(curPoint, false, &distToStartPoly, NULL);
	if (curPoly == INVALID_POLYREF)
	{
		m_map.m_log->Log(5, _T("++ BuildFleePolyPath :: (startPoly == 0)"));
		_type = PathType(PATHFIND_NORMAL | PATHFIND_NOT_USING_PATH);
		return;
	}
	dtPolyRef endRef;
	int resultCount = 0;
	m_cs.Lock();
	dtStatus dtResult = _navMeshQuery->findSafePolysInCircle(
		startPoint,         // start position
		curPoly,          // start polygon
		curPoint,
		radius,
		_filter,           // polygon search filter
		&endRef,     // [out] path
		endPoint);   
	m_cs.Unlock();

	if (dtStatusFailed(dtResult))
	{
		// only happens if we passed bad data to findPath(), or navmesh is messed up
		m_map.m_log->Log(1, _T("Safe Path Build failed: no result"));
		_type = PATHFIND_NOPATH;
		return;
	}
	end.x = endPoint[2];
	end.y = endPoint[0];
	end.z = endPoint[1];
	_type = PATHFIND_NORMAL;
}

///////////////////////////////////////////////////////////////////////////////
SafeFightPathGenerator::SafeFightPathGenerator(CCriticalSection& cs, CMapMgr& map) : StepPathGenerator(cs, map)
{
}

SafeFightPathGenerator::~SafeFightPathGenerator(void)
{
}


void SafeFightPathGenerator::BuildSafePath(G3D::Vector3 const& startPos, G3D::Vector3& end, float radius)
{
	Reset();
	_buildPathTick = GetWoWTickCount();

	// *** getting start/end poly logic ***
	float distToStartPoly;
	float startPoint[VERTEX_SIZE] = { startPos.y, startPos.z, startPos.x };
	float endPoint[VERTEX_SIZE] = { 0.f };
	//_filter->gridMgr.SetDestPos(NULL);

	dtPolyRef startPoly = GetPolyByLocation(startPoint, false, &distToStartPoly, NULL);
	if (startPoly == INVALID_POLYREF)
	{
		m_map.m_log->Log(5, _T("++ BuildFleePolyPath :: (startPoly == 0)"));
		_type = PathType(PATHFIND_NORMAL | PATHFIND_NOT_USING_PATH);
		return;
	}
	dtPolyRef endRef;
	int resultCount = 0;
	m_cs.Lock();
	dtStatus dtResult = _navMeshQuery->findSafePolysInCircle(
		startPoly,          // start polygon
		startPoint,         // start position
		radius,
		_filter,           // polygon search filter
		_pathPolyRefs,     // [out] path
		(int*)&_polyLength,
		MAX_PATH_LENGTH,
		endPoint);   // max number of polygons in output path
	m_cs.Unlock();

	if (dtStatusFailed(dtResult))
	{
		// only happens if we passed bad data to findPath(), or navmesh is messed up
		m_map.m_log->Log(1, _T("Safe Path Build failed: no result"));
		_type = PATHFIND_NOPATH;
		return;
	}
	end.x = endPoint[2];
	end.y = endPoint[0];
	end.z = endPoint[1];
	_type = PATHFIND_NORMAL;
}