#pragma once
#include "stdafx.h"
#include "Game.h"
#include "Updates/Position.h"

class Transport
{
public:
	static Transport instance;
	BOOL Take(CGame& game, uint32 id, int param);
};

class TransportBase
{
public:
	static void CalculatePassengerPosition(WorldPosition& offset, const WorldPosition& transport)
	{
		float inx = offset.x, iny = offset.y, inz = offset.z;
		offset.o = Position::NormalizeOrientation(transport.o + offset.o);

		offset.x = transport.x + inx * std::cos(transport.o) - iny * std::sin(transport.o);
		offset.y = transport.y + iny * std::cos(transport.o) + inx * std::sin(transport.o);
		offset.z = transport.z + inz;
	}
	static void CalculateTransportPosition(WorldPosition& offset, const WorldPosition& player)
	{
		float inx = offset.x, iny = offset.y, inz = offset.z;
		offset.o = Position::NormalizeOrientation(player.o - offset.o);

		offset.x = player.x - inx * std::cos(offset.o) + iny * std::sin(offset.o);
		offset.y = player.y - iny * std::cos(offset.o) - inx * std::sin(offset.o);
		offset.z = player.z - inz;
	}

	static void CalculatePassengerOffset(WorldPosition& player, const WorldPosition& transport)
	{
		player.o = Position::NormalizeOrientation(player.o - transport.o);

		player.z -= transport.z;
		player.y -= transport.y;    // y = searchedY * std::cos(o) + searchedX * std::sin(o)
		player.x -= transport.x;    // x = searchedX * std::cos(o) + searchedY * std::sin(o + pi)
		float inx = player.x, iny = player.y;
		player.y = (iny - inx * std::tan(transport.o)) / (std::cos(transport.o) + std::sin(transport.o) * std::tan(transport.o));
		player.x = (inx + iny * std::tan(transport.o)) / (std::cos(transport.o) + std::sin(transport.o) * std::tan(transport.o));
	}
};


class CGame;
class Subway
{
public:
	enum {
		TO_STORMWIND = 1,
		TO_IRONFORGE = 2
	};
	enum {
		LEAVE_IRONFORGE = 0x87F,
		ENTER_IRONFORGE = 0x876,
		ENTER_STORMWIND = 0x87B,
		LEAVE_STORMWIND = 0x87D
	} AREA_TRIGGER;
	static const uint32 DeeprunTram = 0x171;
	static const uint32 TRAM_ID = 176081;

	const WoWPoint ironforge_side = { 10.984315, 8.418365, -4.029911 }; //
	const WoWPoint ironforge_platform = { 7.8, 8.418365, -3.456943 };
	const WoWPoint stormwind_side = { 9.642371, 2490.88, -4.168931 };//
	const WoWPoint stormwind_platform = { 8.787487, 2490.88, -3.270407 };

	const WoWPoint DunMorogh_topleft = { -3877.0833, 1802.0833, 0 };
	const WoWPoint DunMorogh_botright = { -7160.4165, -3122.9165, 0 };

	const WoWPoint Ironforge_topleft = { -4569.241, -713.5914, 0 };
	const WoWPoint Ironforge_botright = { -5096.8457, -1504.2164, 0 };

	const WoWPoint Elwynn_topleft = { -7939.5833, 1535.4166, 0 };
	const WoWPoint Elwynn_botright = { -10254.166, -1935.4166, 0 };

	const WoWPoint Stormwind_topleft = { -8278.851, 1380.9714, 0 };
	const WoWPoint Stormwind_botright = { -9175.205, 36.70063, 0 };

	BOOL To(CGame& game, int dest);

}; 

// Represents a segment within path leg between stops
struct TransportPathSegment
{
	uint32 SegmentEndArrivalTimestamp = 0;
	uint32 Delay = 0;
	double DistanceFromLegStartAtEnd = 0.0;
};

struct TransportPathEvent
{
	uint32 Timestamp = 0;
	uint32 EventId = 0;
};

// Represents a contignuous part of transport path (without map changes or teleports)
class Vector3D;
struct TransportPathLeg
{
	TransportPathLeg();
	~TransportPathLeg();

	TransportPathLeg(TransportPathLeg const&) = delete;
	TransportPathLeg(TransportPathLeg&&) noexcept;
	TransportPathLeg& operator=(TransportPathLeg const&) = delete;
	TransportPathLeg& operator=(TransportPathLeg&&) noexcept;

	uint32 MapId = 0;
	uint32 StartTimestamp = 0;
	uint32 Duration = 0;
	std::vector<TransportPathSegment> Segments;

	std::vector<Vector3D> splinePath;
	double distance[50] = { 0.f };
};

struct TransportTemplate
{
	TransportTemplate();
	~TransportTemplate();

	TransportTemplate(TransportTemplate const&) = delete;
	TransportTemplate(TransportTemplate&&) noexcept;
	TransportTemplate& operator=(TransportTemplate const&) = delete;
	TransportTemplate& operator=(TransportTemplate&&) noexcept;

	uint32 TotalPathTime = 0;
	double Speed = 0.0;
	double AccelerationRate = 0.0;
	double AccelerationTime = 0.0;
	double AccelerationDistance = 0.0;
	std::vector<TransportPathLeg> PathLegs;
	std::vector<TransportPathEvent> Events;

	uint32 Aboarding(uint32& time, uint32 level, uint32 map, WorldPosition& pos) const;
	TransportPathLeg const* GetLegForTime(uint32 time) const;
	TransportPathLeg const* GetLegForMap(uint32 map) const;
	uint32 GetNextPauseWaypointTimestamp(uint32 time) const;
	double CalculateDistanceMoved(double timePassedInSegment, double segmentDuration, bool isFirstSegment, bool isLastSegment) const;


	std::set<uint32> MapIds;

	void GeneratePath(GameObjectTemplate const* goInfo);

	static TransportTemplate* Load(GameObjectTemplate const* goInfo);

};

class TheramoreBoat
{
public:
	enum {
		TO_KALIMDOR = 1,
		TO_EASTKINGDOM = 0
	};
	static const uint32 BOAT_ID = 176231;

	//player postion : 
	//	player postion : -3898.285400, -595.524170, 6.169140


	BOOL To(CGame& game, int dest);

};

class BootyBayBoat
{
public:
	enum {
		TO_KALIMDOR = 1,
		TO_EASTKINGDOM = 0
	};
	static const uint32 BOAT_ID = 20808;

	//player postion : 
	//	player postion : -3898.285400, -595.524170, 6.169140


	BOOL To(CGame& game, int dest);

};
