#include "stdafx.h"
#include "Config.h"
#include <list>
#include "resource.h"
#include "BotConfig.h"
using namespace std;

int CBotConfig::PropertyNames[18] = 
{IDS_APPPATH, IDS_GATEWAY, IDS_LOCALE, IDS_PROGRAM, IDS_PLATFORM, IDS_PLATFORMTYPE, IDS_VERSIONSTRING, IDS_VERSIONDATABUILD, 
IDS_APPVERSIONBUILD, IDS_APPVERSIONMAJOR, IDS_APPVERSIONMINOR, IDS_APPVERSIONREVISION, IDS_OSARCH, IDS_OSVERSION, IDS_OSBUILDVARIANT, IDS_TIMEZONE,
IDS_ACCOUNT, IDS_PASSWORD};
CBotConfig::GetProperty CBotConfig::GetProperties[18] =
{&CBotConfig::GetAppPath, &CBotConfig::GetGateway, &CBotConfig::GetLocale, &CBotConfig::GetProgram, &CBotConfig::GetPlatform, &CBotConfig::GetPlatformType, &CBotConfig::GetVersionString, &CBotConfig::GetVersionDataBuild, 
	&CBotConfig::GetAppVersionBuild, &CBotConfig::GetAppVersionMajor, &CBotConfig::GetAppVersionMinor, &CBotConfig::GetAppVersionRevision, &CBotConfig::GetOsArch, &CBotConfig::GetOsVersion, &CBotConfig::GetOsBuildVariant, &CBotConfig::GetTimeZone,
		&CBotConfig::GetBNetAccount, &CBotConfig::GetPassword};
CBotConfig::SetProperty CBotConfig::SetProperties[18] =
{&CBotConfig::SetAppPath, &CBotConfig::SetGateway, &CBotConfig::SetLocale, &CBotConfig::SetProgram, &CBotConfig::SetPlatform, &CBotConfig::SetPlatformType, &CBotConfig::SetVersionString, &CBotConfig::SetVersionDataBuild, 
	&CBotConfig::SetAppVersionBuild, &CBotConfig::SetAppVersionMajor, &CBotConfig::SetAppVersionMinor, &CBotConfig::SetAppVersionRevision, &CBotConfig::SetOsArch, &CBotConfig::SetOsVersion, &CBotConfig::SetOsBuildVariant, &CBotConfig::SetTimeZone,
		&CBotConfig::SetBNetAccount, &CBotConfig::SetPassword};


CConfig CConfig::instance;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CConfig::CConfig()
{
}

CConfig::~CConfig()
{
	ToIniFile();
}

void CConfig::Copy(CBotConfig &config)
{
	m_strAppPath = config.m_strAppPath;
	m_strGateway = config.m_strGateway;
	m_strProgram = config.m_strProgram;
	m_strPlatform = config.m_strPlatform;
	m_strPlatformType = config.m_strPlatformType;
	m_strLocale = config.m_strLocale;
	m_strVersionString = config.m_strVersionString;
	m_nVersionDataBuild = config.m_nVersionDataBuild;
	m_nAppVersionBuild = config.m_nAppVersionBuild;
	m_nAppVersionMajor = config.m_nAppVersionMajor;
	m_nAppVersionMinor = config.m_nAppVersionMinor;
	m_nAppVersionRevision = config.m_nAppVersionRevision;
	m_strOsArch = config.m_strOsArch;
	m_strOsVersion = config.m_strOsVersion;
	m_strOsBuildVariant = config.m_strOsBuildVariant;
	m_strTimeZone = config.m_strTimeZone;


	m_strNetProvider = config.m_strNetProvider;
	m_strClientDll = config.m_strClientDll;
	m_strClientParameter = config.m_strClientParameter;
}

void CBotConfig::Copy(CConfig &config)
{
	m_strAppPath = config.m_strAppPath;
	m_strGateway = config.m_strGateway;
	m_strProgram = config.m_strProgram;
	m_strPlatform = config.m_strPlatform;
	m_strPlatformType = config.m_strPlatformType;
	m_strLocale = config.m_strLocale;
	m_strVersionString = config.m_strVersionString;
	m_nVersionDataBuild = config.m_nVersionDataBuild;
	m_nAppVersionBuild = config.m_nAppVersionBuild;
	m_nAppVersionMajor = config.m_nAppVersionMajor;
	m_nAppVersionMinor = config.m_nAppVersionMinor;
	m_nAppVersionRevision = config.m_nAppVersionRevision;
	m_strOsArch = config.m_strOsArch;
	m_strOsVersion = config.m_strOsVersion;
	m_strOsBuildVariant = config.m_strOsBuildVariant;
	m_strTimeZone = config.m_strTimeZone;

	m_strNetProvider = config.m_strNetProvider;
	m_strClientDll = config.m_strClientDll;
	m_strClientParameter = config.m_strClientParameter;
}

void CConfig::Load()
{
	LoadDial();
	LoadRealmName();

	HKEY hKey = NULL;
	TCHAR buf[512];
	LONG nLength = sizeof(buf);
	
	CString strRegPath = _T("Software\\Blizzard Entertainment\\World of Warcraft\\");

	CString strSection = _T("Initial");
	CString strIniFile((LPCTSTR)IDS_DEFAULT_CONFIG);

	CString strInstallPath = _T("InstallPath");
	CString strProtocal = _T("Network provider");
	CString strGateway = _T("Gateway");

	CString strProgram = _T("Program");
	CString strPlatform = _T("Platform");
	CString strPlatformType = _T("Platform Type");
	CString strLocale = _T("Locale");
	CString strVersionString = _T("Version String");
	CString strVersionDataBuild = _T("Version Data Build");
	CString strAppVersionBuild = _T("App Version Build");
	CString strAppVersionMajor = _T("App Version Major");
	CString strAppVersionMinor = _T("App Version Minor");
	CString strAppVersionRevision = _T("App Version Revision");
	CString strOsArch = _T("Os Arch");
	CString strOsVersion = _T("Os Version");
	CString strOsBuildVariant = _T("Os Build Variant");
	CString strTimeZone = _T("Time Zone");

	CString strAvailableProviders = _T("Available Network providers");

	CString strRedialWaitMinutes = _T("Redial Wait Minutes");
	CString strWaitToRedial = _T("Wait To Redial");
	CString strWardenCacheStrategy = _T("Warden Cache Strategy");

	CString strShowNextTime = _T("Show Next Time?");
	CString strMinimizeOnStart = _T("Minimize On Start?");
	CString strHideAtStart = _T("Hide At Start");
	CString strHideTrayIcon = _T("Hide Tray Icon");

	CString strRedialMinutesAfterIPBlock = _T("Redial Minutes After IP Block");

	CString strClientDll = _T("Client Dll");
	CString strClientParameter = _T("Client Parameter");

	CString strLogLevel = _T("Log Level");

	CString strLastAccount = _T("Last Account");
	CString strLastPassword = _T("Last Password");

	CString strWardenMemPatch = _T("Warden Mem Patch");

	DWORD nType;
	if (RegOpenKey(HKEY_LOCAL_MACHINE, strRegPath, &hKey) == ERROR_SUCCESS) 
	{
		nLength = sizeof(buf);
		if (RegQueryValueEx(hKey, strInstallPath, NULL, &nType, (PUCHAR)buf, (PULONG)&nLength) == ERROR_SUCCESS)
			m_strAppPath = buf;

		RegCloseKey(hKey);
	}

	if (GetPrivateProfileString(strSection, strInstallPath, NULL, buf, sizeof(buf), strIniFile))
		m_strAppPath = buf;

	m_strGateway = _T("cn.actual.battle.net");
	if (GetPrivateProfileString(strSection, strGateway, NULL, buf, sizeof(buf), strIniFile))
		m_strGateway = buf;

	m_strProgram = _T("WoW");
	if (GetPrivateProfileString(strSection, strProgram, NULL, buf, sizeof(buf), strIniFile))
		m_strProgram = buf;
	m_strPlatform = _T("Wn64");
	if (GetPrivateProfileString(strSection, strPlatform, NULL, buf, sizeof(buf), strIniFile))
		m_strPlatform = buf;
	m_strPlatformType = _T("Win");
	if (GetPrivateProfileString(strSection, strPlatformType, NULL, buf, sizeof(buf), strIniFile))
		m_strPlatformType = buf;
	m_strLocale = _T("enUS");
	if (GetPrivateProfileString(strSection, strLocale, NULL, buf, sizeof(buf), strIniFile))
		m_strLocale = buf;
	m_strVersionString = _T("Battle.net Game Service SDK v1.19.2 \"80fffb69dd\"/28 (Jul 14 2020 17:12:09)");
	if (GetPrivateProfileString(strSection, strVersionString, NULL, buf, sizeof(buf), strIniFile))
		m_strVersionString = buf;

	m_nVersionDataBuild = 34911;
	if (GetPrivateProfileString(strSection, strVersionDataBuild, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nVersionDataBuild = value;
	}
	m_nAppVersionBuild = 35186;
	if (GetPrivateProfileString(strSection, strAppVersionBuild, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nAppVersionBuild = value;
	}
	m_nAppVersionMajor = 1;
	if (GetPrivateProfileString(strSection, strAppVersionMajor, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nAppVersionMajor = value;
	}
	m_nAppVersionMinor = 13;
	if (GetPrivateProfileString(strSection, strAppVersionMinor, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nAppVersionMinor = value;
	}
	m_nAppVersionRevision = 5;
	if (GetPrivateProfileString(strSection, strAppVersionRevision, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nAppVersionRevision = value;
	}
	m_strOsArch = _T("x64");
	if (GetPrivateProfileString(strSection, strOsArch, NULL, buf, sizeof(buf), strIniFile))
		m_strOsArch = buf;
	m_strOsVersion = _T("10.0.0.18363");
	if (GetPrivateProfileString(strSection, strOsVersion, NULL, buf, sizeof(buf), strIniFile))
		m_strOsVersion = buf;
	m_strOsBuildVariant = _T("win32-x86_64-vc141-release");
	if (GetPrivateProfileString(strSection, strOsBuildVariant, NULL, buf, sizeof(buf), strIniFile))
		m_strOsBuildVariant = buf;
	m_strTimeZone = _T("Etc/UTC");
	if (GetPrivateProfileString(strSection, strTimeZone, NULL, buf, sizeof(buf), strIniFile))
		m_strTimeZone = buf;

	if (GetPrivateProfileString(strSection, strProtocal, NULL, buf, sizeof(buf), strIniFile))
		m_strNetProvider = buf;
	if (GetPrivateProfileString(strSection, strAvailableProviders, NULL, buf, sizeof(buf), strIniFile))
	{
		LPTSTR providers = buf;
		LPCTSTR strProviders = providers;
		while (providers[0])
		{
			LPTSTR next = 0;
			if (providers[0] != _T(','))
				providers++;
			else
			{
				providers[0] = 0;
				providers++;
				m_availableNetProviders.push_back(CString(strProviders));
				strProviders = providers;
			}
		}
		if (strProviders[0])
			m_availableNetProviders.push_back(CString(strProviders));
	}

	if (GetPrivateProfileString(strSection, strRedialWaitMinutes, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nRedialWaitMinutes = value;
	}
	if (GetPrivateProfileString(strSection, strWaitToRedial, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nWaitToRedial = value;
	}
	if (GetPrivateProfileString(strSection, strWardenCacheStrategy, NULL, buf, sizeof(buf), strIniFile))
		m_bWardenCacheStrategy = (_tcsicmp(buf, _T("true")) == 0 || _tcscmp(buf, _T("1")) == 0);
	if (GetPrivateProfileString(strSection, strShowNextTime, NULL, buf, sizeof(buf), strIniFile))
		m_bShowNextTime = (_tcsicmp(buf, _T("true")) == 0 || _tcscmp(buf, _T("1")) == 0);
	if (GetPrivateProfileString(strSection, strMinimizeOnStart, NULL, buf, sizeof(buf), strIniFile))
		m_bMinAtStart = (_tcsicmp(buf, _T("true")) == 0 || _tcscmp(buf, _T("1")) == 0);
	if (GetPrivateProfileString(strSection, strHideAtStart, NULL, buf, sizeof(buf), strIniFile))
		m_bHideAtStart = (_tcsicmp(buf, _T("true")) == 0 || _tcscmp(buf, _T("1")) == 0);
	if (GetPrivateProfileString(strSection, strHideTrayIcon, NULL, buf, sizeof(buf), strIniFile))
		m_bHideTrayIcon = (_tcsicmp(buf, _T("true")) == 0 || _tcscmp(buf, _T("1")) == 0);

	if (GetPrivateProfileString(strSection, strClientDll, NULL, buf, sizeof(buf), strIniFile))
		m_strClientDll = buf;
	if (GetPrivateProfileString(strSection, strClientParameter, NULL, buf, sizeof(buf), strIniFile))
		m_strClientParameter = buf;

	m_nRedialMinutesAfterIPBlock = 1;
	if (GetPrivateProfileString(strSection, strRedialMinutesAfterIPBlock, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nRedialMinutesAfterIPBlock = value;
	}

	m_nLogLevel = 5;
	if (GetPrivateProfileString(strSection, strLogLevel, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			m_nLogLevel = value;
	}

	if (GetPrivateProfileString(strSection, strLastAccount, NULL, buf, sizeof(buf), strIniFile))
		m_strLastAccount = buf;
	if (GetPrivateProfileString(strSection, strLastPassword, NULL, buf, sizeof(buf), strIniFile))
		m_strLastPassword = buf;

	TCHAR data[256] = { 0 };
	GetPrivateProfileSection(strWardenMemPatch, data, sizeof(data), strIniFile);
	PTCHAR strstart = data;
	PTCHAR strend = data;
	PTCHAR strkey = data;
	while (strstart[0])
	{
		while (strend[0] && strend[0] != _T('='))
			strend++;
		strend[0] = 0;
		strkey = strstart;
		strstart = ++strend;
		while (strend[0] && strend[0] != _T('\n'))
			strend++;
		strend[0] = 0;
		m_wardenMemPatch[CString(strkey)] = CString(strstart);
		strstart = ++strend;
	}

}

void CConfig::ToIniFile()
{
	CString strSection = _T("Initial");
	CString strIniFile((LPCTSTR)IDS_DEFAULT_CONFIG);
	CreateDirectory(_T("Conf"), NULL);

	CString strInstallPath = _T("InstallPath");
	CString strGateway = _T("Gateway");

	CString strProgram = _T("Program");
	CString strPlatform = _T("Platform");
	CString strPlatformType = _T("Platform Type");
	CString strLocale = _T("Locale");
	CString strVersionString = _T("Version String");
	CString strVersionDataBuild = _T("Version Data Build");
	CString strAppVersionBuild = _T("App Version Build");
	CString strAppVersionMajor = _T("App Version Major");
	CString strAppVersionMinor = _T("App Version Minor");
	CString strAppVersionRevision = _T("App Version Revision");
	CString strOsArch = _T("Os Arch");
	CString strOsVersion = _T("Os Version");
	CString strOsBuildVariant = _T("Os Build Variant");
	CString strTimeZone = _T("Time Zone");

	CString strProtocal = _T("Network provider");
	CString strAvailableProviders = _T("Available Network providers");

	CString strRedialWaitMinutes = _T("Redial Wait Minutes");
	CString strWaitToRedial = _T("Wait To Redial");
	CString strWardenCacheStrategy = _T("Warden Cache Strategy");

	CString strShowNextTime = _T("Show Next Time?");
	CString strMinimizeOnStart = _T("Minimize On Start?");
	CString strHideAtStart = _T("Hide At Start");
	CString strHideTrayIcon = _T("Hide Tray Icon");

	CString strRedialMinutesAfterIPBlock = _T("Redial Minutes After IP Block");

	CString strClientDll = _T("Client Dll");
	CString strClientParameter = _T("Client Parameter");

	CString strLastAccount = _T("Last Account");
	CString strLastPassword = _T("Last Password");

	WritePrivateProfileString(strSection, strInstallPath, m_strAppPath, strIniFile);
	WritePrivateProfileString(strSection, strGateway, m_strGateway, strIniFile);

	WritePrivateProfileString(strSection, strProgram, m_strProgram, strIniFile);
	WritePrivateProfileString(strSection, strPlatform, m_strPlatform, strIniFile);
	WritePrivateProfileString(strSection, strPlatformType, m_strPlatformType, strIniFile);
	WritePrivateProfileString(strSection, strLocale, m_strLocale, strIniFile);
	WritePrivateProfileString(strSection, strVersionString, m_strVersionString, strIniFile);
	TCHAR number[16];
	WritePrivateProfileString(strSection, strVersionDataBuild, _ltot(m_nVersionDataBuild, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strAppVersionBuild, _ltot(m_nAppVersionBuild, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strAppVersionMajor, _ltot(m_nAppVersionMajor, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strAppVersionMinor, _ltot(m_nAppVersionMinor, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strAppVersionRevision, _ltot(m_nAppVersionRevision, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strOsArch, m_strOsArch, strIniFile);
	WritePrivateProfileString(strSection, strOsVersion, m_strOsVersion, strIniFile);
	WritePrivateProfileString(strSection, strOsBuildVariant, m_strOsBuildVariant, strIniFile);
	WritePrivateProfileString(strSection, strTimeZone, m_strTimeZone, strIniFile);

	WritePrivateProfileString(strSection, strProtocal, m_strNetProvider, strIniFile);
	CString strProviders;
	if (m_availableNetProviders.size() > 0)
	{
		for (list<CString>::iterator i = m_availableNetProviders.begin(); i != m_availableNetProviders.end(); i++)
		{
			if (strProviders.GetLength() > 0)
				strProviders += ',';
			strProviders += *i;
		}
	}
	if (strProviders.GetLength() > 0)
		WritePrivateProfileString(strSection, strAvailableProviders, strProviders, strIniFile);

	WritePrivateProfileString(strSection, strRedialWaitMinutes, _ltot(m_nRedialWaitMinutes, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strWaitToRedial, _ltot(m_nWaitToRedial, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strWardenCacheStrategy, m_bWardenCacheStrategy ? _T("true") : _T("false"), strIniFile);
	WritePrivateProfileString(strSection, strShowNextTime, m_bShowNextTime ? _T("true") : _T("false"), strIniFile);
	WritePrivateProfileString(strSection, strMinimizeOnStart, m_bMinAtStart ? _T("true") : _T("false"), strIniFile);
	WritePrivateProfileString(strSection, strHideAtStart, m_bHideAtStart ? _T("true") : _T("false"), strIniFile);
	WritePrivateProfileString(strSection, strHideTrayIcon, m_bHideTrayIcon ? _T("true") : _T("false"), strIniFile);
	WritePrivateProfileString(strSection, strRedialMinutesAfterIPBlock, _ltot(m_nRedialMinutesAfterIPBlock, number, 10), strIniFile);
	WritePrivateProfileString(strSection, strClientDll, m_strClientDll, strIniFile);
	WritePrivateProfileString(strSection, strClientParameter, m_strClientParameter, strIniFile);
	WritePrivateProfileString(strSection, strLastAccount, m_strLastAccount, strIniFile);
	WritePrivateProfileString(strSection, strLastPassword, m_strLastPassword, strIniFile);
}

MemberInfo GetMemberInfo(LPCTSTR strMember)
{
	int index = 0;
	TCHAR c = 0;
	bool bname = true;
	MemberInfo cm;
	int i = 0;
	while (c = strMember[index++])
	{
		if (c == _T('@'))
		{
			bname = false;
			i = 0;
			continue;
		}
		if (bname)
		{
			cm.character[i++] = c;
			cm.character[i] = 0;
		}
		else
		{
			cm.realm[i++] = c;
			cm.realm[i] = 0;
		}
	}
	return cm;
}
BOOL CConfig::LoadBotConfig(CBotConfig &config)
{
	TCHAR buf[4096];
	CString strIniFile = config.m_strIniFile;// = _T(".\\Conf\\WoWMulti.ini");
	//CString strSection;
	//strSection.Format("%s-%d", "Initial", index);
	CString strInstallPath = _T("InstallPath");
	CString strGateway = _T("Gateway");

	CString strProgram = _T("Program");
	CString strPlatform = _T("Platform");
	CString strPlatformType = _T("Platform Type");
	CString strLocale = _T("Locale");
	CString strVersionString = _T("Version String");
	CString strVersionDataBuild = _T("Version Data Build");
	CString strAppVersionBuild = _T("App Version Build");
	CString strAppVersionMajor = _T("App Version Major");
	CString strAppVersionMinor = _T("App Version Minor");
	CString strAppVersionRevision = _T("App Version Revision");
	CString strOsArch = _T("Os Arch");
	CString strOsVersion = _T("Os Version");
	CString strOsBuildVariant = _T("Os Build Variant");
	CString strTimeZone = _T("Time Zone");


	CString strProtocal = _T("Network provider");

	CString strBNetAccount = _T("Battle Net Account");
	CString strPassword = _T("Password");
	CString strWoWAccount = _T("WoW Account");
	CString strRealm = _T("Realm");
	CString strCharacter = _T("Character");
	CString strTokenSerial = _T("Token Serial");
	CString strTokenRestore = _T("Token Restore");
	CString strTokenSecretKey = _T("Token Secret Key");
	CString strLoginTicket = _T("Login Ticket");

	CString strSocks = _T("Socks");
	CString strClientDll = _T("Client Dll");
	CString strClientParameter = _T("Client Parameter");

	CString strStartTime = _T("Start Time");
	CString strEndTime = _T("End Time");

	CString strLogLevel = _T("Log Level");

	CString strGameRestTicks = _T("Game Rest Ticks");
	CString strGroupLeader = _T("GroupLeader");
	CString strGroupHelper = _T("GroupHelper");
	CString strGroupMember = _T("GroupMember");

	CString strWorkingRealm = _T("WorkingRealm");
	CString strRole = _T("Role");
	CString strRace = _T("Race");
	CString strClassSpec = _T("Class Spec");
	CString strLevel = _T("Level");
	CString strState = _T("State");
	CString strModule = _T("Module");
	CString strParam = _T("Param");

	
	int len = GetPrivateProfileString(config.m_strSection, NULL, NULL, buf, sizeof(buf), strIniFile);
	config.m_TotalConfigs.clear();
	TCHAR *pBuf = buf;
	TCHAR *pEnd = buf + len;
	CString key;
	while (pBuf < pEnd)
	{
		if (*pBuf == 0)
		{
			TCHAR value[4096] = { 0 };
			GetPrivateProfileString(config.m_strSection, key, NULL, value, sizeof(value), strIniFile);
			config.m_TotalConfigs[key] = CString(value);
			key.Empty();
		}
		else
			key += *pBuf;
		pBuf++;
	}
	config.m_TotalConfigs.erase(strInstallPath);
	config.m_TotalConfigs.erase(strGateway);

	config.m_TotalConfigs.erase(strProgram);
	config.m_TotalConfigs.erase(strPlatform);
	config.m_TotalConfigs.erase(strPlatformType);
	config.m_TotalConfigs.erase(strLocale);
	config.m_TotalConfigs.erase(strVersionString);
	config.m_TotalConfigs.erase(strVersionDataBuild);
	config.m_TotalConfigs.erase(strAppVersionBuild);
	config.m_TotalConfigs.erase(strAppVersionMajor);
	config.m_TotalConfigs.erase(strAppVersionMinor);
	config.m_TotalConfigs.erase(strAppVersionRevision);
	config.m_TotalConfigs.erase(strOsArch);
	config.m_TotalConfigs.erase(strOsVersion);
	config.m_TotalConfigs.erase(strOsBuildVariant);
	config.m_TotalConfigs.erase(strTimeZone);

	config.m_TotalConfigs.erase(strProtocal);
	config.m_TotalConfigs.erase(strBNetAccount);
	config.m_TotalConfigs.erase(strPassword);
	config.m_TotalConfigs.erase(strWoWAccount);
	config.m_TotalConfigs.erase(strRealm);
	config.m_TotalConfigs.erase(strCharacter);
	config.m_TotalConfigs.erase(strTokenSerial);
	config.m_TotalConfigs.erase(strTokenRestore);
	config.m_TotalConfigs.erase(strTokenSecretKey);
	config.m_TotalConfigs.erase(strLoginTicket);
	config.m_TotalConfigs.erase(strSocks);
	config.m_TotalConfigs.erase(strClientDll);
	config.m_TotalConfigs.erase(strClientParameter);
	config.m_TotalConfigs.erase(strStartTime);
	config.m_TotalConfigs.erase(strEndTime);
	config.m_TotalConfigs.erase(strLogLevel);
	config.m_TotalConfigs.erase(strGameRestTicks);
	config.m_TotalConfigs.erase(strGroupLeader);
	config.m_TotalConfigs.erase(strGroupHelper);
	config.m_TotalConfigs.erase(strGroupMember);
	config.m_TotalConfigs.erase(strWorkingRealm);
	config.m_TotalConfigs.erase(strRole);
	config.m_TotalConfigs.erase(strRace);
	config.m_TotalConfigs.erase(strClassSpec);
	config.m_TotalConfigs.erase(strLevel);
	config.m_TotalConfigs.erase(strState);
	config.m_TotalConfigs.erase(strModule);
	config.m_TotalConfigs.erase(strParam);

	if (GetPrivateProfileString(config.m_strSection, strGateway, NULL, buf, sizeof(buf), strIniFile))
		config.m_strGateway = buf;
	if (GetPrivateProfileString(config.m_strSection, strBNetAccount, NULL, buf, sizeof(buf), strIniFile))
		config.m_strBNetAccount = buf;
	if (GetPrivateProfileString(config.m_strSection, strPassword, NULL, buf, sizeof(buf), strIniFile))
		config.m_strPassword = buf;
	if (GetPrivateProfileString(config.m_strSection, strWoWAccount, NULL, buf, sizeof(buf), strIniFile))
		config.m_strWoWAccount = buf;
	if (GetPrivateProfileString(config.m_strSection, strRealm, NULL, buf, sizeof(buf), strIniFile))
		config.m_strRealm = buf;
	if (GetPrivateProfileString(config.m_strSection, strCharacter, NULL, buf, sizeof(buf), strIniFile))
		config.m_strCharacter = buf;
	if (GetPrivateProfileString(config.m_strSection, strTokenSerial, NULL, buf, sizeof(buf), strIniFile))
		config.m_strTokenSerial = buf;
	if (GetPrivateProfileString(config.m_strSection, strTokenRestore, NULL, buf, sizeof(buf), strIniFile))
		config.m_strTokenRestore = buf;
	if (GetPrivateProfileString(config.m_strSection, strTokenSecretKey, NULL, buf, sizeof(buf), strIniFile))
		config.m_strTokenSecretKey = buf;
	if (GetPrivateProfileString(config.m_strSection, strLoginTicket, NULL, buf, sizeof(buf), strIniFile))
		config.m_strLoginTicket = buf;

	config.m_strProgram = m_strProgram;
	if (GetPrivateProfileString(config.m_strSection, strProgram, NULL, buf, sizeof(buf), strIniFile))
		config.m_strProgram = buf;
	config.m_strPlatform = m_strPlatform;
	if (GetPrivateProfileString(config.m_strSection, strPlatform, NULL, buf, sizeof(buf), strIniFile))
		config.m_strPlatform = buf;
	config.m_strPlatformType = m_strPlatformType;
	if (GetPrivateProfileString(config.m_strSection, strPlatformType, NULL, buf, sizeof(buf), strIniFile))
		config.m_strPlatformType = buf;
	config.m_strLocale = m_strLocale;
	if (GetPrivateProfileString(config.m_strSection, strLocale, NULL, buf, sizeof(buf), strIniFile))
		config.m_strLocale = buf;
	config.m_strVersionString = m_strVersionString;
	if (GetPrivateProfileString(config.m_strSection, strVersionString, NULL, buf, sizeof(buf), strIniFile))
		config.m_strVersionString = buf;

	config.m_nVersionDataBuild = m_nVersionDataBuild;
	if (GetPrivateProfileString(config.m_strSection, strVersionDataBuild, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nVersionDataBuild = value;
	}
	config.m_nAppVersionBuild = m_nAppVersionBuild;
	if (GetPrivateProfileString(config.m_strSection, strAppVersionBuild, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nAppVersionBuild = value;
	}
	config.m_nAppVersionMajor = m_nAppVersionMajor;
	if (GetPrivateProfileString(config.m_strSection, strAppVersionMajor, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nAppVersionMajor = value;
	}
	config.m_nAppVersionMinor = m_nAppVersionMinor;
	if (GetPrivateProfileString(config.m_strSection, strAppVersionMinor, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nAppVersionMinor = value;
	}
	config.m_nAppVersionRevision = m_nAppVersionRevision;
	if (GetPrivateProfileString(config.m_strSection, strAppVersionRevision, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR* pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nAppVersionRevision = value;
	}
	config.m_strOsArch = m_strOsArch;
	if (GetPrivateProfileString(config.m_strSection, strOsArch, NULL, buf, sizeof(buf), strIniFile))
		config.m_strOsArch = buf;
	config.m_strOsVersion = m_strOsVersion;
	if (GetPrivateProfileString(config.m_strSection, strOsVersion, NULL, buf, sizeof(buf), strIniFile))
		m_strOsVersion = buf;
	config.m_strOsBuildVariant = m_strOsBuildVariant;
	if (GetPrivateProfileString(config.m_strSection, strOsBuildVariant, NULL, buf, sizeof(buf), strIniFile))
		config.m_strOsBuildVariant = buf;
	config.m_strTimeZone = m_strTimeZone;
	if (GetPrivateProfileString(config.m_strSection, strTimeZone, NULL, buf, sizeof(buf), strIniFile))
		config.m_strTimeZone = buf;


	config.m_nStartTime = config.m_nEndTime = 0;
	if (GetPrivateProfileString(config.m_strSection, strStartTime, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pChar = buf;
		while (*pChar && *pChar != _T(':')) pChar ++;
		if (*pChar == _T(':'))
		{
			*pChar = 0;
			pChar ++;
		}
		long hour = _tcstol(buf, NULL, 10);
		long minute = _tcstol(pChar, NULL, 10);
		config.m_nStartTime = hour * 3600 + minute * 60;
	}
	if (GetPrivateProfileString(config.m_strSection, strEndTime, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pChar = buf;
		while (*pChar && *pChar != _T(':')) pChar ++;
		if (*pChar == _T(':'))
		{
			*pChar = 0;
			pChar ++;
		}
		long hour = _tcstol(buf, NULL, 10);
		long minute = _tcstol(pChar, NULL, 10);
		config.m_nEndTime = hour * 3600 + minute * 60;
	}
	if (config.m_nStartTime != 0 || config.m_nEndTime != 0)
	{
		if (config.m_nEndTime < config.m_nStartTime)
			config.m_nEndTime += 24 * 3600;
	}
	
	config.m_nGameRestTicks = 10;
	if (GetPrivateProfileString(config.m_strSection, strGameRestTicks, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nGameRestTicks = value;
	}


	config.m_strNetProvider = m_strNetProvider;
	if (GetPrivateProfileString(config.m_strSection, strProtocal, NULL, buf, sizeof(buf), strIniFile))
		config.m_strNetProvider = buf;

	CString strSocksParam;
	if (GetPrivateProfileString(config.m_strSection, strSocks, NULL, buf, sizeof(buf), strIniFile))
	{	
		strSocksParam = buf;
		list<CString> lstParams;
		CString strTemp;
		for (int i = 0; i < strSocksParam.GetLength(); i ++)
		{
			if (strSocksParam[i] != ';')
				strTemp += strSocksParam[i];
			else
			{
				lstParams.push_back(strTemp);
				strTemp = "";
			}
		}
		lstParams.push_back(strTemp);
		if (lstParams.size() > 0)
		{
			list<CString>::iterator iterator = lstParams.begin();
			config.m_nSocksVersion = _tcstol(*iterator, NULL, 10);
			lstParams.pop_front();
		}
		if (lstParams.size() > 0)
		{
			list<CString>::iterator iterator = lstParams.begin();
			config.m_strSocksServer = *iterator;
			lstParams.pop_front();
		}
		if (lstParams.size() > 0)
		{
			list<CString>::iterator iterator = lstParams.begin();
			config.m_nSocksPort = _tcstol(*iterator, NULL, 10);
			lstParams.pop_front();
		}
		if (lstParams.size() > 0)
		{
			list<CString>::iterator iterator = lstParams.begin();
			config.m_strSocksUserName = *iterator;
			lstParams.pop_front();
		}
		if (lstParams.size() > 0)
		{
			list<CString>::iterator iterator = lstParams.begin();
			config.m_strSocksPassword = *iterator;
			lstParams.pop_front();
		}
		
	}

	config.m_strClientDll = m_strClientDll;
	if (GetPrivateProfileString(config.m_strSection, strClientDll, NULL, buf, sizeof(buf), strIniFile))
		config.m_strClientDll = buf;
	config.m_strClientParameter = m_strClientParameter;
	if (GetPrivateProfileString(config.m_strSection, strClientParameter, NULL, buf, sizeof(buf), strIniFile))
		config.m_strClientParameter = buf;

	config.m_nLogLevel = m_nLogLevel;
	if (GetPrivateProfileString(config.m_strSection, strLogLevel, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nLogLevel = value;
	}

	if (GetPrivateProfileString(config.m_strSection, strGroupLeader, NULL, buf, sizeof(buf), strIniFile))
		config.m_leader = buf;
	if (GetPrivateProfileString(config.m_strSection, strGroupHelper, NULL, buf, sizeof(buf), strIniFile))
		config.m_groupHelper = buf;
	config.m_members.clear();
	if (GetPrivateProfileString(config.m_strSection, strGroupMember, NULL, buf, sizeof(buf), strIniFile))
	{
		LPTSTR member = buf;
		LPCTSTR strMember = member;
		while (member[0])
		{
			LPTSTR next = 0;
			if (member[0] != _T(','))
				member++;
			else
			{
				member[0] = 0;
				member++;
				config.m_members.push_back(GetMemberInfo(strMember));
				strMember = member;
			}
		}
		if (strMember[0])
			config.m_members.push_back(GetMemberInfo(strMember));
	}
	if (GetPrivateProfileString(config.m_strSection, strWorkingRealm, NULL, buf, sizeof(buf), strIniFile))
	{
		LPTSTR realm = buf;
		LPCTSTR strRealm = realm;
		while (realm[0])
		{
			LPTSTR next = 0;
			if (realm[0] != _T(','))
				realm++;
			else
			{
				realm[0] = 0;
				realm++;
				config.m_strWorkingRealms.push_back(strRealm);
				strRealm = realm;
			}
		}
		if (strRealm[0])
			config.m_strWorkingRealms.push_back(strRealm);
		//working realm is not empty, clear the strRealm, as we are working on multi realm
		config.m_strRealm.Empty();
	}
	for (list<CString>::iterator i = config.m_strWorkingRealms.begin(); i != config.m_strWorkingRealms.end(); i++)
	{
		if (GetPrivateProfileString(config.m_strSection, *i, NULL, buf, sizeof(buf), strIniFile))
		{
			config.m_lastWorkingChar[*i] = buf;
		}
	}
	config.m_nRole = 0;
	if (GetPrivateProfileString(config.m_strSection, strRole, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nRole = value;
	}
	config.m_nRace = 1;
	if (GetPrivateProfileString(config.m_strSection, strRace, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nRace = value;
	}
	config.m_nClassSpec = 0;
	if (GetPrivateProfileString(config.m_strSection, strClassSpec, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nClassSpec = value;
	}
	config.m_nLevel = 1;
	if (GetPrivateProfileString(config.m_strSection, strLevel, NULL, buf, sizeof(buf), strIniFile))
	{
		TCHAR *pEnd = NULL;
		LONG value = _tcstol(buf, &pEnd, 10);
		if ((*pEnd == 0) && (pEnd != buf))
			config.m_nLevel = value;
	}
	if (GetPrivateProfileString(config.m_strSection, strState, NULL, buf, sizeof(buf), strIniFile))
		config.m_strState = buf;
	if (GetPrivateProfileString(config.m_strSection, strModule, NULL, buf, sizeof(buf), strIniFile))
		config.m_strModule = buf;
	if (GetPrivateProfileString(config.m_strSection, strParam, NULL, buf, sizeof(buf), strIniFile))
		config.m_strParam = buf;
	return TRUE;

}
CBotConfig::CBotConfig() : m_nSocksVersion(0), m_nSocksPort(1080)
{
	m_nVersionDataBuild = 0;
	m_nAppVersionBuild = 0;
	m_nAppVersionMajor = 0;
	m_nAppVersionMinor = 0;
	m_nAppVersionRevision = 0;
	m_strAppPath = CConfig::instance.m_strAppPath;
};

void CConfig::SaveBotConfig(CBotConfig &config)
{
	CString strIniFile = config.m_strIniFile;// = _T(".\\Conf\\WoWMulti.ini");
	CreateDirectory(_T("Conf"), NULL);
	CString strInstallPath = _T("InstallPath");
	CString strGateway = _T("Gateway");

	CString strProgram = _T("Program");
	CString strPlatform = _T("Platform");
	CString strPlatformType = _T("Platform Type");
	CString strLocale = _T("Locale");
	CString strVersionString = _T("Version String");
	CString strVersionDataBuild = _T("Version Data Build");
	CString strAppVersionBuild = _T("App Version Build");
	CString strAppVersionMajor = _T("App Version Major");
	CString strAppVersionMinor = _T("App Version Minor");
	CString strAppVersionRevision = _T("App Version Revision");
	CString strOsArch = _T("Os Arch");
	CString strOsVersion = _T("Os Version");
	CString strOsBuildVariant = _T("Os Build Variant");
	CString strTimeZone = _T("Time Zone");


	CString strBNetAccount = _T("Battle Net Account");
	CString strPassword = _T("Password");
	CString strWoWAccount = _T("WoW Account");
	CString strRealm = _T("Realm");
	CString strCharacter = _T("Character");
	CString strTokenSerial = _T("Token Serial");
	CString strTokenRestore = _T("Token Restore");
	CString strTokenSecretKey = _T("Token Secret Key");
	CString strLoginTicket = _T("Login Ticket");

	CString strGroupLeader = _T("GroupLeader");
	CString strGroupHelper = _T("GroupHelper");
	CString strGroupMember = _T("GroupMember");
	CString strRole = _T("Role");
	CString strRace = _T("Race");
	CString strClassSpec = _T("Class Spec");
	CString strLevel = _T("Level");
	CString strState = _T("State");
	CString strModule = _T("Module");
	CString strParam = _T("Param");

	if (config.m_strAppPath.Compare(m_strAppPath) != 0)
	{
		WritePrivateProfileString(config.m_strSection, strProgram, config.m_strProgram, strIniFile);
		WritePrivateProfileString(config.m_strSection, strPlatform, config.m_strPlatform, strIniFile);
		WritePrivateProfileString(config.m_strSection, strPlatformType, config.m_strPlatformType, strIniFile);
		WritePrivateProfileString(config.m_strSection, strLocale, config.m_strLocale, strIniFile);
		WritePrivateProfileString(config.m_strSection, strVersionString, config.m_strVersionString, strIniFile);
		TCHAR number[16];
		WritePrivateProfileString(config.m_strSection, strVersionDataBuild, _ltot(config.m_nVersionDataBuild, number, 10), strIniFile);
		WritePrivateProfileString(config.m_strSection, strAppVersionBuild, _ltot(config.m_nAppVersionBuild, number, 10), strIniFile);
		WritePrivateProfileString(config.m_strSection, strAppVersionMajor, _ltot(config.m_nAppVersionMajor, number, 10), strIniFile);
		WritePrivateProfileString(config.m_strSection, strAppVersionMinor, _ltot(config.m_nAppVersionMinor, number, 10), strIniFile);
		WritePrivateProfileString(config.m_strSection, strAppVersionRevision, _ltot(config.m_nAppVersionRevision, number, 10), strIniFile);
		WritePrivateProfileString(config.m_strSection, strOsArch, config.m_strOsArch, strIniFile);
		WritePrivateProfileString(config.m_strSection, strOsVersion, config.m_strOsVersion, strIniFile);
		WritePrivateProfileString(config.m_strSection, strOsBuildVariant, config.m_strOsBuildVariant, strIniFile);
		WritePrivateProfileString(config.m_strSection, strTimeZone, config.m_strTimeZone, strIniFile);
	}
	if (config.m_strGateway.GetLength() == 0)
		config.m_strGateway = m_strGateway;
	WritePrivateProfileString(config.m_strSection, strGateway, config.m_strGateway, strIniFile);
	WritePrivateProfileString(config.m_strSection, strBNetAccount, config.m_strBNetAccount, strIniFile);
	WritePrivateProfileString(config.m_strSection, strPassword, config.m_strPassword, strIniFile);
	WritePrivateProfileString(config.m_strSection, strWoWAccount, config.m_strWoWAccount, strIniFile);
	WritePrivateProfileString(config.m_strSection, strRealm, config.m_strRealm, strIniFile);
	WritePrivateProfileString(config.m_strSection, strCharacter, config.m_strCharacter, strIniFile);
	WritePrivateProfileString(config.m_strSection, strTokenSerial, config.m_strTokenSerial, strIniFile);
	WritePrivateProfileString(config.m_strSection, strTokenRestore, config.m_strTokenRestore, strIniFile);
	WritePrivateProfileString(config.m_strSection, strTokenSecretKey, config.m_strTokenSecretKey, strIniFile);
	WritePrivateProfileString(config.m_strSection, strLoginTicket, config.m_strLoginTicket, strIniFile);
	WritePrivateProfileString(config.m_strSection, strGroupLeader, config.m_leader, strIniFile);
	WritePrivateProfileString(config.m_strSection, strGroupHelper, config.m_groupHelper, strIniFile);
	if (config.m_members.size() > 0)
	{
		CString member;
		config.BuildGroupMember(member, false);
		WritePrivateProfileString(config.m_strSection, strGroupMember, member, strIniFile);
	}
	for (map<CString, CString>::iterator i = config.m_lastWorkingChar.begin(); i != config.m_lastWorkingChar.end(); i++)
	{
		WritePrivateProfileString(config.m_strSection, i->first, i->second, strIniFile);
	}
	TCHAR number[16];
	WritePrivateProfileString(config.m_strSection, strRole, _ltot(config.m_nRole, number, 10), strIniFile);
	WritePrivateProfileString(config.m_strSection, strRace, _ltot(config.m_nRace, number, 10), strIniFile);
	WritePrivateProfileString(config.m_strSection, strClassSpec, _ltot(config.m_nClassSpec, number, 10), strIniFile);
	WritePrivateProfileString(config.m_strSection, strLevel, _ltot(config.m_nLevel, number, 10), strIniFile);

	//for (map<CString, CString>::iterator i = config.m_TotalConfigs.begin(); i != config.m_TotalConfigs.end(); i++)
	//{
	//	WritePrivateProfileString(config.m_strSection, i->first, i->second, strIniFile);
	//}
	WritePrivateProfileString(config.m_strSection, strState, config.m_strState, strIniFile);
	WritePrivateProfileString(config.m_strSection, strModule, config.m_strModule, strIniFile);
	WritePrivateProfileString(config.m_strSection, strParam, config.m_strParam, strIniFile);
}
void CBotConfig::BuildGroupMember(CString &member, bool includeSelf)
{
	if (m_members.size() > 0)
	{
		if (includeSelf)
		{
			member += m_strCharacter;
			member += '@';
			member += m_strRealm;
		}
		for (list<MemberInfo>::iterator i = m_members.begin(); i != m_members.end(); i++)
		{
			if (member.GetLength() > 0)
				member += ',';
			member += i->character;
			member += '@';
			member += i->realm;
		}
	}
}

void CConfig::LoadDial()
{
	m_dials.clear();

	CString strIniFile = _T(".\\Conf\\WoWMulti.ini");
	CString strRedialLibrary = _T("Redial Library");
	CString strRedialParameter = _T("Redial Parameter");

	TCHAR sections[4096];
	TCHAR buf[128];
	DWORD nLen = GetPrivateProfileSectionNames(sections, sizeof(sections), strIniFile);
	PTCHAR pSection = sections;
	PTCHAR pEnd = sections + nLen;
	while (pSection < pEnd)
	{
		if (_tcsncmp(_T("Dial-"), pSection, _tcslen(_T("Dial-"))) == 0)
		{
			CDialConfig dial;
			if (GetPrivateProfileString(pSection, strRedialLibrary, NULL, buf, sizeof(buf), strIniFile))
				dial.m_strLibrary = buf;
			if (GetPrivateProfileString(pSection, strRedialParameter, NULL, buf, sizeof(buf), strIniFile))
				dial.m_strParameter = buf;
			m_dials[pSection] = dial;
		}
		pSection += _tcslen(pSection) + 1;
	}

}
void CConfig::LoadRealmName()
{
	m_realmnames.clear();

	CString strIniFile = _T(".\\Conf\\WoWMulti.ini");
	CString strRedialLibrary = _T("Redial Library");
	CString strRedialParameter = _T("Redial Parameter");

	TCHAR sections[4096];
	TCHAR buf[128];
	DWORD nLen = GetPrivateProfileSectionNames(sections, sizeof(sections), strIniFile);
	PTCHAR pSection = sections;
	PTCHAR pEnd = sections + nLen;
	while (pSection < pEnd)
	{
		if (_tcsncmp(_T("Realm-"), pSection, _tcslen(_T("Realm-"))) == 0)
		{
			CString strRealm = pSection + _tcslen(_T("Realm-"));
			TCHAR data[256] = {0};
			GetPrivateProfileSection(pSection, data, sizeof(data), strIniFile);
			m_realmnames[strRealm] = list<RealmType>();
			list<RealmType> &names = m_realmnames[strRealm];
			PTCHAR strstart = data;
			PTCHAR strend = data;
			while(strstart[0])
			{
				while (strend[0] && strend[0] != _T('='))
					strend ++;
				strend[0] = 0;
				int key = _tcstol(strstart, NULL, 10);
				strstart = ++strend;
				while (strend[0] && strend[0] != _T('\n'))
					strend ++;
				strend[0] = 0;
				names.push_back(RealmType(key, strstart));;
				strstart = ++strend;
			}
		}
		pSection += _tcslen(pSection) + 1;
	}
}
void CConfig::SaveDial(LPCTSTR strProtocal, LPCTSTR strLibrary, LPCTSTR strParameter)
{
	CString strIniFile = _T(".\\Conf\\WoWMulti.ini");
	CString strRedialLibrary = _T("Redial Library");
	CString strRedialParameter = _T("Redial Parameter");

	CString strSection;
	strSection.Format(_T("Dial-%s"), strProtocal);
	CDialConfig dial;
	dial.m_strLibrary = strLibrary;
	dial.m_strParameter = strParameter;
	m_dials[(LPCTSTR)strSection] = dial;

	WritePrivateProfileString(strSection, strRedialLibrary, strLibrary, strIniFile);
	WritePrivateProfileString(strSection, strRedialParameter, strParameter, strIniFile);
}

CDialConfig *CConfig::FindDialConfig(LPCTSTR strProtocal)
{
	CString strSection;
	strSection.Format(_T("Dial-%s"), strProtocal);
	
	map<CString, CDialConfig>::iterator i = m_dials.find((LPCTSTR)strSection);
	if (i != m_dials.end())
		return &i->second;
	return NULL;
}

void CConfig::GetBotsMap(map<CString, WORD> &bots)
{
	CString strIniFile = _T(".\\Conf\\WoWMulti.ini");

	TCHAR sections[4096];
	DWORD nLen = GetPrivateProfileSectionNames(sections, sizeof(sections), strIniFile);
	PTCHAR pSection = sections;
	PTCHAR pEnd = sections + nLen;
	while (pSection < pEnd)
	{
		if (_tcsncmp(_T("Initial-"), pSection, _tcslen((_T("Initial-")))) == 0)
			bots[pSection] = 0;
		pSection += _tcslen(pSection) + 1;
	}
}

void CConfig::GetBotsList(list<CString> &bots)
{
	CString strIniFile = _T(".\\Conf\\WoWMulti.ini");

	TCHAR sections[4096];
	DWORD nLen = GetPrivateProfileSectionNames(sections, sizeof(sections), strIniFile);
	PTCHAR pSection = sections;
	PTCHAR pEnd = sections + nLen;
	while (pSection < pEnd)
	{
		if (_tcsncmp(_T("Initial-"), pSection, _tcslen((_T("Initial-")))) == 0)
			bots.push_back(pSection);
		pSection += _tcslen(pSection) + 1;
	}
}

void CConfig::ParseMultiParam(LPCTSTR strGameModules, list<CString> &gameModules)
{
	CString module = _T("");
	while (strGameModules[0])
	{
		if (strGameModules[0] != _T(';') && strGameModules[0] != _T(','))
			module += strGameModules[0];
		else
		{
			gameModules.push_back(module);
			module = _T("");
		}
		strGameModules ++;
	}
	if (module.GetLength() > 0)
		gameModules.push_back(module);
}
