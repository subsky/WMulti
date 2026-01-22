
// WMultiView.cpp : CWMultiView 类的实现
//

#include "stdafx.h"
#include "WMulti.h"

#include "WMultiDocument.h"
#include "WMultiView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CWMultiView

IMPLEMENT_DYNCREATE(CWMultiView, CListView)

BEGIN_MESSAGE_MAP(CWMultiView, CListView)
	// 标准打印命令
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_COMMAND(ID_FILE_PRINT, &CListView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CListView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CWMultiView::OnFilePrintPreview)
END_MESSAGE_MAP()

// CWMultiView 构造/析构

CWMultiView::CWMultiView()
{
	// TODO: 在此处添加构造代码

}

CWMultiView::~CWMultiView()
{
}

BOOL CWMultiView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式
	cs.style |= LVS_REPORT | LVS_SINGLESEL | LVS_OWNERDRAWFIXED;
	return CListView::PreCreateWindow(cs);
}
int CWMultiView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CListView::OnCreate(lpCreateStruct) == -1)
	return -1;

	RECT rect = {0, 0, 0, 0};
	m_wndEdit.Create(WS_CHILD | ES_LEFT | WS_BORDER, rect, this, IDC_LIST_EDIT);
	return 0;
}

// CWMultiView 绘制

void CWMultiView::OnDraw(CDC* pDC)
{
	CWMultiDocument* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 在此处为本机数据添加绘制代码
}

void CWMultiView::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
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
	CListCtrl &list = GetListCtrl();
	list.GetItem(&item);
	BOOL bSelected = item.state & LVIS_SELECTED;
	
	COLORREF color = (COLORREF)lpDIS->itemData;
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
	for(int nCol = 0; list.GetColumn(nCol,&lvc); nCol++)
	{
		rcCol.left = rcCol.right; 
		rcCol.right = rcCol.left + list.GetColumnWidth(nCol);
		HPEN hOldPen = (HPEN)::SelectObject(lpDIS->hDC, ::CreatePen(PS_SOLID, 1, color));
		HBRUSH hOldBrush = (HBRUSH)::SelectObject(lpDIS->hDC, ::CreateSolidBrush(color));
		::Rectangle(lpDIS->hDC, rcCol.left, rcCol.top, rcCol.right, rcCol.bottom);
		//::Rectangle(lpDIS->hDC, rcCol.left-1, rcCol.top-1, rcCol.right, rcCol.bottom);
		::DeleteObject(SelectObject(lpDIS->hDC, hOldBrush));
		::DeleteObject(SelectObject(lpDIS->hDC, hOldPen));

		//sText=MakeShortString(pDC , GetItemText(nItem, nCol), rcCol.Width());
		sText = list.GetItemText(nItem, nCol);
		pDC->DrawText(sText, -1, CRect::CRect(rcCol.left+3,rcCol.top,rcCol.right,rcCol.bottom-2), DT_LEFT);
	}
	pDC->RestoreDC(nOldDCMode);	
}



// CWMultiView 打印


void CWMultiView::OnFilePrintPreview()
{
	AFXPrintPreview(this);
}

BOOL CWMultiView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CWMultiView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CWMultiView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}

void CWMultiView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CWMultiDocument *pDoc = GetDocument();
	CListCtrl &list = GetListCtrl();
	POSITION pos = list.GetFirstSelectedItemPosition();
	if (pDoc->m_nStatus == CBot::ACCOUNT || pDoc->m_nStatus == CBot::CHARACTER)
	{
		if (pos) 
		{
			int iItem = list.GetNextSelectedItem(pos);
			CString selected = list.GetItemText(iItem, 0);
			if (selected.CompareNoCase(pDoc->m_nStatus == CBot::ACCOUNT ? pDoc->m_pBot->m_config.m_strWoWAccount : pDoc->m_pBot->m_config.m_strCharacter) != 0)
			{
				if (pDoc->m_nStatus == CBot::ACCOUNT)
					pDoc->m_pBot->m_config.m_strWoWAccount = selected;
				else
					pDoc->m_pBot->m_config.m_strCharacter = selected;
				m_pDocument->SetModifiedFlag();
				m_pDocument->DoFileSave();
				//now close window and document
				//GetParent()->SendMessage(WM_CLOSE);
			}
		}
	}
	else
		CListView::OnLButtonDblClk(nFlags, point);
}

void CWMultiView::OnRButtonUp(UINT nFlags, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CWMultiView::OnLButtonDown(UINT nFlags, CPoint point)
{
	UpdateText();

	LVHITTESTINFO info;
	info.pt = point;
	CListCtrl &list = GetListCtrl();
	if(list.SubItemHitTest(&info) != -1 && info.iSubItem == 1 && GetDocument()->m_nStatus == CBot::OPEN)
	{
		ShowEdit(info.iItem, info.iSubItem);
	}
	else
	{
		m_wndEdit.ShowWindow(0);
		CListView::OnLButtonDown(nFlags, point);
	}
}
void CWMultiView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == '\r')
	{
		if (m_wndEdit.IsWindowVisible())
		{
			UpdateText();
			m_wndEdit.ShowWindow(0);
		}
		else if (GetDocument()->m_nStatus != CBot::REALM)
		{
			CListCtrl &list = GetListCtrl();
			POSITION pos = list.GetFirstSelectedItemPosition();
			if (pos) 
			{
				int iItem = list.GetNextSelectedItem(pos);
				ShowEdit(iItem, 1);
			}
		}
	}
	else if (nChar == VK_ESCAPE)
		m_wndEdit.ShowWindow(0);
	else
		CListView::OnChar(nChar, nRepCnt, nFlags);

}
void CWMultiView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if ((nChar == VK_DOWN || nChar == VK_UP || nChar == VK_TAB) && m_wndEdit.IsWindowVisible())
	{
		UpdateText();
		CRect rect;
		m_wndEdit.GetWindowRect(&rect);
		ScreenToClient(&rect);
		CListCtrl &list = GetListCtrl();
		LVHITTESTINFO info;
		info.pt.x = (rect.left + rect.right) / 2;
		info.pt.y = (rect.top + rect.bottom) / 2;
		if(list.SubItemHitTest(&info) != -1)
		{
			if ((info.iItem == 0 && nChar == VK_UP) || (info.iItem == list.GetItemCount() - 1 && nChar == VK_DOWN))
			{
				//m_wndEdit.ShowWindow(0);
			}
			else
			{
				info.iItem += nChar == VK_UP ? -1 : 1;
				if (info.iItem == list.GetItemCount())
					info.iItem = 0;

				ShowEdit(info.iItem, info.iSubItem);
			}
		}
	}
	else
		CListView::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CWMultiView::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->hwnd == m_wndEdit)
	{
		if (pMsg->message == WM_CHAR || pMsg->message == WM_KEYDOWN)
		if (VK_RETURN == pMsg->wParam || VK_DOWN == pMsg->wParam || VK_UP == pMsg->wParam || VK_ESCAPE == pMsg->wParam || VK_TAB == pMsg->wParam)
		{
			pMsg->hwnd = m_hWnd;
		}
	}
	return CListView::PreTranslateMessage(pMsg);
}

void CWMultiView::ShowEdit(int item, int col)
{
	CListCtrl &list = GetListCtrl();
	CRect rect;
	list.GetSubItemRect(item, col, LVIR_BOUNDS, rect);

	CString text = list.GetItemText(item, col);
	m_wndEdit.SetWindowText(text);
	m_wndEdit.MoveWindow(&rect, TRUE);
	m_wndEdit.SetSel(MAKELONG(text.GetLength(), text.GetLength()));
	m_wndEdit.ShowWindow(1);
	LVITEM lvi;
	lvi.stateMask = LVIF_STATE;
	lvi.stateMask = LVIS_SELECTED;
	lvi.state = LVIS_SELECTED;
	list.SetItemState(item, &lvi);
	m_wndEdit.SetFocus();
}

void CWMultiView::UpdateText()
{
	if (!m_wndEdit.IsWindowVisible())
		return;
	CRect rect;
	m_wndEdit.GetWindowRect(&rect);
	ScreenToClient(&rect);
	CListCtrl &list = GetListCtrl();
	LVHITTESTINFO info;
	info.pt.x = (rect.left + rect.right) / 2;
	info.pt.y = (rect.top + rect.bottom) / 2;
	if(list.SubItemHitTest(&info) != -1)
	{
		CString text;
		m_wndEdit.GetWindowText(text);
		CString oldText = list.GetItemText(info.iItem, info.iSubItem);
		if (text.Compare(oldText) != 0)
		{
			CWMultiDocument *pDoc = GetDocument();
			if (pDoc->m_nStatus == CBot::OPEN)
			{
				(pDoc->m_pBot->m_config.*(CBotConfig::SetProperties[info.iItem]))(text);
				list.SetItemText(info.iItem, info.iSubItem, (pDoc->m_pBot->m_config.*(CBotConfig::GetProperties[info.iItem]))());
			}
			if (oldText.Compare(list.GetItemText(info.iItem, info.iSubItem)) != 0)
				m_pDocument->SetModifiedFlag();
		}
	}
}

void CWMultiView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
}

CWMultiDocument* CWMultiView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CWMultiDocument)));
	return (CWMultiDocument*)m_pDocument;
}

// CWMultiView 消息处理程序
void CWMultiView::OnInitialUpdate()
{
	CListCtrl &list = GetListCtrl();
	CWMultiDocument *pDoc = GetDocument();
	CBotConfig &config = pDoc->m_pBot->m_config;
	if (pDoc->m_nStatus == CBot::OPEN)
	{
		CString strProperties((LPCTSTR)IDS_PROPERTIES);
		CString strValues((LPCTSTR)IDS_VALUES);
		list.InsertColumn(0, strProperties, LVCFMT_LEFT, 300);
		list.InsertColumn(1, strValues, LVCFMT_LEFT, 300);
		//load config
		/////		
		CString strProperty;
		CString strValue;
		for (int i = 0; i < sizeof(CBotConfig::PropertyNames) / sizeof(int); i ++)
		{
			strProperty.LoadString(CBotConfig::PropertyNames[i]);
			strValue = (config.*(CBotConfig::GetProperties[i]))();
			list.InsertItem(i, _T(""));
			list.SetItemText(i, 0, strProperty);
			list.SetItemText(i, 1, strValue);
		}
	}
	else if (pDoc->m_nStatus == CBot::ACCOUNT)
	{
		CString strTitle((LPCTSTR)IDS_ACCOUNTS);
		list.InsertColumn(0, strTitle, LVCFMT_LEFT, 500);
		CString strAccounts[20];
		int num = GetDocument()->GetAccounts(strAccounts, 20);
		for (int i = 0; i < num; i ++)
		{
			list.InsertItem(i, _T(""));
			list.SetItemText(i, 0, strAccounts[i]);
		}
	}
	else if (pDoc->m_nStatus == CBot::CHARACTER)
	{
		CString strTitle((LPCTSTR)IDS_CHARACTERS);
		list.InsertColumn(0, strTitle, LVCFMT_LEFT, 500);
		CString strCharacters[20];
		int num = GetDocument()->GetCharacters(strCharacters, 20);
		for (int i = 0; i < num; i ++)
		{
			list.InsertItem(i, _T(""));
			list.SetItemText(i, 0, strCharacters[i]);
		}
	}

	CListView::OnInitialUpdate();
	//UpdateData();
}
