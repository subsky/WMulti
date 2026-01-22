#pragma once

#include <list>
#include <string>
#include "Group.h"

#include "IBotConfig.h"
#include "IBotListener.h"

using namespace std;

class CConfig;

class CBotConfig : public IBotConfig
{
public:
	CBotConfig();
	virtual ~CBotConfig() {};

	void Copy(CConfig &config);

	CString m_strAppPath;
	CString m_strGateway;
	CString m_strProtocal;
	CString m_strLocale;

	CString m_strProgram;
	CString m_strPlatform;
	CString m_strPlatformType;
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

	typedef CString (CBotConfig::*GetProperty)();
	typedef void (CBotConfig::*SetProperty)(LPCTSTR lpszValue);

	static int PropertyNames[18];
	static GetProperty GetProperties[18];
	static SetProperty SetProperties[18];
	CString GetAppPath() {return m_strAppPath;};
	void SetAppPath(LPCTSTR value) {m_strAppPath = value;};
	CString GetGateway() {return m_strGateway;};
	void SetGateway(LPCTSTR value) {m_strGateway = value;};
	CString GetLocale() { return m_strLocale; };
	void SetLocale(LPCTSTR value) { m_strLocale = value; };

	CString GetProgram() { return m_strProgram; };
	void SetProgram(LPCTSTR value) { m_strProgram = value; };
	CString GetPlatform() { return m_strPlatform; };
	void SetPlatform(LPCTSTR value) { m_strPlatform = value; };
	CString GetPlatformType() { return m_strPlatformType; };
	void SetPlatformType(LPCTSTR value) { m_strPlatformType = value; };
	CString GetVersionString() { return m_strVersionString; };
	void SetVersionString(LPCTSTR value) { m_strVersionString = value; };
	CString GetVersionDataBuild() { TCHAR result[0x20] = { 0 }; return _ltot(m_nVersionDataBuild, result, 10); };
	void SetVersionDataBuild(LPCTSTR value) { m_nVersionDataBuild = _tcstol(value, NULL, 10); };
	CString GetAppVersionBuild() { TCHAR result[0x20] = { 0 }; return _ltot(m_nAppVersionBuild, result, 10); };
	void SetAppVersionBuild(LPCTSTR value) { m_nAppVersionBuild = _tcstol(value, NULL, 10); };
	CString GetAppVersionMajor() { TCHAR result[0x20] = { 0 }; return _ltot(m_nAppVersionMajor, result, 10); };
	void SetAppVersionMajor(LPCTSTR value) { m_nAppVersionMajor = _tcstol(value, NULL, 10); };
	CString GetAppVersionMinor() { TCHAR result[0x20] = { 0 }; return _ltot(m_nAppVersionMinor, result, 10); };
	void SetAppVersionMinor(LPCTSTR value) { m_nAppVersionMinor = _tcstol(value, NULL, 10); };
	CString GetAppVersionRevision() { TCHAR result[0x20] = { 0 }; return _ltot(m_nAppVersionRevision, result, 10); };
	void SetAppVersionRevision(LPCTSTR value) { m_nAppVersionRevision = _tcstol(value, NULL, 10); };
	CString GetOsArch() { return m_strOsArch; };
	void SetOsArch(LPCTSTR value) { m_strOsArch = value; };
	CString GetOsVersion() { return m_strOsVersion; };
	void SetOsVersion(LPCTSTR value) { m_strOsVersion = value; };
	CString GetOsBuildVariant() { return m_strOsBuildVariant; };
	void SetOsBuildVariant(LPCTSTR value) { m_strOsBuildVariant = value; };
	CString GetTimeZone() { return m_strTimeZone; };
	void SetTimeZone(LPCTSTR value) { m_strTimeZone = value; };

	CString GetBNetAccount() {return m_strBNetAccount;};
	void SetBNetAccount(LPCTSTR value) {m_strBNetAccount = value;};
	CString GetPassword() {return m_strPassword;};
	void SetPassword(LPCTSTR value) {m_strPassword = value;};
	CString GetWoWAccount() {return m_strWoWAccount;};
	void SetWoWAccount(LPCTSTR value) {m_strWoWAccount = value;};
	

	CString m_strBNetAccount;
	CString m_strPassword;
	CString m_strWoWAccount;
	CString m_strRealm;
	CString m_strCharacter;

	CString m_strTokenSerial;
	CString m_strTokenRestore;
	CString m_strTokenSecretKey;

	CString m_strLoginTicket;

	CString m_strNetProvider;

	DWORD m_nSocksVersion;
	CString m_strSocksServer;
	DWORD m_nSocksPort;
	CString m_strSocksUserName;
	CString m_strSocksPassword;

	CString m_leader;
	CString m_groupHelper;
	list<MemberInfo> m_members;

	CString m_strModule;
	CString m_strParam;

	void BuildGroupMember(CString &member, bool includeSelf);

	list<CString> m_strWorkingRealms;
	map<CString, CString> m_lastWorkingChar;

	map<CString, CString> m_TotalConfigs;

	DWORD m_nStartTime;
	DWORD m_nEndTime;

	DWORD m_nGameRestTicks;

	DWORD m_nRole;
	DWORD m_nClassSpec;
	DWORD m_nRace;
	DWORD m_nLevel;
	CString m_strState;
};
