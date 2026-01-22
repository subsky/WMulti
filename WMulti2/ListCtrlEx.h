#pragma once

#include "afxcmn.h"

class CListCtrlEx :
	public CListCtrl
{
public:
	CListCtrlEx(void);
	~CListCtrlEx(void);

	void DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct );	

protected:
};
