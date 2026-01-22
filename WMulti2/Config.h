#pragma once

#include <map>
#include <list>
#include "BotConfig.h"

using namespace std;

class CDialConfig
{
public:
	CDialConfig() : m_strLibrary("BNRedial.dll") {};
	virtual ~CDialConfig() {};
	CString m_strLibrary;
	CString m_strParameter;
};

typedef struct RealmType
{
	RealmType(int index, LPCTSTR realm)
	{
		this->index = index;
		this->realm = realm;
	};
	int index;
	CString realm;
} RealmType;

class CConfig  
{
public:
	virtual ~CConfig();

	void Copy(CBotConfig &config);
	void Load();
	void Save() {ToIniFile();};
	void LoadDial();
	void LoadRealmName();
	static void GetBotsMap(map<CString, WORD> &bots);
	static void GetBotsList(list<CString> &bots);
	void SaveDial(LPCTSTR strProtocal, LPCTSTR strLibrary, LPCTSTR strParameter);
	BOOL LoadBotConfig(CBotConfig &config);
	void SaveBotConfig(CBotConfig &config);

	void ParseMultiParam(LPCTSTR strParam, list<CString> &params);

	CDialConfig *FindDialConfig(LPCTSTR strProtocal);

	map<CString, list<RealmType>> m_realmnames;

	CString m_strLastAccount;
	CString m_strLastPassword;
	CString m_strLastRealm;

	CString m_strAppPath;
	CString m_strGateway;

	CString m_strProgram;
	CString m_strPlatform;
	CString m_strPlatformType;
	CString m_strLocale;
	CString m_strVersionString;
	DWORD m_nVersionDataBuild;
	DWORD m_nAppVersionBuild;
	DWORD m_nAppVersionMajor;
	DWORD m_nAppVersionMinor;
	DWORD m_nAppVersionRevision;
	CString m_strOsArch;
	CString m_strOsVersion;
	CString m_strOsBuildVariant;
	CString m_strTimeZone;

	DWORD m_nLogLevel;

	CString m_strNetProvider;
	list<CString> m_availableNetProviders;

	DWORD m_nRedialWaitMinutes;
	DWORD m_nWaitToRedial;
	BOOL m_bWardenCacheStrategy;

	BOOL m_bShowNextTime;
	BOOL m_bMinAtStart;
	BOOL	m_bHideAtStart;
	BOOL	m_bHideTrayIcon;
	UINT	m_nRedialMinutesAfterIPBlock;

	map<CString, CString> m_wardenMemPatch;
	map<CString, CDialConfig> m_dials;

	CString m_strClientDll;
	CString m_strClientParameter;

	static CConfig instance;

private:
	CConfig();

	void ToIniFile();
};
