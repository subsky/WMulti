/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2011 MaNGOS <http://getmangos.com/>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "../stdafx.h"
#include "PathGenerator.h"
#include "Detour/DetourCommon.h"
#include "Detour/DetourNode.h"


void dtQueryFilter::getPathCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* posb, float* out)
{
    //ASSERT(FALSE);
    if (!dtVequal(pa->pos_s, posb + 3))
        out[0] = dtVdist2D(pa->pos_s, posb + 3) * m_areaCost[curPoly->getArea()];
    out[1] = dtVdist2D(posb + 3, posb) * m_areaCost[curPoly->getArea()];
    out[2] = 0.f;
};


inline float MyQueryFilter::getCost(const float* pa, const float* pb,
    const dtPolyRef /*prevRef*/, const dtMeshTile* /*prevTile*/, const dtPoly* /*prevPoly*/,
    const dtPolyRef /*curRef*/, const dtMeshTile* /*curTile*/, const dtPoly* curPoly,
    const dtPolyRef /*nextRef*/, const dtMeshTile* /*nextTile*/, const dtPoly* /*nextPoly*/) const
{
    float d = dtVdist(pa, pb);
    
    uint32 health = gridMgr.GetHealth();
    float score = 0.f;
    if (health)
    {
        uint32 o = gridMgr.GetScore(pa, pb, d, DEFAULT_DANGER_RADIUS);
        score = MONSTER_PENALTY_D * o/ health;
        if (Unit::IsDangerous(o, health))
            score *= 2;
    }
    return d * m_areaCost[curPoly->getArea()] + score;
}
inline float MyQueryFilter::getCost(const float* pa) const
{
    return gridMgr.GetScore(pa, DEFAULT_DANGER_RADIUS);
}

inline float MyQueryFilter::getCost(const float* pa, const float* pb, float* out) const
{ 
    return gridMgr.GetMinScore(pa, pb, SAFE_GROUND_RADIUS, out);
};
float MyQueryFilter::getSafeFightGroundCost(const dtNode* pb, const dtPoly* curPoly, const float* verts) const
{
    /*uint32 health = gridMgr.GetHealth();
    //uint32 score = gridMgr.GetMinScore(pa, pb, SAFE_FIGHT_GROUND_RADIUS, out);
    //uint32 score = gridMgr.GetMaxScore(pa, pb, SAFE_FIGHT_GROUND_RADIUS, out);
    uint32 score = gridMgr.GetMinDistScore(pa, pb, SAFE_FIGHT_GROUND_RADIUS, out);
    return health ? SAFE_FIGHT_MONSTER_PENALTY_D * score / health : score;*/

    uint32 health = gridMgr.GetHealth();
    if (health == 0)
        return 0.f;

    int idx = nodePool->getNodeIdx(pb);

    uint32 score = 0;
    if (!cache->HasCache(idx))
    {
        score = gridMgr.GetPolyScore(curPoly->verts, curPoly->vertCount, verts, DEFAULT_DANGER_RADIUS, *cache, idx);
        cache->Add(0, score == 0 ? -1 : score, idx);
    }
    else
        score = cache->Get(idx);
    return MONSTER_PENALTY_D * score / health;
}
/*float MyQueryFilter::getPathCost(const float* from_a, const float* from_b, const float* pa, const float* pb, const dtPoly* curPoly) const
{
    return 0.f;
}
float MyQueryFilter::getPathCost(const float* from_c, const float* from_s, const float* pa, const float* pb, float* out_c, float* out_s, const dtPoly* curPoly) const
{
    float score = 0.f;
    uint32 health = gridMgr.GetHealth();
    uint32 o = gridMgr.GetMaxPosition(from_c, from_s, pa, pb, out_c, out_s, DEFAULT_DANGER_RADIUS);
    float distance = dtVdist2D(from_c, out_c);
    if (health)
    {
        //uint32 o = gridMgr.GetScore(from, out, distance, DEFAULT_DANGER_RADIUS);
        score = MONSTER_PENALTY_D * o / health;
        if (Unit::IsDangerous(o, health))
            score *= 2;
    }

    return distance * m_areaCost[curPoly->getArea()] + score;
}*/
float MyQueryFilter::getFleeCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, float distFromStart) const
{
    ASSERT(FALSE);
    return 0.f;
}
float MyQueryFilter::getPullCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, unsigned int& score) const
{
    ASSERT(FALSE);
    return 0.f;
}

float MyQueryFilter::getSafeObjectCost(const float* center, const dtMeshTile* tile, const dtPoly* curPoly, unsigned int* result)
{
    ASSERT(FALSE);
    return 0.f;
}
float MyQueryFilter::getSafeObjectCost(const float* from, const float* pa, const float* pb, float* out, const dtPoly* curPoly, unsigned int* result)
{
    ASSERT(FALSE);
    return 0.f;
}

void MyQueryFilter::getPathCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* posb, float* out)
{
    if (!dtVequal(pa->pos_s, posb + 3))
        out[0] = dtVdist2D(pa->pos_s, posb + 3) * m_areaCost[curPoly->getArea()];
    out[1] = dtVdist2D(posb + 3, posb) * m_areaCost[curPoly->getArea()];

    int idx = nodePool->getNodeIdx(pb);
    uint32 health = gridMgr.GetHealth();

    uint32 score = 0;
    if (!cache->HasCache(idx))
    {
        score = gridMgr.GetPolyScore(curPoly->verts, curPoly->vertCount, verts, DEFAULT_DANGER_RADIUS, *cache, idx);
        //if (uint32 d = Unit::IsDangerous(score, health))
        //{
        //    if (d != 1)
        //        score = cache->correct(idx, d);
        //}
        cache->Add(0, score == 0 ? -1 : score, idx);
        if (score == 0)
            //return distance * m_areaCost[curPoly->getArea()];
            return;
    }
    /*int dest[DEFAULT_PATH_DEPTH] = {0};
    int i = 0;
    int pidx = nodePool->getNodeIdx(pa);
    dest[i++] = pidx;
    const dtNode* curNode = pa;
    for (; i < DEFAULT_PATH_DEPTH && curNode && curNode->pidx; i++)
    {
        dest[i] = curNode->pidx;
        curNode = nodePool->getNodeAtIdx(curNode->pidx);
    }

    score = cache->calulate(idx, dest, i);*/
    else
        score = cache->Get(idx);

    float result = 0.f;
    if (health)
    {
        //uint32 o = gridMgr.GetScore(from, out, distance, DEFAULT_DANGER_RADIUS);
        result = MONSTER_PENALTY_D * score / health;
        if (isnan(result))
            int jjj = 0;
    }
    //return distance * m_areaCost[curPoly->getArea()] + result;
    out[2] = result;

}
void MyQueryFilter::refreshPolyScore(const dtNavMesh* nav, const dtPolyRef* refs, int size)
{
    uint32 health = gridMgr.GetHealth();

    for (int i = 0; i < size; i ++)
    {
        uint32 score = 0;
        dtNode* node = nodePool->getNode(refs[i]);
        int idx = nodePool->getNodeIdx(node);

        if (!cache->HasCache(idx))
        {
            const dtMeshTile* neighbourTile = 0;
            const dtPoly* neighbourPoly = 0;
            nav->getTileAndPolyByRefUnsafe(refs[i], &neighbourTile, &neighbourPoly);

            score = gridMgr.GetPolyScore(neighbourPoly->verts, neighbourPoly->vertCount, neighbourTile->verts, DEFAULT_DANGER_RADIUS, *cache, idx);
            if (uint32 d = Unit::IsDangerous(score, health))
            {
                if (d != 1)
                    score = cache->correct(idx, d);
            }
            cache->Add(0, score == 0 ? -1 : score, idx);
        }
    }

}


////////////////// PathGenerator //////////////////
PathGenerator::PathGenerator(CCriticalSection &cs, CMapMgr &map, bool useStraightPath) : m_cs(cs),
    _polyLength(0), _type(PATHFIND_BLANK), _useStraightPath(useStraightPath),
    _forceDestination(false), _pointPathLimit(MAX_POINT_PATH_LENGTH), _straightLine(false),
    _navMesh(NULL), _navMeshQuery(NULL), m_map(map), _buildPathTick(0)
{
    memset(_pathPolyRefs, 0, sizeof(_pathPolyRefs));
    _heightRefIndex = 0;

	_navMesh = MapStorageMgr::g_instance.LoadMap(map.GetMapId())->GetNavMesh();
    if (_navMesh)
    {
        _navMeshQuery = dtAllocNavMeshQuery();
        if (dtStatusFailed(_navMeshQuery->init(_navMesh, MAX_NODES)))
        {
            dtFreeNavMeshQuery(_navMeshQuery);
            m_map.m_log->Log(1, _T("PathInfo navMeshQuery failed to init"));
            return;
        }
    }
    ASSERT(_navMesh);
}

PathGenerator::PathGenerator(CCriticalSection &cs, CMapMgr &map, const float fromX, const float fromY, const float fromZ, const float destX, const float destY, const float destZ, bool useStraightPath) :
    m_cs(cs), _polyLength(0), _type(PATHFIND_BLANK), _useStraightPath(useStraightPath),
    _forceDestination(false), _pointPathLimit(MAX_POINT_PATH_LENGTH), _straightLine(false),
    _startPosition(fromX, fromY, fromZ), _endPosition(destX, destY, destZ), _navMesh(NULL),
    _navMeshQuery(NULL), m_map(map), _buildPathTick(0)
{
    memset(_pathPolyRefs, 0, sizeof(_pathPolyRefs));
    _heightRefIndex = 0;

	_navMesh = MapStorageMgr::g_instance.LoadMap(map.GetMapId())->GetNavMesh();
    if (_navMesh)
    {
        _navMeshQuery = dtAllocNavMeshQuery();
        if (dtStatusFailed(_navMeshQuery->init(_navMesh, 4096)))
        {
            dtFreeNavMeshQuery(_navMeshQuery);
            m_map.m_log->Log(1, _T("PathInfo navMeshQuery failed to init"));
            return;
        }
        //BuildPolyPath(_startPosition, _endPosition);
    }
    ASSERT(_navMesh);
}

PathGenerator::~PathGenerator()
{
    // m_navMesh is not ours to delete
    if (_navMesh && _navMeshQuery)
        dtFreeNavMeshQuery(_navMeshQuery);
    if (_filter)
        delete _filter;
}
void PathGenerator::Reset()
{
    memset(_pathPolyRefs, 0, sizeof(_pathPolyRefs));
    _polyLength = 0;
    _type = PATHFIND_BLANK;
    _buildPathTick = 0;
    _heightRefIndex = 0;
    if (_filter)
        _filter->Reset();
}


bool PathGenerator::GetHeight(float x, float y, float& z)
{
    float pos[VERTEX_SIZE] = { y, z, x };
    float result = FLT_MAX;
    float minD = FLT_MAX;
    uint32 len = _polyLength;
    for (uint32 i = _heightRefIndex; i < len; ++i)
    {
        float closestPoint[VERTEX_SIZE];
        if (i < _polyLength)
        {
            if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(_pathPolyRefs[i], pos, closestPoint, NULL, NULL)))
                continue;
            float d = dtVdist2DSqr(pos, closestPoint);
            if (d < 0.01f)
            {
                z = closestPoint[1];
                _heightRefIndex = i;
                return true;
            }
            if (d < minD)
            {
                result = closestPoint[1];
                minD = d;
            }
        }
    }
    if (minD < 0.3f)
    {
        z = result;
        return true;
    }
    return false;
}

dtPolyRef PathGenerator::GetPathPolyByPosition(dtPolyRef const* polyPath, uint32 polyPathSize, float const* point, float* distance) const
{
    if (!polyPath || !polyPathSize)
        return INVALID_POLYREF;

    dtPolyRef nearestPoly = INVALID_POLYREF;
    float minDist2d = FLT_MAX;
    float minDist3d = 0.0f;

    for (uint32 i = 0; i < polyPathSize; ++i)
    {
        float closestPoint[VERTEX_SIZE];
        bool posOverPoly = false;
        if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(polyPath[i], point, closestPoint, &posOverPoly, NULL)))
            continue;
        float d = 0.f;
        //float d = dtVdist2DSqr(point, closestPoint);
        if (posOverPoly || (d = dtVdist2DSqr(point, closestPoint)) < minDist2d)
        {
            minDist2d = d;
            nearestPoly = polyPath[i];
            minDist3d = dtVdistSqr(point, closestPoint);
        }

        if (minDist2d < 0.01f) // shortcut out - close enough for us
            break;
    }

    if (distance)
        *distance = dtMathSqrtf(minDist3d);

    return (minDist2d < 3.0f) ? nearestPoly : INVALID_POLYREF;
}
dtPolyRef PathGenerator::GetPathPolyByPositionReverse(dtPolyRef const* polyPath, uint32 polyPathSize, float const* point, float* distance) const
{
    if (!polyPath || !polyPathSize)
        return INVALID_POLYREF;

    dtPolyRef nearestPoly = INVALID_POLYREF;
    float minDist2d = FLT_MAX;
    float minDist3d = 0.0f;

    for (int i = polyPathSize - 1; i >= 0; --i)
    {
        float closestPoint[VERTEX_SIZE];
        if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(polyPath[i], point, closestPoint, NULL, NULL)))
            continue;

        float d = dtVdist2DSqr(point, closestPoint);
        if (d < minDist2d)
        {
            minDist2d = d;
            nearestPoly = polyPath[i];
            minDist3d = dtVdistSqr(point, closestPoint);
        }

        if (minDist2d < 0.01f) // shortcut out - close enough for us
            break;
    }

    if (distance)
        *distance = dtMathSqrtf(minDist3d);

    return (minDist2d < 3.0f) ? nearestPoly : INVALID_POLYREF;
}

dtPolyRef PathGenerator::GetPolyByLocation(float const* point, bool reverse, float* distance, dtPolyRef* waterRef) const
{
    // first we check the current path
    // if the current path doesn't contain the current poly,
    // we need to use the expensive navMesh.findNearestPoly
    dtPolyRef polyRef = reverse ? GetPathPolyByPositionReverse(_pathPolyRefs, _polyLength, point, distance) : GetPathPolyByPosition(_pathPolyRefs, _polyLength, point, distance);
    if (polyRef != INVALID_POLYREF)
        return polyRef;

    // we don't have it in our old path
    // try to get it by findNearestPoly()
    // first try with low search box
    float extents[VERTEX_SIZE] = {3.0f, 100.0f, 3.0f};    // bounds of poly search area
    float closestPoint[VERTEX_SIZE] = {0.0f, 0.0f, 0.0f};
    if (dtStatusSucceed(_navMeshQuery->findNearestPoly(point, extents, _filter, &polyRef, closestPoint, waterRef)) && polyRef != INVALID_POLYREF)
    {
        *distance = dtVdist(closestPoint, point);
        return polyRef;
    }
    /*
    // still nothing ..
    // try with bigger search box
    // Note that the extent should not overlap more than 128 polygons in the navmesh (see dtNavMeshQuery::findNearestPoly)
    extents[1] = 100.0f;
	extents[0] = 3.0f;
	extents[2] = 3.0f;

    if (dtStatusSucceed(_navMeshQuery->findNearestPoly(point, extents, _filter, &polyRef, closestPoint, waterRef)) && polyRef != INVALID_POLYREF)
    {
        *distance = dtVdist(closestPoint, point);
        return polyRef;
    }*/

    return INVALID_POLYREF;
}
#define LONG_PATH_POLY_LENGTH 15
#define FAR_FAR_AWAY_POLY_LENGTH 300
bool PathGenerator::IsLongPath(float x, float y, float z)
{
    float pos[3] = { y, z, x };
    float d = 0.f;
    dtPolyRef polyRef = GetPathPolyByPosition(_pathPolyRefs, _polyLength, pos, &d);
    int i = 0;
    for (; i < _polyLength; i++)
    {
        if (_pathPolyRefs[i] == polyRef)
            break;
    }
    return _polyLength - i > LONG_PATH_POLY_LENGTH;
}

void PathGenerator::BuildPolyPathReuse(G3D::Vector3 const& startPos, G3D::Vector3 const& endPos)
{
    //check if the last time we built will be helpful
    if ((_polyLength > LONG_PATH_POLY_LENGTH + 1 && _type == PATHFIND_NORMAL) || (_polyLength > FAR_FAR_AWAY_POLY_LENGTH && _type == PATHFIND_INCOMPLETE))
    {
        m_map.m_log->Log(5, _T("++ reuse old poly paths"));
        float d = 0.f;
        float endPoint[3] = { endPos.y, endPos.z, endPos.x };
        float closestPoint[VERTEX_SIZE];
        //if (dtStatusSucceed(_navMeshQuery->closestPointOnPoly(_pathPolyRefs[_polyLength - 1], endPoint, closestPoint, NULL))
        //    && dtVdist2DSqr(endPoint, closestPoint) < 3.f)
        {
            //dtPolyRef endPoly = _pathPolyRefs[_polyLength - 1];
            dtPolyRef endPoly = 0;
            dtPolyRef startPoly = 0;
            dtPolyRef startWaterPoly = 0;
            float startPoint[3] = { startPos.y, startPos.z, startPos.x };
            float extents[VERTEX_SIZE] = { 3.0f, 5.0f, 3.0f };    // bounds of poly search area
            float closestPoint[VERTEX_SIZE] = { 0.0f, 0.0f, 0.0f };
            if (dtStatusSucceed(_navMeshQuery->findNearestPoly(startPoint, extents, _filter, &startPoly, closestPoint, &startWaterPoly)) && startPoly != INVALID_POLYREF)
            {
                if (startPoly != INVALID_POLYREF)
                {
                    int i = 0;
                    for (; i < _polyLength; i++)
                    {
                        if (_pathPolyRefs[i] == startPoly)
                            break;
                    }
                    if (i == _polyLength && startWaterPoly && startWaterPoly != startPoly)
                    {
                        for (i = 0; i < _polyLength; i++)
                        {
                            if (_pathPolyRefs[i] == startWaterPoly)
                                break;
                        }
                        if (i != _polyLength)
                            startPoly = startWaterPoly;
                    }
                    int startPolyIndex = i;
                    //if (i == _polyLength)//BuildPointPath will remove those polies from _pathPolyRefs
                    //    i = LONG_PATH_POLY_LENGTH;
                    //else
                    for (i += LONG_PATH_POLY_LENGTH; i < _polyLength; i++)
                    {
                        float center[3] = { 0.f, 0.f, 0.f };
                        _navMeshQuery->getCenterPoint(_pathPolyRefs[i], center);
                        if (dtVdistSqr(startPoint, center) > 3600.f)//60
                            break;
                    }

                    if (_polyLength > i + 1)//last ref not make sense
                    {
                        dtPolyRef reused[MAX_PATH_LENGTH];
                        int size = _polyLength - i;
                        ASSERT(size > 1);
                        {
                            memcpy(reused, _pathPolyRefs + i, size * sizeof(dtPolyRef));

                            _type = PATHFIND_BLANK;
                            _polyLength = 0;
                            _heightRefIndex = 0;
                            _filter->cache->Reset();
                            _navMeshQuery->clear();
                            //endpoly is not used here
                            BuildPolyPath(startPoint, startPoly, endPoint, endPoly, reused, size);
                            if (_type == PATHFIND_NORMAL)
                                return;
                            //use no monster map to build
                            m_map.m_log->Log(5, _T("++ BuildPolyPath :: try use no monster map to rebuild"));
                            _type = PATHFIND_BLANK;
                            _polyLength = 0;
                            _filter->cache->Reset();
                            _navMeshQuery->clear();
                            _navMeshQuery->disableMonsterCheck = true;
                            _BuildPolyPath(startPoint, startPoly, endPoint, endPoly);
                            _navMeshQuery->disableMonsterCheck = false;

                            
                        }
                    }
                    else
                        m_map.m_log->Log(2, _T("++ reuse failed, start poly:%x, index:%d"), (uint32)startPoly, startPolyIndex);

                }
            }
            else
                m_map.m_log->Log(2, _T("++ reuse Not found the start poly"));
        }
  
        /*int i = _polyLength - 1;
        for (; i >= 0; i--)
        {
            dtNode* node = _filter->nodePool->getNode(_pathPolyRefs[i]);
            int idx = _filter->nodePool->getNodeIdx(node);
            uint32 score = _filter->cache->Get(idx);
            if (score)
                break;            
        }
        dtPolyRef reused[MAX_PATH_LENGTH];
        int size = _polyLength - i - 2;
        if (i > 0 && i < _polyLength - 3 && size > 0)
        {
            //2 means to the second 0 score poly, if monster has updated their pos
            memcpy(reused, _pathPolyRefs + i + 2, size * sizeof(dtPolyRef));
            
            _polyLength = 0;
            _filter->cache->Reset();
            _navMeshQuery->clear();
            BuildPolyPath(startPos, endPos, reused, size);
            return;
        }
        else*/
    }
    m_map.m_log->Log(5, _T("++ reuse old poly paths failed:old path length:%d old path type:%d"), _polyLength, _type);

    _type = PATHFIND_BLANK;
    _polyLength = 0;
    _heightRefIndex = 0;
    _filter->cache->Reset();
    _navMeshQuery->clear();
    BuildPolyPath(startPos, endPos);
}
void PathGenerator::BuildPolyPath(G3D::Vector3 const& startPos, G3D::Vector3 const& endPos)
{
    _buildPathTick = GetWoWTickCount();

    // *** getting start/end poly logic ***
    float distToStartPoly, distToEndPoly;
    float startPoint[VERTEX_SIZE] = { startPos.y, startPos.z, startPos.x };
    float endPoint[VERTEX_SIZE] = { endPos.y, endPos.z, endPos.x };

    //_filter->gridMgr.SetDestPos(endPoint);
    dtPolyRef startWaterPoly = 0;
    dtPolyRef endWaterPoly = 0;

    dtPolyRef startPoly = GetPolyByLocation(startPoint, false, &distToStartPoly, &startWaterPoly);
    dtPolyRef endPoly = GetPolyByLocation(endPoint, true, &distToEndPoly, &endWaterPoly);

    // we have a hole in our mesh
    // make shortcut path and mark it as NOPATH ( with flying and swimming exception )
    // its up to caller how he will use this info
    if (startPoly == INVALID_POLYREF || endPoly == INVALID_POLYREF)
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: (startPoly == 0 || endPoly == 0)"));
        BuildShortcut();

        _type = PathType(PATHFIND_NORMAL | PATHFIND_NOT_USING_PATH);
        return;
    }

    // we may need a better number here
    bool farFromPoly = (distToStartPoly > 7.0f || distToEndPoly > 7.0f);
    if (farFromPoly)
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: farFromPoly distToStartPoly=%.3f distToEndPoly=%.3f"), distToStartPoly, distToEndPoly);
        float closestPoint[VERTEX_SIZE];
        // we may want to use closestPointOnPolyBoundary instead
        if (dtStatusSucceed(_navMeshQuery->closestPointOnPoly(endPoly, endPoint, closestPoint, NULL, NULL)))
        {
            if (startPoint[0] == closestPoint[0] && startPoint[1] == closestPoint[1] && startPoint[2] == closestPoint[2])
            {
                _type = PATHFIND_NOPATH;
                return;
            }
            dtVcopy(endPoint, closestPoint);
            SetActualEndPosition(G3D::Vector3(endPoint[2], endPoint[0], endPoint[1]));
        }

        _type = PATHFIND_INCOMPLETE;
    }
    _heightRefIndex = 0;
    dtPolyRef from, end;
    if (startPoly && startWaterPoly && startPoly != startWaterPoly &&
        endPoly && endWaterPoly && endPoly != endWaterPoly)
    {
        from = startPoly;
        end = endPoly;
    }
    else
    {
        from = startPoly;
        end = endPoly;
        if (startWaterPoly)
            from = startWaterPoly;
        if (endWaterPoly)
            end = endWaterPoly;
    }
    _BuildPolyPath(startPoint, from, endPoint, end);

    if (_type != PATHFIND_INCOMPLETE)
        return;

    if (dtVdist(startPoint, endPoint) > 1200.f && _polyLength > FAR_FAR_AWAY_POLY_LENGTH)
        return;
    bool polychanged = false;

    if (startPoly && startWaterPoly && startPoly != startWaterPoly &&
        endPoly && endWaterPoly && endPoly != endWaterPoly)
    {
        from = startWaterPoly;
        end = endWaterPoly;
        polychanged = true;
    }
    else
    {
        if (startPoly != from)
        {
            m_map.m_log->Log(5, _T("++ BuildPolyPath :: use start poly"));
            from = startPoly;
            polychanged = true;
        }
        if (endPoly != end)
        {
            m_map.m_log->Log(5, _T("++ BuildPolyPath :: use end poly"));
            end = endPoly;
            polychanged = true;
        }
    }
    if (polychanged)
    {
        _type = PATHFIND_BLANK;
        _polyLength = 0;
        _filter->cache->Reset();
        _navMeshQuery->clear();
        _BuildPolyPath(startPoint, from, endPoint, end);
        if (_type != PATHFIND_INCOMPLETE)
            return;
    }
    m_map.m_log->Log(5, _T("++ BuildPolyPath :: imcomplete, try use no monster map to build it"));
    _type = PATHFIND_BLANK;
    _polyLength = 0;
    _filter->cache->Reset();
    _navMeshQuery->clear();
    _navMeshQuery->disableMonsterCheck = true;
    _BuildPolyPath(startPoint, startPoly, endPoint, endPoly);
    _navMeshQuery->disableMonsterCheck = false;
    if (_type != PATHFIND_NORMAL)
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: no monster map build failed"));
        return;
    }
    /*if (_polyLength > LONG_PATH_POLY_LENGTH + 1)//last ref not make sense
    {
        dtPolyRef reused[MAX_PATH_LENGTH];
        int size = _polyLength - LONG_PATH_POLY_LENGTH;
        ASSERT(size > 1);
        {
            memcpy(reused, _pathPolyRefs + LONG_PATH_POLY_LENGTH, size * sizeof(dtPolyRef));

            _type = PATHFIND_BLANK;
            _polyLength = 0;
            _filter->cache->Reset();
            _navMeshQuery->clear();
            BuildPolyPath(startPoint, startPoly, endPoint, endPoly, reused, size);
            return;
        }
    }*/

}
void PathGenerator::_BuildPolyPath(const float* startPoint, dtPolyRef startPoly, const float* endPoint, dtPolyRef endPoly)
{
    // *** poly path generating logic ***

    // start and end are on same polygon
    // just need to move in straight line
    if (startPoly == endPoly)
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: (startPoly == endPoly)"));

        BuildShortcut();

        _pathPolyRefs[0] = startPoly;
        _polyLength = 1;

        _type = PATHFIND_NORMAL;
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: path type %d", _type));
        return;
    }

    // look for startPoly/endPoly in current path
    /// @todo we can merge it with getPathPolyByPosition() loop
    bool startPolyFound = false;
    bool endPolyFound = false;
    uint32 pathStartIndex = 0;
    uint32 pathEndIndex = 0;

    if (_polyLength)
    {
        for (; pathStartIndex < _polyLength; ++pathStartIndex)
        {
            // here to catch few bugs
            if (_pathPolyRefs[pathStartIndex] == INVALID_POLYREF)
            {
                break;
            }

            if (_pathPolyRefs[pathStartIndex] == startPoly)
            {
                startPolyFound = true;
                break;
            }
        }

        for (pathEndIndex = _polyLength - 1; pathEndIndex > pathStartIndex; --pathEndIndex)
            if (_pathPolyRefs[pathEndIndex] == endPoly)
            {
                endPolyFound = true;
                break;
            }
    }

    if (startPolyFound && endPolyFound)
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: (startPolyFound && endPolyFound)"));

        // we moved along the path and the target did not move out of our old poly-path
        // our path is a simple subpath case, we have all the data we need
        // just "cut" it out

        _polyLength = pathEndIndex - pathStartIndex + 1;
        memmove(_pathPolyRefs, _pathPolyRefs + pathStartIndex, _polyLength * sizeof(dtPolyRef));
    }
    else if (startPolyFound && !endPolyFound)
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: (startPolyFound && !endPolyFound)"));

        // we are moving on the old path but target moved out
        // so we have atleast part of poly-path ready

        _polyLength -= pathStartIndex;

        // try to adjust the suffix of the path instead of recalculating entire length
        // at given interval the target cannot get too far from its last location
        // thus we have less poly to cover
        // sub-path of optimal path is optimal

        // take ~80% of the original length
        /// @todo play with the values here
        uint32 prefixPolyLength = uint32(_polyLength * 0.8f + 0.5f);
        memmove(_pathPolyRefs, _pathPolyRefs + pathStartIndex, prefixPolyLength * sizeof(dtPolyRef));

        dtPolyRef suffixStartPoly = _pathPolyRefs[prefixPolyLength - 1];

        // we need any point on our suffix start poly to generate poly-path, so we need last poly in prefix data
        float suffixEndPoint[VERTEX_SIZE];
        if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(suffixStartPoly, endPoint, suffixEndPoint, NULL, NULL)))
        {
            // we can hit offmesh connection as last poly - closestPointOnPoly() don't like that
            // try to recover by using prev polyref
            --prefixPolyLength;
            suffixStartPoly = _pathPolyRefs[prefixPolyLength - 1];
            if (dtStatusFailed(_navMeshQuery->closestPointOnPoly(suffixStartPoly, endPoint, suffixEndPoint, NULL, NULL)))
            {
                // suffixStartPoly is still invalid, error state
                BuildShortcut();
                _type = PATHFIND_NOPATH;
                return;
            }
        }

        // generate suffix
        uint32 suffixPolyLength = 0;

        dtStatus dtResult;
        if (_straightLine)
        {
            float hit = 0;
            float hitNormal[3];
            memset(hitNormal, 0, sizeof(hitNormal));

            m_cs.Lock();
            dtResult = _navMeshQuery->raycast(
                suffixStartPoly,
                suffixEndPoint,
                endPoint,
                _filter,
                &hit,
                hitNormal,
                _pathPolyRefs + prefixPolyLength - 1,
                (int*)&suffixPolyLength,
                MAX_PATH_LENGTH - prefixPolyLength);
            m_cs.Unlock();
            // raycast() sets hit to FLT_MAX if there is a ray between start and end
            if (hit != FLT_MAX)
            {
                // the ray hit something, return no path instead of the incomplete one
                _type = PATHFIND_NOPATH;
                return;
            }
        }
        else
        {
            m_cs.Lock();
            dtResult = _navMeshQuery->findPath(
                suffixStartPoly,    // start polygon
                endPoly,            // end polygon
                suffixEndPoint,     // start position
                endPoint,           // end position
                _filter,            // polygon search filter
                _pathPolyRefs + prefixPolyLength - 1,    // [out] path
                (int*)&suffixPolyLength,
                MAX_PATH_LENGTH - prefixPolyLength);   // max number of polygons in output path
            m_cs.Unlock();
        }

        if (!suffixPolyLength || dtStatusFailed(dtResult))
        {
            // this is probably an error state, but we'll leave it
            // and hopefully recover on the next Update
            // we still need to copy our preffix
            m_map.m_log->Log(1, _T("Path Build failed: 0 length path"));
        }

        m_map.m_log->Log(5, _T("++  m_polyLength=%u prefixPolyLength=%u suffixPolyLength=%u"), _polyLength, prefixPolyLength, suffixPolyLength);

        // new path = prefix + suffix - overlap
        _polyLength = prefixPolyLength + suffixPolyLength - 1;
    }
    else
    {
        m_map.m_log->Log(5, _T("++ BuildPolyPath :: (!startPolyFound && !endPolyFound)"));

        // either we have no path at all -> first run
        // or something went really wrong -> we aren't moving along the path to the target
        // just generate new path

        // free and invalidate old path data
        Clear();

        dtStatus dtResult;
        if (_straightLine)
        {
            float hit = 0;
            float hitNormal[3];
            memset(hitNormal, 0, sizeof(hitNormal));

            m_cs.Lock();
            dtResult = _navMeshQuery->raycast(
                startPoly,
                startPoint,
                endPoint,
                _filter,
                &hit,
                hitNormal,
                _pathPolyRefs,
                (int*)&_polyLength,
                MAX_PATH_LENGTH);
            m_cs.Unlock();

            // raycast() sets hit to FLT_MAX if there is a ray between start and end
            if (hit != FLT_MAX)
            {
                // the ray hit something, return no path instead of the incomplete one
                _type = PATHFIND_NOPATH;
                return;
            }
        }
        else
        {
            m_cs.Lock();
            dtResult = _navMeshQuery->findPath(
                startPoly,          // start polygon
                endPoly,            // end polygon
                startPoint,         // start position
                endPoint,           // end position
                _filter,           // polygon search filter
                _pathPolyRefs,     // [out] path
                (int*)&_polyLength,
                MAX_PATH_LENGTH);   // max number of polygons in output path
            m_cs.Unlock();
        }

        if (!_polyLength || dtStatusFailed(dtResult))
        {
            // only happens if we passed bad data to findPath(), or navmesh is messed up
            //m_map.m_log->Log(1, _T("Path Build failed: 0 length path"));
            //BuildShortcut();
            _type = PATHFIND_NOPATH;
            return;
        }
    }

    // by now we know what type of path we can get
    if (_pathPolyRefs[_polyLength - 1] == endPoly && !(_type & PATHFIND_INCOMPLETE))
        _type = PATHFIND_NORMAL;
    else
        _type = PATHFIND_INCOMPLETE;

}

void PathGenerator::BuildPolyPath(const float* startPos, dtPolyRef startPoly, const float* endPos, dtPolyRef endPoly, dtPolyRef const* reusedLastPath, uint32 reusedPolyPathSize)
{
    if (reusedPolyPathSize > 1)
    {
        float reused[3] = { 0.f, 0.f, 0.f };
        G3D::Vector3 reused3D;
        _navMeshQuery->getCenterPoint(reusedLastPath[0], reused);
        _BuildPolyPath(startPos, startPoly, reused, reusedLastPath[0]);
        if (_polyLength)
        {
            if (_type != PATHFIND_NORMAL)
            {
                m_map.m_log->Log(1, _T("++ Build Reused Path failed %d"), _type);
                return;
            }

            ASSERT(_pathPolyRefs[_polyLength - 1] == reusedLastPath[0]);
            //ASSERT(_polyLength + reusedPolyPathSize - 1 < MAX_PATH_LENGTH);
            uint32 size = min(reusedPolyPathSize - 1, MAX_PATH_LENGTH - _polyLength);
            memcpy(_pathPolyRefs + _polyLength, reusedLastPath + 1, size * sizeof(dtPolyRef));
            _polyLength += reusedPolyPathSize - 1;

            _filter->refreshPolyScore(_navMeshQuery->getAttachedNavMesh(), reusedLastPath + 1, reusedPolyPathSize - 1);
        }
        return;
    }
    _BuildPolyPath(startPos, startPoly, endPos, endPoly);
}


void PathGenerator::BuildPointPath(const float *startPoint, const float *endPoint)
{
    float pathPoints[MAX_POINT_PATH_LENGTH*VERTEX_SIZE];
    uint32 pointCount = 0;
    dtStatus dtResult = DT_FAILURE;
    if (_straightLine)
    {
        dtResult = DT_SUCCESS;
        pointCount = 1;
        memcpy(&pathPoints[VERTEX_SIZE * 0], startPoint, sizeof(float)* 3); // first point

        // path has to be split into polygons with dist SMOOTH_PATH_STEP_SIZE between them
        G3D::Vector3 startVec = G3D::Vector3(startPoint[0], startPoint[1], startPoint[2]);
        G3D::Vector3 endVec = G3D::Vector3(endPoint[0], endPoint[1], endPoint[2]);
        G3D::Vector3 diffVec = (endVec - startVec);
        G3D::Vector3 prevVec = startVec;
        float len = diffVec.length();
        diffVec *= SMOOTH_PATH_STEP_SIZE / len;
        while (len > SMOOTH_PATH_STEP_SIZE)
        {
            len -= SMOOTH_PATH_STEP_SIZE;
            prevVec += diffVec;
            pathPoints[VERTEX_SIZE * pointCount + 0] = prevVec.x;
            pathPoints[VERTEX_SIZE * pointCount + 1] = prevVec.y;
            pathPoints[VERTEX_SIZE * pointCount + 2] = prevVec.z;
            ++pointCount;
        }

        memcpy(&pathPoints[VERTEX_SIZE * pointCount], endPoint, sizeof(float)* 3); // last point
        ++pointCount;
    }
    else if (_useStraightPath)
    {
        dtResult = _navMeshQuery->findStraightPath(
                startPoint,         // start position
                endPoint,           // end position
                _pathPolyRefs,     // current path
                _polyLength,       // lenth of current path
                pathPoints,         // [out] path corner points
                NULL,               // [out] flags
                NULL,               // [out] shortened path
                (int*)&pointCount,
                _pointPathLimit);   // maximum number of points/polygons to use
    }
    else
    {
        dtResult = FindSmoothPath(
                startPoint,         // start position
                endPoint,           // end position
                _pathPolyRefs,     // current path
                _polyLength,       // length of current path
                pathPoints,         // [out] path corner points
                (int*)&pointCount,
                _pointPathLimit);    // maximum number of points
    }

    if (pointCount < 2 || dtStatusFailed(dtResult))
    {
        // only happens if pass bad data to findStraightPath or navmesh is broken
        // single point paths can be generated here
        /// @todo check the exact cases
        m_map.m_log->Log(1, _T("++ PathGenerator::BuildPointPath FAILED! path sized %d returned"), pointCount);
        BuildShortcut();
        _type = PATHFIND_NOPATH;
        return;
    }
    else if (pointCount == _pointPathLimit)
    {
        m_map.m_log->Log(1, _T("++ PathGenerator::BuildPointPath FAILED! path sized %d returned, lower than limit set to %d"), pointCount, _pointPathLimit);
        BuildShortcut();
        _type = PATHFIND_SHORT;
        return;
    }

    _pathPoints.resize(pointCount);
    for (uint32 i = 0; i < pointCount; ++i)
        _pathPoints[i] = G3D::Vector3(pathPoints[i*VERTEX_SIZE+2], pathPoints[i*VERTEX_SIZE], pathPoints[i*VERTEX_SIZE+1]);

    NormalizePath();

    // first point is always our current location - we need the next one
    SetActualEndPosition(_pathPoints[pointCount-1]);

    // force the given destination, if needed
    if (_forceDestination &&
        (!(_type & PATHFIND_NORMAL) || !InRange(GetEndPosition(), GetActualEndPosition(), 1.0f, 1.0f)))
    {
        // we may want to keep partial subpath
        if (Dist3DSqr(GetActualEndPosition(), GetEndPosition()) < 0.3f * Dist3DSqr(GetStartPosition(), GetEndPosition()))
        {
            SetActualEndPosition(GetEndPosition());
            _pathPoints[_pathPoints.size()-1] = GetEndPosition();
        }
        else
        {
            SetActualEndPosition(GetEndPosition());
            BuildShortcut();
        }

        _type = PathType(PATHFIND_NORMAL | PATHFIND_NOT_USING_PATH);
    }

    m_map.m_log->Log(5, _T("++ PathGenerator::BuildPointPath path type %d size %d poly-size %d"), _type, pointCount, _polyLength);
}

void PathGenerator::NormalizePath()
{
    //for (uint32 i = 0; i < _pathPoints.size(); ++i)
    //    _sourceUnit->UpdateAllowedPositionZ(_pathPoints[i].x, _pathPoints[i].y, _pathPoints[i].z);
}

void PathGenerator::BuildShortcut()
{

    Clear();

    // make two point path, our curr pos is the start, and dest is the end
    _pathPoints.resize(2);

    // set start and a default next position
    _pathPoints[0] = GetStartPosition();
    _pathPoints[1] = GetActualEndPosition();

    NormalizePath();

    _type = PATHFIND_SHORTCUT;
}

void PathGenerator::CreateFilter(MonsterGridMgr& gridMgr)
{
    _filter = new MyQueryFilter(gridMgr, _navMeshQuery->getNodePool());
    UpdateFilter();
}

void PathGenerator::UpdateFilter()
{
    uint16 includeFlags = 0;
    uint16 excludeFlags = 0;
    includeFlags |= (NAV_GROUND | NAV_WMO | NAV_M2 | NAV_WATER | NAV_MAGMA_SLIME);


    _filter->setIncludeFlags(includeFlags);
    _filter->setExcludeFlags(excludeFlags);

    // allow creatures to cheat and use different movement types if they are moved
    // forcefully into terrain they can't normally move in
}

NavTerrain PathGenerator::GetNavTerrain(float x, float y, float z)
{
    LiquidData data;
    ZLiquidStatus liquidStatus = m_map.getLiquidStatus(x, y, z, z, MAP_ALL_LIQUIDS, 2.f, &data);
    if (liquidStatus == LIQUID_MAP_NO_WATER)
        return NAV_GROUND;

	switch (data.type_flags)
    {
        case MAP_LIQUID_TYPE_WATER:
        case MAP_LIQUID_TYPE_OCEAN:
            return NAV_WATER;
        case MAP_LIQUID_TYPE_MAGMA:
            return NAV_MAGMA_SLIME;
        case MAP_LIQUID_TYPE_SLIME:
            return NAV_MAGMA_SLIME;
        default:
            return NAV_GROUND;
    }
}

bool PathGenerator::HaveTile(const G3D::Vector3& p) const
{
    int tx = -1, ty = -1;
    float point[VERTEX_SIZE] = {p.y, p.z, p.x};

    _navMesh->calcTileLoc(point, &tx, &ty);

    /// Workaround
    /// For some reason, often the tx and ty variables wont get a valid value
    /// Use this check to prevent getting negative tile coords and crashing on getTileAt
    if (tx < 0 || ty < 0)
        return false;

    return (_navMesh->getTileAt(tx, ty, 0) != NULL);
}

uint32 PathGenerator::FixupCorridor(dtPolyRef* path, uint32 npath, uint32 maxPath, dtPolyRef const* visited, uint32 nvisited)
{
    int32 furthestPath = -1;
    int32 furthestVisited = -1;

    // Find furthest common polygon.
    for (int32 i = npath-1; i >= 0; --i)
    {
        bool found = false;
        for (int32 j = nvisited-1; j >= 0; --j)
        {
            if (path[i] == visited[j])
            {
                furthestPath = i;
                furthestVisited = j;
                found = true;
            }
        }
        if (found)
            break;
    }

    // If no intersection found just return current path.
    if (furthestPath == -1 || furthestVisited == -1)
        return npath;

    // Concatenate paths.

    // Adjust beginning of the buffer to include the visited.
    uint32 req = nvisited - furthestVisited;
    uint32 orig = uint32(furthestPath + 1) < npath ? furthestPath + 1 : npath;
    uint32 size = npath > orig ? npath - orig : 0;
    if (req + size > maxPath)
        size = maxPath-req;

    if (size)
        memmove(path + req, path + orig, size * sizeof(dtPolyRef));

    // Store visited
    for (uint32 i = 0; i < req; ++i)
        path[i] = visited[(nvisited - 1) - i];

    return req+size;
}

bool PathGenerator::GetSteerTarget(float const* startPos, float const* endPos,
                              float minTargetDist, dtPolyRef * path, uint32 pathSize,
                              float* steerPos, unsigned char& steerPosFlag, dtPolyRef& steerPosRef)
{
    // Find steer target.
    static const uint32 MAX_STEER_POINTS = 3;
    float steerPath[MAX_STEER_POINTS*VERTEX_SIZE];
    unsigned char steerPathFlags[MAX_STEER_POINTS];
    dtPolyRef steerPathPolys[MAX_STEER_POINTS];
    uint32 nsteerPath = 0;
    dtStatus dtResult = _navMeshQuery->findStraightPathOneStep(startPos, endPos, path, pathSize, _filter,
                                                steerPath, steerPathFlags, steerPathPolys, (int*)&nsteerPath, MAX_STEER_POINTS);
    if (!nsteerPath || dtStatusFailed(dtResult))
        return false;

    // Find vertex far enough to steer to.
    uint32 ns = nsteerPath > 1 ? 1 : 0;
    while (ns < nsteerPath)
    {
        // Stop at Off-Mesh link or when point is further than slop away.
        if ((steerPathFlags[ns] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) ||
            !InRangeYZX(&steerPath[ns*VERTEX_SIZE], startPos, minTargetDist, 1000.0f))
            break;
        ns++;
    }
    // Failed to find good point to steer to.
    if (ns >= nsteerPath)
    {
        if (ns < 2)
        {
            m_map.m_log->Log(1, _T("Steer target error!"));
            return false;
        }
        ns = nsteerPath - 1;
    }

    dtVcopy(steerPos, &steerPath[ns*VERTEX_SIZE]);
    steerPos[1] = startPos[1];  // keep Z value
    steerPosFlag = steerPathFlags[ns];
    steerPosRef = steerPathPolys[ns];

    return true;
}

dtStatus PathGenerator::FindSmoothPath(float const* startPos, float const* endPos,
                                     dtPolyRef const* polyPath, uint32 polyPathSize,
                                     float* smoothPath, int* smoothPathSize, uint32 maxSmoothPathSize)
{
    *smoothPathSize = 0;
    uint32 nsmoothPath = 0;

    dtPolyRef polys[MAX_PATH_LENGTH];
    memcpy(polys, polyPath, sizeof(dtPolyRef)*polyPathSize);
    uint32 npolys = polyPathSize;

    float iterPos[VERTEX_SIZE], targetPos[VERTEX_SIZE];
    if (dtStatusFailed(_navMeshQuery->closestPointOnPolyBoundary(polys[0], startPos, iterPos)))
        return DT_FAILURE;

    if (dtStatusFailed(_navMeshQuery->closestPointOnPolyBoundary(polys[npolys-1], endPos, targetPos)))
        return DT_FAILURE;

    dtVcopy(&smoothPath[nsmoothPath*VERTEX_SIZE], iterPos);
    nsmoothPath++;

    // Move towards target a small advancement at a time until target reached or
    // when ran out of memory to store the path.
    while (npolys && nsmoothPath < maxSmoothPathSize)
    {
        // Find location to steer towards.
        float steerPos[VERTEX_SIZE];
        unsigned char steerPosFlag;
        dtPolyRef steerPosRef = INVALID_POLYREF;

        if (!GetSteerTarget(iterPos, targetPos, SMOOTH_PATH_SLOP, polys, npolys, steerPos, steerPosFlag, steerPosRef))
            break;

        bool endOfPath = (steerPosFlag & DT_STRAIGHTPATH_END) != 0;
        bool offMeshConnection = (steerPosFlag & DT_STRAIGHTPATH_OFFMESH_CONNECTION) != 0;

        // Find movement delta.
        float delta[VERTEX_SIZE];
        dtVsub(delta, steerPos, iterPos);
        float len = dtMathSqrtf(dtVdot(delta, delta));
        // If the steer target is end of path or off-mesh link, do not move past the location.
        /*if ((endOfPath || offMeshConnection) && len < SMOOTH_PATH_STEP_SIZE)
            len = 1.0f;
        else
            len = SMOOTH_PATH_STEP_SIZE / len;*/
		len = 1.0f;

        float moveTgt[VERTEX_SIZE];
        dtVmad(moveTgt, iterPos, delta, len);

        // Move
        float result[VERTEX_SIZE];
        const static uint32 MAX_VISIT_POLY = 16;
        dtPolyRef visited[MAX_VISIT_POLY];

		uint32 nvisited = 0;
		//_navMeshQuery->moveAlongSurface(polys[0], iterPos, moveTgt, &_filter, result, visited, (int*)&nvisited, MAX_VISIT_POLY);
		for (; nvisited < npolys && nvisited < MAX_VISIT_POLY;)
		{
			visited[nvisited] = polys[nvisited];
			if (polys[nvisited++] == steerPosRef)
				break;
		}
		dtVcopy(result, steerPos);

		npolys = FixupCorridor(polys, npolys, MAX_PATH_LENGTH, visited, nvisited);

        _navMeshQuery->getPolyHeight(polys[0], result, &result[1], NULL);
        result[1] += 0.5f;
        dtVcopy(iterPos, result);

        // Handle end of path and off-mesh links when close enough.
        if (endOfPath && InRangeYZX(iterPos, targetPos, SMOOTH_PATH_SLOP, 1.0f))
        {
            // Reached end of path.
            dtVcopy(iterPos, targetPos);
            if (nsmoothPath < maxSmoothPathSize)
            {
                dtVcopy(&smoothPath[nsmoothPath*VERTEX_SIZE], iterPos);
                nsmoothPath++;
            }
            break;
        }
        else if (offMeshConnection && InRangeYZX(iterPos, steerPos, SMOOTH_PATH_SLOP, 3.0f))
        {
            // Advance the path up to and over the off-mesh connection.
            dtPolyRef prevRef = INVALID_POLYREF;
            dtPolyRef polyRef = polys[0];
            uint32 npos = 0;
            while (npos < npolys && polyRef != steerPosRef)
            {
                prevRef = polyRef;
                polyRef = polys[npos];
                npos++;
            }

            for (uint32 i = npos; i < npolys; ++i)
                polys[i-npos] = polys[i];

            npolys -= npos;

            // Handle the connection.
            float startPos[VERTEX_SIZE], endPos[VERTEX_SIZE];
            if (dtStatusSucceed(_navMesh->getOffMeshConnectionPolyEndPoints(prevRef, polyRef, startPos, endPos)))
            {
                if (nsmoothPath < maxSmoothPathSize)
                {
                    dtVcopy(&smoothPath[nsmoothPath*VERTEX_SIZE], startPos);
                    nsmoothPath++;
                }
                // Move position at the other side of the off-mesh link.
                dtVcopy(iterPos, endPos);
                _navMeshQuery->getPolyHeight(polys[0], iterPos, &iterPos[1], NULL);
                iterPos[1] += 0.5f;
            }
        }

        // Store results.
        if (nsmoothPath < maxSmoothPathSize)
        {
            dtVcopy(&smoothPath[nsmoothPath*VERTEX_SIZE], iterPos);
			//TRACE(_T("%f, %f, %f\n"), iterPos[2], iterPos[0], iterPos[1]);
			//if (iterPos[0] > 82.f)
			//	int jjjj = 0;
            nsmoothPath++;
        }
    }

    *smoothPathSize = nsmoothPath;

    // this is most likely a loop
    return nsmoothPath < MAX_POINT_PATH_LENGTH ? DT_SUCCESS : DT_FAILURE;
}

bool PathGenerator::InRangeYZX(const float* v1, const float* v2, float r, float h) const
{
    const float dx = v2[0] - v1[0];
    const float dy = v2[1] - v1[1]; // elevation
    const float dz = v2[2] - v1[2];
    return (dx * dx + dz * dz) < r * r && fabsf(dy) < h;
}

bool PathGenerator::InRange(G3D::Vector3 const& p1, G3D::Vector3 const& p2, float r, float h) const
{
    G3D::Vector3 d = p1 - p2;
    return (d.x * d.x + d.y * d.y) < r * r && fabsf(d.z) < h;
}

float PathGenerator::Dist3DSqr(G3D::Vector3 const& p1, G3D::Vector3 const& p2) const
{
    return (p1 - p2).squaredLength();
}

void PathGenerator::ReducePathLenghtByDist(float dist)
{
    if (GetPathType() == PATHFIND_BLANK)
    {
		m_map.m_log->Log(1, _T("PathGenerator::ReducePathLenghtByDist called before path was built"));
        return;
    }

    if (_pathPoints.size() < 2) // path building failure
        return;

    uint32 i = _pathPoints.size();
    G3D::Vector3 nextVec = _pathPoints[--i];
    while (i > 0)
    {
        G3D::Vector3 currVec = _pathPoints[--i];
        G3D::Vector3 diffVec = (nextVec - currVec);
        float len = diffVec.length();
        if (len > dist)
        {
            float step = dist / len;
            // same as nextVec
            _pathPoints[i + 1] -= diffVec * step;
            _pathPoints.resize(i + 2);
            break;
        }
        else if (i == 0) // at second point
        {
            _pathPoints[1] = _pathPoints[0];
            _pathPoints.resize(2);
            break;
        }

        dist -= len;
        nextVec = currVec; // we're going backwards
    }
}
bool PathGenerator::MonsterWillAttack(uint32 refFrom, uint32 refTo, Unit* monster, int playerlevel, bool onlyClose)
{
    int from = std::min(refFrom, _polyLength);
    int to = std::min(refTo, _polyLength);
    for (uint32 i = from; i < to; i++)
    {
        float center[3] = { 0.f, 0.f, 0.f };
        _navMeshQuery->getCenterPoint(_pathPolyRefs[i], center);
        uint32 willattack = monster->WillAttackMe(playerlevel, center[2], center[0], center[1]);
        if (onlyClose ? willattack > 1 : willattack)
            return true;
    }
    return false;
}
