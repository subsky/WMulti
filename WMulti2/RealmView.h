#pragma once

#include "ListCtrlEx.h"

class CRealmListCtrl : public CListCtrlEx
{
public:
	CRealmListCtrl() {};
	virtual ~CRealmListCtrl() {};
protected:
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

class CRealmView : public CView
{
public:
	DECLARE_DYNCREATE(CRealmView)
	CRealmView(void);
	virtual ~CRealmView(void);

	virtual void OnDraw(CDC* pDC);


protected:
	CMFCTabCtrl m_wndTab;

	CRealmListCtrl *CreateListCtrl(int wndId, int serverId, LPCTSTR display);

	map<int, CRealmListCtrl *> m_lstCtrls;

	virtual void OnInitialUpdate();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	DECLARE_MESSAGE_MAP()
};
