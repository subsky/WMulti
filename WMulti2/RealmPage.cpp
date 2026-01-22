// RealmPage.cpp : implementation file
//

#include "stdafx.h"
#include "WMulti.h"
#include "RealmPage.h"
#include "afxdialogex.h"
#include "NewAccountWizard.h"



//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
// CRealmPage dialog

IMPLEMENT_DYNAMIC(CRealmPage, CPropertyPage)

CRealmPage::CRealmPage()
	: CPropertyPage(CRealmPage::IDD)
{

}

CRealmPage::~CRealmPage()
{
	for (map<int, CListCtrlEx*>::iterator i = m_lstCtrls.begin(); i != m_lstCtrls.end(); i++)
		delete i->second;
	m_lstCtrls.clear();
}

void CRealmPage::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
}

CListCtrlEx *CRealmPage::CreateListCtrl(int wndId, int serverId, LPCTSTR display)
{
	CListCtrlEx *ctrl = new CListCtrlEx();
	RECT rect = { 0, 0, 0, 0 };
	CMFCTabCtrl *tab = (CMFCTabCtrl *)GetDlgItem(IDC_TAB_REALM);
	ctrl->Create(WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL | LVS_OWNERDRAWFIXED, rect, tab, wndId);
	m_lstCtrls[serverId] = ctrl;
	tab->AddTab(ctrl, display);

	ctrl->InsertColumn(0, _T("Realm Name"), LVCFMT_LEFT, 150);
	ctrl->InsertColumn(1, _T("Population"), LVCFMT_LEFT, 80);
	ctrl->InsertColumn(2, _T("Type"), LVCFMT_LEFT, 80);
	ctrl->InsertColumn(3, _T("Count"), LVCFMT_LEFT, 50);
	return ctrl;
}

void CRealmPage::UpdateList()
{
	int index = 0;
	map<CString, list<RealmType>>::iterator i = CConfig::instance.m_realmnames.find(CConfig::instance.m_strLocale);
	if (i != CConfig::instance.m_realmnames.end())
	{
		for (list<RealmType>::iterator j = i->second.begin(); j != i->second.end(); j++)
		{
			if (m_lstCtrls.find(j->index) == m_lstCtrls.end())
				CreateListCtrl(index++, j->index, j->realm);
		}
	}
	for (map<int, CListCtrlEx *>::iterator i = m_lstCtrls.begin(); i != m_lstCtrls.end(); i++)
		i->second->DeleteAllItems();
	IBNet *pBnet = ((CNewAccountWizard *)GetParent())->GetBNet();
	if (!pBnet)
		return;
	if (!pBnet->ListRealm())
		return;
	int count = pBnet->GetRealms(NULL, 0);
	if (count == 0)
		return;
	RealmInfo *realms = new RealmInfo[count];
	pBnet->GetRealms(realms, count);
	for (int i = 0; i < count; i++)
	{
		CString strDisplay;
		CListCtrlEx *listCtrl = NULL;
		map<int, CListCtrlEx *>::iterator j = m_lstCtrls.find(realms[i].site);
		if (j == m_lstCtrls.end())
		{
			strDisplay.Format(_T("%d"), realms[i].site);
			listCtrl = CreateListCtrl(index++, realms[i].site, strDisplay);
		}
		else
			listCtrl = j->second;
		int line = listCtrl->GetItemCount();
		int count = pBnet->GetCharacterCount(&realms[i]);

		TCHAR realm[0x40] = { 0 };
		MultiByteToWideChar(CP_UTF8, 0, realms[i].name, -1, realm, sizeof(realm));
		if (count > 0 || CConfig::instance.m_strLastRealm == realm)
			line = 0;
		line = listCtrl->InsertItem(line, _T(""));
		listCtrl->SetItemText(line, 0, realm);
		strDisplay.Format(_T("%d%s"), realms[i].population * 1000, realms[i].locked ? _T(" - Locked") : _T(""));
		listCtrl->SetItemText(line, 1, strDisplay);
		listCtrl->SetItemText(line, 2, realms[i].pvp ? _T("PVP") : _T("Normal"));
		if (count > 0)
		{
			strDisplay.Format(_T("%d"), count);
			listCtrl->SetItemText(line, 3, strDisplay);
		}
	}
	delete[] realms;
}


BEGIN_MESSAGE_MAP(CRealmPage, CPropertyPage)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CRealmPage message handlers


BOOL CRealmPage::OnSetActive()
{
	// TODO: Add your specialized code here and/or call the base class
	CPropertySheet* pParent = (CPropertySheet*)GetParent(); // 获得属性表的指针
	pParent->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT); // 设置属性表的显示按钮只为下一步
	UpdateList();

	return CPropertyPage::OnSetActive();
}


//BOOL CRealmPage::OnInitDialog()
//{
//	CPropertyPage::OnInitDialog();
//
//	// TODO:  Add extra initialization here
//
//	return TRUE;  // return TRUE unless you set the focus to a control
//	// EXCEPTION: OCX Property Pages should return FALSE
//}


BOOL CRealmPage::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


int CRealmPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CPropertyPage::OnCreate(lpCreateStruct) == -1)
		return -1;

	RECT rect = { 0, 0, 0, 0 };
	m_wndTab.Create(CMFCTabCtrl::STYLE_3D_VS2005, rect, this, IDC_TAB_REALM);
	// TODO:  Add your specialized creation code here

	return 0;
}


void CRealmPage::OnSize(UINT nType, int cx, int cy)
{
	CPropertyPage::OnSize(nType, cx, cy);

	CRect rect(0, 0, cx, cy);
	m_wndTab.SetWindowPos(NULL, -1, -1, cx, cy, SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
	// TODO: Add your message handler code here
}


LRESULT CRealmPage::OnWizardNext()
{
	// TODO: Add your specialized code here and/or call the base class
	IBNet *pBnet = ((CNewAccountWizard *)GetParent())->GetBNet();
	if (!pBnet)
		return 0;
	CListCtrlEx *list = (CListCtrlEx *)m_wndTab.GetActiveWnd();
	
	POSITION pos = list->GetFirstSelectedItemPosition();
	if (pos)
	{
		int iItem = list->GetNextSelectedItem(pos);
		CString selected = list->GetItemText(iItem, 0);
		((CNewAccountWizard *)GetParent())->SelectRealm(selected);
	}
	return 0;
}
