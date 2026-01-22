#include "../stdafx.h"
#include "Trade.h"
#include "../Game.h"
#include "LootMgr.h"
#include <map>

TradeMgr::TradeMgr(CGame &game) : m_game(game)
{
	acceptGold = 0;
	id = 0;
	initialSide = false;
	m_nStatus = 0;
}


TradeMgr::~TradeMgr(void)
{

}

void TradeMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_TRADE_STATUS, this, static_cast<MessageFunc>(&TradeMgr::OnTradeStatus));
	game.RegisterMessageHandler(SMSG_TRADE_UPDATED, this, static_cast<MessageFunc>(&TradeMgr::OnTradeUpdate));
}

void TradeMgr::Start(const WoWGUID &player, list<uint32> &items, uint64 gold)
{
	stateIndex = 0;
	initialSide = true;
	m_nStatus = 0;
	ByteBuffer packet;
	packet << player;
	m_game.m_action.Reset(CActionState::_TRADE);
	m_game.SendPacket(CMSG_INITIATE_TRADE, packet);
	m_game.m_action.Lock();
	/*if (m_game.m_action.Lock())
		{
		packet.clear();
		m_game.m_action.Reset(CActionState::_TRADE);
		m_game.SendPacket(CMSG_BUSY_TRADE, packet);
		m_game.m_action.Lock();
	}*/	
	TradeGold(gold);
	for(list<uint32>::iterator i = items.begin(); i != items.end(); i ++)
	{
		TradeItem(*i & 0x0000FFFF, (*i & 0xFFFF0000) >> 16);
	}
	m_game.m_action.Reset(CActionState::_TRADE);
	while (m_nStatus != TRADE_STATUS_ACCEPTED || stateIndex == 0)
	{
		if (m_game.IsTimerOut() || m_game.IsGameEnd())
			return;
		m_game.m_action.Lock();
		m_game.m_action.Reset(CActionState::_TRADE);
	}
	Finish();
}
void TradeMgr::TradeGold(uint64 amount, bool wait)
{
	ByteBuffer packet;
	packet << amount;
	if (wait)
		m_game.m_action.Reset(CActionState::_TRADE);
	m_game.SendPacket(CMSG_SET_TRADE_GOLD, packet);
	if (wait)
		m_game.m_action.Lock();
}
void TradeMgr::TradeItem(uint8 bag, uint8 slot)
{
	ByteBuffer packet;
	packet << (uint8)0;//trade slot
	packet << bag << slot;
	m_game.m_action.Reset(CActionState::_TRADE);
	m_game.SendPacket(CMSG_SET_TRADE_ITEM, packet);
	m_game.m_action.Lock();
}
void TradeMgr::Finish(bool wait)
{
	initialSide = false;
	ByteBuffer packet;
	packet << stateIndex;
	m_game.m_action.Reset(CActionState::_TRADE);
	m_game.SendPacket(CMSG_ACCEPT_TRADE, packet);
	if (wait)
		m_game.m_action.Lock();
}

void TradeMgr::OnTradeStatus(OpcodeServer cmd, ByteBuffer& packet)
{
	bool PartnerIsSameBnetAccount = packet.ReadBit();
	m_nStatus = packet.ReadBits(5);
	if (m_nStatus == TRADE_STATUS_PROPOSED)
	{
		WoWGUID PartnerGuid, PartnerWowAccount;
		packet >> PartnerGuid >> PartnerWowAccount;

		ByteBuffer bb;
		m_game.SendPacket(initialSide ? CMSG_BUSY_TRADE : CMSG_BEGIN_TRADE, bb);
	}
	else if (m_nStatus == TRADE_STATUS_INITIATED)
	{
		if (!initialSide)
			TradeGold(0, false);
	}
	/*
	if (status == 13)
		bool PartnerIsSameBnetAccount = packet.ReadBit();
	if (status == 13)
	{
		uint32 CurrencyType, CurrencyQuantity;
		packet >> CurrencyType >> CurrencyQuantity;
	}
	if (status == 31)
	{
		uint32 ID;
		packet >> ID;
	}
	uint8 TradeSlot;
	if (status == 1 || status == 0)
		packet >> TradeSlot;
	if (status == 21)
	{
		uint32 BagResult, ItemID;
		packet >> BagResult >> ItemID;
	}*/
	m_game.Log(2, _T("trade status is %d"), m_nStatus);
	if (m_nStatus != TRADE_STATUS_INITIATED)
		m_game.m_action.Unlock(CActionState::_TRADE, m_nStatus);
}

void TradeMgr::OnTradeUpdate(OpcodeServer cmd, ByteBuffer& packet)
{
	uint8 WhichPlayer;
	uint32 ID, CurrentStateIndex, ClientStateIndex, CurrencyType, CurrencyQuantity, ProposedEnchantment, ItemCount;
	uint64 Gold;

	packet >> WhichPlayer >> ID >> ClientStateIndex >> CurrentStateIndex >> Gold >> CurrencyType >> CurrencyQuantity >> ProposedEnchantment >> ItemCount;
	for (uint32 i = 0 ; i < ItemCount; i ++)
	{
		uint8 Slot;
		uint32 EntryID, StackCount;
		WoWGUID GiftCreator;
		ItemInstance item;
		packet >> Slot >> StackCount >> GiftCreator >> item;
		bool HasUnwrapped = packet.ReadBit();
		packet.ResetBits();
		if (HasUnwrapped)
		{
			uint32 EnchantID, OnUseEnchantmentID, MaxDurability, Durability, Charges;
			WoWGUID Creator;
			bool Lock;
			packet >> EnchantID >> OnUseEnchantmentID;
			packet >> Creator >> Charges >> MaxDurability >> Durability;

			uint32 gemSize = packet.ReadBits(2);
			Lock = packet.ReadBit();
			packet.ResetBits();

			for (int j = 0; j < gemSize; j++)
			{
				uint8 slot;
				ItemInstance item;
				packet >> slot >> item;
			}
		}

	}
	if (WhichPlayer == 1)
	{
		id = ID;
		stateIndex = ClientStateIndex;
		m_game.m_action.Unlock(CActionState::_TRADE);
		if (!initialSide && Gold >= acceptGold)
			Finish(false);
	}
}
