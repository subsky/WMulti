// IBNet.h: interface for the IBNet class.
//
//////////////////////////////////////////////////////////////////////

#if !defined IBNET_H
#define IBNET_H
#pragma once

#include "IGame.h"
#include "ILog.h"

class WOWNETEXPORT IConnectListener
{
public:
	virtual bool GetToken(const char* lpstrToken) = 0;
	virtual bool GetMatrix(void *lpPosition, void *lpMatrixValue) = 0;
	virtual bool GetPing(char *lpstrPing) = 0;
};
enum RealmFlags
{
	REALM_FLAG_NONE = 0x00,
	REALM_FLAG_VERSION_MISMATCH = 0x01,
	REALM_FLAG_OFFLINE = 0x02,
	REALM_FLAG_SPECIFYBUILD = 0x04,
	REALM_FLAG_UNK1 = 0x08,
	REALM_FLAG_UNK2 = 0x10,
	REALM_FLAG_RECOMMENDED = 0x20,
	REALM_FLAG_NEW = 0x40,
	REALM_FLAG_FULL = 0x80
};

struct RealmId
{
	RealmId(uint32 id) : region(id >> 24), site((id >> 16) & 0x0FF), index(id & 0x0FFFF) {};
	RealmId() : RealmId(0) {}
	unsigned char region;
	unsigned char site;
	unsigned short index;
};

struct RealmInfo
{
public:
	RealmInfo() { memset(name, 0, sizeof(name)); };
	RealmInfo(const char* n, uint32 f, uint32 address, const char* k) : id(address), flag(f)
	{
		strcpy(name, n);
		strcpy(siteKey, k);
	}
	union 
	{
		struct
		{
			unsigned short index;
			unsigned char site;
			unsigned char region;
		};
		unsigned long id;
	};
	unsigned long	check;		//the first char take action
	unsigned long length;
	char name[40];
    unsigned long	pvp;			// icon near realm
    unsigned long	timezone;		// timezone
    unsigned long   locked;         // the first char take action
    float	population;		// 1.6 -> population value. lower == lower population and vice versa
	unsigned long flag;		//the first char take action
	unsigned long unknown;
	char siteKey[40];
};

class IBNetMessager
{
public:
	virtual void OnRealmUpdate(RealmInfo &info) = 0;
	virtual void OnBNetClose() = 0;
protected:
	virtual ~IBNetMessager() {};
};

class WOWNETEXPORT IBNet  
{
public:
	enum
	{
		CONNECT_SUCCEED = 0,
		CONNECT_FORCE_CLOSED,
		CONNECT_INNER_ERROR,
		CONNECT_FAILED_TIMEOUT,
		CONNECT_FAILED_NOMOREMESSAGE,
		CONNECT_FAILED_UNKNOWN,
		CONNECT_FAILED_CANTFINDHOST,
		CONNECT_FAILED_WRONGBNETACCOUNT,
		CONNECT_FAILED_WRONGACCOUNT,
		CONNECT_FAILED_WRONGVERSION,
		CONNECT_FAILED_EXPIRED,
		CONNECT_FAILED_BANNED,
		CONNECT_FAILED_TEMPBANNED,
		CONNECT_FAILED_NEEDCHARGE,
		CONNECT_REALM_NOREALM,
		CONNECT_REALM_REALMOFFLINE,
		CONNECT_REALM_TIMEOUT,
		CONNECT_REALM_AUTHFAILED
	};

	virtual void Initial(const char* strWowPath) = 0;

	virtual int Connect(const char* strProtocal, const char* strBattlenet, unsigned long port,
		const char* strProgram, const char* strPlatform, const char* strPlatformType, const char* locale, const char* strVersionString,
		unsigned long nVersionDataBuild, unsigned long nAppVersionBuild, unsigned long nAppVersionMajor, unsigned long nAppVersionMinor, unsigned long nAppVersionRevision,
		const char* strOsArch, const char* strOsVersion, const char* strOsBuildVariant, const char* strTimeZone,
		const char* strBNetAccount, const char* strPassword, const char* strTokenSerial, const char* strLoginTicket,
		IBNetMessager *pBNetMessager, IGameListener *pGameListener, IConnectListener *pCallbak) = 0;

	virtual bool IsConnected() = 0;
	virtual bool Disconnect() = 0;

	virtual int GetGameAccounts(char* accounts[], int nLen) = 0;
	virtual int SelectGameAccount(const char* account) = 0;

	virtual bool ListRealm() = 0;
	virtual int GetRealms(RealmInfo realms[], int nLen) = 0;
	virtual int GetCharacterCount(RealmInfo *realm) = 0;

	virtual IGame * SelectRealm(const char* lpRealm, int &nReason) = 0;
	virtual IGame * RefreshRealm(const char* lpRealm, int &nReason) = 0;

	virtual void SetLog(LPLog log) = 0;
	
	virtual ~IBNet() {};
};

typedef IBNet * LPBNet;


#endif // !defined(AFX_IBNET_H__6316F7AE_E980_4D58_8D3C_722D9DFE38DA__INCLUDED_)
