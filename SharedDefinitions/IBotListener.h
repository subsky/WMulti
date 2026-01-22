#pragma once

#include "ByteBuffer.h"
#include "ILog.h"
#include <list>
#include "Opcodes.h"

#pragma warning(disable:4996)

using namespace std;
enum
{
	INTERNAL_MESSAGE_WHISPER = -1,
	INTERNAL_MESSAGE_GROUP = -2,
	INTERNAL_MESSAGE_LEADER = -3
};
struct MemberInfo
{
public:
	TCHAR character[64];
	TCHAR realm[64];
	WoWGUID guid;

	MemberInfo() 
	{
		memset(character, 0, sizeof(character));
		memset(realm, 0, sizeof(realm));
	}
	MemberInfo(LPCTSTR c, LPCTSTR r)
	{
		_tcscpy(character, c);
		_tcscpy(realm, r);
	}
	MemberInfo(const MemberInfo &info)
	{
		*this = info;
	}
	MemberInfo & operator=(const MemberInfo &info)
	{
		memcpy(character, info.character, sizeof(character));
		memcpy(realm, info.realm, sizeof(realm));
		guid = info.guid;
		return *this;
	}
};
class IGameTunnel
{
public:
	virtual int SendPacket(OpcodeClient cmd, ByteBuffer &packet, bool game = true) = 0;
	/**
	* result: 0 succeed
	1 death
	2 other reason
	*/
	enum
	{
		RESULT_SUCCESS = 0x00000001,
		RESULT_DEATH = 0x00000002,
		FREE_BAG_SPACE = 0x00000004,
		RESULT_HEALTH = 0x00000008,
		RESULT_MAXHEALTH = 0x00000010,
		RESULT_MANA = 0x00000020,
		RESULT_MAXMANA = 0x00000040,
		RESULT_COINAGE = 0x00000080,
		RESULT_MAIL = 0x00000100,
		RESULT_LEVEL = 0x00000200,
	};
	virtual void PrintGameResult(int flag, int result) = 0;
	virtual void EndGame(int restartseconds, LPCTSTR state) = 0;
	virtual void RefreshRealm() = 0;
	virtual void SendInternalMessage(const WoWGUID &to, LPCTSTR message, LPVOID data) = 0;
	virtual WoWGUID FindPlayer(LPCTSTR player, LPCTSTR realm) = 0;
	virtual void StartBot(LPCTSTR player, LPCTSTR realm) = 0;
	virtual void CreateCharAndRun() = 0;

	virtual int RequestGroupHelper(LPCTSTR name) = 0;
	virtual int RequestNewGuild() = 0;
	virtual WoWGUID RequestCreateGuild() = 0;
	virtual int GetGuildRequestList(MemberInfo *info, int len) = 0;
	virtual int GenerateRandomName(LPSTR name, uint8 race, uint8 sex, int nLen) = 0;
	virtual void GuildInviteFinish() = 0;
	virtual void GuildCreateFinish() = 0;

	virtual list<MemberInfo> GetPredefinedGroup() = 0;
	virtual int GetTryCount() = 0;

	virtual ~IGameTunnel() {};
};

class IBotListener
{
public:
	IBotListener(ILog *log, IGameTunnel *tunnel) : m_pLog(log), m_pTunnel(tunnel) {};
	IBotListener() : m_pLog(NULL), m_pTunnel(NULL) { };
	virtual void OnEnter(const WoWGUID &id, LPCTSTR name) = 0;
	virtual void OnLeave() = 0;
	virtual void OnServerSwitching() = 0;
	virtual void OnServerSwitched() = 0;
	virtual void OnClose() = 0;
	virtual void OnPacket(OpcodeServer cmd, ByteBuffer &packet) = 0;

	inline void SetGameTunnel(IGameTunnel *tunnel) { m_pTunnel = tunnel; };
	inline IGameTunnel * GetGameTunnel() { return m_pTunnel; };

	virtual void OnInternalMessage(int nType, const WoWGUID &player, LPCTSTR strMsg, LPVOID data) = 0;

	inline void SetLog(ILog *pLog) { m_pLog = pLog; };

	virtual ~IBotListener() {};

protected:
	IGameTunnel *m_pTunnel;
	ILog *m_pLog;

};
typedef IBotListener *LPBotListener;
