#pragma once
#include "PathGenerator.h"
class StepPathGenerator : public PathGenerator
{
public:
	StepPathGenerator(CCriticalSection& cs, CMapMgr &mapp);
	StepPathGenerator(StepPathGenerator &from);
	~StepPathGenerator(void);

	uint32 BuildPointPath(float *start, float *end, float *steerPos);
	void BuildPolyPath(float* startPos, float* endPos);
	void BuildPolyPathReuse(float* const& startPos, float* const& endPos);
	void SplitPath(const float* from, float* to, float heartbeat, bool flyOrSwim);
	bool IsPositionAtEndPoly(float x, float y, float z);
	bool IsPositionFarFromEndPoly(float x, float y, float z, bool *at);

	StepPathGenerator &operator=(StepPathGenerator &from);

	//dtPolyRef _oldPolyRefs[MAX_PATH_LENGTH];   // array of detour polygon references
	//uint32 _oldPolyLength;                         // number of polygons in the path
	uint32 _steerRefIndex;
	void Reset()
	{
		_steerRefIndex = 0;
		PathGenerator::Reset();
	}

private:
};

