#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"


class CGame;
class ChatMgr : public IMessageHandler
{
public:
    ChatMgr(CGame& game);
    ~ChatMgr(void);
    void Reset()
    {
    };

	void RegisterMessageHandler(CGame& game);
	void OnChat(OpcodeServer cmd, ByteBuffer& packet);

 
    void Yell(std::string& message);
    void Guild(std::string& message);
    void Say(std::string& message);
    void Party(std::string& message);
    void Raid(std::string& message);

    void Whisper(std::string& recv, std::string& message);

private:
    void _Say(OpcodeClient cmd, std::string& message);


	CGame& m_game;
};

