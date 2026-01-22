#pragma once
#include "ListCtrlEx.h"


// CBotManageView

class CBotManageView : public CMFCTabCtrl
{
	DECLARE_DYNAMIC(CBotManageView)

public:
	CBotManageView();
	virtual ~CBotManageView();
	void AdjustLayout();

	CListCtrlEx m_wndBanList;
	CListCtrlEx m_wndGuildList;
	CListCtrlEx m_wndNormalList;
	CComboBox m_comBox;
	CComboBox m_comBoxModule;
	CComboBox m_comBoxParam;
	CComboBox m_comBoxHelper;
	CComboBox m_comBoxNetworkProvider;
	CEdit m_editState;

	void UpdateParamByModule(LPCTSTR module);

protected:
	void FillListView();

	enum
	{
		VIEWMODE_LFG = 1,
		VIEWMODE_GROUPLEVEL = 2,
	};
	DWORD m_mode;

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void OnNormalBotsItemchanged(NMHDR *pNMHDR, LRESULT *pResult);
};


class CBotManagerFrame : public CFrameWnd
{
public:
	CBotManagerFrame() {};
	DECLARE_DYNAMIC(CBotManagerFrame)
	DECLARE_MESSAGE_MAP()
	void OnDestroy()
	{
		delete this;
	}
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBmSave();
	CBotManageView m_view;

};

