#include "../stdafx.h"
#include "StepPathGenerator.h"
#include "Detour/DetourCommon.h"

StepPathGenerator::StepPathGenerator(CCriticalSection& cs, CMapMgr &map) : PathGenerator(cs, map)
{
	//_oldPolyLength = 0;
	_steerRefIndex = 0;
	_heightRefIndex = 0;
}
StepPathGenerator::StepPathGenerator(StepPathGenerator &from) : PathGenerator(from.m_cs, from.m_map)
{
	_polyLength = from._polyLength;
	_steerRefIndex = from._steerRefIndex;
	_heightRefIndex = from._heightRefIndex;
	memcpy(_pathPolyRefs, from._pathPolyRefs, _polyLength * sizeof(dtPolyRef));
	//_oldPolyLength = from._oldPolyLength;
	//memcpy(_oldPolyRefs, from._oldPolyRefs, _oldPolyLength * sizeof(dtPolyRef));
}
StepPathGenerator &StepPathGenerator::operator=(StepPathGenerator &from)
{
	_polyLength = from._polyLength;
	_steerRefIndex = from._steerRefIndex;
	_heightRefIndex = from._heightRefIndex;
	memcpy(_pathPolyRefs, from._pathPolyRefs, _polyLength * sizeof(dtPolyRef));
	//_oldPolyLength = from._oldPolyLength;
	//memcpy(_oldPolyRefs, from._oldPolyRefs, _oldPolyLength * sizeof(dtPolyRef));
	return *this;
}

StepPathGenerator::~StepPathGenerator(void)
{
}

bool StepPathGenerator::IsPositionAtEndPoly(float x, float y, float z)
{
    float pos[VERTEX_SIZE] = {y, z, x};
	float closestPoint[VERTEX_SIZE];
	if (_polyLength)
	{
		bool water = false;
        if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(_pathPolyRefs[_polyLength - 1], pos, closestPoint, NULL, &water)))
			return false;
		if (fabs(closestPoint[0] - pos[0]) < 1.f && fabs(closestPoint[2] - pos[2]) < 1.f)
			return true;			
	}
	return false;
}
bool StepPathGenerator::IsPositionFarFromEndPoly(float x, float y, float z, bool* at)
{
	float pos[VERTEX_SIZE] = { y, z, x };
	float closestPoint[VERTEX_SIZE];
	if (_polyLength)
	{
		bool water = false;
		if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(_pathPolyRefs[_polyLength - 1], pos, closestPoint, NULL, &water)))
			return false;
		if (at)
			*at = (fabs(closestPoint[0] - pos[0]) < 0.5f && fabs(closestPoint[2] - pos[2]) < 0.5f);
		if (!water && dtVdistSqr(closestPoint, pos) > 9.f)
			return true;
	}
	return false;
}

uint32 StepPathGenerator::BuildPointPath(float *startPoint, float *endPoint, float *steerPos)
{
    // Find location to steer towards.
    unsigned char steerPosFlag;
    dtPolyRef steerPosRef = INVALID_POLYREF;

	if (InRangeYZX(startPoint, endPoint, 1.f, 2.f))
	{
		dtVcopy(steerPos, endPoint);
		return PATHFIND_NORMAL;
	}

	if (!GetSteerTarget(startPoint, endPoint, SMOOTH_PATH_SLOP, _pathPolyRefs + _steerRefIndex, _polyLength - _steerRefIndex, steerPos, steerPosFlag, steerPosRef))
        return PATHFIND_NOPATH;
	if (dtVequal(startPoint, steerPos))
	{
		m_map.m_log->Log(2, _T("BuildPointPath: result same with start!!!"));
		return PATHFIND_NOPATH;
	}

    bool endOfPath = (steerPosFlag & DT_STRAIGHTPATH_END) != 0;
    bool offMeshConnection = (steerPosFlag & DT_STRAIGHTPATH_OFFMESH_CONNECTION) != 0;
	if (offMeshConnection)
		m_map.m_log->Log(2, _T("BuildPointPath: offMeshConnection"));


	if (endOfPath)
	{
		//dtVcopy(steerPos, endPoint);
		if (/*steerPosRef != INVALID_POLYREF && */_polyLength)
			steerPosRef = _pathPolyRefs[_polyLength - 1];
	}

    // Find movement delta.
    /*float delta[VERTEX_SIZE];
    dtVsub(delta, steerPos, startPoint);
    float len = dtMathSqrtf(dtVdot(delta, delta));
    // If the steer target is end of path or off-mesh link, do not move past the location.
    //if ((endOfPath || offMeshConnection) || len < SMOOTH_PATH_STEP_SIZE)
	if (len < heartbeat)
        len = 1.0f;
    else
        len = heartbeat / len;

	float moveTgt[VERTEX_SIZE];
    dtVmad(moveTgt, startPoint, delta, len);

    // Move
    const static uint32 MAX_VISIT_POLY = 16;
    dtPolyRef visited[MAX_VISIT_POLY];

    uint32 nvisited = 0;
    //_navMeshQuery->moveAlongSurface(_pathPolyRefs[0], startPoint, moveTgt, &_filter, result, visited, (int*)&nvisited, MAX_VISIT_POLY);
	if (len != 1.f)
	{
		float d;
		steerPosRef = GetPathPolyByPosition(_pathPolyRefs, _polyLength, moveTgt, &d);
		endOfPath = false;
		offMeshConnection = false;
	}*/
	/*const static uint32 MAX_VISIT_POLY = 128;
	dtPolyRef visited[MAX_VISIT_POLY];

	uint32 nvisited = 0;
	if (steerPosRef != INVALID_POLYREF)
	{
		for (; nvisited < _polyLength && nvisited < MAX_VISIT_POLY;)
		{
			visited[nvisited] = _pathPolyRefs[nvisited];
			if (_pathPolyRefs[nvisited++] == steerPosRef)
				break;
			for (int i = _oldPolyLength - 1; i >= 0; i--)
			{
				//remove the old and update the new one to the last position
				if (_oldPolyRefs[i] == _pathPolyRefs[nvisited - 1])
				{
					memmove(_oldPolyRefs + i, &_oldPolyRefs[i + 1], (_oldPolyLength - i - 1) * sizeof(dtPolyRef));
					_oldPolyLength--;
					break;
				}
			}
			if ((_oldPolyLength + 1) < MAX_PATH_LENGTH)
				_oldPolyRefs[_oldPolyLength++] = _pathPolyRefs[nvisited - 1];
		}
		_polyLength = FixupCorridor(_pathPolyRefs, _polyLength, MAX_PATH_LENGTH, visited, nvisited);
		//ASSERT(nvisited < MAX_VISIT_POLY);
	}
	else if (_polyLength)
	{
		if ((_oldPolyLength + _polyLength) <= MAX_PATH_LENGTH)
		{
			memcpy(_oldPolyRefs + _oldPolyLength, _pathPolyRefs, _polyLength * sizeof(dtPolyRef));
			_oldPolyLength += _polyLength;
		}
	}*/
	for (; _steerRefIndex < _polyLength; _steerRefIndex++)
	{
		if (_pathPolyRefs[_steerRefIndex] == steerPosRef)
			break;
	}
	//dtVcopy(result, moveTgt);
	//fix the height
	if (steerPosRef != INVALID_POLYREF)
		_navMeshQuery->getPolyHeight(steerPosRef, steerPos, &steerPos[1], NULL);
	else if (!endOfPath)
		Reset();
	// Handle end of path and off-mesh links when close enough.
	if (endOfPath && InRangeYZX(endPoint, steerPos, SMOOTH_PATH_SLOP, 3.f))
	{
		// Reached end of path.
		dtVcopy(steerPos, endPoint);
		return PATHFIND_END_POINT;
	}
	else if (offMeshConnection && InRangeYZX(startPoint, steerPos, SMOOTH_PATH_SLOP, 3.0f))
	{
		// Advance the path up to and over the off-mesh connection.
		dtPolyRef prevRef = INVALID_POLYREF;
		dtPolyRef polyRef = _pathPolyRefs[0];
		uint32 npos = 0;
		while (npos < _polyLength && polyRef != steerPosRef)
		{
			prevRef = polyRef;
			polyRef = _pathPolyRefs[npos];
			npos++;
		}
		for (uint32 i = npos; i < _polyLength; ++i)
			_pathPolyRefs[i - npos] = _pathPolyRefs[i];

		_polyLength -= npos;

		// Handle the connection.
		float startPos[VERTEX_SIZE], endPos[VERTEX_SIZE];
		if (dtStatusSucceed(_navMesh->getOffMeshConnectionPolyEndPoints(prevRef, polyRef, startPos, endPos)))
		{
			//if (nsmoothPath < maxSmoothPathSize)
			//{
			//	dtVcopy(&smoothPath[nsmoothPath*VERTEX_SIZE], startPos);
			//	nsmoothPath++;
			//}
			// Move position at the other side of the off-mesh link.
			_navMeshQuery->getPolyHeight(_pathPolyRefs[0], endPos, &endPos[1], NULL);
			endPos[1] += 0.5f;
			dtVcopy(steerPos, endPos);
		}
	}
	return PATHFIND_NORMAL;
}

void StepPathGenerator::BuildPolyPath(float* startPos, float* endPos)
{
	_startPosition.x = startPos[2];
	_startPosition.y = startPos[0];
	_startPosition.z = startPos[1];
	_endPosition.x = endPos[2];
	_endPosition.y = endPos[0];
	_endPosition.z = endPos[1];
	// generate the point-path out of our up-to-date poly-path
	_steerRefIndex = 0;
	_heightRefIndex = 0;
	PathGenerator::BuildPolyPath(_startPosition, _endPosition);
	for (int i = 0; i < _polyLength; i++)
	{
		dtNode* node = _filter->nodePool->findNode(_pathPolyRefs[i], 0);
		if (node)
		{
			int score = 0;
			int idx = _filter->nodePool->getNodeIdx(node);
			if (_filter->cache->HasCache(idx))
				score = _filter->cache->Get(idx);
			m_map.m_log->Log(5, _T("++ StepPathGenerator::Poly:%x   Path score %f, %f, %f, %d"), (uint32)node->id,  node->pos[2], node->pos[0], node->pos[1], score);
		}
	}
}
void StepPathGenerator::BuildPolyPathReuse(float* const& startPos, float* const& endPos)
{
	_startPosition.x = startPos[2];
	_startPosition.y = startPos[0];
	_startPosition.z = startPos[1];
	_endPosition.x = endPos[2];
	_endPosition.y = endPos[0];
	_endPosition.z = endPos[1];

	_steerRefIndex = 0;
	_heightRefIndex = 0;
	PathGenerator::BuildPolyPathReuse(_startPosition, _endPosition);
	for (int i = 0; i < _polyLength; i++)
	{
		dtNode* node = _filter->nodePool->findNode(_pathPolyRefs[i], 0);
		if (node)
		{
			int score = 0;
			int idx = _filter->nodePool->getNodeIdx(node);
			if (_filter->cache->HasCache(idx))
				score = _filter->cache->Get(idx);
			m_map.m_log->Log(5, _T("++ StepPathGenerator::Poly:%x   Path score %f, %f, %f, %d"), (uint32)node->id, node->pos[2], node->pos[0], node->pos[1], score);
		}
	}
}
void StepPathGenerator::SplitPath(const float* from, float* end, float heartbeat, bool flyOrSwim)
{
	float x = from[2] - end[2];
	float y = from[0] - end[0];
	float d = sqrt(x * x + y * y);
	if (d > heartbeat)
	{
		float delta[VERTEX_SIZE];
		dtVsub(delta, end, from);
		dtVmad(end, from, delta, heartbeat / d);
		//dtPolyRef ref = PathGenerator::GetPathPolyByPositionReverse(_oldPolyRefs, _oldPolyLength, end, &d);
		if (!flyOrSwim)
		{
			dtPolyRef ref = PathGenerator::GetPathPolyByPositionReverse(_pathPolyRefs, _steerRefIndex + 1 <= _polyLength ? _steerRefIndex + 1 : _polyLength, end, &d);
			if (ref != INVALID_POLYREF)
			{
				float height = end[1];
				unsigned char area = 0;
				_navMeshQuery->getPolyHeight(ref, end, &height, &area);
				//if (area != NAV_AREA_WATER && area != NAV_AREA_MAGMA_SLIME)
				end[1] = height;
			}
		}
	}
}

