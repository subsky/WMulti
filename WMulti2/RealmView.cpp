#include "StdAfx.h"
#include "Config.h"
#include "RealmView.h"
#include "Resource.h"
#include "WMultiDocument.h"

/////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CRealmListCtrl, CListCtrlEx)
	// ±ê×¼´òÓ¡ÃüÁî
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

void CRealmListCtrl::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CRealmView *pRealm = (CRealmView *)GetParent()->GetParent();
	CWMultiDocument *pDoc = (CWMultiDocument *)pRealm->GetDocument();
	POSITION pos = GetFirstSelectedItemPosition();
	if (pos) 
	{
		int iItem = GetNextSelectedItem(pos);
		CString selected = GetItemText(iItem, 0);
		//if (selected.CompareNoCase(pDoc->m_pBot->m_config.m_strRealm) != 0)
		{
			pDoc->m_pBot->m_config.m_strRealm = selected;
			pDoc->SetModifiedFlag();
			pDoc->DoFileSave();
			//now close window and document
			//pRealm->GetParent()->SendMessage(WM_CLOSE);
		}
	}
	else
		CListCtrlEx::OnLButtonDblClk(nFlags, point);
}

/////////////////////////////////////////////////////////////////
IMPLEMENT_DYNCREATE(CRealmView, CView)

BEGIN_MESSAGE_MAP(CRealmView, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()

CRealmView::CRealmView(void)
{
}

CRealmView::~CRealmView(void)
{
	for (map<int, CRealmListCtrl *>::iterator i = m_lstCtrls.begin(); i != m_lstCtrls.end(); i ++)
		delete i->second;
	m_lstCtrls.clear();
}
int CRealmView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	RECT rect = {0, 0, 0, 0};
	m_wndTab.Create(CMFCTabCtrl::STYLE_3D_VS2005, rect, this, IDC_LIST_EDIT);
	return 0;
}
void CRealmView::OnSize(UINT nType, int cx, int cy)
{
	CRect rect(0, 0, cx, cy);
	m_wndTab.SetWindowPos (NULL, -1, -1, cx, cy, SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
}
void CRealmView::OnDraw(CDC* pDC)
{
}
CRealmListCtrl *CRealmView::CreateListCtrl(int wndId, int serverId, LPCTSTR display)
{
	CRealmListCtrl *ctrl = new CRealmListCtrl();
	RECT rect = {0, 0, 0, 0};
	ctrl->Create(WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL | LVS_OWNERDRAWFIXED, rect, &m_wndTab, wndId);
	m_lstCtrls[serverId] = ctrl;
	m_wndTab.AddTab(ctrl, display);
		
	ctrl->InsertColumn(0, _T("Realm Name"), LVCFMT_LEFT, 300);
	ctrl->InsertColumn(1, _T("Population"), LVCFMT_LEFT, 200);
	ctrl->InsertColumn(2, _T("Type"), LVCFMT_LEFT, 100);
	ctrl->InsertColumn(3, _T("Count"), LVCFMT_LEFT, 100);
	return ctrl;
}
void CRealmView::OnInitialUpdate()
{
	int index = 0;
	map<CString, list<RealmType>>::iterator i = CConfig::instance.m_realmnames.find(((CWMultiDocument *)m_pDocument)->m_pBot->m_config.m_strLocale);
	if (i != CConfig::instance.m_realmnames.end())
	{
		for (list<RealmType>::iterator j = i->second.begin(); j != i->second.end(); j ++)
			CreateListCtrl(index ++, j->index, j->realm);
	}
	int count = ((CWMultiDocument *)m_pDocument)->GetRealms(NULL, 0);
	if (count == 0)
		return;
	RealmInfo *realms = new RealmInfo[count];
	((CWMultiDocument *)m_pDocument)->GetRealms(realms, count);
	for (int i = 0; i < count; i ++)
	{
		CString strDisplay;
		CListCtrlEx *listCtrl = NULL;
		map<int, CRealmListCtrl *>::iterator j = m_lstCtrls.find(realms[i].timezone);
		if (j == m_lstCtrls.end())
		{
			strDisplay.Format(_T("%d"), realms[i].timezone);
			listCtrl = CreateListCtrl(index ++, realms[i].timezone, strDisplay);
		}
		else
			listCtrl = j->second;
		int line = listCtrl->GetItemCount();
		int count = ((CWMultiDocument *)m_pDocument)->GetCharacterCount(&realms[i]);
		if (count > 0)
			line = 0;
		line = listCtrl->InsertItem(line, _T(""));
		listCtrl->SetItemText(line, 0, (LPCTSTR)realms[i].name);
		strDisplay.Format(_T("%f%s"), realms[i].population * 1000, realms[i].locked ? _T(" - Locked") : _T(""));
		listCtrl->SetItemText(line, 1, strDisplay);
		listCtrl->SetItemText(line, 2, realms[i].pvp ? _T("PVP") : _T("Normal"));
		if (count > 0)
		{
			strDisplay.Format(_T("%d"), count);
			listCtrl->SetItemText(line, 3, strDisplay);
		}
	}
	delete [] realms;
}