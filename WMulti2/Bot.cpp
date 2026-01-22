#include "stdafx.h"
#include "Bot.h"
#include "Config.h"
#include "MainFrm.h"
#include "Adapter.h"
#include "WoWDK.h"
#include "BotManager.h"
#include "Opcodes.h"
#include "Group.h"
#include "PlayerInfo.h"

#include "WMulti.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
void CGroup::Clear()
{
	for (list<CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i++)
	{
		(*i)->m_group = NULL;
	}
	m_bots.clear();
}

////////////////////////////////////////////////////////////////////////////////////////////////////
CBot::Update CBot::g_Updates[TOTALCOUNT] = {
	(CBot::Update)&CBot::UpdateAccount,
	(CBot::Update)&CBot::UpdateWoWAccount,
	(CBot::Update)&CBot::UpdateAccountInfo,
	(CBot::Update)&CBot::UpdateRealm,
	(CBot::Update)&CBot::UpdateCharacter,
	(CBot::Update)&CBot::UpdateStatus,
	(CBot::Update)&CBot::UpdatePing,
	(CBot::Update)&CBot::UpdateInGame,
	(CBot::Update)&CBot::UpdateLevel,
	(CBot::Update)&CBot::UpdateHealth,
	(CBot::Update)&CBot::UpdateMana,
	(CBot::Update)&CBot::UpdateCoinage,
	//(CBot::Update)&CBot::UpdateTotal,
	//(CBot::Update)&CBot::UpdateSuccess,
	(CBot::Update)&CBot::UpdateDeath,
	(CBot::Update)&CBot::UpdateBag,
	(CBot::Update)&CBot::UpdateMailLeft,
};
CBot::Message CBot::g_Messages[TOTALCOUNT] = {
	(CBot::Message)&CBot::MessageAccount,
	(CBot::Message)&CBot::MessageWoWAccount,
	(CBot::Message)&CBot::MessageAccountInfo,
	(CBot::Message)&CBot::MessageRealm,
	(CBot::Message)&CBot::MessageCharacter,
	(CBot::Message)&CBot::MessageStatus,
	(CBot::Message)&CBot::MessagePing,
	(CBot::Message)&CBot::MessageInGame,
	(CBot::Message)&CBot::MessageLevel,
	(CBot::Message)&CBot::MessageHealth,
	(CBot::Message)&CBot::MessageMana,
	(CBot::Message)&CBot::MessageCoinage,
	//(CBot::Message)&CBot::MessageTotal,
	//(CBot::Message)&CBot::MessageSuccess,
	(CBot::Message)&CBot::MessageDeath,
	(CBot::Message)&CBot::MessageBag,
	(CBot::Message)&CBot::MessageMailLeft,
};
CString CBot::OPERATION[8] = {_T("SCHEDULE"), _T("RESTART"), _T("CLOSE"), _T("OPEN"), _T("ACCOUNT"), _T("REALM"), _T("CHARACTER"), _T("WORKING")};
CString CBot::HEADER[TOTALCOUNT] = { _T("Account"), _T("WoW Account"), _T("Account Info"), _T("Realm"), _T("Character"), _T("Status"), _T("Ping"), _T("In Game"), _T("Level"), _T("Health"), _T("Mana"), _T("Coinage"), /*_T("Total"), _T("Success"), */_T("Death"), _T("Bag"), _T("Mail Left")};


CBot::CBot()
	: m_guid(0), m_nDeath(0), m_nTotal(0), m_nSuccess(0), 
	m_nInGameSeconds(-1), m_nBagSpace(0), m_nSessionStartTime(-1),
	m_nHealth(0), m_nMaxHealth(0), m_nMana(0), m_nMaxMana(0), m_nCoinage(0),
	m_pNet(NULL), m_pGame(NULL), m_pBotListener(NULL), m_log(this), m_nLeftSeconds(0), m_nWaitSeconds(10), m_nRestartSeconds(10)
{
	m_nStatus = CLOSE;
	m_hThread = NULL;
	m_group = NULL;
}

CBot::~CBot()
{
	if (m_hThread)
	{
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread = NULL;
	}
	DoClose();
	//CBNetFactory::instance.GetTickGenerator().RemoveListener(&m_botTickListener);
}

CString CBot::ToString(BOOL bOperation)
{
	CString result;
	if (bOperation)
		result.Format(_T("%s[%s].%s"), m_config.m_strIniFile, m_config.m_strSection, OPERATION[m_nStatus]);
	else
		result.Format(_T("%s[%s]"), m_config.m_strIniFile, m_config.m_strSection);
	return result;
}

BOOL CBot::LoadConfig(LPCTSTR file, LPCTSTR section)
{
	m_config.m_strIniFile = file;
	m_config.m_strSection = section;
	if (CConfig::instance.LoadBotConfig(m_config))
	{	
		if (m_config.m_strNetProvider.GetLength() > 0)
			m_config.m_strProtocal = "127.0.0.1";
		list<CString> lstNames;
		CAdapter::instance.GetAdapterNames(lstNames);
		BOOL bFound = FALSE;
		for (list<CString>::iterator i = lstNames.begin(); i != lstNames.end(); i ++)
		{
			if (_tcscmp(m_config.m_strNetProvider, *i) == 0)
			{
				CHAR ip[64];
				int len = sizeof(ip);
				if (CAdapter::instance.GetIPAddress(m_config.m_strNetProvider, ip, len) == 0)
				{
					m_config.m_strProtocal = ip;
					bFound = TRUE;
					break;
				}
			}
		}
		if (!bFound)
		{
			/*m_config.m_strProtocal = _T("");
			if (lstNames.size() > 0)
			{
				CString strTitle;
				strTitle.Format(_T("%s@%s %s"), m_config.m_strAccount, m_config.m_strGateway, m_config.m_strRealm);
				CNetworkProviderDlg networkProvider(strTitle, NULL);
				//networkProvider.SetRedialLibrary(m_strRedialLibrary);
			
				POSITION pos = lstNames.GetHeadPosition();
				while (pos != NULL)
				{
					networkProvider.AddNetworkProvider(lstNames.GetNext(pos));
				}
				networkProvider.DoModal();
				//m_strRedialLibrary = networkProvider.GetRedialLibrary();
				m_config.m_strProtocal = networkProvider.GetSelectedNetworkProvider();
				SaveConfig();
			}*/
		}
		if (!m_log.IsInitialized())
		{
			CString logfile;
			CreateDirectory(_T("log"), NULL);
			logfile.Format(_T(".\\log\\%s"), m_config.m_strSection);
			m_log.Set(logfile, m_config.m_nLogLevel);
		}
		else
			m_log.Set(m_config.m_nLogLevel);
		if (m_config.m_leader.GetLength() > 0)
		{
			if (m_config.m_strCharacter.Compare(m_config.m_leader) == 0)
			{
				if (m_group)
				{
					CGroup *tmp = m_group;
					m_group->Clear();
					m_group = tmp;
				}
				else
					m_group = CBotManager::instance.CreateGroup();
				m_group->Add(this);
				for (list<MemberInfo>::iterator i = m_config.m_members.begin(); i != m_config.m_members.end(); i++)
				{
					CBot *bot = CBotManager::instance.FindByCharacter(i->character);
					if (bot)
					{
						bot->m_group = m_group;
						m_group->Add(bot);
					}
				}
			}
			else
			{
				CBot *bot = CBotManager::instance.FindByCharacter(m_config.m_leader);
				if (bot)
				{
					m_group = bot->m_group;
					m_group->Add(this);
				}
			}
		}
		return TRUE;
	}
	return FALSE;
}

void CBot::SaveConfig(LPCTSTR file, int nOldStatus)
{
	m_config.m_strIniFile = file;
	if (nOldStatus != WORKING)
		CConfig::instance.SaveBotConfig(m_config);
}
list<MemberInfo> CBot::GetPredefinedGroup()
{
	list<MemberInfo> result;;
	if (m_group)
	{
		for (list<CBot *>::iterator i = m_group->m_bots.begin(); i != m_group->m_bots.end(); i++)
		{
			MemberInfo info;
			_tcscpy(info.character, (*i)->m_config.m_strCharacter);
			_tcscpy(info.realm, (*i)->m_config.m_strRealm);
			info.guid = (*i)->m_guid;
			result.push_back(info);
		}
	}
	return result;
}
void CBot::SendInternalMessage(const WoWGUID &to, LPCTSTR message, LPVOID data)
{
	//this method almost safe only when we closing the bot, the bot object is destructed, and the point is invalid
	//to solve this, post a message to system message thread, and do this in ActionProc, same as DoClose/DoOpen does
	if (to.IsEmpty())
	{
		//broadcast
		if (m_group)
		{
			bool leader = m_config.m_leader.Compare(m_config.m_strCharacter) == 0;
			for (list<CBot *>::iterator i = m_group->m_bots.begin(); i != m_group->m_bots.end(); i++)
			{
				//take as normal group message, the sender can see the message 
				//if ((*i) == this)
				//	continue;
				if ((*i)->m_pBotListener)
					(*i)->m_pBotListener->OnInternalMessage(leader ? INTERNAL_MESSAGE_LEADER : INTERNAL_MESSAGE_GROUP, m_guid, message, data);
			}
		}
	}
	else
	{
		CBot *bot = CBotManager::instance.Find(to);
		if (bot && bot->m_pBotListener)
			bot->m_pBotListener->OnInternalMessage(INTERNAL_MESSAGE_WHISPER, m_guid, message, data);
	}
}
WoWGUID CBot::FindPlayer(LPCTSTR player, LPCTSTR realm)
{
	CBot *bot = CBotManager::instance.FindByCharacter(player);
	if (bot)
		return bot->m_guid;
	return WoWGUID();
}
void CBot::StartBot(LPCTSTR player, LPCTSTR realm)
{
	CBotManager::instance.StartBot(player, realm);
}
int CBot::RequestGroupHelper(LPCTSTR name)
{
	return CBotManager::instance.RequestGroupHelper(this, name);
}

int CBot::RequestNewGuild()
{
	return CBotManager::instance.RequestGuild(this);
}
WoWGUID CBot::RequestCreateGuild()
{
	return CBotManager::instance.RequestCreateGuild(this);
}

int CBot::GetGuildRequestList(MemberInfo *info, int len)
{
	if (info == 0)
		return 0;
	CBotManager::instance.m_cs.Lock();
	list<MemberInfo> result = m_requestGuildInfo;
	int index = 0;
	for (list<MemberInfo>::iterator i = m_requestGuildInfo.begin(); i != m_requestGuildInfo.end() && index < len; i++, index++)
	{
		info[index] = *i;
	}
	CBotManager::instance.m_cs.Unlock();
	return index;
}
int CBot::GenerateRandomName(LPSTR name, uint8 race, uint8 sex, int nLen)
{
	return m_pGame->GenerateRandomName(name, race, sex, nLen);
}
void CBot::GuildInviteFinish()
{
	CBotManager::instance.m_cs.Lock();
	m_config.m_lastWorkingChar[m_config.m_strRealm] = m_bLastChar ? _T("Exhausted_Today") : m_config.m_strCharacter;
	m_config.m_strCharacter.Empty();
	m_config.m_strRealm.Empty();
	m_requestGuildInfo.clear();
	SaveConfig(m_config.m_strIniFile, CLOSE);
	CBotManager::instance.m_cs.Unlock();
	Stop();
}
void CBot::GuildCreateFinish()
{
	CBotManager::instance.m_cs.Lock();
	//m_config.m_strRealm.Empty();
	m_config.m_strCharacter.Empty();
	m_requestGuildInfo.clear();
	m_guid.Clear();
	//SaveConfig(m_config.m_strIniFile, CLOSE);
	CBotManager::instance.m_cs.Unlock();
	RefreshRealm();
}
////////////////////////////////////////////////////////////////////
////
////////////////////////////////////////////////////////////////////
BOOL CBot::UpdateAccount(LPCTSTR lpszParam)
{
	//m_hWnd = (HWND)strtol(lpszParam, NULL, 10);
	return FALSE;
}
void CBot::MessageAccount(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_config.m_strBNetAccount);
}
BOOL CBot::UpdateWoWAccount(LPCTSTR lpszParam)
{
	return FALSE;
}
void CBot::MessageWoWAccount(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_config.m_strWoWAccount);
}
BOOL CBot::UpdateAccountInfo(LPCTSTR lpszParam)
{
	return FALSE;
}
void CBot::MessageAccountInfo(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_strAccountInfo);
}

BOOL CBot::UpdateCharacter(LPCTSTR lpszParam)
{
	//never update this
	//unexpire routine will send this message, and we will get the wrong character
	//m_config.m_strCharacter = lpszParam;
	return true;
}
void CBot::MessageCharacter(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_config.m_strCharacter);
}
BOOL CBot::UpdateRealm(LPCTSTR lpszParam)
{
	m_config.m_strRealm = lpszParam; 
	return true;
}
void CBot::MessageRealm(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_config.m_strRealm);
}

BOOL CBot::UpdateStatus(LPCTSTR lpszParam)
{
	m_strStatus = lpszParam;
	return true;
}
void CBot::MessageStatus(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_strStatus);
}
BOOL CBot::UpdatePing(LPCTSTR lpszParam)
{
	m_strPing = lpszParam;
	return true;
}
void CBot::MessagePing(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_strPing);
}

BOOL CBot::UpdateInGame(LPCTSTR lpszParam)
{
	//OnGameEnd();
	return FALSE;
}
void CBot::MessageInGame(LPTSTR lpszParam)
{
	if (m_pGame)
	{
		m_nLeftSeconds --;
		m_strAccountInfo.Format(_T("%d"), m_nLeftSeconds / 60);
		NotifyControlCenter(INDEX_ACCOUNTINFO, NULL);
	}
	TCHAR ingame[256];
	if (m_nInGameSeconds == -1)
		_stprintf(ingame, _T(""));
	else
	{
		m_nInGameSeconds ++;
		_stprintf(ingame, _T("%02d:%02d:%02d"), m_nInGameSeconds / (3600), (m_nInGameSeconds % (3600)) / 60, m_nInGameSeconds % 60);
	}
	if (m_nSessionStartTime == -1)
		_stprintf(lpszParam, _T("%s/"), ingame);
	else
	{
		DWORD seconds = (GetWoWTickCount() - m_nSessionStartTime) / 1000;
		_stprintf(lpszParam, _T("%s/%02d:%02d:%02d"), ingame, seconds / (3600), (seconds % (3600)) / 60, seconds % 60);
	}

}
BOOL CBot::UpdateLevel(LPCTSTR lpszParam)
{
	return FALSE;
}
void CBot::MessageLevel(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d"), m_config.m_nLevel);
}

BOOL CBot::UpdateHealth(LPCTSTR lpszParam)
{
	return FALSE;
}
void CBot::MessageHealth(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d/%d"), m_nHealth, m_nMaxHealth);
}
BOOL CBot::UpdateMana(LPCTSTR lpszParam)
{
	return FALSE;
}
void CBot::MessageMana(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d/%d"), m_nMana, m_nMaxMana);
}
BOOL CBot::UpdateCoinage(LPCTSTR lpszParam)
{
	return FALSE;
}
void CBot::MessageCoinage(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d.%d.%d"), m_nCoinage / 10000, m_nCoinage / 100 % 100, m_nCoinage % 100);
}
/*
BOOL CBot::UpdateTotal(LPCTSTR lpszParam)
{	
	return TRUE;
}
void CBot::MessageTotal(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d"), m_nTotal);
}
BOOL CBot::UpdateSuccess(LPCTSTR lpszParam)
{
	return TRUE;
}
void CBot::MessageSuccess(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d"), m_nSuccess);
}*/

BOOL CBot::UpdateDeath(LPCTSTR lpszParam)
{
	m_nDeath ++;
	return TRUE;
}
void CBot::MessageDeath(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%d"), m_nDeath);
}
BOOL CBot::UpdateBag(LPCTSTR lpszParam)
{
	return TRUE;
}
void CBot::MessageBag(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%02d/%02d"), m_nBagSpace >> 8, m_nBagSpace & 0x000000FF);
}
BOOL CBot::UpdateMailLeft(LPCTSTR lpszParam)
{
	return TRUE;
}
void CBot::MessageMailLeft(LPTSTR lpszParam)
{
	_stprintf(lpszParam, _T("%s"), m_strMailLeft);
}
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
void CBot::Stop()
{
	CBotManager::instance.PostBotAction(this, CLOSE);
}

void CBot::Start(bool force)
{
	if (force || (m_config.m_nStartTime == 0 && m_config.m_nEndTime == 0))
	{
		CBotManager::instance.PostBotAction(this, OPEN);
		return;
	}
	SYSTEMTIME datetime;
	GetLocalTime(&datetime);
	DWORD current = datetime.wHour * 3600 + datetime.wMinute * 60 + datetime.wSecond;
	DWORD current2 = current + 24 * 3600;
	if ((current >= m_config.m_nStartTime && current < m_config.m_nEndTime) || (current2 >= m_config.m_nStartTime && current2 < m_config.m_nEndTime))
	{
		CBotManager::instance.PostBotSchedule(this, SCHEDULE, 1);
	}
	else
	{
		DWORD nPeriod = m_config.m_nStartTime - current;
		if (m_config.m_nStartTime < current)
			nPeriod += 24 * 3600;
		CBotManager::instance.PostBotSchedule(this, SCHEDULE, nPeriod);
	}
}

typedef struct ThreadParam
{
	ThreadParam(CBot *pBot, int nStatus, int inSeconds) 
	{
		this->m_pBot = pBot;
		this->m_nStatus = nStatus;
		this->inSeconds = inSeconds;
	};
	CBot *m_pBot;
	int m_nStatus;
	int inSeconds;
} ThreadParam;
DWORD ActionProc(ThreadParam *pThis)
{
	if ((pThis->m_nStatus == CBot::OPEN && !pThis->m_pBot->DoConnect()) 
		|| (pThis->m_nStatus == CBot::ACCOUNT && !pThis->m_pBot->DoAccount())
		|| (pThis->m_nStatus == CBot::REALM && !pThis->m_pBot->DoRealm())
		|| (pThis->m_nStatus == CBot::CHARACTER && !pThis->m_pBot->DoCharacter())
		|| (pThis->m_nStatus == CBot::REFRESH_REALM && !pThis->m_pBot->DoRefreshRealm()))
	{
		CString file = pThis->m_pBot->ToString();
		TCHAR *pFile = new TCHAR[file.GetLength() + 1];
		_tcscpy(pFile, file);
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_BOT_OPENFILE, (WPARAM)pFile, 0);
	}
	else
	{
		if (pThis->m_nStatus == CBot::CLOSE)
			pThis->m_pBot->DoClose();
		else if (pThis->m_nStatus == CBot::SCHEDULE)
			pThis->m_pBot->DoSchedule();
		else if (pThis->m_nStatus == CBot::RESTART)
		{
			pThis->m_pBot->DoClose();
			CBotManager::instance.PostBotSchedule(pThis->m_pBot, CBot::OPEN, pThis->inSeconds);
		}
	}
	delete pThis;
	return 0;
}

int CBot::GenerateToken(char *buf, int len)
{
	/*if (m_config.m_strTokenSerial.GetLength() == 0 || m_config.m_strTokenRestore.GetLength() == 0)
		return 0;
	if (buf == NULL || len < 8)
		return 0;
	if (m_config.m_strTokenSecretKey.GetLength() == 0)
	{
		if (!m_authenticator.Restore(m_config.m_strTokenSerial, m_config.m_strTokenRestore))
			return 0;
		TCHAR secret[0x80] = { 0 };
		int len = m_authenticator.GetSecretKeyHexString(secret, sizeof(secret));
		m_config.m_strTokenSecretKey = secret;
		SaveConfig(m_config.m_strIniFile, CLOSE);
	}
	if (m_authenticator.key_len == 0)
	{
		if (m_config.m_strTokenSecretKey.GetLength() == 0)
			return 0;
		m_authenticator.UpdateRegion(m_config.m_strTokenSerial);
		m_authenticator.GetSecretKeyFromHexString(m_config.m_strTokenSecretKey);
	}
	std::string code = m_authenticator.CalculateCode(true);
	len = min(code.size(), len);
	memcpy(buf, code.c_str(), len);
	return len;*/
	return 0;
}


//only message thread can do this funciton!!!!
void CBot::OnDoAction(int nStatus, int startTime)
{
	Log(_T("OnDoAction with code:%d in seconds %d"), nStatus, startTime);
	if (m_hThread)
	{
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread = NULL;
	}
	if (m_nStatus == CLOSE && nStatus != SCHEDULE && nStatus != OPEN)
	{
		Log(_T("Bot is closed...!"));
		return;
	}

	if (nStatus == CLOSE)
	{
		//remove the timer
		CBotManager::instance.KillBotSchedule(this);
		//close all opened documents
		CString prefix;
		prefix.Format(_T("%s[%s]"), m_config.m_strIniFile, m_config.m_strSection);
		POSITION pos = theApp.GetFirstDocTemplatePosition();
		while (pos)
		{
			CDocTemplate *doc = theApp.GetNextDocTemplate(pos);
			POSITION pos1 = doc->GetFirstDocPosition();
			while (pos1 != NULL)
			{
				CDocument* pDoc = doc->GetNextDoc(pos1);
				if (_tcsncmp(pDoc->GetPathName(), prefix, prefix.GetLength()) == 0)
				{
					POSITION pos = pDoc->GetFirstViewPosition();
					while (pos != NULL)
					{
						CView* pView = pDoc->GetNextView(pos);
						//pView->GetParentFrame()->PostMessage(WM_CLOSE);
						pView->GetParentFrame()->SendMessage(WM_CLOSE);
					}
				}
			}
		}
	}
	ThreadParam *pParam = new ThreadParam(this, nStatus, startTime);
	m_hThread = CreateThread(NULL,
							0,
							(LPTHREAD_START_ROUTINE)ActionProc,
							pParam,
							NULL,
							NULL);
}

void CBot::DoSchedule()
{

	if (IsStarted())
	{
		DoClose();
	}
	else
	{
		DoConnect();
		//set the end time
		SYSTEMTIME datetime;
		GetLocalTime(&datetime);
		DWORD current = datetime.wHour * 3600 + datetime.wMinute * 60 + datetime.wSecond;
		DWORD nPeriod = m_config.m_nEndTime - current;
		if (m_config.m_nEndTime < current)
			nPeriod += 24 * 3600;
		if (nPeriod > 24 * 3600)
			nPeriod -= 24 * 3600;
		CBotManager::instance.PostBotSchedule(this, SCHEDULE, nPeriod);
	}
}

void CBot::DoClose()
{
	Log(_T("Stopping bot now"));
	if (m_pNet)
	{
		CBNetFactory::instance.Release(m_pNet);
		m_pNet = NULL;
		m_pGame = NULL;
	}
	if (m_pBotListener)
	{
		CWoWDK::instance.RealeaseGDK(m_pBotListener);
		m_pBotListener = NULL;
	}
	m_nStatus = CLOSE;
	SaveConfig(m_config.m_strIniFile, CLOSE);

	Log(_T("Bot stopped"));

	if (m_config.m_nStartTime == 0 && m_config.m_nEndTime == 0)
		return;
	SYSTEMTIME datetime;
	GetLocalTime(&datetime);
	DWORD current = datetime.wHour * 3600 + datetime.wMinute * 60 + datetime.wSecond;

	DWORD nPeriod = m_config.m_nStartTime - current;
	if (m_config.m_nStartTime < current)
		nPeriod += 24 * 3600;
	CBotManager::instance.PostBotSchedule(this, SCHEDULE, nPeriod);
}

BOOL CBot::DoConnect()
{
	//refresh the configs
	if (m_config.m_strSection[0] == _T('I'))//only if normal bots, no guild bots
		LoadConfig(m_config.m_strIniFile, m_config.m_strSection);

	Log(_T("Connecting bot now"));
	m_nStatus = OPEN;
	if (m_config.m_strGateway.GetLength() == 0 ||
		m_config.m_strBNetAccount.GetLength() == 0 || m_config.m_strPassword.GetLength() == 0)
		return FALSE;
	DWORD hfile = GetFileAttributes(m_config.m_strAppPath);
	if(hfile == -1|| (hfile & FILE_ATTRIBUTE_DIRECTORY) == 0)
	{
		Log(_T(" WoW Directory not found"));
		MessageBox(NULL, _T("No WoW Directory found"),  _T("Alert!"), MB_OK); 
		return FALSE;
	}
	USES_CONVERSION;
	if (!m_pBotListener)
	{
		m_pBotListener = CWoWDK::instance.CreateGDK(&m_config, CBotManager::instance.GetSystemLog(), &m_log, this);
		
		m_pNet = CBNetFactory::instance.CreateBNet(&m_log);
		if (!m_pNet) return FALSE;
	}

	//char token[32] = { 0 };
	//GenerateToken(token, sizeof(token));
	int result = m_pNet->Connect(T2A(m_config.m_strProtocal),
								T2A(m_config.m_strGateway), 
								1119, 
								T2A(m_config.m_strProgram),
								T2A(m_config.m_strPlatform),
								T2A(m_config.m_strPlatformType),
								T2A(m_config.m_strLocale),
								T2A(m_config.m_strVersionString),
								m_config.m_nVersionDataBuild,
								m_config.m_nAppVersionBuild, 
								m_config.m_nAppVersionMajor,
								m_config.m_nAppVersionMinor,
								m_config.m_nAppVersionRevision,
								T2A(m_config.m_strOsArch),
								T2A(m_config.m_strOsVersion),
								T2A(m_config.m_strOsBuildVariant),
								T2A(m_config.m_strTimeZone),
								T2A(m_config.m_strBNetAccount), 
								T2A(m_config.m_strPassword), 
								T2A(m_config.m_strTokenSerial),
								T2A(m_config.m_strLoginTicket),
								this,
								this,
								NULL);
	if (result == IBNet::CONNECT_FAILED_TIMEOUT || result == IBNet::CONNECT_FAILED_UNKNOWN)
	{
		m_nWaitSeconds  *= 2;
		if (m_nWaitSeconds > 10 * 60)
			m_nWaitSeconds = 30 * 60;
		CBotManager::instance.PostBotSchedule(this, OPEN, m_nWaitSeconds);
		return TRUE;
	}
	if (result != IBNet::CONNECT_FAILED_WRONGACCOUNT && result != IBNet::CONNECT_SUCCEED)
	{
		Log(_T("connecting failed, check your gateway and battel.net account settings"));
		return FALSE;
	}
	//if (result == IBNet::CONNECT_FAILED_WRONGACCOUNT)
	//	return DoAccount();
	//return DoRealm();
	return DoAccount();
}
BOOL CBot::DoAccount()
{
	Log(_T("Logining account now"));
	m_nStatus = ACCOUNT;
	char data[0x800] = {0};
	CString strAccounts[20];
	LPSTR accounts[20] = {NULL};
	for (int i = 0; i < 20; i ++)
		accounts[i] = data + i * 0x40;
	int num = m_pNet->GetGameAccounts(accounts, 20);
	wchar_t display[0x40] = {0};
	for (int i = 0; i < num; i ++)
	{
		MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)accounts[i], -1, display, sizeof(display));
		strAccounts[i] = display;
	}
	int i = 0;
	for (; i < num; i ++)
		if (m_config.m_strWoWAccount.Compare(strAccounts[i]) == 0)
			break;
    if (i == num) 
	{
		Log(_T("no wow account found!"));
		return FALSE;
	}
	int accountresult = 0;
	WideCharToMultiByte(CP_UTF8, 0, m_config.m_strWoWAccount, -1, data, sizeof(data) - 1, NULL, NULL );  
	if ((accountresult = m_pNet->SelectGameAccount(data)) != 0)
	{
		Log(_T("wow account login failed!"));
		bool banned = false;
		if (accountresult == IBNet::CONNECT_FAILED_EXPIRED)
			m_strAccountInfo = _T("Account is expired");
		else if (accountresult == IBNet::CONNECT_FAILED_BANNED)
		{
			banned = true;
			m_strAccountInfo = _T("Account is banned");
		}
		else if (accountresult == IBNet::CONNECT_FAILED_TEMPBANNED)
		{
			banned = true;
			m_strAccountInfo = _T("Account is temp banned");
		}
		else if (accountresult == IBNet::CONNECT_FAILED_NEEDCHARGE)
			m_strAccountInfo = _T("Account need charge");
		else if (accountresult == IBNet::CONNECT_FAILED_NOMOREMESSAGE)
			m_strAccountInfo = _T("Unknown error!");
		if (banned)
		{
			CBotManager::instance.AccountBanned(this);
		}
		return FALSE;
	}
	//get account left time
	else
	{
		m_strAccountInfo = _T("");
	}
	NotifyControlCenter(INDEX_ACCOUNTINFO, NULL);
	return DoRealm();
}
BOOL CBot::DoRealm()
{
	Log(_T("Connecting game server now"));
	int nReason = 0;
	m_nStatus = REALM;
	char data[0x40] = {0};
	if (m_pNet->ListRealm())
	{
		WideCharToMultiByte(CP_UTF8, 0, m_config.m_strRealm, -1, data, sizeof(data) - 1, NULL, NULL );  
		if (m_pGame = m_pNet->SelectRealm(data, nReason))
		{
			//m_pGame->BindListener(this);
		}
		else
		{
			Log(_T("not found the desired game server!"));
			//if (nReason == IBNet::CONNECT_REALM_NOREALM)
			//	return FALSE;
			m_nWaitSeconds  *= 2;
			if (m_nWaitSeconds > 30 * 60)
				m_nWaitSeconds = 30 * 60;
			CBotManager::instance.PostBotSchedule(this, OPEN, m_nWaitSeconds);
			return TRUE;
		}
	}
	else
	{
		Log(_T("List game server failed!"));
			m_nWaitSeconds  *= 2;
			if (m_nWaitSeconds > 30 * 60)
				m_nWaitSeconds = 30 * 60;
			CBotManager::instance.PostBotSchedule(this, OPEN, m_nWaitSeconds);
		return FALSE;
	}
	return DoCharacter();
}
int CBot::GetClassFromSpec(DWORD spec)
{
	switch (spec)
	{
	case TALENT_SPEC_MAGE_ARCANE:
	case TALENT_SPEC_MAGE_FIRE:
	case TALENT_SPEC_MAGE_FROST:
		return CLASS_MAGE;

	case TALENT_SPEC_PALADIN_HOLY:
	case TALENT_SPEC_PALADIN_PROTECTION:
	case TALENT_SPEC_PALADIN_RETRIBUTION:
		return CLASS_PALADIN;
	case TALENT_SPEC_WARRIOR_ARMS:
	case TALENT_SPEC_WARRIOR_FURY:
	case TALENT_SPEC_WARRIOR_PROTECTION:
		return CLASS_WARRIOR;
	case TALENT_SPEC_DRUID_BALANCE:
	case TALENT_SPEC_DRUID_CAT:
	case TALENT_SPEC_DRUID_BEAR:
	case TALENT_SPEC_DRUID_RESTORATION:
		return CLASS_DRUID;
	case TALENT_SPEC_DEATHKNIGHT_BLOOD:
	case TALENT_SPEC_DEATHKNIGHT_FROST:
	case TALENT_SPEC_DEATHKNIGHT_UNHOLY:
		return CLASS_DEATH_KNIGHT;
	case TALENT_SPEC_HUNTER_BEASTMASTER:
	case TALENT_SPEC_HUNTER_MARKSMAN:
	case TALENT_SPEC_HUNTER_SURVIVAL:
		return CLASS_HUNTER;
	case TALENT_SPEC_PRIEST_DISCIPLINE:
	case TALENT_SPEC_PRIEST_HOLY:
	case TALENT_SPEC_PRIEST_SHADOW:
		return CLASS_PRIEST;
	case TALENT_SPEC_ROGUE_ASSASSINATION:
	case TALENT_SPEC_ROGUE_COMBAT:
	case TALENT_SPEC_ROGUE_SUBTLETY:
		return CLASS_ROGUE;
	case TALENT_SPEC_SHAMAN_ELEMENTAL:
	case TALENT_SPEC_SHAMAN_ENHANCEMENT:
	case TALENT_SPEC_SHAMAN_RESTORATION:
		return CLASS_SHAMAN;
	case TALENT_SPEC_WARLOCK_AFFLICTION:
	case TALENT_SPEC_WARLOCK_DEMONOLOGY:
	case TALENT_SPEC_WARLOCK_DESTRUCTION:
		return CLASS_WARLOCK;
	case TALENT_SPEC_MONK_BREWMASTER:
	case TALENT_SPEC_MONK_BATTLEDANCER:
	case TALENT_SPEC_MONK_MISTWEAVER:
		return CLASS_MONK;
	default:
		return CLASS_WARRIOR;
	}
}

BOOL CBot::DoCharacter()
{
	Log(_T("Logining character now"));
	m_nStatus = CHARACTER;
	char data[0x40] = {0};
	if (m_config.m_strCharacter.GetLength() == 0)
	{
		uint32 MAX_CHAR_ONE_REALM = 11;
		m_bLastChar = FALSE;
		PlayerEnum players[50];
		int count = m_pGame->ListCharacters(players, 50);
		int i = 0;
		CString lastCharacter;
		map<CString, CString>::iterator iLastChar = m_config.m_lastWorkingChar.find(m_config.m_strRealm);
		if (iLastChar != m_config.m_lastWorkingChar.end())
			lastCharacter = iLastChar->second;
		WideCharToMultiByte(CP_UTF8, 0, lastCharacter, -1, data, sizeof(data) - 1, NULL, NULL);
		for (; i < count; i++)
		{
			if (players[i].m_name.compare(data) == 0)
			{
				i++;
				break;
			}
		}
		if (i == count)
		{
			if ((m_config.m_strSection[0] == _T('G') && (m_config.m_nRole == 1 || m_config.m_nRole == 2) && count < MAX_CHAR_ONE_REALM) || count == 0)
			{
				//create char
				//human
				int len = m_pGame->GenerateRandomName(data, 1, 0, sizeof(data));
				if (len == 0)
				{
					Log(_T("Generated name failed!"));
					return FALSE;
				}
				srand(GetWoWTickCount());
				if (m_pGame->CreateCharacter(data, m_config.m_nRace, GetClassFromSpec(m_config.m_nClassSpec), rand() % 2, rand() % 3, rand() % 3, rand() % 3, rand() % 3, rand() % 3, 0) != CHAR_CREATE_SUCCESS)
				{
					Log(_T("create character failed!"));
					return FALSE;
				}
				count ++;
				if (count == MAX_CHAR_ONE_REALM)
					m_bLastChar = TRUE;
			}
			else if (lastCharacter.GetLength() == 0 && count > 0)
			{
				strcpy(data, players[0].m_name.c_str());
			}
		}
		else if (i < MAX_CHAR_ONE_REALM)
		{
			//strcpy(data, players[0].m_name.c_str());
			strcpy(data, players[i].m_name.c_str());
			if (i == (count - 1))
				m_bLastChar = TRUE;
		}
		if (data[0])
		{
			TCHAR display[0x40] = { 0 };
			MultiByteToWideChar(CP_UTF8, 0, data, -1, display, sizeof(display));
			m_config.m_strCharacter = display;
			if (!m_pGame->LogonCharater(data, m_guid) && !m_guid.IsEmpty())
			{
				Log(_T("Enumerate characters or login character failed!"));
				return FALSE;
			}
		}
	}
	else
	{
		WideCharToMultiByte(CP_UTF8, 0, m_config.m_strCharacter, -1, data, sizeof(data) - 1, NULL, NULL);
		//m_guid = 0;
		PlayerEnum players[50];
		int len = 50;
		if (((len = m_pGame->ListCharacters(players, len)) == 0) || (!m_pGame->LogonCharater(data, m_guid) && !m_guid.IsEmpty()))
		{
			Log(_T("Enumerate characters or login character failed!"));
			//m_nWaitSeconds  *= 6;//sometimes the char will be locked by the server for 30 minutes
			m_nWaitSeconds = 5;//sometimes the char will be locked by the server for 30 minutes
			if (m_nWaitSeconds > 30 * 60)
				m_nWaitSeconds = 30 * 60;
			CBotManager::instance.PostBotSchedule(this, OPEN, m_nWaitSeconds);
			return TRUE;
		}
		//update the character level
		for (int i = 0; i < len; i++)
		{
			if (strcmp(data, players[i].m_name.c_str()) == 0)
			{
				m_config.m_nLevel = players[i].m_level;
				break;
			}
		}
	}
	if (m_guid == 0)
	{
		return FALSE;
	}
	Log(_T("Logining character successfully"));
	m_nStatus = WORKING;
	return TRUE;
}
BOOL CBot::DoRefreshRealm()
{
	Log(_T("Refresh to game server now"));
	int nReason = 0;
	m_nStatus = REFRESH_REALM;
	char data[0x40] = {0};
	WideCharToMultiByte(CP_UTF8, 0, m_config.m_strRealm, -1, data, sizeof(data) - 1, NULL, NULL );  
	if (m_pGame = m_pNet->RefreshRealm(data, nReason))
	{
		//m_pGame->BindListener(this);
		return DoCharacter();
	}
	else
	{
		Log(_T("Refresh to Game Server failed!"));
		//if (nReason == IBNet::CONNECT_REALM_NOREALM)
		//	return FALSE;
		m_nWaitSeconds  *= 2;
		if (m_nWaitSeconds > 30 * 60)
			m_nWaitSeconds = 30 * 60;
		CBotManager::instance.PostBotSchedule(this, OPEN, m_nWaitSeconds);
		return FALSE;
	}
}
BOOL CBot::DoCreateCharAndRun()
{
	char data[0x40] = { 0 };
	int len = m_pGame->GenerateRandomName(data, 1, 0, sizeof(data));
	if (len == 0)
	{
		Log(_T("Generated name failed!"));
		return FALSE;
	}
	srand(GetWoWTickCount());
	if (m_pGame->CreateCharacter(data, m_config.m_nRace, GetClassFromSpec(m_config.m_nClassSpec), rand() % 2, rand() % 3, rand() % 3, rand() % 3, rand() % 3, rand() % 3, 0) != CHAR_CREATE_SUCCESS)
	{
		Log(_T("create character failed!"));
		return FALSE;
	}
	PlayerEnum players[50];
	len = 50;
	if (((len = m_pGame->ListCharacters(players, len)) == 0) || (!m_pGame->LogonCharater(data, m_guid) && !m_guid.IsEmpty()))
	{
		Log(_T("Enumerate characters or login character failed!"));
		return FALSE;
	}
	Log(_T("Logining character successfully"));
	m_nStatus = WORKING;
	return TRUE;
}

////////////////////////////////////////////////////////////////////
////
////////////////////////////////////////////////////////////////////
void CBot::OnLeave()
{
	if (m_pBotListener) m_pBotListener->OnLeave();
	m_nInGameSeconds = -1;
	CBotManager::instance.PostBotSchedule(this, CHARACTER, m_config.m_nGameRestTicks);
}
void CBot::OnGameClose(int code)
{
	m_nInGameSeconds = -1;
	if (m_pBotListener) m_pBotListener->OnClose();
	if (code != 0x4e21) //force close
	{
		//CBotManager::instance.PostBotSchedule(this, OPEN, m_config.m_nGameRestTicks);
	}
};
void CBot::OnPacket(OpcodeServer cmd, ByteBuffer &packet)
{
	if (m_pBotListener)
		m_pBotListener->OnPacket(cmd, packet);
	if (cmd == SMSG_AUTH_RESPONSE)
	{
		uint8 BillingPlanFlags, expansion;
		uint32 BillingTimeRemaining, BillingTimeRested, Time, TimeSecondsUntilPCKick;
		uint32 errcode;
		packet >> errcode;
		bool ok = packet.ReadBit();
		bool queued = packet.ReadBit();
		if (ok)
		{
			uint8 ActiveExpansionLevel, AccountExpansionLevel;
			uint32 VirtualRealmAddress, realms, AvailableClasses, Templates, AccountCurrency;
			packet >> VirtualRealmAddress >> realms >> BillingTimeRested;
			packet >> ActiveExpansionLevel >> AccountExpansionLevel;
			packet >> TimeSecondsUntilPCKick >> AvailableClasses >> Templates >> AccountCurrency;
			packet >> Time;
			//BillingTimeRemaining 8.3 is more complex
			m_strAccountInfo.Format(_T("%d"), BillingTimeRested);
			m_nLeftSeconds = BillingTimeRested * 60 + 60;
		}
		NotifyControlCenter(INDEX_ACCOUNTINFO, NULL);
	}
}


void CBot::EndGame(int restartseconds, LPCTSTR state)
{
	//if (m_pGame) //this disconnect action in the message thread, and another connecting thread may also call this function
					// and result into a CSocket::WaitForThreadExit broken!
					//make sure only 1 thread call disconnect!
	m_config.m_strState = state;
	m_nRestartSeconds = restartseconds;
	CBotManager::instance.PostBotAction(this, RESTART);
	//CBotManager::instance.PostBotSchedule(this, OPEN, restartseconds);
}
void CBot::RefreshRealm()
{
	CBotManager::instance.PostBotAction(this, REFRESH_REALM);
}
void CBot::CreateCharAndRun()
{
	CBotManager::instance.PostBotAction(this, CREATE_CHAR_AND_RUN);
}

void CBot::NotifyControlCenter(int nMsg, LPCTSTR lpszInfo)
{
	CBotManager::instance.PostMessage(this, nMsg);
}
