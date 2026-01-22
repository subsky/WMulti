#ifndef CLIENTIMPL_H
#define CLIENTIMPL_H

#pragma once

#include <boost/asio.hpp> 
#include <boost/asio/ssl.hpp> 
#include <boost/asio/ssl/context.hpp>

#include "Session.h"
#include "Game.h"

namespace Battlenet
{
	class CBNet : public IBNet
	{
	public:
		void Initial(const char* strWowPath);

		int Connect(const char* strProtocal, const char* strBattlenet, unsigned long port,
			const char* strProgram, const char* strPlatform, const char* strPlatformType, const char* locale, const char* strVersionString,
			unsigned long nVersionDataBuild, unsigned long nAppVersionBuild, unsigned long nAppVersionMajor, unsigned long nAppVersionMinor, unsigned long nAppVersionRevision,
			const char* strOsArch, const char* strOsVersion, const char* strOsBuildVariant, const char* strTimeZone,
			const char* strBNetAccount, const char* strPassword, const char* strTokenSerial, const char* strLoginTicket,
			IBNetMessager* pBNetMessager, IGameListener* pGameListener, IConnectListener* pCallbak);

		virtual bool IsConnected();
		virtual bool Disconnect();

		virtual int GetGameAccounts(char* accounts[], int nLen);
		virtual int SelectGameAccount(const char* gameAccount);

		virtual bool ListRealm();
		virtual int GetRealms(RealmInfo realms[], int nLen);
		virtual int GetCharacterCount(RealmInfo* realm);

		virtual IGame* SelectRealm(const char* lpRealm, int& nReason);
		virtual IGame* RefreshRealm(const char* lpRealm, int& nReason);

		virtual void SetSocksParam(int version, const char* strSocksServer, int nSocksPort,
			const char* strUserName, const char* strPassword)
		{
		};

		virtual void SetLog(LPLog log);


		CBNet(ILog* log);
		virtual ~CBNet(void);

	private:
		Session m_session;
		CGame m_game;

		std::string m_protocal;

	};

}

#endif

