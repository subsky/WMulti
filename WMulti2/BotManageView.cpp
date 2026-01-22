// BotManageView.cpp : implementation file
//

#include "stdafx.h"
#include "WMulti.h"
#include "BotManageView.h"
#include "BotManager.h"
#include "PlayerInfo.h"


IMPLEMENT_DYNAMIC(CBotManagerFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CBotManagerFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_COMMAND(ID_BM_SAVE, &CBotManagerFrame::OnBmSave)
END_MESSAGE_MAP()

int CBotManagerFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	//EnableDocking(CBRS_ALIGN_ANY);

	//if (!m_view.Create(_T("Bot Manager"), this, CRect(0, 0, 300, 200), TRUE, ID_VIEW_BOTMANAGEVIEW, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI))
	//	return -1;
	//m_view.EnableDocking(CBRS_ALIGN_ANY);
	//DockPane(&m_view);
	if (!m_view.Create(CMFCTabCtrl::STYLE_FLAT, CRect(0, 0, 300, 200), this, ID_VIEW_BOTMANAGEVIEW))
		return -1;
	return 0;
}

void CBotManagerFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	CRect rectClient;
	GetClientRect(rectClient);

	m_view.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), rectClient.Height(), SWP_NOACTIVATE | SWP_NOZORDER);
}

void CBotManagerFrame::OnBmSave()
{
	// TODO: Add your command handler code here
	for (map<CString, CBot *>::iterator i = CBotManager::instance.m_bots.begin(); i != CBotManager::instance.m_bots.end(); i++)
	{
		i->second->SaveConfig(i->second->m_config.m_strIniFile, CBot::CLOSE);
	}
}

// CBotManageView

IMPLEMENT_DYNAMIC(CBotManageView, CMFCTabCtrl)

CBotManageView::CBotManageView()
{

}

CBotManageView::~CBotManageView()
{
}


BEGIN_MESSAGE_MAP(CBotManageView, CMFCTabCtrl)
	ON_WM_CREATE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_MANAGENORMAL, OnNormalBotsItemchanged)
	ON_WM_SIZE()
END_MESSAGE_MAP()



void CBotManageView::OnSize(UINT nType, int cx, int cy)
{
	CMFCTabCtrl::OnSize(nType, cx, cy);
	AdjustLayout();
}
void CBotManageView::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);
	//m_wndNormalList.SetWindowPos(NULL, rectClient.left - 1, rectClient.top - 1, rectClient.Width() + 2, rectClient.Height() + 2 - m_rectTabsArea.Height(), SWP_NOACTIVATE | SWP_NOZORDER);
	//m_wndGuildList.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + 1, rectClient.Width() - 2, rectClient.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER);
	//m_wndBanList.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + 1, rectClient.Width() - 2, rectClient.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}

// CBotManageView message handlers

int CBotManageView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMFCTabCtrl::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_bDrawFrame = FALSE;

	CRect rectDummy;
	rectDummy.SetRectEmpty();
	const DWORD dwViewStyle = WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL | LVS_OWNERDRAWFIXED;

	if (!m_wndBanList.CreateEx(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES, dwViewStyle, rectDummy, this, IDC_LIST_MANAGEBAN))
	{
		TRACE0("cant create list view\n");
		return -1;
	}
	if (!m_wndGuildList.CreateEx(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES, dwViewStyle, rectDummy, this, IDC_LIST_MANAGEGUILD))
	{
		TRACE0("cant create list view\n");
		return -1;
	}
	if (!m_wndNormalList.CreateEx(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES, dwViewStyle, rectDummy, this, IDC_LIST_MANAGENORMAL))
	{
		TRACE0("cant create list view\n");
		return -1;
	}
	//AddTab(&m_wndNormalList, TRUE, TRUE, FALSE);
	//AddTab(&m_wndGuildList, TRUE, FALSE, FALSE);
	//AddTab(&m_wndBanList, TRUE, FALSE, FALSE);
	AddTab(&m_wndNormalList, _T("Normal"));
	AddTab(&m_wndGuildList, _T("Guild"));
	AddTab(&m_wndBanList, _T("Ban"));

	m_comBox.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(0, 0, 40, 40), this, ID_COMBO_LEADER);
	//CBS_OEMCONVERT 实现可编辑  
	//CBS_DROPDOWN   产生一个下拉式框,小图标  
	//CBS_DROPDOWNLIST   图标代替单元格  
	m_comBox.SetFont(this->GetFont(), FALSE);
	m_comBox.ShowWindow(SW_HIDE);
	m_comBoxModule.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(0, 0, 40, 40), this, ID_COMBO_MODULE);
	m_comBoxModule.SetFont(this->GetFont(), FALSE);
	m_comBoxModule.ShowWindow(SW_HIDE);
	m_comBoxParam.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(0, 0, 40, 40), this, ID_COMBO_PARAM);
	m_comBoxParam.SetFont(this->GetFont(), FALSE);
	m_comBoxParam.ShowWindow(SW_HIDE);

	m_comBoxHelper.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(0, 0, 40, 40), this, ID_COMBO_HELPER);
	m_comBoxHelper.SetFont(this->GetFont(), FALSE);
	m_comBoxHelper.ShowWindow(SW_HIDE);

	m_comBoxNetworkProvider.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(0, 0, 40, 40), this, ID_COMBO_NETWORKPROVIDER);
	m_comBoxNetworkProvider.SetFont(this->GetFont(), FALSE);
	m_comBoxNetworkProvider.ShowWindow(SW_HIDE);

	m_editState.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 40, 40), this, ID_EDIT_STATE);
	m_editState.SetFont(this->GetFont(), FALSE);
	m_editState.ShowWindow(SW_HIDE);
	// 填入一些静态树视图数据(此处只需填入虚拟代码，而不是复杂的数据)
	FillListView();
	//AdjustLayout();
	// TODO:  Add your specialized creation code here

	return 0;
}

LPCTSTR SpecToString(DWORD spec)
{
	if (spec == TALENT_SPEC_MAGE_ARCANE)
		return _T("Mage-Arcane");
	if (spec == TALENT_SPEC_MAGE_FIRE)
		return _T("Mage-Fire");
	if (spec == TALENT_SPEC_MAGE_FROST)
		return _T("Mage-Frost");
	if (spec == TALENT_SPEC_PALADIN_HOLY)
		return _T("Paladin-Holy");
	if (spec == TALENT_SPEC_PALADIN_PROTECTION)
		return _T("Paladin-Protection");
	if (spec == TALENT_SPEC_PALADIN_RETRIBUTION)
		return _T("Paladin-Retribution");
	if (spec == TALENT_SPEC_WARRIOR_ARMS)
		return _T("Warrior-Arms");
	if (spec == TALENT_SPEC_WARRIOR_FURY)
		return _T("Warrior-Fury");
	if (spec == TALENT_SPEC_WARRIOR_PROTECTION)
		return _T("Warrior-Protection");
	if (spec == TALENT_SPEC_DRUID_BALANCE)
		return _T("Druid-Balance");
	if (spec == TALENT_SPEC_DRUID_CAT)
		return _T("Druid-Cat");
	if (spec == TALENT_SPEC_DRUID_BEAR)
		return _T("Druid-Bear");
	if (spec == TALENT_SPEC_DRUID_RESTORATION)
		return _T("Druid-Restoration");
	if (spec == TALENT_SPEC_DEATHKNIGHT_BLOOD)
		return _T("DeathKnight-Blood");
	if (spec == TALENT_SPEC_DEATHKNIGHT_FROST)
		return _T("DeathKnight-Frost");
	if (spec == TALENT_SPEC_DEATHKNIGHT_UNHOLY)
		return _T("DeathKnight-Unholy");
	if (spec == TALENT_SPEC_HUNTER_BEASTMASTER)
		return _T("Hunter-Beastmaster");
	if (spec == TALENT_SPEC_HUNTER_MARKSMAN)
		return _T("Hunter-Marksman");
	if (spec == TALENT_SPEC_HUNTER_SURVIVAL)
		return _T("Hunter-Survival");
	if (spec == TALENT_SPEC_PRIEST_DISCIPLINE)
		return _T("Priest-Discipline");
	if (spec == TALENT_SPEC_PRIEST_HOLY)
		return _T("Priest-Holy");
	if (spec == TALENT_SPEC_PRIEST_SHADOW)
		return _T("Priest-Shadow");
	if (spec == TALENT_SPEC_ROGUE_ASSASSINATION)
		return _T("Rogue-Assassination");
	if (spec == TALENT_SPEC_ROGUE_COMBAT)
		return _T("Rogue-Combat");
	if (spec == TALENT_SPEC_ROGUE_SUBTLETY)
		return _T("Rogue-Subtlety");
	if (spec == TALENT_SPEC_SHAMAN_ELEMENTAL)
		return _T("Shaman-Elemental");
	if (spec == TALENT_SPEC_SHAMAN_ENHANCEMENT)
		return _T("Shaman-Enhancement");
	if (spec == TALENT_SPEC_SHAMAN_RESTORATION)
		return _T("Shaman-Restoration");
	if (spec == TALENT_SPEC_WARLOCK_AFFLICTION)
		return _T("Warlock-Affliction");
	if (spec == TALENT_SPEC_WARLOCK_DEMONOLOGY)
		return _T("Warlock-Demonology");
	if (spec == TALENT_SPEC_WARLOCK_DESTRUCTION)
		return _T("Warlock-Destruction");
	if (spec == TALENT_SPEC_MONK_BREWMASTER)
		return _T("Monk-Brewmaster");
	if (spec == TALENT_SPEC_MONK_BATTLEDANCER)
		return _T("Monk-Battledancer");
	if (spec == TALENT_SPEC_MONK_MISTWEAVER)
		return _T("Monk-Mistweaver");
	return _T("");
}

void CBotManageView::FillListView()
{
	m_wndBanList.InsertColumn(0, CBot::HEADER[CBot::INDEX_ACCOUNT], LVCFMT_LEFT, 100);
	m_wndBanList.InsertColumn(1, CBot::HEADER[CBot::INDEX_WOWACCOUNT], LVCFMT_LEFT, 100);
	m_wndBanList.InsertColumn(2, CBot::HEADER[CBot::INDEX_REALM], LVCFMT_LEFT, 100);
	m_wndBanList.InsertColumn(3, CBot::HEADER[CBot::INDEX_CHARACTER], LVCFMT_LEFT, 100);
	int index = 0;
	for (map<CString, CBot *>::iterator i = CBotManager::instance.m_banBots.begin(); i != CBotManager::instance.m_banBots.end(); i++)
	{
		m_wndBanList.InsertItem(index, _T(""));
		m_wndBanList.SetItemText(index, 0, i->second->m_config.m_strBNetAccount);
		m_wndBanList.SetItemText(index, 1, i->second->m_config.m_strWoWAccount);
		m_wndBanList.SetItemText(index, 2, i->second->m_config.m_strRealm);
		m_wndBanList.SetItemText(index, 3, i->second->m_config.m_strCharacter);
		index++;
	}


	m_wndNormalList.InsertColumn(0, CBot::HEADER[CBot::INDEX_ACCOUNT], LVCFMT_LEFT, 150);
	m_wndNormalList.InsertColumn(1, CBot::HEADER[CBot::INDEX_WOWACCOUNT], LVCFMT_LEFT, 100);
	m_wndNormalList.InsertColumn(2, CBot::HEADER[CBot::INDEX_REALM], LVCFMT_LEFT, 100);
	m_wndNormalList.InsertColumn(3, CBot::HEADER[CBot::INDEX_CHARACTER], LVCFMT_LEFT, 100);
	m_wndNormalList.InsertColumn(4, _T("Spec"), LVCFMT_LEFT, 150);
	m_wndNormalList.InsertColumn(5, CBot::HEADER[CBot::INDEX_LEVEL], LVCFMT_LEFT, 80);
	m_wndNormalList.InsertColumn(6, _T("Group Leader"), LVCFMT_LEFT, 100);
	m_wndNormalList.InsertColumn(7, _T("Group Helper"), LVCFMT_LEFT, 100);
	m_wndNormalList.InsertColumn(8, _T("Module"), LVCFMT_LEFT, 150);
	m_wndNormalList.InsertColumn(9, _T("Parameter"), LVCFMT_LEFT, 150);
	m_wndNormalList.InsertColumn(10, _T("State"), LVCFMT_LEFT, 100);
	m_wndNormalList.InsertColumn(11, _T("Network Provider"), LVCFMT_LEFT, 200);
	index = 0;
	for (map<CString, CBot *>::iterator i = CBotManager::instance.m_bots.begin(); i != CBotManager::instance.m_bots.end(); i++)
	{
		m_wndNormalList.InsertItem(index, _T(""));
		m_wndNormalList.SetItemText(index, 0, i->second->m_config.m_strBNetAccount);
		m_wndNormalList.SetItemText(index, 1, i->second->m_config.m_strWoWAccount);
		m_wndNormalList.SetItemText(index, 2, i->second->m_config.m_strRealm);
		m_wndNormalList.SetItemText(index, 3, i->second->m_config.m_strCharacter);
		m_wndNormalList.SetItemText(index, 4, SpecToString(i->second->m_config.m_nClassSpec));
		CString level;
		level.Format(_T("%d"), i->second->m_config.m_nLevel);
		m_wndNormalList.SetItemText(index, 5, level);
		m_wndNormalList.SetItemText(index, 6, i->second->m_config.m_leader);
		m_wndNormalList.SetItemText(index, 7, i->second->m_config.m_groupHelper);
		m_wndNormalList.SetItemText(index, 8, i->second->m_config.m_strModule);
		m_wndNormalList.SetItemText(index, 9, i->second->m_config.m_strParam);
		m_wndNormalList.SetItemText(index, 10, i->second->m_config.m_strState);
		m_wndNormalList.SetItemText(index, 11, i->second->m_config.m_strNetProvider);

		m_wndNormalList.SetItemData(index, (DWORD_PTR)&i->second->m_config);
		index++;
	}

	m_wndGuildList.InsertColumn(0, CBot::HEADER[CBot::INDEX_ACCOUNT], LVCFMT_LEFT, 100);
	m_wndGuildList.InsertColumn(1, CBot::HEADER[CBot::INDEX_WOWACCOUNT], LVCFMT_LEFT, 100);
	m_wndGuildList.InsertColumn(2, CBot::HEADER[CBot::INDEX_REALM], LVCFMT_LEFT, 100);
	m_wndGuildList.InsertColumn(3, CBot::HEADER[CBot::INDEX_CHARACTER], LVCFMT_LEFT, 100);
	m_wndGuildList.InsertColumn(4, _T("Group Leader"), LVCFMT_LEFT, 100);
	index = 0;
	for (map<CString, CBot *>::iterator i = CBotManager::instance.m_guildBots.begin(); i != CBotManager::instance.m_guildBots.end(); i++)
	{
		m_wndGuildList.InsertItem(index, _T(""));
		m_wndGuildList.SetItemText(index, 0, i->second->m_config.m_strBNetAccount);
		m_wndGuildList.SetItemText(index, 1, i->second->m_config.m_strWoWAccount);
		m_wndGuildList.SetItemText(index, 2, i->second->m_config.m_strRealm);
		m_wndGuildList.SetItemText(index, 3, i->second->m_config.m_strCharacter);
		m_wndGuildList.SetItemText(index, 4, i->second->m_config.m_leader);
		index++;
	}
}
class CBotUpdateView : public UpdateView
{
public:
	CBotUpdateView(CBotManageView &view, CListCtrlEx &list) : m_view(view), m_list(list) {};
	virtual void Update(CBotConfig *config, LPCTSTR tag)
	{
		int count = m_list.GetItemCount();
		for (int i = 0; i < count; i++)
		{
			if (m_list.GetItemData(i) == (DWORD_PTR)config)
			{
				if (_tcscmp(_T("Leader"), tag) == 0)
				{
					m_list.SetItemText(i, 6, config->m_leader);
					if (::GetWindowLongPtr(m_view.m_comBox, GWLP_USERDATA) == (LONG_PTR)config)
						m_view.m_comBox.SetWindowText(config->m_leader);
				}
				if (_tcscmp(_T("Helper"), tag) == 0)
				{
					m_list.SetItemText(i, 7, config->m_groupHelper);
					if (::GetWindowLongPtr(m_view.m_comBoxHelper, GWLP_USERDATA) == (LONG_PTR)config)
						m_view.m_comBoxHelper.SetWindowText(config->m_groupHelper);
				}
				if (_tcscmp(_T("Module"), tag) == 0)
				{
					m_list.SetItemText(i, 8, config->m_strModule);
					m_view.UpdateParamByModule(config->m_strModule);
					if (::GetWindowLongPtr(m_view.m_comBoxModule, GWLP_USERDATA) == (LONG_PTR)config)
						m_view.m_comBoxModule.SetWindowText(config->m_strModule);
				}
				if (_tcscmp(_T("Param"), tag) == 0)
				{
					m_list.SetItemText(i, 9, config->m_strParam);
					//here we use m_comBoxParam to compare, coz param user data is special
					if (::GetWindowLongPtr(m_view.m_comBoxModule, GWLP_USERDATA) == (LONG_PTR)config)
						m_view.m_comBoxParam.SetWindowText(config->m_strParam);
				}
				if (_tcscmp(_T("State"), tag) == 0)
				{
					m_list.SetItemText(i, 10, config->m_strState);
					if (::GetWindowLongPtr(m_view.m_editState, GWLP_USERDATA) == (LONG_PTR)config)
						m_view.m_editState.SetWindowText(config->m_strState);
				}
				return;
			}
		}
	};
	CListCtrlEx &m_list;
	CBotManageView &m_view;
};
void CBotManageView::OnNormalBotsItemchanged(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	//LVIS_SELECTED
	if (pNMLV->uChanged != LVIF_STATE)
		return;
	if (pNMLV->uOldState & LVIS_SELECTED)
	{
		//save
		CBotUpdateView updater(*this, m_wndNormalList);
		CString leader;
		m_comBox.GetWindowText(leader);
		CBotConfig *config = (CBotConfig *)m_wndNormalList.GetItemData(pNMLV->iItem);
		m_wndNormalList.SetItemText(pNMLV->iItem, 6, leader);
		CBotManager::instance.ChangeLeader(CBotManager::instance.FindByCharacter(config->m_strCharacter), leader, &updater);
		::SetWindowLongPtr(m_comBox, GWLP_USERDATA, (LONG_PTR)0);
		m_comBox.ShowWindow(SW_HIDE);

		CString helper;
		m_comBoxHelper.GetWindowText(helper);
		m_wndNormalList.SetItemText(pNMLV->iItem, 7, helper);
		CBotManager::instance.ChangeHelper(CBotManager::instance.FindByCharacter(config->m_strCharacter), helper, &updater);
		::SetWindowLongPtr(m_comBoxHelper, GWLP_USERDATA, (LONG_PTR)0);
		m_comBoxHelper.ShowWindow(SW_HIDE);

		CString module;
		m_comBoxModule.GetWindowText(module);
		m_wndNormalList.SetItemText(pNMLV->iItem, 8, module);
		CBotManager::instance.ChangeModule(CBotManager::instance.FindByCharacter(config->m_strCharacter), module, &updater);
		::SetWindowLongPtr(m_comBoxModule, GWLP_USERDATA, (LONG_PTR)0);
		m_comBoxModule.ShowWindow(SW_HIDE);

		CString param;
		m_comBoxParam.GetWindowText(param);
		m_wndNormalList.SetItemText(pNMLV->iItem, 9, param);
		CBotManager::instance.ChangeParam(CBotManager::instance.FindByCharacter(config->m_strCharacter), param, &updater);
		::SetWindowLongPtr(m_comBoxParam, GWLP_USERDATA, (LONG_PTR)0);
		m_comBoxParam.ShowWindow(SW_HIDE);

		CString state;
		m_editState.GetWindowText(state);
		m_wndNormalList.SetItemText(pNMLV->iItem, 10, state);
		config->m_strState = state;
		CBotManager::instance.ChangeState(CBotManager::instance.FindByCharacter(config->m_strCharacter), state, &updater);
		::SetWindowLongPtr(m_editState, GWLP_USERDATA, (LONG_PTR)0);
		m_editState.ShowWindow(SW_HIDE);

		CString networkProvider;
		m_comBoxNetworkProvider.GetWindowText(networkProvider);
		m_wndNormalList.SetItemText(pNMLV->iItem, 11, networkProvider);
		config->m_strNetProvider = networkProvider;
		//CBotManager::instance.ChangeParam(CBotManager::instance.FindByCharacter(config->m_strCharacter), param, &updater);
		//::SetWindowLong(m_comBoxNetworkProvider, GWL_USERDATA, (LONG)0);
		m_comBoxNetworkProvider.ShowWindow(SW_HIDE);
	}
	else if (pNMLV->uNewState & LVIS_SELECTED)
	{
		/*if (m_Edit.m_hWnd != NULL)
		{
		CString  EditStr;
		m_Edit.GetWindowText(EditStr); //获取输入的内容
		m_list.SetItemText(m_Item, m_SubItem, EditStr); //m_Item,m_SubItem这两个变量的值是原来的单元格的值
		m_Edit.ShowWindow(SW_HIDE);
		}
		if (ComneedSave)
		{
		CString strCom;
		m_comBox.GetWindowText(strCom);
		m_list.SetItemText(m_ComItem, m_ComSubItem, strCom);
		}*/
		m_comBox.ResetContent();

		CBotConfig *config = (CBotConfig *)m_wndNormalList.GetItemData(pNMLV->iItem);
		int index = 0;
		for (map<CString, CBot *>::iterator i = CBotManager::instance.m_bots.begin(); i != CBotManager::instance.m_bots.end(); i++)
		{
			CBotConfig *pConfig = &i->second->m_config;
			if (pConfig->m_leader.GetLength() > 0)
			{
				if (pConfig->m_leader != pConfig->m_strCharacter)
					continue;
				if (m_mode == VIEWMODE_LFG && pConfig->m_members.size() > 4)
					continue;
				else if (m_mode == VIEWMODE_GROUPLEVEL && pConfig->m_members.size() > 3)
					continue;
			}
			m_comBox.AddString(pConfig->m_strCharacter);
			if (config->m_leader == pConfig->m_strCharacter)
				m_comBox.SetCurSel(index);
			index++;
		}

		//m_ComItem = pNMLV->iItem; //行数  
		//m_ComSubItem = pNMLV->iSubItem; //列数  
		CRect  ComRect;
		m_wndNormalList.GetSubItemRect(pNMLV->iItem, 6, LVIR_LABEL, ComRect);

		CString  ComstrItem;
		m_comBox.SetParent(&m_wndNormalList);
		ComstrItem = m_wndNormalList.GetItemText(pNMLV->iItem, 6);
		m_comBox.MoveWindow(&ComRect);
		m_comBox.SetWindowText(ComstrItem);  //当显示Combo Box控件时里面的内容为原来的内容,不然是空白的  
		::SetWindowLongPtr(m_comBox, GWLP_USERDATA, (LONG_PTR)config);
		m_comBox.ShowWindow(SW_SHOW);
		//m_comBox.SetFocus(); //设置焦点  
		m_wndNormalList.GetSubItemRect(pNMLV->iItem, 7, LVIR_LABEL, ComRect);
		m_comBoxHelper.SetParent(&m_wndNormalList);
		ComstrItem = m_wndNormalList.GetItemText(pNMLV->iItem, 7);
		m_comBoxHelper.MoveWindow(&ComRect);
		index = 0;
		m_comBoxHelper.ResetContent();
		for (map<CString, CBot *>::iterator i = CBotManager::instance.m_helperBots.begin(); i != CBotManager::instance.m_helperBots.end(); i++)
		{
			CBotConfig *pConfig = &i->second->m_config;
			m_comBoxHelper.AddString(pConfig->m_strCharacter);
			if (config->m_groupHelper == pConfig->m_strCharacter)
				m_comBoxHelper.SetCurSel(index);
			index++;
		}
		::SetWindowLongPtr(m_comBoxHelper, GWLP_USERDATA, (LONG_PTR)config);
		m_comBoxHelper.ShowWindow(SW_SHOW);

		m_comBoxModule.ResetContent();
		m_comBoxModule.AddString(_T("MonsterLevelup"));
		m_comBoxModule.AddString(_T("LookingForGroup"));
		m_wndNormalList.GetSubItemRect(pNMLV->iItem, 8, LVIR_LABEL, ComRect);
		m_comBoxModule.SetParent(&m_wndNormalList);
		ComstrItem = m_wndNormalList.GetItemText(pNMLV->iItem, 8);
		m_comBoxModule.MoveWindow(&ComRect);
		m_comBoxModule.SetWindowText(ComstrItem);  //当显示Combo Box控件时里面的内容为原来的内容,不然是空白的  
		::SetWindowLongPtr(m_comBoxModule, GWLP_USERDATA, (LONG_PTR)config);
		m_comBoxModule.ShowWindow(SW_SHOW);

		UpdateParamByModule(ComstrItem);
		m_wndNormalList.GetSubItemRect(pNMLV->iItem, 9, LVIR_LABEL, ComRect);
		m_comBoxParam.SetParent(&m_wndNormalList);
		ComstrItem = m_wndNormalList.GetItemText(pNMLV->iItem, 9);
		m_comBoxParam.MoveWindow(&ComRect);
		m_comBoxParam.SetWindowText(ComstrItem);  //当显示Combo Box控件时里面的内容为原来的内容,不然是空白的  
		//::SetWindowLongPtr(m_comBoxParam, GWL_USERDATA, (LONG_PTR)config);
		m_comBoxParam.ShowWindow(SW_SHOW);

		m_wndNormalList.GetSubItemRect(pNMLV->iItem, 10, LVIR_LABEL, ComRect);
		m_editState.SetParent(&m_wndNormalList);
		ComstrItem = m_wndNormalList.GetItemText(pNMLV->iItem, 10);
		m_editState.MoveWindow(&ComRect);
		m_editState.SetWindowText(ComstrItem);  //当显示Combo Box控件时里面的内容为原来的内容,不然是空白的  
		::SetWindowLongPtr(m_editState, GWLP_USERDATA, (LONG_PTR)config);
		m_editState.ShowWindow(SW_SHOW);

		m_comBoxNetworkProvider.ResetContent();
		m_comBoxNetworkProvider.AddString(_T(""));
		for (list<CString>::iterator i = CConfig::instance.m_availableNetProviders.begin(); i != CConfig::instance.m_availableNetProviders.end(); i++)
		{
			m_comBoxNetworkProvider.AddString(*i);
		}
		m_wndNormalList.GetSubItemRect(pNMLV->iItem, 11, LVIR_LABEL, ComRect);
		m_comBoxNetworkProvider.SetParent(&m_wndNormalList);
		ComstrItem = m_wndNormalList.GetItemText(pNMLV->iItem, 11);
		m_comBoxNetworkProvider.MoveWindow(&ComRect);
		m_comBoxNetworkProvider.SetWindowText(ComstrItem);  //当显示Combo Box控件时里面的内容为原来的内容,不然是空白的  
		::SetWindowLongPtr(m_comBoxNetworkProvider, GWLP_USERDATA, (LONG_PTR)config);
		m_comBoxNetworkProvider.ShowWindow(SW_SHOW);
	}
}

void CBotManageView::UpdateParamByModule(LPCTSTR module)
{
	LPCTSTR old = (LPCTSTR)::GetWindowLongPtr(m_comBoxParam, GWLP_USERDATA);
	if (old && _tcscmp(old, module) == 0)
		return;
	m_comBoxParam.ResetContent();
	if (_tcscmp(module, _T("MonsterLevelup")) == 0)
	{
		m_comBoxParam.AddString(_T("conf\\MonsterLevelA.xml"));
		::SetWindowLongPtr(m_comBoxParam, GWLP_USERDATA, (LONG_PTR)_T("MonsterLevelup"));
	}
	else if (_tcscmp(module, _T("LookingForGroup")) == 0)
	{
		m_comBoxParam.AddString(_T("Deadmines"));
		m_comBoxParam.AddString(_T("Shadowfang Keep"));
		::SetWindowLongPtr(m_comBoxParam, GWLP_USERDATA, (LONG_PTR)_T("LookingForGroup"));
	}
}
