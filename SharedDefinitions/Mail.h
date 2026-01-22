#pragma once

#include <list>
#include <string>

using namespace std;

enum MailMessageType
{
    MAIL_NORMAL         = 0,
    MAIL_AUCTION        = 2,
    MAIL_CREATURE       = 3,                                // client send CMSG_CREATURE_QUERY on this mailmessagetype
    MAIL_GAMEOBJECT     = 4,                                // client send CMSG_GAMEOBJECT_QUERY on this mailmessagetype
    MAIL_ITEM           = 5,                                // client send CMSG_ITEM_QUERY on this mailmessagetype
};

enum MailCheckMask
{
    MAIL_CHECK_MASK_NONE        = 0x00,
    MAIL_CHECK_MASK_READ        = 0x01,
    MAIL_CHECK_MASK_AUCTION     = 0x04,
    MAIL_CHECK_MASK_COD_PAYMENT = 0x08,
    MAIL_CHECK_MASK_RETURNED    = 0x10
};

// gathered from Stationery.dbc
enum MailStationery
{
    MAIL_STATIONERY_UNKNOWN =  1,
    MAIL_STATIONERY_NORMAL  = 41,
    MAIL_STATIONERY_GM      = 61,
    MAIL_STATIONERY_AUCTION = 62,
    MAIL_STATIONERY_VAL     = 64,
    MAIL_STATIONERY_CHR     = 65,
    MAIL_STATIONERY_ORP     = 67,                           // new in 3.2.2
};

enum MailState
{
    MAIL_STATE_UNCHANGED = 1,
    MAIL_STATE_CHANGED   = 2,
    MAIL_STATE_DELETED   = 3
};

enum MailAuctionAnswers
{
    AUCTION_OUTBIDDED           = 0,
    AUCTION_WON                 = 1,
    AUCTION_SUCCESSFUL          = 2,
    AUCTION_EXPIRED             = 3,
    AUCTION_CANCELLED_TO_BIDDER = 4,
    AUCTION_CANCELED            = 5,
    AUCTION_SALE_PENDING        = 6
};

struct MailItem
{
    uint64 itemid;
    uint32 proto;
	uint32 suffix, count, charges, maxdurability, durability;
	uint8 unk4;
	uint32 RandomPropertiesSeed, RandomPropertiesID;

	//send and receive
	uint8 index;
	WoWGUID guid;
};
struct Mail
{
	//only receive properties
	uint16 size;
    uint64 messageid;
    uint32 type, sender32, textId, unk, stationery, show_flags, templateId, item_count, PackageID;
	WoWGUID sender;
	float expire;

	//send and receive properties
	CString receiver;
	CString subject;
	CString body;
	uint64 money, COD; //c.o.d cash on delivery 也称CC,就是收件方付费
	list<MailItem> items;

	bool IsEmpty()
	{
		return money == 0 && COD == 0 && items.size() == 0 && item_count == 0;
	};

};
inline ByteBuffer& operator>>(ByteBuffer& packet, MailItem& item);
inline ByteBuffer& operator<<(ByteBuffer& packet, MailItem& item);
inline ByteBuffer& operator>>(ByteBuffer& packet, Mail& mail);
inline ByteBuffer& operator<<(ByteBuffer& packet, Mail& mail);