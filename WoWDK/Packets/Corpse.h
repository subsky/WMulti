#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>

using namespace std;

struct CorpseInfo
{
	uint32 ghostMap;
	float x;
	float y;
	float z;
	uint32 corpseMap;
	WoWGUID guid;

	void Reset()
	{
		ghostMap = -1;
		corpseMap = -1;
		guid = 0;
		x = y = z = 0.f;
	};
	bool IsValid()
	{
		return ghostMap != -1 && corpseMap != -1;
	};
};


class CGame;
class CorpseMgr : public IMessageHandler
{
public:
	CorpseMgr(CGame &game);
	~CorpseMgr(void);

	void Reset();

	void RegisterMessageHandler(CGame &game);

	int PickCorpse();
	int CorpseQuery(bool wait = true);
	int RepopRequest();

	void OnCorpseQuery(OpcodeServer cmd, ByteBuffer &packet);
	void OnCorpseDelay(OpcodeServer cmd, ByteBuffer &packet);
	void OnDeathUpdate(OpcodeServer cmd, ByteBuffer &packet);

private:
	CGame &m_game;

public:
	CorpseInfo m_corpse;
	uint32 m_corpseDelay;
};
