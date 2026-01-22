#include "../stdafx.h"
#include "MailMgr.h"
#include "../Game.h"
#include <map>

MailMgr::MailMgr(CGame &game) : m_game(game)
{
}


MailMgr::~MailMgr(void)
{

}

void MailMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_MAIL_LIST_RESULT, this, static_cast<MessageFunc>(&MailMgr::OnMailList));
	game.RegisterMessageHandler(SMSG_MAIL_COMMAND_RESULT, this, static_cast<MessageFunc>(&MailMgr::OnSendMailResult));
}


int MailMgr::Start(const WoWGUID &mailbox)
{
	ByteBuffer packet;
	packet << mailbox;
	m_mails.clear();
	m_game.m_action.Reset(CActionState::_MAIL);
	m_game.SendPacket(CMSG_MAIL_GET_LIST, packet);
	m_game.SendPacket(CMSG_GAME_OBJ_REPORT_USE, packet);
	if (!m_game.m_action.Lock())
		return 2;
	map<CString, int> itemcount;
	map<CString, int> leftcount = itemcount;
	for (map<CString, int>::iterator i = leftcount.begin(); i != leftcount.end(); i ++)
		i->second = 0;

	m_game.m_player.m_itemmanager.GetKeepItemCount(itemcount);

	for (list<Mail>::iterator i = m_mails.begin(); i != m_mails.end(); i ++)
	{
		for (list<MailItem>::iterator j = i->items.begin(); j != i->items.end(); j ++)
		{
			ItemProto *proto = m_game.m_player.m_itemmanager.GetItemProto(j->proto, true);
			//if (proto && (proto->Quality >= ITEM_QUALITY_RARE || m_game.m_player.m_itemmanager.IsLessOfItem(proto->strName, itemcount)))
			{
				if (TakeMailItem(mailbox, i->messageid, j->itemid))
					itemcount[proto->strName] = m_game.m_action.m_nMagic;//m_itemmanager.GetItemCount(m_game.m_config.m_strFood);
			}
			//else
			//	leftcount[proto->strName] += j->count;
		}
		if (i->money > 0)
			TakeMailMoney(mailbox, i->messageid);
		if (i->IsEmpty())
			DeleteMail(mailbox, *i);
	}
	for (map<CString, int>::iterator i = itemcount.begin(); i != itemcount.end(); i ++)
		m_game.Log(2, _T("After read mail, we have %d of %s"), i->second, i->first);
	/*CHAR message[200] = {_T("Left in the mail:")};
	LPTSTR lpmsg = message + _tcslen(message);
	for (map<CString, int>::iterator i = leftcount.begin(); i != leftcount.end(); i ++)
	{
		_stprintf(lpmsg, _T(" %s=%d"), i->first, i->second);
		lpmsg += _tcslen(lpmsg);
	}
	m_game.PrintGameResult(IGameTunnel::RESULT_MAIL, (int)message);*/

	//send g
	Mail email;
	m_game.m_player.m_itemmanager.GetMailItem(email.items);
	if ((m_game.GetCoinage() >= m_game.m_config.m_nStartSendGold || email.items.size() > 0) && m_game.m_config.m_strMailReceiver.GetLength() > 0)
	{
		email.receiver = m_game.m_config.m_strMailReceiver;
		email.subject = _T("g");
		//email.subject = _T("thanks for your help");
		//email.body = _T("Take the gold.\nThanks once more!");
		email.COD = 0;//GetWoWTickCount();
		email.money = m_game.GetCoinage() > m_game.m_config.m_nKeepGold ? m_game.GetCoinage() - m_game.m_config.m_nKeepGold : 0;
		m_game.Log(2, _T("Send mail to %s with gold:%d and %d items"), email.receiver, email.money, email.items.size());
		Send(mailbox, email);
	}
	return 0;
}

int MailMgr::Send(const WoWGUID &mailbox, Mail &mail)
{
	ByteBuffer packet(200);
	packet << mailbox;
	packet << mail;
	m_game.m_action.Reset128(CActionState::_MAIL, mailbox);
	m_game.SendPacket(CMSG_SEND_MAIL, packet, false);
	return m_game.m_action.Lock() ? 0 : 2;
}

int MailMgr::TakeMailItem(const WoWGUID &mailbox, uint64 mailid, uint64 itemid)
{
	ByteBuffer packet(16);
	packet << mailbox;
	packet << mailid;
	packet << itemid;
	m_game.m_action.Reset64(CActionState::_MAIL, mailid);
	m_game.m_action.m_nMagic = itemid;
	m_game.SendPacket(CMSG_MAIL_TAKE_ITEM, packet);
	return m_game.m_action.Lock() ?  0: 2;
}
int MailMgr::TakeMailMoney(const WoWGUID &mailbox, uint64 mailid)
{
	ByteBuffer packet(16);
	packet << mailbox;
	packet << mailid;
	packet << (uint64)0;
	m_game.m_action.Reset64(CActionState::_MAIL, mailid);
	m_game.SendPacket(CMSG_MAIL_TAKE_MONEY, packet);
	return m_game.m_action.Lock() ? 0 : 2;
}
int MailMgr::DeleteMail(const WoWGUID &mailbox, Mail &mail)
{
	ByteBuffer packet(60);
	packet << mail.messageid;
	packet << (uint32)3;
	m_game.m_action.Reset128(CActionState::_MAIL, mailbox);
	m_game.SendPacket(CMSG_MAIL_DELETE, packet);
	return m_game.m_action.Lock() ? 0 : 2;
}

inline ByteBuffer& operator>>(ByteBuffer& packet, MailItem& item)
{
	packet >> item.index >> item.itemid;
	packet >> item.count >> item.charges >> item.maxdurability >> item.durability;

	packet >> item.proto >> item.RandomPropertiesSeed >> item.RandomPropertiesID;

	bool hasBonuses = packet.ReadBit();
	packet.ResetBits();
	{
		bool modificationCount = packet.ReadBits(6);
		packet.ResetBits();
		for (int j = 0; j < modificationCount; ++j)
		{
			uint32 value;
			uint8 ItemModifier;
			packet >> value >> ItemModifier;
		}
	}
	if (hasBonuses)
	{
		uint8 Context;
		uint32 bonusCount;
		packet >> Context >> bonusCount;
		for (int j = 0; j < bonusCount; ++j)
		{
			uint32 BonusListID;
			packet >> BonusListID;
		}
	}
	uint32 gemSize = packet.ReadBits(4);
	uint32 EnchantSize = packet.ReadBits(2);
	bool Unlocked = packet.ReadBit();
	packet.ResetBits();

	for (uint32 i = 0; i < gemSize; i++)
	{
		uint8 slot;
		ItemInstance item;
		packet >> slot >> item;
	}

	for (uint32 k = 0; k < EnchantSize; ++k)
	{
		ItemEnchantData enchantData;
		packet >> enchantData;
	}


	return packet;
}
inline ByteBuffer& operator<<(ByteBuffer& packet, MailItem& item)
{
	packet << item.index << item.guid;
	return packet;
}
inline ByteBuffer& operator>>(ByteBuffer& packet, Mail& mail)
{
	packet >> mail.messageid >> mail.type;
	packet >> mail.COD >> mail.stationery >> mail.money >> mail.show_flags >> mail.expire >> mail.templateId;
	packet >> mail.item_count;

	switch (mail.type)
	{
	case MAIL_NORMAL:                               // sender guid
		packet >> mail.sender;
		break;
	case MAIL_CREATURE:
	case MAIL_GAMEOBJECT:
	case MAIL_AUCTION:
	case MAIL_ITEM:                                 // item entry (?) sender = "Unknown", NYI
		packet >> mail.sender32;             // creature/gameobject entry, auction id
		break;
	}

	//bool HasSenderCharacter = packet.ReadBit();
	//bool HasAltSenderID = packet.ReadBit();
	uint32 bits23 = packet.ReadBits(8);
	uint32 bits87 = packet.ReadBits(13);

	packet.ResetBits();

    // CliMailAttachedItem
	for (uint32 j = 0; j < mail.item_count; ++j)
	{
		MailItem item;
		packet >> item;
		mail.items.push_back(item);
	}

    //if (HasSenderCharacter)
	//	packet >> mail.sender;

    //if (HasAltSenderID)
	//	packet >> mail.sender32;

	string subject, body;
    packet.read_string(subject, bits23);
    packet.read_string(body, bits87);
	wchar_t display[0x200] = {0};
	assert(MultiByteToWideChar(CP_UTF8, 0, subject.c_str(), -1, display, sizeof(display)) != 0);
	mail.subject = display;
	wchar_t Body[0x800] = {0};
	assert(MultiByteToWideChar(CP_UTF8, 0, body.c_str(), -1, Body, sizeof(Body)) != 0);
	mail.body = Body;
	return packet;
}
inline ByteBuffer& operator<<(ByteBuffer& packet, Mail& mail)
{
	packet << (uint32)0x29;//unk1
	//packet << (uint32)0;//unk2
	packet << mail.money << mail.COD;                              // money and cod

#ifdef UNICODE
	char receiver[0x400] = { 0 };
	char subject[0x400] = { 0 };
	char body[0x400] = { 0 };

	int receiver_len = WideCharToMultiByte(CP_UTF8, 0, mail.receiver, -1, receiver, sizeof(receiver) - 1, NULL, NULL);
	--receiver_len;
	int subject_len = WideCharToMultiByte(CP_UTF8, 0, mail.subject, -1, subject, sizeof(subject) - 1, NULL, NULL);
	--subject_len;
	int body_len = WideCharToMultiByte(CP_UTF8, 0, mail.body, -1, body, sizeof(body) - 1, NULL, NULL);
	--body_len;
#else
	int receiver_len = mail.receiver.GetLength();
	int subject_len = mail.subject.GetLength();
	int body_len = mail.body.GetLength();
#endif

	packet.WriteBits(receiver_len, 9);
	packet.WriteBits(subject_len, 9);
	packet.WriteBits(body_len, 11);
	int attachsize = mail.items.size();
	if (attachsize > 12)
		attachsize = 12;
	packet.WriteBits(attachsize, 5);
	packet.FlushBits();

#ifdef UNICODE
	packet.append(receiver, receiver_len);//receiver
	packet.append(subject, subject_len);//subject
	packet.append(body, body_len);//body
#else
	packet.write_string((string)mail.receiver);//receiver
	packet.write_string((string)mail.subject);//subject
	packet.write_string((string)mail.body);
#endif

	int index = 0;
	for (list<MailItem>::iterator i = mail.items.begin(); i != mail.items.end() && index < attachsize; i++, index ++)
		packet << *i;
	return packet;
}

void MailMgr::OnMailList(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 realcount, count;
	packet >> realcount >> count;
    for (uint32 i = 0; i < count; ++i)
    {
		Mail mail;
		packet >> mail;
		m_mails.push_back(mail);
    }
	m_game.m_action.Unlock(CActionState::_MAIL);
}

void MailMgr::OnSendMailResult(OpcodeServer cmd, ByteBuffer& packet)
{
	uint64 mailId, AttachID;
	uint32 Command, ErrorCode;
	uint32 BagResult, QtyInInventory;

	packet >> mailId >> Command >> ErrorCode >> BagResult >> AttachID >> QtyInInventory;
    //if ( mailError == MAIL_ERR_EQUIP_ERROR )
     //   packet >> equipError;
	//if (mailAction == MAIL_MONEY_TAKEN)
	//	m_game.m_action.Unlock(CActionState::_MAIL, 0);
    if(Command == MAIL_ITEM_TAKEN )
    {
        //packet >> item_guid;                         // item guid low?
        //packet >> item_count;                        // item count?
 		if (m_game.m_action.m_nMagic == AttachID && m_game.m_action.m_nMagic64 == mailId)
		{
			m_game.m_action.Unlock(CActionState::_MAIL, QtyInInventory);
			return;
		}
   }
	m_game.m_action.Unlock(CActionState::_MAIL);
}