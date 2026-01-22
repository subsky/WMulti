// NewAccountWizard.cpp : implementation file
//

#include "stdafx.h"
#include "WMulti.h"
#include "NewAccountWizard.h"


// CNewAccountWizard

IMPLEMENT_DYNAMIC(CNewAccountWizard, CPropertySheet)

CNewAccountWizard::CNewAccountWizard(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage), m_log(NULL)
{
	//m_config.m_strAppPath = CConfig::instance.m_strAppPath;
	m_config.Copy(CConfig::instance);
	m_config.m_strState = _T("NewBot");
	CreateDirectory(_T("log"), NULL);
	m_log.Set(_T(".\\log\\new.log"), CConfig::instance.m_nLogLevel);
	m_pBNet = CBNetFactory::instance.CreateBNet(&m_log);
	AddPage(&m_stepInfo);
	AddPage(&m_stepRealm);
	AddPage(&m_stepChar);
}

CNewAccountWizard::CNewAccountWizard(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage), m_log(NULL)
{
	//m_config.m_strAppPath = CConfig::instance.m_strAppPath;
	m_config.Copy(CConfig::instance);
	m_config.m_strState = _T("NewBot");
	CreateDirectory(_T("log"), NULL);
	m_log.Set(_T(".\\log\\new.log"), CConfig::instance.m_nLogLevel);
	m_pBNet = CBNetFactory::instance.CreateBNet(&m_log);
	AddPage(&m_stepInfo);
	AddPage(&m_stepRealm);
	AddPage(&m_stepChar);
}

CNewAccountWizard::~CNewAccountWizard()
{
	if (m_pBNet)
		CBNetFactory::instance.Release(m_pBNet);
}

void CNewAccountWizard::SelectRealm(LPCTSTR realm)
{
	GetBotConfig()->m_strRealm = realm;
	CConfig::instance.m_strLastRealm = realm;
	CHAR data[50] = { 0 };
	WideCharToMultiByte(CP_UTF8, 0, realm, -1, data, sizeof(data) - 1, NULL, NULL);
	int nReason = 0;
	if (m_pGame = m_pBNet->SelectRealm(data, nReason))
	{
		//m_pGame->BindListener(this);
	}
	else
	{
		m_log.Log(2, _T("not found the desired game server!"));
	}
}



BEGIN_MESSAGE_MAP(CNewAccountWizard, CPropertySheet)
END_MESSAGE_MAP()


// CNewAccountWizard message handlers
