// NewAccountInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WMulti.h"
#include "NewAccountInfoDlg.h"
#include "afxdialogex.h"
#include "NewAccountWizard.h"
#include "BotManager.h"
#include "Adapter.h"


// CNewAccountInfoDlg dialog

IMPLEMENT_DYNAMIC(CNewAccountInfoDlg, CPropertyPage)

CNewAccountInfoDlg::CNewAccountInfoDlg()
	: CPropertyPage(CNewAccountInfoDlg::IDD)
{

}

CNewAccountInfoDlg::~CNewAccountInfoDlg()
{
}

void CNewAccountInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CNewAccountInfoDlg, CPropertyPage)
	ON_EN_KILLFOCUS(IDC_EDIT_ACCOUNT, &CNewAccountInfoDlg::OnEnKillfocusEditAccount)
END_MESSAGE_MAP()


// CNewAccountInfoDlg message handlers


BOOL CNewAccountInfoDlg::OnSetActive()
{
	// TODO: Add your specialized code here and/or call the base class
	CPropertySheet* pParent = (CPropertySheet*)GetParent(); // 获得属性表的指针
	pParent->SetWizardButtons(PSWIZB_NEXT); // 设置属性表的显示按钮只为下一步

	return CPropertyPage::OnSetActive();
}


LRESULT CNewAccountInfoDlg::OnWizardNext()
{
	// TODO: Add your specialized code here and/or call the base class
	CBotConfig *config = ((CNewAccountWizard *)GetParent())->GetBotConfig();
	CString account, password, subaccount;
	CString tokenserial, tokenrestore, tokensecret, loginticket;
	GetDlgItemText(IDC_EDIT_ACCOUNT, account);
	GetDlgItemText(IDC_EDIT_PASSWORD, password);
	GetDlgItemText(IDC_COMBO_SUBACCOUNT, subaccount);
	GetDlgItemText(IDC_EDIT_TOKENSERIALNO, tokenserial);
	GetDlgItemText(IDC_EDIT_TOKENRESTORECODE, tokenrestore);
	GetDlgItemText(IDC_STATIC_TOKENSECRETKEY, tokensecret);
	GetDlgItemText(IDC_EDIT_LOGINTICKET, loginticket);
	if (config->m_strBNetAccount != account || config->m_strPassword != password || config->m_strWoWAccount != subaccount
		|| config->m_strBNetAccount.GetLength() == 0 || config->m_strPassword.GetLength() == 0 || config->m_strWoWAccount.GetLength() == 0)
	{
		config->m_strBNetAccount = account;
		config->m_strPassword = password;
		config->m_strWoWAccount = subaccount;
		config->m_strTokenSerial = tokenserial;
		config->m_strTokenRestore = tokenrestore;
		config->m_strTokenSecretKey = tokensecret;
		config->m_strLoginTicket = loginticket;
		CConfig::instance.m_strLastAccount = account;
		CConfig::instance.m_strLastPassword = password;
		CNewAccountWizard* pParent = (CNewAccountWizard*)GetParent(); // 获得属性表的指针
		USES_CONVERSION;
		CHAR ip[64] = { 0 };
		int len = sizeof(ip);
		CAdapter::instance.GetIPAddress(CConfig::instance.m_strNetProvider, ip, len);

		//char token[32] = { 0 };
		if (config->m_strTokenSerial.GetLength() != 0 && config->m_strTokenRestore.GetLength() != 0)
		{
			/*BattleNetAuthenticator authenticator;
			if (config->m_strTokenSecretKey.GetLength() == 0)
			{
				if (authenticator.Restore(config->m_strTokenSerial, config->m_strTokenRestore))
				{
					TCHAR secret[0x80] = { 0 };
					int len = authenticator.GetSecretKeyHexString(secret, sizeof(secret));
					config->m_strTokenSecretKey = secret;
				}
			}
			if (authenticator.key_len == 0 && config->m_strTokenSecretKey.GetLength() > 0)
			{
				authenticator.UpdateRegion(config->m_strTokenSerial);
				authenticator.GetSecretKeyFromHexString(config->m_strTokenSecretKey);
			}
			std::string code = authenticator.CalculateCode(true);
			len = min(code.size(), sizeof(token));
			memcpy(token, code.c_str(), len);*/
		}
		int success = IBNet::CONNECT_SUCCEED;
		if (!pParent->GetBNet()->IsConnected())
			success =pParent->GetBNet()->Connect(ip,
				T2A(CConfig::instance.m_strGateway), 
				1119,
				T2A(CConfig::instance.m_strProgram),
				T2A(CConfig::instance.m_strPlatform),
				T2A(CConfig::instance.m_strPlatformType),
				T2A(CConfig::instance.m_strLocale),
				T2A(CConfig::instance.m_strVersionString),
				CConfig::instance.m_nVersionDataBuild,
				CConfig::instance.m_nAppVersionBuild,
				CConfig::instance.m_nAppVersionMajor,
				CConfig::instance.m_nAppVersionMinor,
				CConfig::instance.m_nAppVersionRevision,
				T2A(CConfig::instance.m_strOsArch),
				T2A(CConfig::instance.m_strOsVersion),
				T2A(CConfig::instance.m_strOsBuildVariant),
				T2A(CConfig::instance.m_strTimeZone),
				T2A(account),
				T2A(password),
				T2A(config->m_strTokenSerial),//token
				T2A(config->m_strLoginTicket),
				pParent,
				pParent,
				NULL);
		if (success != IBNet::CONNECT_SUCCEED)
			return -1;
		if ((success = pParent->GetBNet()->SelectGameAccount(T2A(subaccount))) != IBNet::CONNECT_SUCCEED)
		{
			char data[0x800] = { 0 };
			CString strAccounts[20];
			LPSTR accounts[20] = { NULL };
			for (int i = 0; i < 20; i++)
				accounts[i] = data + i * 0x40;
			int num = pParent->GetBNet()->GetGameAccounts(accounts, 20);
			wchar_t display[0x40] = { 0 };
			CComboBox* race = (CComboBox*)GetDlgItem(IDC_COMBO_SUBACCOUNT);
			race->ResetContent();
			for (int i = 0; i < num; i++)
			{
				MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)accounts[i], -1, display, sizeof(display));
				strAccounts[i] = display;
				race->AddString(strAccounts[i]);
			}
			return -1;
		}
	}
	return CPropertyPage::OnWizardNext();
}


BOOL CNewAccountInfoDlg::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	// TODO:  Add extra initialization here
	SetDlgItemText(IDC_EDIT_ACCOUNT, CConfig::instance.m_strLastAccount);
	SetDlgItemText(IDC_EDIT_PASSWORD, CConfig::instance.m_strLastPassword);
	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_SUBACCOUNT);
	race->AddString(_T("WoW1"));
	race->AddString(_T("WoW2"));
	race->AddString(_T("WoW3"));
	race->AddString(_T("WoW4"));
	race->AddString(_T("WoW5"));
	race->AddString(_T("WoW6"));
	race->AddString(_T("WoW7"));
	race->AddString(_T("WoW8"));
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CNewAccountInfoDlg::OnEnKillfocusEditAccount()
{
	// TODO: Add your control notification handler code here
	CString account;
	GetDlgItemText(IDC_EDIT_ACCOUNT, account);
	list<LPCTSTR> subaccount;
	CString tokenserial, tokenrestore, tokensecret, loginticket;
	CBotManager::instance.GetWowAccount(account, subaccount, tokenserial, tokenrestore, tokensecret, loginticket);
	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_SUBACCOUNT);
	CString text;
	race->GetWindowText(text);
	race->ResetContent();
	int sel = -1;
	BOOL found = FALSE;
	for (int i = 1; i <= 8; i++)
	{
		CString sub_name;
		sub_name.Format(_T("WoW%d"), i);
		list<LPCTSTR>::iterator j = subaccount.begin();
		for (; j != subaccount.end(); j++)
		{
			if (sub_name == *j)
				break;
		}
		if (j != subaccount.end())
			continue;
		if (!found)
			sel++;
		if (sub_name == text)
			found = TRUE;
		race->AddString(sub_name);
	}
	if (found)
		race->SetCurSel(sel);

	CEdit *token_serial = (CEdit *)GetDlgItem(IDC_EDIT_TOKENSERIALNO);
	token_serial->SetWindowText(tokenserial);
	CEdit *token_restore = (CEdit *)GetDlgItem(IDC_EDIT_TOKENRESTORECODE);
	token_restore->SetWindowText(tokenrestore);
	CStatic *token_secretkey = (CStatic *)GetDlgItem(IDC_STATIC_TOKENSECRETKEY);
	token_secretkey->SetWindowText(tokensecret);
	CEdit* login_ticket = (CEdit*)GetDlgItem(IDC_EDIT_LOGINTICKET);
	login_ticket->SetWindowText(loginticket);
}
