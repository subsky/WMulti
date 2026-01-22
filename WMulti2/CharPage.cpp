// CharPage.cpp : implementation file
//

#include "stdafx.h"
#include "WMulti.h"
#include "CharPage.h"
#include "NewAccountWizard.h"
#include "afxdialogex.h"
#include "SharedDefines.h"
#include "PlayerInfo.h"
#include "BotManager.h"


// CCharPage dialog

IMPLEMENT_DYNAMIC(CCharPage, CPropertyPage)

CCharPage::CCharPage()
	: CPropertyPage(CCharPage::IDD)
{

}

CCharPage::~CCharPage()
{
}

void CCharPage::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CCharPage, CPropertyPage)
	ON_BN_CLICKED(ID_CREATENEWCHAR, &CCharPage::OnBnClickedCreatenewchar)
	ON_BN_CLICKED(IDC_BUTTON_RANDOMNAME, &CCharPage::OnBnClickedButtonRandomname)
	ON_CBN_SELCHANGE(IDC_COMBO_CLASS, &CCharPage::OnCbnSelchangeComboClass)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_CHARACTERS, &CCharPage::OnLvnItemchangedListCharacters)
END_MESSAGE_MAP()


// CCharPage message handlers
void CCharPage::ListCharacters()
{
	IGame *pGame = ((CNewAccountWizard *)GetParent())->GetGame();
	if (!pGame)
		return;
	PlayerEnum players[50];
	int count = pGame->ListCharacters(players, 50);
	CListCtrl *chars = (CListCtrl *)GetDlgItem(IDC_LIST_CHARACTERS);
	chars->DeleteAllItems();
	for (uint32 i = 0; i < count; i++)
	{
		TCHAR name[0x40] = { 0 };
		MultiByteToWideChar(CP_UTF8, 0, players[i].m_name.c_str(), -1, name, sizeof(name));
		chars->InsertItem(i, _T(""));
		chars->SetItemText(i, 0, name);
		CString level;
		level.Format(_T("%d"), players[i].m_level);
		chars->SetItemText(i, 1, level);
	}
}

BOOL CCharPage::OnSetActive()
{
	// TODO: Add your specialized code here and/or call the base class
	CPropertySheet* pParent = (CPropertySheet*)GetParent(); // 获得属性表的指针
	pParent->SetWizardButtons(PSWIZB_BACK | PSWIZB_FINISH); // 设置属性表的显示按钮只为下一步
	
	ListCharacters();
	OnCbnSelchangeComboClass();

	return CPropertyPage::OnSetActive();
}


BOOL CCharPage::OnInitDialog()
{
	CPropertyPage::OnInitDialog();
	// TODO:  Add extra initialization here
	CComboBox *gender = (CComboBox *)GetDlgItem(IDC_COMBO_GENDER);
	int index = 0;
	gender->AddString(_T("Male"));
	gender->SetItemData(index++, GENDER_MALE);
	gender->AddString(_T("Female"));
	gender->SetItemData(index++, GENDER_FEMALE);
	srand(GetWoWTickCount());
	gender->SetCurSel(rand() % 2);
	CComboBox *klass = (CComboBox *)GetDlgItem(IDC_COMBO_CLASS);
	index = 0;
	klass->AddString(_T("Warrior"));
	klass->SetItemData(index++, CLASS_WARRIOR);
	klass->AddString(_T("Paladin"));
	klass->SetItemData(index++, CLASS_PALADIN);
	klass->AddString(_T("Hunter"));
	klass->SetItemData(index++, CLASS_HUNTER);
	klass->AddString(_T("Rogue"));
	klass->SetItemData(index++, CLASS_ROGUE);
	klass->AddString(_T("Priest"));
	klass->SetItemData(index++, CLASS_PRIEST);
	klass->AddString(_T("DeathKnight"));
	klass->SetItemData(index++, CLASS_DEATH_KNIGHT);
	klass->AddString(_T("Shaman"));
	klass->SetItemData(index++, CLASS_SHAMAN);
	klass->AddString(_T("Mage"));
	klass->SetItemData(index++, CLASS_MAGE);
	klass->AddString(_T("Warlock"));
	klass->SetItemData(index++, CLASS_WARLOCK);
	klass->AddString(_T("Monk"));
	klass->SetItemData(index++, CLASS_MONK);
	klass->AddString(_T("Druid"));
	klass->SetItemData(index++, CLASS_DRUID);
	klass->SetCurSel(1);
	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_RACE);
	index = 0;
	race->AddString(_T("Human"));
	race->SetItemData(index++, RACE_HUMAN);
	race->AddString(_T("Orc"));
	race->SetItemData(index++, RACE_ORC);
	race->AddString(_T("Dwarf"));
	race->SetItemData(index++, RACE_DWARF);
	race->AddString(_T("Nightelf"));
	race->SetItemData(index++, RACE_NIGHTELF);
	race->AddString(_T("Undead"));
	race->SetItemData(index++, RACE_UNDEAD_PLAYER);
	race->AddString(_T("Tauren"));
	race->SetItemData(index++, RACE_TAUREN);
	race->AddString(_T("Gnome"));
	race->SetItemData(index++, RACE_GNOME);
	race->AddString(_T("Troll"));
	race->SetItemData(index++, RACE_TROLL);
	race->AddString(_T("Goblin"));
	race->SetItemData(index++, RACE_GOBLIN);
	race->AddString(_T("Bloodelf"));
	race->SetItemData(index++, RACE_BLOODELF);
	race->AddString(_T("Draenei"));
	race->SetItemData(index++, RACE_DRAENEI);
	race->AddString(_T("Worgen"));
	race->SetItemData(index++, RACE_WORGEN);
	race->SetCurSel(0);


	CListCtrl *chars = (CListCtrl *)GetDlgItem(IDC_LIST_CHARACTERS);
	chars->InsertColumn(0, _T("Characters"), LVCFMT_LEFT, 150);
	chars->InsertColumn(1, _T("Level"), LVCFMT_LEFT, 50);

	chars->ModifyStyleEx(0, LVS_EX_FULLROWSELECT);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CCharPage::OnBnClickedCreatenewchar()
{
	// TODO: Add your control notification handler code here
	CString strName;
	GetDlgItemText(IDC_EDIT_NAME, strName);
	if (strName.GetLength() == 0)
	{
		MessageBox(_T("user name cant's be empty"), _T("warning"), MB_OK);
		return;
	}
	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_RACE);
	int index = race->GetCurSel();
	uint32 nRace = (uint32)race->GetItemData(index);
	CComboBox *gender = (CComboBox *)GetDlgItem(IDC_COMBO_GENDER);
	index = gender->GetCurSel();
	uint32 nGender = (uint32)gender->GetItemData(index);
	CComboBox *klass = (CComboBox *)GetDlgItem(IDC_COMBO_CLASS);
	index = klass->GetCurSel();
	uint32 nKlass = (uint32)klass->GetItemData(index);

	IGame *pGame = ((CNewAccountWizard *)GetParent())->GetGame();
	if (!pGame)
		return;
	srand(GetWoWTickCount());
	CHAR name[0x64] = { 0 };
	WideCharToMultiByte(CP_UTF8, 0, strName, -1, name, sizeof(name), NULL, NULL);
	if (pGame->CreateCharacter(name, nRace, nKlass, rand() % 2, rand() % 3, rand() % 3, rand() % 3, rand() % 3, rand() % 3, 0) != CHAR_CREATE_SUCCESS)
		return;
	ListCharacters();
}


void CCharPage::OnBnClickedButtonRandomname()
{
	// TODO: Add your control notification handler code here
	IGame *pGame = ((CNewAccountWizard *)GetParent())->GetGame();
	if (!pGame)
		return;
	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_RACE);
	int index = race->GetCurSel();
	uint32 nRace = (uint32)race->GetItemData(index);
	CComboBox *gender = (CComboBox *)GetDlgItem(IDC_COMBO_GENDER);
	index = gender->GetCurSel();
	uint32 nGender = (uint32)gender->GetItemData(index);

	CHAR name[0x64] = { 0 };
	int len = pGame->GenerateRandomName(name, nRace, nGender, sizeof(name));
	if (len)
	{
		TCHAR tname[0x64] = { 0 };
		MultiByteToWideChar(CP_UTF8, 0, name, -1, tname, sizeof(tname));
		SetDlgItemText(IDC_EDIT_NAME, tname);
	}
}


BOOL CCharPage::OnWizardFinish()
{
	// TODO: Add your specialized code here and/or call the base class
	CListCtrl *chars = (CListCtrl *)GetDlgItem(IDC_LIST_CHARACTERS);
	if (chars->GetItemCount() == 0)
	{
		MessageBox(_T("No character available!"), _T("No char!"), MB_OK);
		return FALSE;
	}

	CBotConfig *config = ((CNewAccountWizard *)GetParent())->GetBotConfig();
	CString strName;
	GetDlgItemText(IDC_EDIT_NAME, strName);
	config->m_strCharacter = strName;
	CComboBox *spec = (CComboBox *)GetDlgItem(IDC_COMBO_SPEC);
	config->m_nClassSpec = spec->GetItemData(spec->GetCurSel());
	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_RACE);
	config->m_nRace = (uint32)race->GetItemData(race->GetCurSel());
	CBotManager::instance.Save(config);
	return CPropertyPage::OnWizardFinish();
}


void CCharPage::OnCbnSelchangeComboClass()
{
	// TODO: Add your control notification handler code here
	CComboBox *klass = (CComboBox *)GetDlgItem(IDC_COMBO_CLASS);
	int index = klass->GetCurSel();
	uint32 nKlass = (uint32)klass->GetItemData(index);
	CComboBox *spec = (CComboBox *)GetDlgItem(IDC_COMBO_SPEC);
	spec->ResetContent();

	if (nKlass == CLASS_WARRIOR)
	{
		int index = 0;
		spec->AddString(_T("Arms"));
		spec->SetItemData(index++, TALENT_SPEC_WARRIOR_ARMS);
		spec->AddString(_T("Fury"));
		spec->SetItemData(index++, TALENT_SPEC_WARRIOR_FURY);
		spec->AddString(_T("Protection"));
		spec->SetItemData(index++, TALENT_SPEC_WARRIOR_PROTECTION);
	}
	else if (nKlass == CLASS_PALADIN)
	{
		int index = 0;
		spec->AddString(_T("Holy"));
		spec->SetItemData(index++, TALENT_SPEC_PALADIN_HOLY);
		spec->AddString(_T("Protection"));
		spec->SetItemData(index++, TALENT_SPEC_PALADIN_PROTECTION);
		spec->AddString(_T("Retribution"));
		spec->SetItemData(index++, TALENT_SPEC_PALADIN_RETRIBUTION);
	}
	else if (nKlass == CLASS_HUNTER)
	{
		int index = 0;
		spec->AddString(_T("Beastmaster"));
		spec->SetItemData(index++, TALENT_SPEC_HUNTER_BEASTMASTER);
		spec->AddString(_T("Marksman"));
		spec->SetItemData(index++, TALENT_SPEC_HUNTER_MARKSMAN);
		spec->AddString(_T("Survival"));
		spec->SetItemData(index++, TALENT_SPEC_HUNTER_SURVIVAL);
	}
	else if (nKlass == CLASS_ROGUE)
	{
		int index = 0;
		spec->AddString(_T("Assassination"));
		spec->SetItemData(index++, TALENT_SPEC_ROGUE_ASSASSINATION);
		spec->AddString(_T("Combat"));
		spec->SetItemData(index++, TALENT_SPEC_ROGUE_COMBAT);
		spec->AddString(_T("Subtlety"));
		spec->SetItemData(index++, TALENT_SPEC_ROGUE_SUBTLETY);
	}
	else if (nKlass == CLASS_PRIEST)
	{
		int index = 0;
		spec->AddString(_T("Discipline"));
		spec->SetItemData(index++, TALENT_SPEC_PRIEST_DISCIPLINE);
		spec->AddString(_T("Holy"));
		spec->SetItemData(index++, TALENT_SPEC_PRIEST_HOLY);
		spec->AddString(_T("Shadow"));
		spec->SetItemData(index++, TALENT_SPEC_PRIEST_SHADOW);
	}
	else if (nKlass == CLASS_DEATH_KNIGHT)
	{
		int index = 0;
		spec->AddString(_T("Blood"));
		spec->SetItemData(index++, TALENT_SPEC_DEATHKNIGHT_BLOOD);
		spec->AddString(_T("Frost"));
		spec->SetItemData(index++, TALENT_SPEC_DEATHKNIGHT_FROST);
		spec->AddString(_T("Unholy"));
		spec->SetItemData(index++, TALENT_SPEC_DEATHKNIGHT_UNHOLY);
	}
	else if (nKlass == CLASS_SHAMAN)
	{
		int index = 0;
		spec->AddString(_T("Elemental"));
		spec->SetItemData(index++, TALENT_SPEC_SHAMAN_ELEMENTAL);
		spec->AddString(_T("Enhancement"));
		spec->SetItemData(index++, TALENT_SPEC_SHAMAN_ENHANCEMENT);
		spec->AddString(_T("Restoration"));
		spec->SetItemData(index++, TALENT_SPEC_SHAMAN_RESTORATION);
	}
	else if (nKlass == CLASS_MAGE)
	{
		int index = 0;
		spec->AddString(_T("Arcane"));
		spec->SetItemData(index++, TALENT_SPEC_MAGE_ARCANE);
		spec->AddString(_T("Fire"));
		spec->SetItemData(index++, TALENT_SPEC_MAGE_FIRE);
		spec->AddString(_T("Frost"));
		spec->SetItemData(index++, TALENT_SPEC_MAGE_FROST);
	}
	else if (nKlass == CLASS_WARLOCK)
	{
		int index = 0;
		spec->AddString(_T("Affliction"));
		spec->SetItemData(index++, TALENT_SPEC_WARLOCK_AFFLICTION);
		spec->AddString(_T("Demonology"));
		spec->SetItemData(index++, TALENT_SPEC_WARLOCK_DEMONOLOGY);
		spec->AddString(_T("Destruction"));
		spec->SetItemData(index++, TALENT_SPEC_WARLOCK_DESTRUCTION);
	}
	else if (nKlass == CLASS_MONK)
	{
		int index = 0;
		spec->AddString(_T("Brewmaster"));
		spec->SetItemData(index++, TALENT_SPEC_MONK_BREWMASTER);
		spec->AddString(_T("Battledancer"));
		spec->SetItemData(index++, TALENT_SPEC_MONK_BATTLEDANCER);
		spec->AddString(_T("Mistweaver"));
		spec->SetItemData(index++, TALENT_SPEC_MONK_MISTWEAVER);
	}
	else if (nKlass == CLASS_DRUID)
	{
		int index = 0;
		spec->AddString(_T("Balance"));
		spec->SetItemData(index++, TALENT_SPEC_DRUID_BALANCE);
		spec->AddString(_T("Cat"));
		spec->SetItemData(index++, TALENT_SPEC_DRUID_CAT);
		spec->AddString(_T("Bear"));
		spec->SetItemData(index++, TALENT_SPEC_DRUID_BEAR);
		spec->AddString(_T("Restoration"));
		spec->SetItemData(index++, TALENT_SPEC_DRUID_RESTORATION);
	}
	spec->SetCurSel(0);
}


void CCharPage::OnLvnItemchangedListCharacters(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	if (pNMLV->uChanged != LVIF_STATE || !pNMLV->uNewState)
		return;
	// TODO: Add your control notification handler code here
	CListCtrl *chars = (CListCtrl *)GetDlgItem(IDC_LIST_CHARACTERS);
	int nIndex = chars->GetSelectionMark();//获取选中的行
	CString strName = chars->GetItemText(nIndex, 0);
	SetDlgItemText(IDC_EDIT_NAME, strName);


	IGame *pGame = ((CNewAccountWizard *)GetParent())->GetGame();
	if (!pGame)
		return;

	CComboBox *race = (CComboBox *)GetDlgItem(IDC_COMBO_RACE);
	CComboBox *klass = (CComboBox *)GetDlgItem(IDC_COMBO_CLASS);
	CComboBox *spec = (CComboBox *)GetDlgItem(IDC_COMBO_SPEC);

	PlayerEnum players[50];
	int count = pGame->ListCharacters(players, 50);
	for (uint32 i = 0; i < count; i++)
	{
		TCHAR name[0x40] = { 0 };
		MultiByteToWideChar(CP_UTF8, 0, players[i].m_name.c_str(), -1, name, sizeof(name));
		if (strName == name)
		{
			for (int j = 0; j < klass->GetCount(); j++)
			{
				if (klass->GetItemData(j) == players[i].m_class)
				{
					klass->SetCurSel(j);
					OnCbnSelchangeComboClass();
					break;
				}
			}
			for (int j = 0; j < race->GetCount(); j++)
			{
				if (race->GetItemData(j) == players[i].m_race)
				{
					race->SetCurSel(j);
					break;
				}
			}
		}
	}

	*pResult = 0;
}
