#pragma once

#include "ListCtrlEx.h"
#include <map>

using namespace std;

// CRealmPage dialog
class CRealmPage : public CPropertyPage
{
	DECLARE_DYNAMIC(CRealmPage)

public:
	CRealmPage();
	virtual ~CRealmPage();

	CListCtrlEx *CreateListCtrl(int wndId, int serverId, LPCTSTR display);
	// Dialog Data
	enum { IDD = IDD_REALMPAGE };

	void UpdateList();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	map<int, CListCtrlEx *> m_lstCtrls;
	CMFCTabCtrl m_wndTab;

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnSetActive();
//	virtual BOOL OnInitDialog();
	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual LRESULT OnWizardNext();
};
