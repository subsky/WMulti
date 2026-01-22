#pragma once

#include "Resource.h"
#include "ListCtrlEx.h"
#include "Bot.h"


#define WM_BOT_NEW WM_USER + 0x800
#define WM_BOT_OPENFILE WM_BOT_NEW + 1
#define WM_BOT_MESSAGE WM_BOT_OPENFILE + 1
#define WM_BOT_DOACTION WM_BOT_MESSAGE + 1


struct BotSchedule
{
	BotSchedule() : m_pBot(NULL), m_nStatus(0) {};
	BotSchedule(CBot *pBot, int nStatus) : m_pBot(pBot), m_nStatus(nStatus) {};
	CBot *m_pBot;
	int m_nStatus;
};

class CBotViewToolBar : public CMFCToolBar
{
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CBotView :
	public CDockablePane
{
public:
	CBotView(void);
	~CBotView(void);

	void OnChangeVisualStyle();
	void AdjustLayout();

protected:
	void FillListView();


	CListCtrlEx m_wndList;
	CImageList m_ListImages;
	CBotViewToolBar m_wndToolBar;

	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg LRESULT OnNewBot(WPARAM lpszName, LPARAM);
	afx_msg LRESULT OnBotMessage(WPARAM lpszName, LPARAM);
	afx_msg LRESULT OnBotDoAction(WPARAM bot, LPARAM);
	afx_msg	void OnDblclkList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);

	DECLARE_MESSAGE_MAP()
};
