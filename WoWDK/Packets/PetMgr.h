#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>
#include "IGamePlay.h"

using namespace std;

enum ActiveStates
{
	ACT_PASSIVE = 0x01,                                    // 0x01 - passive
	ACT_DISABLED = 0x81,                                    // 0x80 - castable
	ACT_ENABLED = 0xC1,                                    // 0x40 | 0x80 - auto cast + castable
	ACT_COMMAND = 0x07,                                    // 0x01 | 0x02 | 0x04
	ACT_REACTION = 0x06,                                    // 0x02 | 0x04
	ACT_DECIDE = 0x00                                     // custom
};

enum ReactStates
{
	REACT_PASSIVE = 0,
	REACT_DEFENSIVE = 1,
	REACT_AGGRESSIVE = 2
};

enum CommandStates
{
	COMMAND_STAY = 0,
	COMMAND_FOLLOW = 1,
	COMMAND_ATTACK = 2,
	COMMAND_ABANDON = 3,
	COMMAND_MOVE_TO = 4
};

class CGame;
class PetMgr : public IMessageHandler
{
public:
	PetMgr(CGame &game);
	~PetMgr(void);

	void Reset();

	void RegisterMessageHandler(CGame &game);

	void PetAction(uint32 spell, uint32 flag, const WoWGUID &target, const WoWPoint *pos);


	void OnPetGUID(OpcodeServer cmd, ByteBuffer &packet);


private:
	CGame &m_game;

public:
};
