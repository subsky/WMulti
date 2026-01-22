#include "../stdafx.h"
#include "Chat.h"
#include "../Game.h"


ChatMgr::ChatMgr(CGame& game) : m_game(game)
{

}
ChatMgr::~ChatMgr(void)
{

}

void ChatMgr::RegisterMessageHandler(CGame& game)
{
    game.RegisterMessageHandler(SMSG_CHAT, this, static_cast<MessageFunc>(&ChatMgr::OnChat));
}

void ChatMgr::OnChat(OpcodeServer cmd, ByteBuffer& packet)
{
    uint8 t;
    uint32 Language, TargetVirtualAddress, SenderVirtualAddress, AchievementID, SpellID;
    WoWGUID SenderGUID, SenderGuildGUID, WowAccountGUID, ReceiverGUID, ChannelGUID;
    float DisplayTime;

    uint32 senderNameLen, receiverNameLen, prefixLen, channelLen, textLen;
    uint16 chatFlags;

    packet >> t >> Language >> SenderGUID >> SenderGuildGUID >> WowAccountGUID >> ReceiverGUID;
    packet >> TargetVirtualAddress >> SenderVirtualAddress;
    packet >> AchievementID;
#ifdef ERA
    packet >> chatFlags;
#endif
    packet >> DisplayTime >> SpellID;

    senderNameLen = packet.ReadBits(11);
    receiverNameLen = packet.ReadBits(11);
    prefixLen = packet.ReadBits(5);
    channelLen = packet.ReadBits(7);
    textLen = packet.ReadBits(12);
#ifndef ERA
    chatFlags = packet.ReadBits(15);
#endif
    bool HideChatLog = packet.ReadBit();
    bool FakeSenderName = packet.ReadBit();
    bool unk801bit = packet.ReadBit();
    bool hasChannelGuid = packet.ReadBit();
    packet.ResetBits();
    std::string SenderName, ReceiverName, AddonMessagePrefix, ChannelName, text;
    packet.read_string(SenderName, senderNameLen);
    packet.read_string(ReceiverName, receiverNameLen);
    packet.read_string(AddonMessagePrefix, prefixLen);
    packet.read_string(ChannelName, channelLen);
    packet.read_string(text, textLen);

    if (unk801bit)
        uint32 Unk801 = packet.read<uint32>();
    if (hasChannelGuid)
        packet >> ChannelGUID;

    ChatMessageType type = (ChatMessageType)t;
}


void ChatMgr::Say(std::string& message)
{
    _Say(CMSG_CHAT_MESSAGE_SAY, message);
}
void ChatMgr::Raid(std::string& message)
{
    _Say(CMSG_CHAT_MESSAGE_RAID, message);
}
void ChatMgr::Party(std::string& message)
{
    _Say(CMSG_CHAT_MESSAGE_PARTY, message);
}
void ChatMgr::Yell(std::string& message)
{
    ByteBuffer packet;
    packet << (uint32)7;
    packet.WriteBits(message.length(), 11);
    packet.FlushBits();
    packet.write_string(message);
    m_game.SendPacket(CMSG_CHAT_MESSAGE_YELL, packet);
}
void ChatMgr::Guild(std::string& message)
{
    ByteBuffer packet;
    packet << (uint32)7;
    packet.WriteBits(message.length(), 11);
    packet.FlushBits();
    packet.write_string(message);
    m_game.SendPacket(CMSG_CHAT_MESSAGE_GUILD, packet);
}
void ChatMgr::_Say(OpcodeClient cmd, std::string& message)
{
    ByteBuffer packet;
    packet << (uint32)7;
    packet.WriteBits(message.length(), 11);
    packet.WriteBit(1);
    packet.FlushBits();
    packet.write_string(message);
    m_game.SendPacket(cmd, packet);
}
void ChatMgr::Whisper(std::string& recv, std::string& message)
{
    ByteBuffer packet;
    packet << (uint32)7;
    packet.WriteBits(recv.length(), 9);
    packet.WriteBits(message.length(), 11);
    packet.FlushBits();
    packet.write_string(recv);
    packet.write_string(message);
    m_game.SendPacket(CMSG_CHAT_MESSAGE_WHISPER, packet);

}

