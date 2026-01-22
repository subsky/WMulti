#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>

using namespace std;


/*
	every version update, this code is changed, we only care about these two code, initial code, and the other side accept code
*/
enum TradeCode
{
	TRADE_INITIAL					   = 1,
	TRADE_START						   = 3,
	TRADE_PARTER_ACCEPTED			   = 8,
};

class CGame;
class TradeMgr : public IMessageHandler
{
public:
	TradeMgr(CGame &game);
	~TradeMgr(void);

	void RegisterMessageHandler(CGame &game);

	void OnTradeStatus(OpcodeServer cmd, ByteBuffer& packet);
	void OnTradeUpdate(OpcodeServer cmd, ByteBuffer& packet);

	void SetAcceptGold(uint64 gold)
	{
		acceptGold = gold;
	};
	void Start(const WoWGUID &player, list<uint32> &items, uint64 gold);
	void TradeGold(uint64 amount, bool wait = true);
	void TradeItem(uint8 bag, uint8 slot);
	void Finish(bool wait = true);

private:
	CGame &m_game;
	uint32 m_nStatus;
	uint32 id;
	uint32 stateIndex;
	uint64 acceptGold;
	bool initialSide;

};
