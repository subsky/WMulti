#include "BNet.h"


#include "zlib/zlib.h"
#include "Log.h"

namespace Battlenet
{

	CBNet::CBNet(ILog* log) : m_session(log), m_game(log)
	{
		//m_session.SetClient(this);
	}

	CBNet::~CBNet(void)
	{
		m_game.Disconnect();
		Disconnect();
	}

	void CBNet::Initial(const char* strWowPath)
	{

	}
	int CBNet::Connect(const char* strProtocal, const char* strBattlenet, unsigned long port,
		const char* strProgram, const char* strPlatform, const char* strPlatformType, const char* locale, const char* strVersionString,
		unsigned long nVersionDataBuild, unsigned long nAppVersionBuild, unsigned long nAppVersionMajor, unsigned long nAppVersionMinor, unsigned long nAppVersionRevision,
		const char* strOsArch, const char* strOsVersion, const char* strOsBuildVariant, const char* strTimeZone,
		const char* strBNetAccount, const char* strPassword, const char* strTokenSerial, const char* strLoginTicket,
		IBNetMessager* pBNetMessager, IGameListener* pGameListener, IConnectListener* pCallbak)
	{
		Disconnect();
		m_game.BindListener(pGameListener);
		m_protocal = strProtocal;
		m_session.m_bnetGateway = strBattlenet;
		m_session.m_port = port;
		m_session.m_program = strProgram;
		m_session.m_platform = strPlatform;
		m_session.m_platformType = strPlatformType;
		m_session.m_locale = locale;
		m_session.m_versionString = strVersionString;
		m_session.m_nVersionDataBuild = nVersionDataBuild;
		m_session.m_nAppVersionBuild = nAppVersionBuild;
		m_session.m_nAppVersionMajor = nAppVersionMajor;
		m_session.m_nAppVersionMinor = nAppVersionMinor;
		m_session.m_nAppVersionRevision = nAppVersionRevision;
		m_session.m_osArch = strOsArch;
		m_session.m_osVersion = strOsVersion;
		m_session.m_osBuildVariant = strOsBuildVariant;
		m_session.m_timeZone = strTimeZone;

		m_session.m_strBNetAccount = strBNetAccount;
		m_session.m_strPassword = strPassword;
		m_session.m_strLoginTicket = strLoginTicket;

		m_session.m_deviceId = "{ \"RGKY\" : 2296364252, \"CPGE\" : 2003029333, \"ULNG\" : 1506416753, \"SLNG\" : 1506416753, \"CNME\" : 325002110, \"UNME\" : 2663010116, \"UTCO\" : 440680675, \"CARC\" : 1007465396, \"CREV\" : 752562357, \"CLVL\" : 2398264082, \"PMEM\" : 4174990021, \"PSZE\" : 2179800848, \"OVER\" : 4194460691, \"CVRA\" : 1272474909, \"CFTC\" : 4002195102, \"CFTD\" : 3153620279, \"CEFC\" : 4256379607, \"CEFD\" : 1259323440, \"CBRD\" : 3856551015, \"CVEN\" : 1262429830, \"ANME\" : 3192613648, \"ADSC\" : 3919845512, \"MAC\" : 1756745723 }";

		m_session.start(strBattlenet, port);
		return m_session.Connect();
	}

	bool CBNet::IsConnected()
	{
		return m_session.IsConnected();
	}
	bool CBNet::Disconnect()
	{
		m_session.CloseSocket();
		m_game.Disconnect();
		return true;
	}

	bool CBNet::ListRealm()
	{
		if (!m_session.RealmTicket())
			return false;
		if (!m_session.LastCharPlayed())
			return false;
		if (!m_session.ListRealm())
			return false;
		return true;
	}
	int CBNet::GetRealms(RealmInfo realms[], int nLen)
	{
		if (nLen == 0)
			return m_session.AllRealms().size();
		int index = 0;
		for (int i = 0; i < m_session.AllRealms().size() && index < nLen; i++)
		{
			realms[index++] = m_session.AllRealms()[i];
		}
		return index;
	}
	int CBNet::GetCharacterCount(RealmInfo* realm)
	{
		if (realm == NULL)
			return 0;
		for (int i = 0; i < m_session.CharacterCounts().size(); i++)
		{
			if (m_session.CharacterCounts()[i].realm == realm->id)
				return m_session.CharacterCounts()[i].count;
		}
		return 0;
	}

	IGame* CBNet::SelectRealm(const char* lpRealm, int& nReason)
	{
		m_game.Disconnect();

		RealmId realm = m_session.JoinRealm(lpRealm);
		if (realm.index == 0 || realm.region == 0 || realm.site == 0)
			return NULL;

		uint8 keyData[64];
		memcpy(keyData, m_session.GetClientSecret().data(), 32);
		memcpy(keyData + 32, m_session.GetServerSecret().data(), 32);
		if (m_game.Connect(m_protocal.c_str(), m_session.ServerAddress().c_str(), m_session.ServerPort(), keyData, &m_session.RealmJoinTicket(),
			realm.region, realm.site, realm.index) != 0)
			return NULL;

		return &m_game;
	}
	IGame* CBNet::RefreshRealm(const char* lpRealm, int& nReason)
	{
		return NULL;
	}
	int CBNet::GetGameAccounts(char* accounts[], int nLen)
	{
		int index = 0;
		for (int i = 0; i < m_session.GameAccounts().size() && index < nLen; i++)
		{
			strcpy(accounts[index++], m_session.GameAccounts()[i].name.c_str());
		}
		return index;
	}
	int CBNet::SelectGameAccount(const char* name)
	{
		for (int i = 0; i < m_session.GameAccounts().size(); i++)
		{
			if (m_session.GameAccounts()[i].name == name)
			{
				m_session.SelectedGameAccount() = m_session.GameAccounts()[i].accountId;
				return IBNet::CONNECT_SUCCEED;
			}
		}
		return IBNet::CONNECT_FAILED_UNKNOWN;
	}

	void CBNet::SetLog(LPLog log)
	{
		m_session.SetLog(log);
	}
}