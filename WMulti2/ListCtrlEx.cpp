#include "StdAfx.h"
#include "ListCtrlEx.h"

CListCtrlEx::CListCtrlEx(void)
{
}

CListCtrlEx::~CListCtrlEx(void)
{
}

void CListCtrlEx::DrawItem(LPDRAWITEMSTRUCT lpDIS)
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
	GetItem(&item);
	BOOL bSelected = item.state & LVIS_SELECTED;

	COLORREF color = ::GetSysColor(COLOR_WINDOW);
	if(bSelected)
	{
		color = ::GetSysColor(COLOR_HIGHLIGHT);
		pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
	}
	else
		pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));

	LV_COLUMN lvc;
	lvc.mask=LVCF_FMT|LVCF_WIDTH;

	rcCol.right = rcCol.left; 
	for(int nCol=0; GetColumn(nCol,&lvc); nCol++)
	{
		rcCol.left = rcCol.right; 
		rcCol.right = rcCol.left + GetColumnWidth(nCol);
		HPEN hOldPen = (HPEN)::SelectObject(lpDIS->hDC, ::CreatePen(PS_SOLID, 1, color));
		HBRUSH hOldBrush = (HBRUSH)::SelectObject(lpDIS->hDC, ::CreateSolidBrush(color));
		::Rectangle(lpDIS->hDC, rcCol.left, rcCol.top, rcCol.right, rcCol.bottom);
		//::Rectangle(lpDIS->hDC, rcCol.left-1, rcCol.top-1, rcCol.right, rcCol.bottom);
		::DeleteObject(SelectObject(lpDIS->hDC, hOldBrush));
		::DeleteObject(SelectObject(lpDIS->hDC, hOldPen));

		//sText=MakeShortString(pDC , GetItemText(nItem, nCol), rcCol.Width());
		sText = GetItemText(nItem, nCol);
		pDC->DrawText(sText, -1, CRect::CRect(rcCol.left+3,rcCol.top,rcCol.right,rcCol.bottom-2), DT_LEFT);
	}
	pDC->RestoreDC(nOldDCMode);	
}

