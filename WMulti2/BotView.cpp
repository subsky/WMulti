#include "StdAfx.h"
#include "WMulti.h"
#include "BotView.h"
#include "BotManager.h"

BEGIN_MESSAGE_MAP(CBotView, CDockablePane)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_DRAWITEM()
	ON_WM_CONTEXTMENU()
	ON_MESSAGE(WM_BOT_NEW, &CBotView::OnNewBot)
	ON_MESSAGE(WM_BOT_MESSAGE, &CBotView::OnBotMessage)
	ON_MESSAGE(WM_BOT_DOACTION, &CBotView::OnBotDoAction)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_BOT, OnDblclkList)
END_MESSAGE_MAP()

CBotView::CBotView(void)
{
}

CBotView::~CBotView(void)
{
}


int CBotView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// 创建视图:
	const DWORD dwViewStyle = WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL | LVS_OWNERDRAWFIXED;

	if (!m_wndList.Create(dwViewStyle, rectDummy, this, IDC_LIST_BOT))
	{
		TRACE0("cant create list view\n");
		return -1;
	}
	m_wndList.ModifyStyleEx(0, LVS_EX_GRIDLINES);
	// 加载视图图像:
	//m_ListImages.Create(IDB_FILE_VIEW, 16, 0, RGB(255, 0, 255));
	//m_wndList.SetImageList(&m_FileViewImages, TVSIL_NORMAL);

	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_EXPLORER);
	m_wndToolBar.LoadToolBar(IDR_EXPLORER, 0, 0, TRUE /* 已锁定*/);

	OnChangeVisualStyle();

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));

	m_wndToolBar.SetOwner(this);

	// 所有命令将通过此控件路由，而不是通过主框架路由:
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);

	// 填入一些静态树视图数据(此处只需填入虚拟代码，而不是复杂的数据)
	FillListView();
	AdjustLayout();

	CBotManager::instance.m_hBotView = m_hWnd;

	SetTimer(1, 1000, NULL);

	return 0;
}

void CBotView::OnDestroy()
{
	CBotManager::instance.m_hBotView = NULL;
	
	/*int count = m_wndList.GetItemCount();
	for (int i = 0; i < count; i ++)
		delete (LPCTSTR)m_wndList.GetItemData(i);*/
	m_wndList.DeleteAllItems();
	CDockablePane::OnDestroy();
}

void CBotView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	//theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
	CPoint original = point;
	m_wndList.ScreenToClient(&point);
	LVHITTESTINFO lvinfo;
	lvinfo.pt = point;
	lvinfo.flags = LVHT_ABOVE;
	int nItem = m_wndList.SubItemHitTest(&lvinfo);
	if(nItem != -1)
	{
		CBot *bot = (CBot *)m_wndList.GetItemData(nItem);
		CMenu menu;
		menu.CreatePopupMenu();
		CString strItem;
		strItem.LoadString(IDS_START_BOT);
		menu.AppendMenu(MF_STRING, ID_START_BOT, strItem);

		strItem.LoadString(IDS_STOP_BOT);
		menu.AppendMenu(MF_STRING, ID_STOP_BOT, strItem);

		if (bot->GetGroup())
		{
			
			menu.AppendMenu(MF_SEPARATOR);
			
			strItem.LoadString(IDS_START_GROUPBOT);
			menu.AppendMenu(MF_STRING, ID_START_GROUPBOT, strItem);

			strItem.LoadString(IDS_STOP_GROUPBOT);
			menu.AppendMenu(MF_STRING, ID_STOP_GROUPBOT, strItem);
		}
		if (bot->IsStarted())
			menu.EnableMenuItem(ID_START_BOT, MF_GRAYED);
		else
			menu.EnableMenuItem(ID_STOP_BOT, MF_GRAYED);
		int nMenuResult = theApp.GetContextMenuManager()->TrackPopupMenu(menu, original.x, original.y, this);
		CGroup *group = NULL;
		switch (nMenuResult)
		{
		case ID_START_BOT:
			bot->Start(true);
			break;
		case ID_STOP_BOT:
			bot->Stop();
			break;
		case ID_START_GROUPBOT:
			group = bot->GetGroup();
			if (group)
			{
				for (list<CBot *>::iterator i = group->m_bots.begin(); i != group->m_bots.end(); i++)
				{
					(*i)->Start();
				}
			}
			break;
		case ID_STOP_GROUPBOT:
			group = bot->GetGroup();
			if (group)
			{
				for (list<CBot *>::iterator i = group->m_bots.begin(); i != group->m_bots.end(); i++)
				{
					(*i)->Stop();
				}
			}
			break;
		}
	}
	else
		CDockablePane::OnContextMenu(pWnd, original);
}

void CBotView::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDIS)
{
	if (nIDCtl != m_wndList.GetDlgCtrlID())
		return;
	int nItem=lpDIS->itemID;
	if(nItem == -1)
		return ;

	CRect rcCol = lpDIS->rcItem;
	CString sText;

	CDC* pDC = CDC::FromHandle(lpDIS->hDC);
	int nOldDCMode=pDC->SaveDC();

	LVITEM item;
	item.iItem = nItem;
	item.iSubItem = 0;
	item.mask = LVIF_IMAGE|LVIF_STATE;
	item.stateMask = 0XFFFF;
	m_wndList.GetItem(&item);
	BOOL bSelected = item.state & LVIS_SELECTED;
	
	COLORREF color = ((CBot *)lpDIS->itemData)->GetBackground();
	if (color == NULL)
	{
		if (bSelected)
			color = ::GetSysColor(COLOR_HIGHLIGHT);
		else
			color = ::GetSysColor(COLOR_WINDOW);
	}
	else if (bSelected)
		color = RGB((color & 0x00FF + 128) % 256,
					(((color & 0x00FF00) >> 8) + 128) % 256,
					(((color & 0x00FF0000) >> 16) + 128) % 256);

	if(bSelected)
		pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
	else
		pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));

	LV_COLUMN lvc;
	lvc.mask=LVCF_FMT|LVCF_WIDTH;

	rcCol.right = rcCol.left; 
	for(int nCol = 0; m_wndList.GetColumn(nCol,&lvc); nCol++)
	{
		rcCol.left = rcCol.right; 
		rcCol.right = rcCol.left + m_wndList.GetColumnWidth(nCol);
		HPEN hOldPen = (HPEN)::SelectObject(lpDIS->hDC, ::CreatePen(PS_SOLID, 1, color));
		HBRUSH hOldBrush = (HBRUSH)::SelectObject(lpDIS->hDC, ::CreateSolidBrush(color));
		::Rectangle(lpDIS->hDC, rcCol.left, rcCol.top, rcCol.right, rcCol.bottom);
		//::Rectangle(lpDIS->hDC, rcCol.left-1, rcCol.top-1, rcCol.right, rcCol.bottom);
		::DeleteObject(SelectObject(lpDIS->hDC, hOldBrush));
		::DeleteObject(SelectObject(lpDIS->hDC, hOldPen));

		//sText=MakeShortString(pDC , GetItemText(nItem, nCol), rcCol.Width());
		sText = m_wndList.GetItemText(nItem, nCol);
		pDC->DrawText(sText, -1, CRect::CRect(rcCol.left+3,rcCol.top,rcCol.right,rcCol.bottom-2), DT_LEFT);
	}
	pDC->RestoreDC(nOldDCMode);	
}


void CBotView::OnChangeVisualStyle()
{
	/*
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_EXPLORER_24 : IDR_EXPLORER, 0, 0, TRUE);

	m_ListImages.DeleteImageList();

	UINT uiBmpId = theApp.m_bHiColorIcons ? IDB_FILE_VIEW_24 : IDB_FILE_VIEW;

	CBitmap bmp;
	if (!bmp.LoadBitmap(uiBmpId))
	{
		TRACE(_T("无法加载位图: %x\n"), uiBmpId);
		ASSERT(FALSE);
		return;
	}

	BITMAP bmpObj;
	bmp.GetBitmap(&bmpObj);

	UINT nFlags = ILC_MASK;

	nFlags |= (theApp.m_bHiColorIcons) ? ILC_COLOR24 : ILC_COLOR4;

	m_ListImages.Create(16, bmpObj.bmHeight, nFlags, 0, 0);
	m_ListImages.Add(&bmp, RGB(255, 0, 255));

	m_wndList.SetImageList(&m_ListImages, TVSIL_NORMAL);*/
}

void CBotView::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndList.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + cyTlb + 1, rectClient.Width() - 2, rectClient.Height() - cyTlb - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}

void CBotView::FillListView()
{
	m_wndList.InsertColumn(CBot::INDEX_ACCOUNT, CBot::HEADER[CBot::INDEX_ACCOUNT],LVCFMT_LEFT,150);
	m_wndList.InsertColumn(CBot::INDEX_WOWACCOUNT, CBot::HEADER[CBot::INDEX_WOWACCOUNT],LVCFMT_LEFT,100);
	m_wndList.InsertColumn(CBot::INDEX_ACCOUNTINFO, CBot::HEADER[CBot::INDEX_ACCOUNTINFO],LVCFMT_LEFT,100);
	m_wndList.InsertColumn(CBot::INDEX_REALM, CBot::HEADER[CBot::INDEX_REALM],LVCFMT_LEFT,100);
	m_wndList.InsertColumn(CBot::INDEX_CHARACTER, CBot::HEADER[CBot::INDEX_CHARACTER],LVCFMT_LEFT,80);
	m_wndList.InsertColumn(CBot::INDEX_STATUS, CBot::HEADER[CBot::INDEX_STATUS],LVCFMT_LEFT,300);
	m_wndList.InsertColumn(CBot::INDEX_PING, CBot::HEADER[CBot::INDEX_PING],LVCFMT_LEFT,40);
	m_wndList.InsertColumn(CBot::INDEX_INGAME, CBot::HEADER[CBot::INDEX_INGAME],LVCFMT_LEFT,120);
	m_wndList.InsertColumn(CBot::INDEX_LEVEL, CBot::HEADER[CBot::INDEX_LEVEL], LVCFMT_LEFT, 50);
	m_wndList.InsertColumn(CBot::INDEX_HEALTH, CBot::HEADER[CBot::INDEX_HEALTH], LVCFMT_LEFT, 80);
	m_wndList.InsertColumn(CBot::INDEX_MANA, CBot::HEADER[CBot::INDEX_MANA],LVCFMT_LEFT,80);
	m_wndList.InsertColumn(CBot::INDEX_COINAGE, CBot::HEADER[CBot::INDEX_COINAGE],LVCFMT_LEFT,60);
	//m_wndList.InsertColumn(CBot::INDEX_TOTAL, CBot::HEADER[CBot::INDEX_TOTAL],LVCFMT_LEFT,60);
	//m_wndList.InsertColumn(CBot::INDEX_SUCCESS, CBot::HEADER[CBot::INDEX_SUCCESS],LVCFMT_LEFT,60);
	m_wndList.InsertColumn(CBot::INDEX_DEATH, CBot::HEADER[CBot::INDEX_DEATH],LVCFMT_LEFT,50);
	m_wndList.InsertColumn(CBot::INDEX_BAG, CBot::HEADER[CBot::INDEX_BAG],LVCFMT_LEFT,50);
	m_wndList.InsertColumn(CBot::INDEX_MAILLEFT, CBot::HEADER[CBot::INDEX_MAILLEFT],LVCFMT_LEFT,100);
}


void CBotView::OnPaint()
{
	CPaintDC dc(this); // 用于绘制的设备上下文

	CRect rect;
	m_wndList.GetWindowRect(rect);
	ScreenToClient(rect);

	rect.InflateRect(1, 1);
	dc.Draw3dRect(rect, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
}

void CBotView::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

/////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////

LRESULT CBotView::OnNewBot(WPARAM lpszName, LPARAM)
{
	CBot *pBot = (CBot *)lpszName;//CBotManager::instance.Find((LPCTSTR)lpszName);
	if (pBot)
	{
		int index = 0;
		int nCount = m_wndList.GetItemCount();
		for (; index < nCount; index ++)
		{
			//if (_tcsicmp((LPCTSTR)lpszName, (LPCTSTR)m_wndList.GetItemData(index)) == 0)
			if (lpszName == m_wndList.GetItemData(index))
				break;
		}
		if (index == nCount)
		{
			m_wndList.InsertItem(index, _T(""));
			m_wndList.SetItemData(index, lpszName);
			pBot->m_viewIndex = index;
		}
		//else
		//	delete (LPCTSTR)lpszName;
		for (int i = 0; i < CBot::TOTALCOUNT; i ++)
		{
			TCHAR message[512];
			(pBot->*(CBot::g_Messages[i]))(message);
			m_wndList.SetItemText(index, i, message);
		}
	}
	//else
	//	delete (LPCTSTR)lpszName;
	return 0;
}
LRESULT CBotView::OnBotMessage(WPARAM lpszName, LPARAM column)
{
	CBot *pBot = (CBot *)lpszName;//CBotManager::instance.Find((LPCTSTR)lpszName);
	if (pBot && column < CBot::TOTALCOUNT)
	{
		int nCount = m_wndList.GetItemCount();
		//for (int index = 0; index < nCount; index ++)
		{
			//if (_tcsicmp((LPCTSTR)lpszName, (LPCTSTR)m_wndList.GetItemData(index)) == 0)
			if (lpszName == m_wndList.GetItemData(pBot->m_viewIndex))
			{
				TCHAR message[512];
				(pBot->*(CBot::g_Messages[column]))(message);
				m_wndList.SetItemText(pBot->m_viewIndex, column, message);
				//break;
			}
		}
	}
	//delete (LPCTSTR)lpszName;
	return 0;
}
LRESULT CBotView::OnBotDoAction(WPARAM bot, LPARAM status)
{
	((CBot *)bot)->OnDoAction((int)status, status == CBot::RESTART ? ((CBot *)bot)->m_nRestartSeconds : ((CBot *)bot)->m_nWaitSeconds);
	return 0;
}

void CBotView::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent < 10)
	{
		if (nIDEvent == 1)
		{
			int nCount = m_wndList.GetItemCount();
			for (int index = 0; index < nCount; index ++)
			{
				CBot *pBot = (CBot *)m_wndList.GetItemData(index);
				TCHAR message[512];
				(pBot->*(CBot::g_Messages[CBot::INDEX_INGAME]))(message);
				m_wndList.SetItemText(index, CBot::INDEX_INGAME, message);
			}
		}
	}
	else
	{
		KillTimer(nIDEvent);
		BotSchedule *schedule = (BotSchedule *)nIDEvent;
		schedule->m_pBot->OnDoAction(schedule->m_nStatus, schedule->m_pBot->m_config.m_nGameRestTicks);
	}
}

void CBotView::OnDblclkList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	NMITEMACTIVATE *pItem = (NMITEMACTIVATE *)pNMHDR;
	if (pItem->iItem != -1) 
	{
		//LPCTSTR lpszName = (LPCTSTR)m_wndList.GetItemData(pItem->iItem);
		//CBot *pBot = CBotManager::instance.Find(lpszName);
		CBot *pBot = (CBot *)m_wndList.GetItemData(pItem->iItem);
		if (pBot)
			theApp.OpenDocumentFile(pBot->ToString());
	}
	*pResult = 0;
}