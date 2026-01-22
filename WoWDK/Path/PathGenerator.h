/*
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

#ifndef _PATH_GENERATOR_H
#define _PATH_GENERATOR_H

#include <afxmt.h>
#include "MapMgr.h"
#include "Detour/DetourNavMesh.h"
#include "Detour/DetourNavMeshQuery.h"
#include "G3D/Vector3.h"
#include "../MonsterGrid.h"

// 74*4.0f=296y  number_of_points*interval = max_path_len
// this is way more than actual evade range
// I think we can safely cut those down even more
#define MAX_PATH_LENGTH         600
#define MAX_POINT_PATH_LENGTH   1200

#define SMOOTH_PATH_STEP_SIZE   4.0f
#define SMOOTH_PATH_SLOP        0.3f

#define VERTEX_SIZE       3
#define INVALID_POLYREF   0

#define MONSTER_PENALTY_D            6.666f
#define SAFE_FIGHT_MONSTER_PENALTY_D 100.f
#define FLEE_PENALTY_D 3.f


enum PathType
{
    PATHFIND_BLANK          = 0x00,   // path not built yet
    PATHFIND_NORMAL         = 0x01,   // normal path
    PATHFIND_SHORTCUT       = 0x02,   // travel through obstacles, terrain, air, etc (old behavior)
    PATHFIND_INCOMPLETE     = 0x04,   // we have partial path to follow - getting closer to target
    PATHFIND_NOPATH         = 0x08,   // no valid path at all or error in generating one
    PATHFIND_NOT_USING_PATH = 0x10,   // used when we are either flying/swiming or on map w/o mmaps
    PATHFIND_SHORT          = 0x20,   // path is longer or equal to its limited path length
    PATHFIND_END_POINT      = 0x40,   // path is longer or equal to its limited path length
};


enum NavTerrain
{
    NAV_EMPTY   = 0x00,
    NAV_GROUND  = 0x01,
    NAV_WMO     = 0x02,
    NAV_M2      = 0x04,
    NAV_WATER   = 0x08,
    NAV_MAGMA_SLIME = 0x10,
    NAV_UNUSED2 = 0x20,
    NAV_UNUSED3 = 0x40,
    NAV_UNUSED4 = 0x80
    // we only have 8 bits
};

typedef std::vector<G3D::Vector3> PointsArray;

class dtNodePool;
class dtNode;
class MyQueryFilter : public dtQueryFilter
{
public:
    MyQueryFilter(MonsterGridMgr& mgr, dtNodePool *nodes) : gridMgr(mgr), nodePool(nodes)
    {
        cache = new GridCache();
    }
    virtual ~MyQueryFilter() 
    { 
        delete cache; 
    }
    void Reset()
    {
        if (cache)
        {
            cache->Reset();
        }
    }

    inline float getCost(const float* pa, const float* pb,
        const dtPolyRef /*prevRef*/, const dtMeshTile* /*prevTile*/, const dtPoly* /*prevPoly*/,
        const dtPolyRef /*curRef*/, const dtMeshTile* /*curTile*/, const dtPoly* curPoly,
        const dtPolyRef /*nextRef*/, const dtMeshTile* /*nextTile*/, const dtPoly* /*nextPoly*/) const;
    inline float getCost(const float* pa) const;
    inline float getCost(const float* pa, const float* pb, float* out) const;
    float getSafeFightGroundCost(const dtNode* pb, const dtPoly* curPoly, const float* verts) const;
    //float getPathCost(const float* from_a, const float* from_b, const float* pa, const float* pb, const dtPoly* curPoly) const;
    //float getPathCost(const float* from_c, const float* from_s, const float* pa, const float* pb, float* out_c, float* out_s, const dtPoly* curPoly) const;
    float getFleeCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, float distFromStart) const;
    float getPullCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* pc, unsigned int& score) const;
    float getSafeObjectCost(const float* center, const dtMeshTile* tile, const dtPoly* curPoly, unsigned int* result);
    float getSafeObjectCost(const float* from, const float* pa, const float* pb, float* out, const dtPoly* curPoly, unsigned int* result);
    void getPathCost(const dtNode* pa, const dtNode* pb, const dtPoly* curPoly, const float* verts, const float* posb, float* out);
    void refreshPolyScore(const dtNavMesh* nav, const dtPolyRef* refs, int size);

    MonsterGridMgr & gridMgr;
    dtNodePool* nodePool;		
    GridCache* cache;

};

class PathGenerator
{
    public:
        explicit PathGenerator(CCriticalSection &cs, CMapMgr &map, const float fromX, const float fromY, const float fromZ, const float destX, const float destY, const float destZ, bool useStraightPath = false);
		explicit PathGenerator(CCriticalSection &cs, CMapMgr &mapp, bool useStraightPath = false);
        ~PathGenerator();

        void Reset();

        // option setters - use optional
        void SetUseStraightPath(bool useStraightPath) { _useStraightPath = useStraightPath; }
        void SetPathLengthLimit(float distance) { _pointPathLimit = std::min<uint32>(uint32(distance/SMOOTH_PATH_STEP_SIZE), MAX_POINT_PATH_LENGTH); }

        // result getters
        G3D::Vector3 const& GetStartPosition() const { return _startPosition; }
        G3D::Vector3 const& GetEndPosition() const { return _endPosition; }
        G3D::Vector3 const& GetActualEndPosition() const { return _actualEndPosition; }

        PointsArray const& GetPath() const { return _pathPoints; }

        PathType GetPathType() const { return _type; }
		uint32 GetPolyLength() {return _polyLength;};

        dtPolyRef GetPolyByLocation(float const* Point, bool reverse, float* Distance, dtPolyRef *waterRef) const;

		void BuildPolyPath()
		{
	        BuildPolyPath(_startPosition, _endPosition);
		};
        void BuildPointPath()
		{
		    float startPoint[VERTEX_SIZE] = {_startPosition.y, _startPosition.z, _startPosition.x};
			float endPoint[VERTEX_SIZE] = {_endPosition.y, _endPosition.z, _endPosition.x};
		    // generate the point-path out of our up-to-date poly-path
			BuildPointPath(startPoint, endPoint);
		};
		void BuildPointPath(float const* startPoint, float const* endPoint);

        void ReducePathLenghtByDist(float dist); // path must be already built
		bool GetHeight(float x, float y, float& z);

        uint32 GetBuildTick() { return _buildPathTick; };

        virtual void CreateFilter(MonsterGridMgr& gridMgr);
        void UpdateFilter();
        MyQueryFilter* GetFilter() { return _filter; };

        MonsterGridMgr& GetGridMgr() { return _filter->gridMgr; };
        bool IsLongPath(float x, float y, float z);

        uint32 GetHeightRefIndex() { return _heightRefIndex; };

        bool IsSameStartEndPoint(const float* start, const float* end)
        {
            return (_startPosition.x == start[2] && _startPosition.y == start[0] && _startPosition.z == start[1]
                && _endPosition.x == end[2] && _endPosition.y == end[0] && _endPosition.z == end[1]);
        }

        bool MonsterWillAttack(uint32 refFrom, uint32 refTo, Unit* monster, int playerlevel, bool onlyClose);

        dtPolyRef GetPathPolyByPosition(dtPolyRef const* polyPath, uint32 polyPathSize, float const* Point, float* Distance = NULL) const;
        dtPolyRef GetPathPolyByPositionReverse(dtPolyRef const* polyPath, uint32 polyPathSize, float const* Point, float* Distance = NULL) const;

    private:
		friend class StepPathGenerator;
        friend class FleePathGenerator;
        friend class SafePathGenerator;
        friend class SafeFightPathGenerator;
        friend class PullPathGenerator;
        friend class MyQuestMgr;
        friend class QuestRunningCallback;
        friend class RunningToPositionCallback;
        CMapMgr			&m_map;
        CCriticalSection& m_cs;

        uint32 _buildPathTick;

        dtPolyRef _pathPolyRefs[MAX_PATH_LENGTH];   // array of detour polygon references
        uint32 _polyLength;                         // number of polygons in the path

        PointsArray _pathPoints;  // our actual (x,y,z) path to the target
        PathType _type;                     // tells what kind of path this is

        bool _useStraightPath;  // type of path will be generated
        bool _forceDestination; // when set, we will always arrive at given point
        uint32 _pointPathLimit; // limit point path size; min(this, MAX_POINT_PATH_LENGTH)
        bool _straightLine;     // use raycast if true for a straight line path

        G3D::Vector3 _startPosition;        // {x, y, z} of current location
        G3D::Vector3 _endPosition;          // {x, y, z} of the destination
        G3D::Vector3 _actualEndPosition;    // {x, y, z} of the closest possible point to given destination

        dtNavMesh const* _navMesh;              // the nav mesh
        dtNavMeshQuery * _navMeshQuery;    // the nav mesh query used to find the path

        MyQueryFilter *_filter = NULL;  // use single filter for all movements, update it when needed

        uint32 _heightRefIndex = 0;


        void SetStartPosition(G3D::Vector3 const& point) { _startPosition = point; }
        void SetEndPosition(G3D::Vector3 const& point) { _actualEndPosition = point; _endPosition = point; }
        void SetActualEndPosition(G3D::Vector3 const& point) { _actualEndPosition = point; }
        void NormalizePath();

        void Clear()
        {
            _heightRefIndex = 0;
            _polyLength = 0;
            _pathPoints.clear();
        }

        bool InRange(G3D::Vector3 const& p1, G3D::Vector3 const& p2, float r, float h) const;
        float Dist3DSqr(G3D::Vector3 const& p1, G3D::Vector3 const& p2) const;
        bool InRangeYZX(float const* v1, float const* v2, float r, float h) const;

        bool HaveTile(G3D::Vector3 const& p) const;

        void BuildShortcut();

        NavTerrain GetNavTerrain(float x, float y, float z);
		void BuildPolyPath(G3D::Vector3 const& startPos, G3D::Vector3 const& endPos);
        void _BuildPolyPath(const float* startPos, dtPolyRef startPoly, const float* endPos, dtPolyRef endPoly);
        void BuildPolyPath(const float* startPos, dtPolyRef startPoly, const float* endPos, dtPolyRef endPoly, dtPolyRef const* reusedLastPath, uint32 polyPathSize);

        void BuildPolyPathReuse(G3D::Vector3 const& startPos, G3D::Vector3 const& endPos);

        // smooth path aux functions
        uint32 FixupCorridor(dtPolyRef* path, uint32 npath, uint32 maxPath, dtPolyRef const* visited, uint32 nvisited);
        bool GetSteerTarget(float const* startPos, float const* endPos, float minTargetDist, dtPolyRef * path, uint32 pathSize, float* steerPos,
                            unsigned char& steerPosFlag, dtPolyRef& steerPosRef);
        dtStatus FindSmoothPath(float const* startPos, float const* endPos,
                              dtPolyRef const* polyPath, uint32 polyPathSize,
                              float* smoothPath, int* smoothPathSize, uint32 smoothPathMaxSize);
};

#endif
