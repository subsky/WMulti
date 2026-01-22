#include "../stdafx.h"
#include "Auction.h"
#include "../Game.h"
#include "../NPCInfo.h"

ByteBuffer& operator<<(ByteBuffer& packet, const AuctionSort& as)
{
	packet << (uint8)as.type << (uint8)as.ReverseSort;
	return packet;
}
ByteBuffer& operator<<(ByteBuffer& packet, const AuctionQuery& aq)
{
	packet << aq.Auctioneer << aq.Offset;
	packet << aq.MinLevel << aq.MaxLevel << (uint32)aq.Quality;
	packet << (uint8)aq.sorts.size();
	packet << (uint32)0 << (uint8)1;//KnownPetsCount, MaxPetLevel

	packet.WriteBits(aq.name.length(), 9);
	packet.FlushBits();
	packet.write_string(aq.name);

	packet.WriteBits(aq.filters.size(), 3);
	packet.WriteBit(aq.OnlyUsable);
	packet.WriteBit(aq.ExactMatch);
	packet.FlushBits();

	for (std::list<ClassFilter>::const_iterator i = aq.filters.begin(); i != aq.filters.end(); i++)
	{
		packet << (uint32)i->ItemClass;
		packet.WriteBits(i->subClasses.size(), 5);
		packet.FlushBits();
		for (std::list<ClassFilterSubItem>::const_iterator j = i->subClasses.begin(); j != i->subClasses.end(); j++)
		{
			packet << j->subclass << j->invTypeMask;
		}
	}
	packet << (uint32)(aq.sorts.size() * 2);//DataSize
	for (std::list<AuctionSort>::const_iterator i = aq.sorts.begin(); i != aq.sorts.end(); i++)
	{
		packet << (*i);
	}
	return packet;
}

ByteBuffer& operator >> (ByteBuffer& packet, AuctionItem& ai)
{
	bool item_is_initialized = packet.ReadBit();
	uint32 EnchantmentsCount = packet.ReadBits(4);
	uint32 GemSize = packet.ReadBits(2);
	bool MinBid_is_initialized = packet.ReadBit();
	
	bool MinIncrement_is_initialized = packet.ReadBit();
	bool BuyoutPrice_is_initialized = packet.ReadBit();
	bool UnitPrice_is_initialized = packet.ReadBit();
	bool CensorServerSideInfo = packet.ReadBit();
	bool CensorBidInfo = packet.ReadBit();
	bool AuctionBucketKey_is_initialized = packet.ReadBit();
	bool Creator_is_initialized = packet.ReadBit();
	bool Bidder_is_initialized = false;
	bool BidAmount_is_initialized = false;
	if (!CensorBidInfo)
	{
		Bidder_is_initialized = packet.ReadBit();
		BidAmount_is_initialized = packet.ReadBit();
	}
	packet.ResetBits();

	if (item_is_initialized)
		packet >> ai.Item;
	packet >> ai.Count >> ai.Charges >> ai.Flags >> ai.AuctionID >> ai.Owner >> ai.DurationLeft >> ai.DeleteReason;
	ai.Enchantments.resize(EnchantmentsCount);
	for (uint32 i = 0; i < EnchantmentsCount; i++)
	{
		packet >> ai.Enchantments[i];
	}
	if (MinBid_is_initialized)
		packet >> ai.MinBid;
	if (MinIncrement_is_initialized)
		packet >> ai.MinIncrement;
	if (BuyoutPrice_is_initialized)
		packet >> ai.BuyoutPrice;
	uint64 unitPrice;
	if (UnitPrice_is_initialized)
		packet >> unitPrice;

	if (!CensorServerSideInfo)
	{
		packet >> ai.ItemGuid >> ai.OwnerAccountID >> ai.EndTime;
	}

	if (Creator_is_initialized)
	{
		ai.Creator.emplace();
		packet >> *ai.Creator;
	}

	if (!CensorBidInfo)
	{
		if (Bidder_is_initialized)
		{
			ai.Bidder.emplace();
			packet >> *ai.Bidder;
		}
		if (BidAmount_is_initialized)
		{
			ai.BidAmount.emplace();
			packet >> *ai.BidAmount;
		}
	}
	ai.Gems.resize(GemSize);
	for (uint32 i = 0; i < GemSize; i++)
	{
		packet >> ai.Gems[i];
	}
	if (AuctionBucketKey_is_initialized)
	{
		//
	}
	return packet;
}

AuctionMgr::AuctionMgr(CGame& game) : m_game(game), m_queryitems(NULL)
{

}
AuctionMgr::~AuctionMgr(void)
{

}

void AuctionMgr::RegisterMessageHandler(CGame& game)
{
    game.RegisterMessageHandler(SMSG_AUCTION_HELLO_RESPONSE, this, static_cast<MessageFunc>(&AuctionMgr::OnHelloResponse));
	game.RegisterMessageHandler(SMSG_AUCTION_LIST_OWNER_ITEMS_RESULT, this, static_cast<MessageFunc>(&AuctionMgr::OnListOwnerItems));
	game.RegisterMessageHandler(SMSG_AUCTION_LIST_BIDDER_ITEMS_RESULT, this, static_cast<MessageFunc>(&AuctionMgr::OnListBidderItems));
	game.RegisterMessageHandler(SMSG_AUCTION_LIST_PENDING_SALES_RESULT, this, static_cast<MessageFunc>(&AuctionMgr::OnPendingSalesResult));
	game.RegisterMessageHandler(SMSG_AUCTION_LIST_ITEMS_RESULT, this, static_cast<MessageFunc>(&AuctionMgr::OnListItemsResult));
	game.RegisterMessageHandler(SMSG_AUCTION_COMMAND_RESULT, this, static_cast<MessageFunc>(&AuctionMgr::OnCommandResult));
	game.RegisterMessageHandler(SMSG_AUCTION_CLOSED_NOTIFICATION, this, static_cast<MessageFunc>(&AuctionMgr::OnClosedNotification));
	game.RegisterMessageHandler(SMSG_AUCTION_OUTBID_NOTIFICATION, this, static_cast<MessageFunc>(&AuctionMgr::OnOutbitNotification));
	game.RegisterMessageHandler(SMSG_AUCTION_WON_NOTIFICATION, this, static_cast<MessageFunc>(&AuctionMgr::OnWonNotification));
	game.RegisterMessageHandler(SMSG_AUCTION_OWNER_BID_NOTIFICATION, this, static_cast<MessageFunc>(&AuctionMgr::OnOwnerBidNotification));
}

bool AuctionMgr::Hello(WoWGUID& n)
{
	npc = n;
	ByteBuffer packet;
	packet << npc;
	m_game.m_action.Reset(CActionState::_AUCTION_HELLO);
	m_game.SendPacket(CMSG_AUCTION_HELLO_REQUEST, packet);
	return m_game.m_action.Lock();
}
void AuctionMgr::OnHelloResponse(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID npc;
	uint32 AuctionHouseID;
	packet >> npc >> AuctionHouseID;
	bool OpenForBusiness = packet.ReadBit();
	m_game.m_action.Unlock(CActionState::_AUCTION_HELLO);
}

void AuctionMgr::ListBidderItems(uint32 offset) const
{
	ByteBuffer packet;
	packet << npc << offset;
	uint32 AuctionItemCount = 0;
	packet.WriteBits<uint32>(AuctionItemCount, 7);
	packet.FlushBits();

	for (uint32 i = 0; i < AuctionItemCount; ++i)
	{
		//packet.ReadUInt32("AuctionItemID", i);
	}
	m_game.m_action.Reset(CActionState::_AUCTION_BIDDER_LIST);
	m_game.SendPacket(CMSG_AUCTION_LIST_BIDDER_ITEMS, packet);
}
void AuctionMgr::ListOwnerItems(uint32 offset) const
{
	ByteBuffer packet;
	packet << npc << offset;
	m_game.m_action.Reset(CActionState::_AUCTION_OWNER_LIST);
	m_game.SendPacket(CMSG_AUCTION_LIST_OWNER_ITEMS, packet);
}
void AuctionMgr::OnListBidderItems(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 ItemsCount, TotalCount, DesiredDelay;
	packet >> ItemsCount >> TotalCount >> DesiredDelay;
	m_items.resize(ItemsCount);
	for (uint32 i = 0; i < ItemsCount; i++)
	{
		packet >> m_items[i];
	}
	m_game.m_action.Unlock(CActionState::_AUCTION_BIDDER_LIST);
}

void AuctionMgr::OnListOwnerItems(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 ItemsCount, TotalCount, DesiredDelay;
	packet >> ItemsCount >> TotalCount >> DesiredDelay;
	m_items.resize(ItemsCount);
	for (uint32 i = 0; i < ItemsCount; i++)
	{
		packet >> m_items[i];
	}
	m_game.m_action.Unlock(CActionState::_AUCTION_OWNER_LIST);
}


void AuctionMgr::PendingSales() const
{
	ByteBuffer packet;
	m_game.SendPacket(CMSG_AUCTION_LIST_PENDING_SALES, packet);
	m_game.m_action.Reset(CActionState::_AUCTION_PENDING_SALES);
}
void AuctionMgr::OnPendingSalesResult(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 MailsCount, TotalNumRecords;
	packet >> MailsCount >> TotalNumRecords;

	for (uint32 i = 0; i < MailsCount; i++) // Mails
	{
		//MailHandler.ReadMailListEntry(packet, i, "MailListEntry");
	}
	m_game.m_action.Unlock(CActionState::_AUCTION_PENDING_SALES);
}


/*void Auction::ListItems(const AuctionQuery& query) const
{
	ByteBuffer packet;
	packet << query;
	m_game.m_action.Reset(CActionState::_AUCTION_QUERY);
	m_game.SendPacket(CMSG_AUCTION_LIST_ITEMS, packet);
}*/
void AuctionMgr::OnListItemsResult(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 ItemsCount, TotalCount, DesiredDelay;
	packet >> ItemsCount >> TotalCount >> DesiredDelay;
	bool OnlyUsable = packet.ReadBit();
	packet.ResetBits();
	
	//items.resize(ItemsCount);
	if (!m_queryitems)
		return;
	uint32 mincount = min(ItemsCount, (uint32)m_queryitems->size());
	for (uint32 i = 0; i < mincount; i++)
	{
		packet >> (*m_queryitems)[i];
	}
	m_game.m_action.Unlock(CActionState::_AUCTION_QUERY, ItemsCount);
}

int AuctionMgr::Query(AuctionQuery& query, std::vector<AuctionItem>& items)
{
	ByteBuffer packet;
	query.Auctioneer = npc;
	packet << query;
	m_game.m_action.Reset(CActionState::_AUCTION_QUERY);
	m_queryitems = &items;
	m_game.SendPacket(CMSG_AUCTION_LIST_ITEMS, packet);
	uint32 result = m_game.m_action.Lock() ? m_game.m_action.m_nMagic : 0;
	m_queryitems = NULL;
	return result;
}


/////////////////////////////////////////////////////////////////////////////////
/// actions
//////////////////////////////////////////////////////////////////////////////////
void AuctionMgr::OnCommandResult(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 AuctionItemID, BagResult, DesiredDelay;
	WoWGUID guid;
	uint64 MinIncrement, Money;
	AuctionHouseAction command;
	AuctionHouseError error;
	packet >> AuctionItemID >> (uint32&)command >> (uint32&)error >> BagResult;
	packet >> guid;
	packet >> MinIncrement >> Money;
	packet >> DesiredDelay;

	m_game.m_action.Unlock(CActionState::_AUCTION_COMMAND, (uint32)error);
}

bool AuctionMgr::SellItem(uint64 minprice, uint64 buyout, uint32 runTime, const WoWGUID item, uint32 itemCount)
{
	ByteBuffer packet;
	packet << npc;
	packet << minprice << buyout << runTime;
	uint32 sellCount = 1;
	//tainedby
	packet.WriteBit(0);
	packet.WriteBits(sellCount, 5);
	packet.FlushBits();

	for (uint32 i = 0; i < sellCount; i++)
	{
		packet << item << itemCount;
	}
	m_game.m_action.Reset(CActionState::_AUCTION_COMMAND);
	m_game.SendPacket(CMSG_AUCTION_SELL_ITEM, packet);
	return m_game.m_action.Lock();
}

void AuctionMgr::CancelItem(uint32 itemId)
{
	ByteBuffer packet;
	packet << npc << itemId;
	packet.WriteBit(0);//TaintedBy
	packet.FlushBits();
	m_game.m_action.Reset(CActionState::_AUCTION_COMMAND);
	m_game.SendPacket(CMSG_AUCTION_REMOVE_ITEM, packet);
}
uint32 AuctionMgr::Bid(uint32 itemId, uint64 bidAmount)
{
	ByteBuffer packet;
	packet << npc << itemId << bidAmount;
	packet.WriteBit(0);//TaintedBy
	packet.FlushBits();
	m_game.m_action.Reset(CActionState::_AUCTION_COMMAND);
	m_game.SendPacket(CMSG_AUCTION_PLACE_BID, packet);
	return m_game.m_action.Lock() ? m_game.m_action.m_nMagic : (uint32)AuctionHouseError::InternalError;
}

/////////////////////////////////////////////////////////////////////////////////
// notifications
/////////////////////////////////////////////////////////////////////////////////
void AuctionMgr::OnClosedNotification(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 itemId;
	uint64 bidAmount;
	ItemInstance item;
	packet >> itemId >> bidAmount;
	packet >> item;
	float ProceedsMailDelay;
	packet >> ProceedsMailDelay;
	bool sold = packet.ReadBit();
	packet.ResetBits();

}
void AuctionMgr::OnOutbitNotification(OpcodeServer cmd, ByteBuffer& packet)
{
	AuctionHouseAction command;
	uint32 itemId;
	ItemInstance item;
	WoWGUID bidder;
	packet >> (uint32&)command >> itemId >> bidder;
	packet >> item;

	uint64 BidAmount, MinIncrement;
	packet >> BidAmount >> MinIncrement;
}
void AuctionMgr::OnWonNotification(OpcodeServer cmd, ByteBuffer& packet)
{
	AuctionHouseAction command;
	uint32 itemId;
	ItemInstance item;
	WoWGUID bidder;
	packet >> (uint32&)command >> itemId >> bidder;
	packet >> item;
}
void AuctionMgr::OnOwnerBidNotification(OpcodeServer cmd, ByteBuffer& packet)
{
	AuctionHouseAction command;
	uint32 itemId;
	ItemInstance item;
	WoWGUID bidder;
	packet >> (uint32&)command >> itemId >> bidder;
	packet >> item;

	uint64 MinIncrement;
	WoWGUID Bidder;
	packet >> MinIncrement >> Bidder;
}
