#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include "Mail.h"
#include <list>

using namespace std;

class CGame;
class MailMgr : public IMessageHandler
{
public:
	MailMgr(CGame &game);
	~MailMgr(void);

	void RegisterMessageHandler(CGame &game);

	int Start(const WoWGUID &mailbox);
	int Send(const WoWGUID &mailbox, Mail &mail);
	int TakeMailItem(const WoWGUID &mailbox, uint64 mailid, uint64 itemid);
	int TakeMailMoney(const WoWGUID &mailbox, uint64 mailid);
	int DeleteMail(const WoWGUID &mailbox, Mail &mail);

	void OnMailList(OpcodeServer cmd, ByteBuffer& packet);
	void OnSendMailResult(OpcodeServer cmd, ByteBuffer& packet);


private:
	CGame &m_game;
	list<Mail> m_mails;
};
