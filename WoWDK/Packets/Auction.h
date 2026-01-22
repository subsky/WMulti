#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include "../Item.h"
#include <string>
#include <list>
#include <vector>
#include "IGamePlay.h"


ByteBuffer& operator<<(ByteBuffer& packet, const AuctionSort& as);

ByteBuffer& operator<<(ByteBuffer& packet, const AuctionQuery& aq);
ByteBuffer& operator >> (ByteBuffer& packet, AuctionItem& ai);


class CGame;
class AuctionMgr : public IMessageHandler, public IAuction
{
public:
    AuctionMgr(CGame& game);
    ~AuctionMgr(void);
    void Reset()
    {
    };

	bool Hello(WoWGUID &npc);
	void ListBidderItems(uint32 offset) const;
	void ListOwnerItems(uint32 offset) const;
	void PendingSales() const;
    //void ListItems(const AuctionQuery& query) const;
    int Query(AuctionQuery& query, std::vector<AuctionItem>&);

    bool SellItem(uint64 minprice, uint64 buyout, uint32 runTime, const WoWGUID item, uint32 itemCount);
    void CancelItem(uint32 itemId);
    uint32 Bid(uint32 itemId, uint64 bidAmount);

	void RegisterMessageHandler(CGame& game);
	void OnHelloResponse(OpcodeServer cmd, ByteBuffer& packet);
	void OnListBidderItems(OpcodeServer cmd, ByteBuffer& packet);
	void OnListOwnerItems(OpcodeServer cmd, ByteBuffer& packet);
	void OnPendingSalesResult(OpcodeServer cmd, ByteBuffer& packet);
    void OnListItemsResult(OpcodeServer cmd, ByteBuffer& packet);
    void OnCommandResult(OpcodeServer cmd, ByteBuffer& packet);

    void OnClosedNotification(OpcodeServer cmd, ByteBuffer& packet);
    void OnOutbitNotification(OpcodeServer cmd, ByteBuffer& packet);
    void OnWonNotification(OpcodeServer cmd, ByteBuffer& packet);
    void OnOwnerBidNotification(OpcodeServer cmd, ByteBuffer& packet);

private:
    std::vector<AuctionItem>* m_queryitems;
    std::vector<AuctionItem> m_items;
    WoWGUID npc;

	CGame& m_game;
};

