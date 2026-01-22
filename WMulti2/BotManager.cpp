#include "StdAfx.h"
#include "BotManager.h"
#include "WMulti.h"
#include "MainFrm.h"

CBotManager CBotManager::instance;

CBotManager::CBotManager(void) : m_systemLog(NULL)
{
	m_hBotView = NULL;
	m_nMaxIndex = 0;
}

CBotManager::~CBotManager(void)
{
	Unload();
}

void CBotManager::BuildBotName(CString &result, LPCTSTR file, LPCTSTR section)
{
	result.Format(_T("%s[%s]"), file, section);
}

BOOL CBotManager::ParseBotName(LPCTSTR lpszPathName, CString &file, CString &section, CString &operation)
{
	LPCTSTR lpszLast = _tcsrchr(lpszPathName, '[');
	if (lpszLast == NULL)
		return FALSE;
	file.Append(lpszPathName, lpszLast - lpszPathName);
	lpszPathName = lpszLast;
	lpszLast = _tcsrchr(lpszPathName, ']');
	if (!lpszLast)
		return FALSE;
	section.Append(lpszPathName + 1, lpszLast - lpszPathName - 1);
	lpszLast = _tcsrchr(lpszPathName, '.');
	if (!lpszLast)
		return FALSE;
	operation.Append(lpszLast + 1);
	return TRUE;
}

CBot *CBotManager::Find(LPCTSTR name)
{
	CString botName = name;
	CString file, section, operation;
	if (ParseBotName(name, file, section, operation))
		BuildBotName(botName, file, section);
	map<CString, CBot *>::iterator i = m_bots.find(botName);
	if (i != m_bots.end())
		return i->second;
	i = m_guildBots.find(botName);
	if (i != m_guildBots.end())
		return i->second;	
	return NULL;
}
CBot *CBotManager::FindByCharacter(LPCTSTR name)
{
	for (map<CString, CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i++)
	{
		if (i->second->m_config.m_strCharacter.Compare(name) == 0)
			return i->second;
	}
	for (map<CString, CBot *>::iterator i = m_guildBots.begin(); i != m_guildBots.end(); i++)
	{
		if (i->second->m_config.m_strCharacter.Compare(name) == 0)
			return i->second;
	}
	return NULL;
}
CBot *CBotManager::Find(const WoWGUID &guid)
{
	if (guid.IsEmpty())
		return NULL;
	for (map<CString, CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i++)
	{
		if (i->second->m_guid == guid)
			return i->second;
	}
	for (map<CString, CBot *>::iterator i = m_guildBots.begin(); i != m_guildBots.end(); i++)
	{
		if (i->second->m_guid == guid)
			return i->second;
	}
	return NULL;
}
void CBotManager::GetWowAccount(LPCTSTR bnet, list<LPCTSTR> &subaccounts, CString &tokenserial, CString &tokenrestore, CString &tokensecret, CString& loginticket)
{
	for (map<CString, CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i++)
	{
		if (i->second->m_config.m_strBNetAccount == bnet)
		{
			subaccounts.push_back(i->second->m_config.m_strWoWAccount);
			tokenserial = i->second->m_config.m_strTokenSerial;
			tokenrestore = i->second->m_config.m_strTokenRestore;
			tokensecret = i->second->m_config.m_strTokenSecretKey;
			loginticket = i->second->m_config.m_strLoginTicket;
		}
	}
	for (map<CString, CBot *>::iterator i = m_guildBots.begin(); i != m_guildBots.end(); i++)
	{
		if (i->second->m_config.m_strBNetAccount == bnet)
		{
			subaccounts.push_back(i->second->m_config.m_strWoWAccount);
			tokenserial = i->second->m_config.m_strTokenSerial;
			tokenrestore = i->second->m_config.m_strTokenRestore;
			tokensecret = i->second->m_config.m_strTokenSecretKey;
			loginticket = i->second->m_config.m_strLoginTicket;
		}
	}
	for (map<CString, CBot *>::iterator i = m_banBots.begin(); i != m_banBots.end(); i++)
	{
		if (i->second->m_config.m_strBNetAccount == bnet)
		{
			subaccounts.push_back(i->second->m_config.m_strWoWAccount);
			tokenserial = i->second->m_config.m_strTokenSerial;
			tokenrestore = i->second->m_config.m_strTokenRestore;
			tokensecret = i->second->m_config.m_strTokenSecretKey;
			loginticket = i->second->m_config.m_strLoginTicket;
		}
	}
}

CBot *CBotManager::New()
{
	CBot *pBot = new CBot();
	CString strSection;
	strSection.Format(_T("Initial-%d"), m_nMaxIndex ++);
	pBot->LoadConfig(NULL, strSection);
	return pBot;
}
CBot *CBotManager::Save(CBotConfig *config)
{
	CString strSection;
	strSection.Format(_T("Initial-%d"), m_nMaxIndex++);
	config->m_strIniFile = m_strIniFile;
	config->m_strSection = strSection;
	CConfig::instance.SaveBotConfig(*config);

	CBot *pBot = new CBot();
	pBot->LoadConfig(m_strIniFile, strSection);
	Add(pBot);
	return pBot;
}

void CBotManager::Add(CBot *pBot)
{
	CString name = pBot->ToString(FALSE);
	if (pBot->m_config.m_strSection[0] == _T('I'))
	{
		Delete(name);
		m_schedules[pBot] = BotSchedule(pBot, 0);
		m_bots[name] = pBot;
		/*name = _T("");
		pBot->ToString(name, FALSE);
		LPTSTR lpszName = new TCHAR[name.GetLength() + 1];
		_tcscpy(lpszName, name);
		::PostMessage(m_hBotView, WM_BOT_NEW, (WPARAM)lpszName, 0);*/
		::PostMessage(m_hBotView, WM_BOT_NEW, (WPARAM)pBot, 0);
	}
	else if (pBot->m_config.m_strSection[0] == _T('*'))
	{
		m_banBots[name] = pBot;
	}
	else if (_tcsncmp(_T("Guild-"), pBot->m_config.m_strSection, _tcslen(_T("Guild-"))) == 0)//guild
	{
		m_guildBots[name] = pBot;
		::PostMessage(m_hBotView, WM_BOT_NEW, (WPARAM)pBot, 0);
	}
	else if (_tcsncmp(_T("Group-Helper-"), pBot->m_config.m_strSection, _tcslen(_T("Group-Helper-"))) == 0)//helper
	{
		m_helperBots[name] = pBot;
		::PostMessage(m_hBotView, WM_BOT_NEW, (WPARAM)pBot, 0);
	}
}
void CBotManager::StartBot(LPCTSTR player, LPCTSTR realm)
{
	CBot *pbot = FindByCharacter(player);
	if (pbot)
		pbot->Start();
}

void CBotManager::RefreshView(CBot *pBot)
{
	/*CString name = _T("");
	pBot->ToString(name, FALSE);
	LPTSTR lpszName = new TCHAR[name.GetLength() + 1];
	_tcscpy(lpszName, name);
	::PostMessage(m_hBotView, WM_BOT_NEW, (WPARAM)lpszName, 0);*/
	::PostMessage(m_hBotView, WM_BOT_NEW, (WPARAM)pBot, 0);
}
void CBotManager::PostMessage(CBot *pBot, int column)
{
	if (m_hBotView)
	{
		/*CString name = _T("");
		pBot->ToString(name, FALSE);
		LPTSTR lpszName = new TCHAR[name.GetLength() + 1];
		_tcscpy(lpszName, name);
		::PostMessage(m_hBotView, WM_BOT_MESSAGE, (WPARAM)lpszName, column);*/
		::PostMessage(m_hBotView, WM_BOT_MESSAGE, (WPARAM)pBot, column);
	}
}
void CBotManager::PostBotAction(CBot *pBot, int nStatus)
{
	if (m_hBotView)
	{
		pBot->Log(_T("Post Bot Action:%d  BotView:%x bot:%s"), nStatus, m_hBotView, pBot->m_config.m_strCharacter);
		::PostMessage(m_hBotView, WM_BOT_DOACTION, (WPARAM)pBot, (LPARAM)nStatus);
	}
}
void CBotManager::PostBotSchedule(CBot *pBot, int nStatus, int seconds)
{
	if (m_hBotView)
	{
		//::PostMessage(m_hBotView, WM_BOT_SCHEDULE, (WPARAM)pBot, seconds);
		pBot->Log(_T("Post Bot Schedule:%d in second:%d"), nStatus, seconds);
		m_schedules[pBot] = BotSchedule(pBot, nStatus);
		::SetTimer(m_hBotView, (UINT_PTR)&m_schedules[pBot], seconds * 1000, NULL);
	}
}
void CBotManager::KillBotSchedule(CBot *pBot)
{
	if (m_hBotView)
	{
		//::PostMessage(m_hBotView, WM_BOT_SCHEDULE, (WPARAM)pBot, seconds);
		m_schedules[pBot] = BotSchedule(pBot, CBot::CLOSE);
		::KillTimer(m_hBotView, (UINT_PTR)&m_schedules[pBot]);
	}
}
int CBotManager::RequestGroupHelper(CBot *pBot, LPCTSTR name)
{
	////
	CBot *helper = NULL;
	for (map<CString, CBot *>::iterator i = m_helperBots.begin(); i != m_helperBots.end(); i++)
	{
		if (_tcscmp(i->second->m_config.m_strCharacter, name) == 0)
		{
			helper = i->second;
			break;
		}
	}
	if (helper == NULL)
	{
		CString text;
		text.Format(_T("Group Helper %s is not Set"), name);
		MessageBox(NULL, text, _T("Group Helper"), MB_OK);
		return 1;
	}
	m_cs.Lock();
	if (helper->m_nStatus != CBot::CLOSE)
	{
		m_cs.Unlock();
		return 2;
	}
	helper->m_nStatus = CBot::INUSE;
	helper->m_config.m_members.clear();
	helper->m_config.m_members = pBot->m_config.m_members;
	MemberInfo mi(pBot->m_config.m_strCharacter, pBot->m_config.m_strRealm);
	helper->m_config.m_members.push_front(mi);
	helper->SaveConfig(helper->m_config.m_strIniFile, CBot::CLOSE);
	m_cs.Unlock();
	helper->Start();

	return 0;
}

int CBotManager::RequestGuild(CBot *pBot)
{
	CString realm = pBot->m_config.m_strRealm;
	CBot *guild = NULL;
	for (map<CString, CBot *>::iterator i = m_guildBots.begin(); i != m_guildBots.end(); i++)
	{
		for (list<CString>::iterator j = i->second->m_config.m_strWorkingRealms.begin(); j != i->second->m_config.m_strWorkingRealms.end(); j++)
		{
			if (realm.Compare(*j) == 0)
			{
				guild = i->second;
				break;
			}
		}
		if (guild != NULL)
			break;
	}
	if (!guild)
		return 2;//not available
	//lock
	m_cs.Lock();
	if (guild->m_config.m_strRealm.GetLength() > 0 && realm != guild->m_config.m_strRealm)
	{
		m_cs.Unlock();
		return 1;
	}
	MemberInfo info;
	_tcscpy(info.character, pBot->m_config.m_strCharacter);
	info.guid = pBot->m_guid;
	_tcscpy(info.realm, realm);
	list<MemberInfo>::iterator i = guild->m_requestGuildInfo.begin();
	for (; i != guild->m_requestGuildInfo.end(); i++)
	{
		if (info.guid == i->guid)
			break;
	}
	if (i == guild->m_requestGuildInfo.end())
		guild->m_requestGuildInfo.push_back(info);

	if (guild->m_config.m_strRealm.GetLength() == 0)
	{
		guild->m_config.m_strRealm = realm;
		//guild->SaveConfig()
		guild->Start();
	}
	//unlock
	m_cs.Unlock();
	return true;
}
WoWGUID CBotManager::RequestCreateGuild(CBot *pBot)
{
	CString realm = pBot->m_config.m_strRealm;
	CBot *guild = NULL;
	for (map<CString, CBot *>::iterator i = m_guildBots.begin(); i != m_guildBots.end(); i++)
	{
		if (i->second->m_config.m_nRole == 1 && realm.Compare(i->second->m_config.m_strRealm) == 0)
		{
			if (i->second->m_config.m_lastWorkingChar[realm] != _T("Exhausted_Today"))
			{
				guild = i->second;
				break;
			}
		}
	}
	if (!guild)
		return FALSE;
	//lock
	m_cs.Lock();
	if (guild->m_requestGuildInfo.size() > 4)
	{
		//error;
	}
	MemberInfo info;
	_tcscpy(info.character, pBot->m_config.m_strCharacter);
	info.guid = pBot->m_guid;
	_tcscpy(info.realm, realm);
	list<MemberInfo>::iterator i = guild->m_requestGuildInfo.begin();
	for (; i != guild->m_requestGuildInfo.end(); i++)
	{
		if (info.guid == i->guid)
			break;
	}
	if (i == guild->m_requestGuildInfo.end())
		guild->m_requestGuildInfo.push_back(info);
	//unlock
	m_cs.Unlock();
	return guild->m_guid;
}
/*
	update bot section to *xxxx, and stop it.
*/
void CBotManager::AccountBanned(CBot *pbot)
{
	m_bots.erase(pbot->ToString(false));
	m_guildBots.erase(pbot->ToString(false));
	pbot->Stop();
	WritePrivateProfileSection(pbot->m_config.m_strSection, NULL, pbot->m_config.m_strIniFile);
	pbot->m_config.m_strSection = CString(_T("*")) + pbot->m_config.m_strSection;
	m_banBots[pbot->ToString(false)] = pbot;
	pbot->SaveConfig(pbot->m_config.m_strIniFile, CBot::CLOSE);
}


void CBotManager::Delete(LPCTSTR name)
{
	map<CString, CBot *>::iterator i = m_bots.find(name);
	if (i != m_bots.end())
	{
		m_schedules.erase(i->second);
		delete i->second;
		m_bots.erase(i);
	}
}
BOOL AFXAPI AfxFullPath(_Pre_notnull_ _Post_z_ LPTSTR lpszPathOut, LPCTSTR lpszFileIn);
void CBotManager::Load(LPCTSTR config)
{
	m_systemLog.Set(_T("./Log/System"), CConfig::instance.m_nLogLevel);
	TCHAR szPath[_MAX_PATH] = {0};	
	if (config && _tcslen(config) > 0)
	{
		AfxFullPath(szPath, config);
		config = szPath;
	}
	m_strIniFile = config;
	TCHAR sections[4096];
	DWORD nLen = GetPrivateProfileSectionNames(sections, sizeof(sections), config);
	TCHAR *pSection = sections;
	TCHAR *pEnd = sections + nLen;
	while (pSection < pEnd)
	{
		if (_tcsncmp(_T("Initial-"), pSection, _tcslen(_T("Initial-"))) == 0
			|| _tcsncmp(_T("*Initial-"), pSection, _tcslen(_T("*Initial-"))) == 0
			|| _tcsncmp(_T("Guild-"), pSection, _tcslen(_T("Guild-"))) == 0
			|| _tcsncmp(_T("Group-Helper-"), pSection, _tcslen(_T("Group-Helper-"))) == 0)
		{
			CBot *pBot = new CBot();
			if (!pBot->LoadConfig(config, pSection))
				delete pBot;
			else
			{
				Add(pBot);
				if (pSection[0] == _T('I') || (pSection[0] == _T('G') && pSection[1] == _T('u') && (pBot->m_config.m_nRole == 1 || pBot->m_config.m_nRole == 2)))
				{
					if (pBot->m_config.m_strState.GetLength() == 0)
						pBot->Start();
				}
			}
			if (pSection[0] == _T('I'))
				pSection += _tcslen(_T("Initial-"));
			else if(pSection[0] == _T('*'))
				pSection += _tcslen(_T("*Initial-"));
			else if (pSection[0] == _T('G'))
			{
				if (pSection[1] == _T('u'))
					pSection += _tcslen(_T("Guild-"));
				else if (pSection[1] == _T('r'))
					pSection += _tcslen(_T("Group-Helper-"));
			}
			int number = _tcstol(pSection, NULL, 10);
			if (number >= m_nMaxIndex)
				m_nMaxIndex = number + 1;
		}
		pSection += _tcslen(pSection) + 1;
	}
}
void CBotManager::Unload()
{
	StopAll();
	for (map<CString, CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i ++)
		delete i->second;
	for (map<CString, CBot *>::iterator i = m_banBots.begin(); i != m_banBots.end(); i++)
		delete i->second;
	for (map<CString, CBot *>::iterator i = m_guildBots.begin(); i != m_guildBots.end(); i++)
		delete i->second;
	m_schedules.clear();
	m_bots.clear();
	m_banBots.clear();
	m_guildBots.clear();
}
void CBotManager::StartAll()
{
	for (map<CString, CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i ++)
		i->second->Start();

}
void CBotManager::StopAll()
{
	for (map<CString, CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i ++)
		i->second->Stop();
}
void CBotManager::DisbandGroup(CGroup *group)
{
	for (list<CGroup>::iterator i = m_groups.begin(); i != m_groups.end(); i++)
	{
		if (group == &(*i))
		{
			for (list<CBot *>::iterator j = i->m_bots.begin(); j != i->m_bots.end(); j++)
			{
				(*j)->m_group = NULL;
			}
			m_groups.erase(i);
			break;
		}
	}
}
void CBotManager::RemoveFromGroup(CBot *pBot)
{
	if (pBot->m_group)
	{
		for (list<CBot *>::iterator j = pBot->m_group->m_bots.begin(); j != pBot->m_group->m_bots.end(); j++)
		{
			if (*j == pBot)
			{
				pBot->m_group->m_bots.erase(j);
				break;
			}
		}
	}
}

void CBotManager::ChangeLeader(CBot *pBot, LPCTSTR newLeader, UpdateView *updater)
{
	if (!pBot)
		return;
	CBotConfig *config = &pBot->m_config;
	if (config->m_leader == newLeader)
		return;
	if (config->m_leader.GetLength() > 0)
	{
		if (config->m_leader == config->m_strCharacter)
		{
			for (list<MemberInfo>::iterator i = config->m_members.begin(); i != config->m_members.end(); i++)
			{
				if (i->character != config->m_strCharacter)
				{
					CBot *bot = FindByCharacter(i->character);
					if (bot)
					{
						bot->m_config.m_leader.Empty();
						if (updater)
							updater->Update(&bot->m_config, _T("Leader"));
					}
				}
			}
			if (pBot->m_group)
				DisbandGroup(pBot->m_group);
		}
		else //remove from the old group
		{
			CBot *leader = FindByCharacter(config->m_leader);
			if (leader)
			{
				for (list<MemberInfo>::iterator i = leader->m_config.m_members.begin(); i != leader->m_config.m_members.end(); i++)
				{
					if (i->character == config->m_strCharacter)
					{
						leader->m_config.m_members.erase(i);
						break;
					}
				}
			}
			RemoveFromGroup(pBot);
		}
	}
	//now add to new group
	CBot *leader = FindByCharacter(newLeader);
	if (leader)
	{
		if (config->m_strCharacter != newLeader)
		{
			if (leader->m_config.m_members.size() >= 4)
			{
				MessageBox(NULL, _T("members size is over 4"), _T("Too many group members"), MB_OK);
				return;
			}
			MemberInfo info;
			_tcscpy(info.character, config->m_strCharacter);
			_tcscpy(info.realm, config->m_strRealm);
			leader->m_config.m_members.push_back(info);
		}
		if (leader->m_group && leader->m_group->m_bots.size() >= 5)
		{
			MessageBox(NULL, _T("group size is over 5"), _T("Too many group members"), MB_OK);
			leader->m_config.m_members.pop_back();
			return;
		}
		if (!leader->m_group)
		{
			leader->m_group = CreateGroup();
			leader->m_group->Add(leader);
		}
		if (config->m_strCharacter != newLeader)
		{
			leader->m_group->Add(pBot);
			pBot->m_group = leader->m_group;
			pBot->m_config.m_groupHelper = leader->m_config.m_groupHelper;
			pBot->m_config.m_strModule = leader->m_config.m_strModule;
			pBot->m_config.m_strParam = leader->m_config.m_strParam;
			pBot->m_config.m_strState = leader->m_config.m_strState;
			if (updater)
			{
				updater->Update(&pBot->m_config, _T("Helper"));
				updater->Update(&pBot->m_config, _T("Module"));
				updater->Update(&pBot->m_config, _T("Param"));
				updater->Update(&pBot->m_config, _T("State"));
			}
		}
		config->m_leader = newLeader;
	}
	else 
	{
		if (_tcslen(newLeader) > 0)
			MessageBox(NULL, _T("Not found the group leader"), _T("Input invalid"), MB_OK);
		//reset leader
		config->m_leader = newLeader;
		config->m_members.clear();
		pBot->m_group = NULL;
	}
}

void CBotManager::ChangeHelper(CBot *pBot, LPCTSTR newHelper, UpdateView *updater)
{
	if (pBot == NULL)
		return;
	CBot *leader = FindByCharacter(pBot->m_config.m_leader);
	if (!leader)
		return;
	CBot *helper = NULL;
	if (newHelper && newHelper[0])
	{
		for (map<CString, CBot *>::iterator i = m_helperBots.begin(); i != m_helperBots.end(); i++)
		{
			if (_tcscmp(i->second->m_config.m_strCharacter, newHelper) == 0)
			{
				helper = i->second;
				break;
			}
		}
		if (!helper)
		{
			CString text;
			text.Format(_T("Group Helper %s is not Set"), newHelper);
			MessageBox(NULL, text, _T("group help"), MB_OK);
			return;
		}
	}
	if (!pBot->m_group)
		return;
	for (list<CBot *>::iterator j = pBot->m_group->m_bots.begin(); j != pBot->m_group->m_bots.end(); j++)
	{
		(*j)->m_config.m_groupHelper = newHelper;
		if (updater)
			updater->Update(&(*j)->m_config, _T("Helper"));
	}
}

void CBotManager::ChangeModule(CBot *pBot, LPCTSTR newModule, UpdateView *updater)
{
	if (pBot == NULL)
		return;
	CBot *leader = FindByCharacter(pBot->m_config.m_leader);
	if (leader && pBot->m_group)
	{
		for (list<CBot*>::iterator j = pBot->m_group->m_bots.begin(); j != pBot->m_group->m_bots.end(); j++)
		{
			(*j)->m_config.m_strModule = newModule;
			if (updater)
				updater->Update(&(*j)->m_config, _T("Module"));
		}
	}
	else
		pBot->m_config.m_strModule = newModule;
}
void CBotManager::ChangeParam(CBot *pBot, LPCTSTR newParam, UpdateView *updater)
{
	if (pBot == NULL)
		return;
	CBot *leader = FindByCharacter(pBot->m_config.m_leader);
	if (leader && pBot->m_group)
	{
		for (list<CBot*>::iterator j = pBot->m_group->m_bots.begin(); j != pBot->m_group->m_bots.end(); j++)
		{
			(*j)->m_config.m_strParam = newParam;
			if (updater)
				updater->Update(&(*j)->m_config, _T("Param"));
		}
	}
	else
		pBot->m_config.m_strParam = newParam;
}
void CBotManager::ChangeState(CBot* pBot, LPCTSTR newState, UpdateView* updater)
{
	if (pBot == NULL)
		return;
	CBot* leader = FindByCharacter(pBot->m_config.m_leader);
	if (leader && pBot->m_group)
	{
		for (list<CBot*>::iterator j = pBot->m_group->m_bots.begin(); j != pBot->m_group->m_bots.end(); j++)
		{
			(*j)->m_config.m_strState = newState;
			if (updater)
				updater->Update(&(*j)->m_config, _T("State"));
		}
	}
	else
		pBot->m_config.m_strState = newState;
}