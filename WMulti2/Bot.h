#pragma once

#include "Config.h"
#include "LogImpl.h"
#include <map>
#include <list>
#include "IBNet.h"
#include "IGame.h"

#include "IBotListener.h"
#include "BNetFactory.h"


#pragma comment(lib, "BNet.lib")
#pragma comment(lib, "WowDK.lib")
#pragma comment(lib, "Rasapi32.lib")

using namespace std;

class CGroup;
class CBot : public IGameTunnel, public IBNetMessager, public IGameListener
{
public:

	enum 
	{
		INDEX_ACCOUNT = 0,
		INDEX_WOWACCOUNT,
		INDEX_ACCOUNTINFO,
		INDEX_CHARACTER,
		INDEX_REALM,
		INDEX_STATUS,
		//for message, it's game close message
		INDEX_PING,
		INDEX_INGAME,
		INDEX_LEVEL,
		INDEX_HEALTH,
		INDEX_MANA,
		INDEX_COINAGE,
		//INDEX_TOTAL,
		//INDEX_SUCCESS,
		INDEX_DEATH,
		INDEX_BAG,
		INDEX_MAILLEFT,
		TOTALCOUNT
	};
	enum 
	{
		SCHEDULE,
		RESTART,
		CLOSE,
		OPEN,
		ACCOUNT,
		REALM,
		CHARACTER,
		WORKING,
		REFRESH_REALM,
		CREATE_CHAR_AND_RUN,
		INUSE
	};
	static CString OPERATION[8];
	static CString HEADER[TOTALCOUNT];

	CBot();
	virtual ~CBot();

	CString ToString(BOOL bOperation = TRUE);

	LPCTSTR GetLog() {return m_log.GetFileName();};

	BOOL LoadConfig(LPCTSTR file, LPCTSTR section);
	void SaveConfig(LPCTSTR file, int nOldStatus);

	/*
	LPCTSTR GetMessage(int nMsg) 
	{
		return m_botMsg[nMsg];
	};*/

	void OnShowCharacter();

	int GetClassFromSpec(DWORD spec);

	COLORREF GetBackground()
	{
		if ((m_nBagSpace & 0x000000FF) == 0)
			return NULL;
		uint32 free = (m_nBagSpace >> 8) * 100 / (m_nBagSpace & 0x000000FF);
		if (free > 20)
			return NULL;
		if (free > 0)
			return RGB(255, 255, 0);
		else 
			return RGB(255, 0 , 0);
	};


	typedef BOOL (CBot::*Update)(LPCTSTR lpszMessage);
	typedef void (CBot::*Message)(LPTSTR lpszMessage);

	BOOL UpdateAccount(LPCTSTR lpszParam);
	void MessageAccount(LPTSTR lpszParam);
	BOOL UpdateWoWAccount(LPCTSTR lpszParam);
	void MessageWoWAccount(LPTSTR lpszParam);
	BOOL UpdateAccountInfo(LPCTSTR lpszParam);
	void MessageAccountInfo(LPTSTR lpszParam);
	BOOL UpdateCharacter(LPCTSTR lpszParam);
	void MessageCharacter(LPTSTR lpszParam);
	BOOL UpdateRealm(LPCTSTR lpszParam);
	void MessageRealm(LPTSTR lpszParam);
	BOOL UpdateStatus(LPCTSTR lpszParam);
	void MessageStatus(LPTSTR lpszParam);
	BOOL UpdatePing(LPCTSTR lpszParam);
	void MessagePing(LPTSTR lpszParam);
	BOOL UpdateInGame(LPCTSTR lpszParam);
	void MessageInGame(LPTSTR lpszParam);
	BOOL UpdateLevel(LPCTSTR lpszParam);
	void MessageLevel(LPTSTR lpszParam);
	BOOL UpdateHealth(LPCTSTR lpszParam);
	void MessageHealth(LPTSTR lpszParam);
	BOOL UpdateMana(LPCTSTR lpszParam);
	void MessageMana(LPTSTR lpszParam);
	BOOL UpdateCoinage(LPCTSTR lpszParam);
	void MessageCoinage(LPTSTR lpszParam);
	//BOOL UpdateTotal(LPCTSTR lpszParam);
	//void MessageTotal(LPTSTR lpszParam);
	//BOOL UpdateSuccess(LPCTSTR lpszParam);
	//void MessageSuccess(LPTSTR lpszParam);
	BOOL UpdateDeath(LPCTSTR lpszParam);
	void MessageDeath(LPTSTR lpszParam);
	BOOL UpdateBag(LPCTSTR lpszParam);
	void MessageBag(LPTSTR lpszParam);
	BOOL UpdateMailLeft(LPCTSTR lpszParam);
	void MessageMailLeft(LPTSTR lpszParam);

	static Update g_Updates[TOTALCOUNT];
	static Message g_Messages[TOTALCOUNT];

	CLog m_log;
	
	void NotifyControlCenter(int nMsg, LPCTSTR lpszInfo);

	BOOL IsStarted() 
	{
		return m_pNet != NULL;
	};


	void Stop();
	void Start(bool force = false);

	int GenerateToken(char *buf, int len);

	void OnDoAction(int nAction, int startTime);

	void DoClose();
	void DoSchedule();
	BOOL DoConnect();
	BOOL DoAccount();
	BOOL DoRealm();
	BOOL DoRefreshRealm();
	BOOL DoCharacter();
	BOOL DoCreateCharAndRun();

	CGroup *GetGroup() { return m_group; };

	CString m_strAccountInfo;
	DWORD m_nLeftSeconds;

	DWORD m_nDeath;
	DWORD m_nSuccess;
	DWORD m_nTotal;
	DWORD m_nInGameSeconds;
	DWORD m_nSessionStartTime;
	DWORD m_nBagSpace;
	DWORD m_nHealth;
	DWORD m_nMaxHealth;
	DWORD m_nMana;
	DWORD m_nMaxMana;
	DWORD m_nCoinage;
	CString m_strPing;
	CString m_strStatus;

	CBotConfig m_config;

	CString m_strMailLeft;

	int m_nStatus;

	IBNet *m_pNet;
	IGame *m_pGame;
	IBotListener *m_pBotListener;

	WoWGUID m_guid;

	DWORD m_nWaitSeconds;
	DWORD m_nRestartSeconds;

	list<MemberInfo> m_requestGuildInfo;
	BOOL m_bLastChar;

	//BattleNetAuthenticator m_authenticator;

	//////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////
	void EndGame(int restartseconds, LPCTSTR state);
	void RefreshRealm();
	void CreateCharAndRun();
	int GetTryCount()
	{
		return m_nTotal;
	};

	void PrintGameResult(int flag, int result)
	{
		switch(flag)
		{
		case RESULT_LEVEL:
			m_config.m_nLevel = result;
			NotifyControlCenter(CBot::INDEX_LEVEL, _T(""));
			break;
		case FREE_BAG_SPACE:
			m_nBagSpace = result;
			NotifyControlCenter(CBot::INDEX_BAG, _T(""));
			break;
		case RESULT_HEALTH:
			m_nHealth = result;
			NotifyControlCenter(CBot::INDEX_HEALTH, _T(""));
			break;
		case RESULT_MAXHEALTH:
			m_nMaxHealth = result;
			NotifyControlCenter(CBot::INDEX_HEALTH, _T(""));
			break;
		case RESULT_MANA:
			m_nMana = result;
			NotifyControlCenter(CBot::INDEX_MANA, _T(""));
			break;
		case RESULT_MAXMANA:
			m_nMaxMana = result;
			NotifyControlCenter(CBot::INDEX_MANA, _T(""));
			break;
		case RESULT_COINAGE:
			m_nCoinage = result;
			NotifyControlCenter(CBot::INDEX_COINAGE, _T(""));
			break;
		//case RESULT_SUCCESS:
		//	m_nSuccess ++;
		//	NotifyControlCenter(CBot::INDEX_SUCCESS, _T(""));
		//	break;
		case RESULT_DEATH:
			m_nDeath ++;
			NotifyControlCenter(CBot::INDEX_DEATH, _T(""));
			break;
		case RESULT_MAIL:
			m_strMailLeft = (LPCTSTR)result;
			NotifyControlCenter(CBot::INDEX_MAILLEFT, _T(""));
			break;
		}
	};
	void Log(LPCTSTR lpszFormat, ...)
	{
		TCHAR szString[512] = {0};
		va_list args;
		va_start(args, lpszFormat);
		_vsntprintf(szString, 511, lpszFormat, args);
		va_end(args);
		m_log.WriteLog(1, szString);
	};
	void PrintGameInfo(LPCTSTR info)
	{
		m_strStatus = info;
		NotifyControlCenter(CBot::INDEX_STATUS, info);
	};
	int SendPacket(OpcodeClient cmd, ByteBuffer &packet, bool game)
	{
		if (!m_pGame)
			return 0;
		return game ? m_pGame->SendGamePacket(cmd, packet) : m_pGame->SendAssistPacket(cmd, packet);
	};
	list<MemberInfo> GetPredefinedGroup();
	void SendInternalMessage(const WoWGUID &to, LPCTSTR message, LPVOID data);
	WoWGUID FindPlayer(LPCTSTR player, LPCTSTR realm);
	virtual void StartBot(LPCTSTR player, LPCTSTR realm);
	virtual int RequestGroupHelper(LPCTSTR name);
	int RequestNewGuild();
	WoWGUID RequestCreateGuild();

	int GetGuildRequestList(MemberInfo *info, int len);
	int GenerateRandomName(LPSTR name, uint8 race, uint8 sex, int nLen);
	void GuildInviteFinish();
	void GuildCreateFinish();

	void OnEnter()
	{
		m_nWaitSeconds = 10;//reset to default
		m_nInGameSeconds = 0;
		m_nTotal ++;
		//NotifyControlCenter(CBot::INDEX_TOTAL, _T(""));
		if (m_pBotListener) m_pBotListener->OnEnter(m_guid, m_config.m_strCharacter);
	};
	void OnLeave();
	void OnGameClose(int code);
	void OnServerSwitching()
	{
		if (m_pBotListener) m_pBotListener->OnServerSwitching();
	};
	void OnServerSwitched()
	{
		if (m_pBotListener) m_pBotListener->OnServerSwitched();
	};
	void OnSessionStarted()
	{
		m_nSessionStartTime = GetWoWTickCount();
	};
	void OnSessionEnded()
	{
		m_nSessionStartTime = -1;
	};


	void OnPacket(OpcodeServer cmd, ByteBuffer &packet);
	void OnPing(DWORD nPing)
	{
		m_strPing.Format(_T("%d"), nPing);
		NotifyControlCenter(CBot::INDEX_PING, m_strPing);
	};
	void OnAuthQueue(unsigned long pos)
	{
		m_strStatus.Format(_T("Queue:%d"), pos);
		NotifyControlCenter(CBot::INDEX_STATUS, m_strStatus);
	};
	void OnRealmNameList(list<RealmNameInfo> &ri)
	{
	};
	void OnRealmUpdate(RealmInfo &info)
	{
	};
	void OnBNetClose()
	{
	};

private:
	HANDLE m_hThread;
	CGroup *m_group;
	DWORD m_viewIndex;
	friend class CBotManager;
	friend class CBotView;
	friend class CGroup;

};
