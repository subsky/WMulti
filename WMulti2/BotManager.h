#pragma once

#include "Bot.h"
#include "Group.h"
#include <map>
#include "BotView.h"
#include <afxmt.h>

class UpdateView
{
public:
	virtual void Update(CBotConfig *config, LPCTSTR tag) = 0;
};
class CBotManager
{
public:
	static CBotManager instance;


	static void BuildBotName(CString &result, LPCTSTR file, LPCTSTR section);
	static BOOL ParseBotName(LPCTSTR lpszPathName, CString &file, CString &section, CString &operation);

	CBot *Find(LPCTSTR name);
	CBot *FindByCharacter(LPCTSTR name);
	CBot *Find(const WoWGUID &guid);
	void Add(CBot *pBot);
	CBot *New();
	CBot *Save(CBotConfig *config);
	void Delete(LPCTSTR name);
	void StartBot(LPCTSTR player, LPCTSTR realm);
	void RefreshView(CBot *pBot);
	void PostMessage(CBot *pBot, int column);
	void PostBotAction(CBot *pBot, int nStatus);
	void PostBotSchedule(CBot *pBot, int nStatus, int seconds);
	void KillBotSchedule(CBot *pBot);

	int RequestGroupHelper(CBot *pBot, LPCTSTR name);
	int RequestGuild(CBot *pBot);
	WoWGUID RequestCreateGuild(CBot *pBot);

	void Load(LPCTSTR config);
	void Unload();

	int Count() {return m_bots.size();};
	void GetWowAccount(LPCTSTR bnet, list<LPCTSTR> &subaccounts, CString &tokenserial, CString &tokenrestore, CString &tokensecret, CString& loginticket);


	void AccountBanned(CBot *pbot);

	CGroup *CreateGroup()
	{
		m_groups.push_back(CGroup());
		return &(*m_groups.rbegin());
	};
	void DisbandGroup(CGroup *group);
	void RemoveFromGroup(CBot *pBot);
	void ChangeLeader(CBot *pBot, LPCTSTR newLeader, UpdateView *updater);
	void ChangeHelper(CBot *pBot, LPCTSTR newHelper, UpdateView *updater);
	void ChangeModule(CBot *pBot, LPCTSTR newHelper, UpdateView *updater);
	void ChangeParam(CBot *pBot, LPCTSTR newHelper, UpdateView *updater);
	void ChangeState(CBot *pBot, LPCTSTR newHelper, UpdateView *updater);

	void StartAll();
	void StopAll();

	virtual ~CBotManager(void);

	CLog *GetSystemLog()
	{
		return &m_systemLog;
	};

	HWND m_hBotView;
	CCriticalSection m_cs;

private:
	HANDLE m_hThread;
	int m_nMaxIndex;

	CLog m_systemLog;
	CString m_strIniFile;

	map<CString, CBot *> m_bots;
	map<CString, CBot *> m_banBots;
	map<CString, CBot *> m_guildBots;
	map<CString, CBot *> m_helperBots;
	list<CGroup> m_groups;
	map<CBot *, BotSchedule> m_schedules;
	CBotManager(void);

	friend class CBotManageView;
	friend class CBotManagerFrame;

};
