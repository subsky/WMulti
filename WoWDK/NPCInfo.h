#pragma once

#pragma once
#include "ByteBuffer.h"
#include "SharedDefines.h"
#include <list>
#include <vector>
#include <map>
#include "ObjectManager.h"
#include "Path/MapMgr.h"

#define MAX_SMALL_GRIDS      16

struct NPCInfo
{
	static bool isInteresting(uint32 type)
	{
		if (type & UNIT_NPC_FLAG_TRAINER)
			int i = 0;
		return type & (UNIT_NPC_FLAG_VENDOR | UNIT_NPC_FLAG_REPAIR | UNIT_NPC_FLAG_VENDOR_REAGENT | UNIT_NPC_FLAG_FLIGHTMASTER | UNIT_NPC_FLAG_TRAINER_CLASS);
	};
	NPCInfo(uint8 c, uint32 f, uint32 t, uint32 k, float x1, float y1, float z1) : camp(c), flags(f), type(t), subtype(k), x(x1), y(y1), z(z1) {};

	float x;
	float y;
	float z;
	//1 alliance 2 horde
	uint8 camp;
	//see NPCFlags
	uint32 flags;
	uint32 type;
	uint32 subtype;
};
struct NPCGrid
{
	bool Add(uint8 camp, uint32 flags, uint32 type, uint32 subtype, float x, float y, float z, vector<uint32>* sells)
	{
		if (flags & (UNIT_NPC_FLAG_VENDOR | UNIT_NPC_FLAG_REPAIR | UNIT_NPC_FLAG_VENDOR_REAGENT))
		{
			vendors.emplace_back(NPCInfo(camp, flags, type, subtype, x, y, z));
			if (!sells)
				return true;
			NPCInfo* npc = &(*vendors.rbegin());
			for (vector<uint32>::iterator i = sells->begin(); i != sells->end(); i++)
			{
				if (this->sells.find(*i) == this->sells.end())
					this->sells[*i] = npc;
				else
				{
					if ((type & UNIT_NPC_FLAG_VENDOR_REAGENT) == 0)
						this->sells[*i] = npc;
				}
			}
			return true;
		}
		else if (flags & (UNIT_NPC_FLAG_TRAINER_CLASS | UNIT_NPC_FLAG_TRAINER_PROFESSION))
		{
			trainers.emplace_back(NPCInfo(camp, flags, type, subtype, x, y, z));
			return true;
		}
		others.emplace_back(NPCInfo(camp, flags, type, subtype, x, y, z));
		return true;
	}
	NPCInfo* Find(uint8 camp, uint32 flag, uint32 type, uint32 subtype)
	{
		if (flag & (UNIT_NPC_FLAG_VENDOR | UNIT_NPC_FLAG_REPAIR | UNIT_NPC_FLAG_VENDOR_REAGENT))
		{
			std::list<NPCInfo>::iterator i = vendors.begin();
			for (; i != vendors.end(); i++)
			{
				if ((*i).camp != 0 && camp != (*i).camp)
					continue;
				if ((i->flags & flag) == 0)
					continue;
				if ((type == 0 || type == (*i).type))
					return &(*i);
			}
			if (type && subtype)//subtype means items entry id
			{
				std::map<uint32, NPCInfo*>::iterator j = sells.find(subtype);
				if (j != sells.end())
					return j->second;
			}
		}
		else if (flag & (UNIT_NPC_FLAG_TRAINER_CLASS | UNIT_NPC_FLAG_TRAINER_PROFESSION))
		{
			std::list<NPCInfo>::iterator i = trainers.begin();
			for (; i != trainers.end(); i++)
			{
				if ((*i).camp != 0 && camp != (*i).camp)
					continue;
				if ((i->flags & flag) == 0)
					continue;
				if ((type == 0 || type == (*i).type) && (subtype == 0 || subtype == (*i).subtype))
					return &(*i);
			}
		}
		else
		{
			std::list<NPCInfo>::iterator i = others.begin();
			for (; i != others.end(); i++)
			{
				if ((*i).camp != 0 && camp != (*i).camp)
					continue;
				if ((type == 0 || type == (*i).type) && (subtype == 0 || subtype == (*i).subtype))
					return &(*i);
			}
		}
		return NULL;
	}

	std::list<NPCInfo> trainers;
	std::list<NPCInfo> vendors;
	std::list<NPCInfo> others;
	std::map<uint32, NPCInfo*> sells;

	~NPCGrid()
	{
		//for (std::list<NPCInfo*>::iterator i = npcs.begin(); i != npcs.end(); i++)
		//	delete* i;
	};
};
struct NPCContainer
{
	NPCGrid* grids[MAX_SMALL_GRIDS][MAX_SMALL_GRIDS];

};
struct NPCContinent
{
	NPCGrid* grids[MAX_NUMBER_OF_GRIDS][MAX_NUMBER_OF_GRIDS] = { 0 };
	~NPCContinent()
	{
		for (uint32 x = 0; x < MAX_NUMBER_OF_GRIDS; x++)
		for (uint32 y = 0; y < MAX_NUMBER_OF_GRIDS; y++)
			if(grids[y][x])
				delete grids[y][x];
	}
};


class NPCInfoMgr
{
public:
	~NPCInfoMgr()
	{
		for (std::map<uint16, NPCContinent*>::iterator i = all.begin(); i != all.end(); i++)
		{
			if (i->second)
				delete i->second;
		}
	};
	void Load(uint16 map, uint16 gridx, uint16 gridy);
	void Save(uint16 map, uint16 gridx, uint16 gridy);
	bool Add(uint16 map, uint8 camp, uint32 flags, uint32 type, uint32 subtype, float x, float y, float z, vector<uint32> *sells);

	NPCInfo* Find(uint16 map, uint8 camp, uint32 flag, uint32 type, uint32 subtype, float x, float y, float z);

	std::map<uint16, NPCContinent*> all;

	void Initialize(LPCTSTR path, LPCTSTR locale);

	static NPCInfoMgr instance;
private:
	NPCGrid* _Load(uint16 map, uint16 gridx, uint16 gridy);


	NPCInfoMgr()
	{
		InitializeCriticalSection(&m_cs);
	};
	CRITICAL_SECTION m_cs;
};