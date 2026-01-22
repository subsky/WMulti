#pragma once

#include "IBNet.h"
#include "IGame.h"
#include "NewAccountInfoDlg.h"
#include "RealmPage.h"
#include "CharPage.h"



// CNewAccountWizard

class CNewAccountWizard : public CPropertySheet, public IBNetMessager, public IGameListener
{
	DECLARE_DYNAMIC(CNewAccountWizard)

public:
	CNewAccountWizard(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CNewAccountWizard(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CNewAccountWizard();

	void SelectRealm(LPCTSTR realm);

	IBNet *GetBNet() { return m_pBNet; };
	IGame *GetGame() { return m_pGame; };
	CBotConfig *GetBotConfig() { return &m_config; };

protected:
	DECLARE_MESSAGE_MAP()

protected:
	IBNet *m_pBNet;
	IGame *m_pGame;
	CLog m_log;

	CBotConfig m_config;

	CNewAccountInfoDlg m_stepInfo;
	CRealmPage m_stepRealm;
	CCharPage m_stepChar;


public:
	void OnEnter()
	{
	};
	void OnLeave()
	{
	};
	void OnGameClose(int code)
	{
	};
	void OnServerSwitching()
	{
	};
	void OnServerSwitched()
	{
	};
	void OnSessionStarted()
	{
	};
	void OnSessionEnded()
	{
	};


	void OnPacket(OpcodeServer cmd, ByteBuffer &packet)
	{
	};
	void OnPing(DWORD nPing)
	{
	};
	void OnAuthQueue(unsigned long)
	{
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


};


