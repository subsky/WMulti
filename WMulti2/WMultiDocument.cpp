#include "StdAfx.h"
#include "WMultiDocument.h"
#include "BotManager.h"
#include "Resource.h"

IMPLEMENT_DYNCREATE(CWMultiDocument, CDocument)

BEGIN_MESSAGE_MAP(CWMultiDocument, CDocument)
END_MESSAGE_MAP()



CWMultiDocument::CWMultiDocument(void)
{
	m_pBot = NULL;
}

CWMultiDocument::~CWMultiDocument(void)
{
	if (m_pBot && m_pBot != CBotManager::instance.Find(m_pBot->ToString()))
		delete m_pBot;
}
void CWMultiDocument::SetModifiedFlag(BOOL bModified)
{
	if (m_bModified != bModified)
	{
		m_bModified = bModified;
		if (bModified)
		{
			SetTitle(GetTitle() + _T("*"));
		}
		else
		{
			CString title = GetTitle();
			if (title.GetLength() > 0 && title[title.GetLength() - 1] == _T('*'))
			{
				title.SetAt(title.GetLength() - 1, 0);
				SetTitle(title);
			}
		}
	}
}

void CWMultiDocument::SetPathName(LPCTSTR lpszPathName, BOOL bAddToMRU)
{
	CString strTitle = m_strTitle;
	CDocument::SetPathName(lpszPathName, FALSE);
	m_strTitle = strTitle;
}
BOOL CWMultiDocument::OnNewDocument()
{
	m_pBot = CBotManager::instance.New();
	m_nStatus = m_pBot->m_nStatus;
	return TRUE;
}

UINT AFXAPI AfxGetFileTitle(LPCTSTR lpszPathName, _Out_cap_(nMax) LPTSTR lpszTitle, UINT nMax);
BOOL CWMultiDocument::OnOpenDocument(LPCTSTR lpszPathName) 
{
	ASSERT(lpszPathName != NULL);//new bot
	m_pBot = CBotManager::instance.Find(lpszPathName);
	if (m_pBot == NULL)
	{
		TRACE(_T("Bot not found by name:%s\n"), lpszPathName);		
		return FALSE;
	}
	m_nStatus = m_pBot->m_nStatus;
	if (m_nStatus == CBot::CLOSE || m_nStatus == CBot::SCHEDULE || m_nStatus == CBot::WORKING)
		return FALSE;
	TCHAR szTitle[_MAX_FNAME] = {0};
	AfxGetFileTitle(m_pBot->m_config.m_strIniFile, szTitle, _MAX_FNAME);
	SetTitle((CString)(szTitle) + _T("-[") + m_pBot->m_config.m_strSection + _T("]"));
	return TRUE;
}
BOOL CWMultiDocument::OnSaveDocument(LPCTSTR lpszPathName)
{
	if (m_strPathName.GetLength() == 0) //new bot
	{
		m_pBot->SaveConfig(lpszPathName, m_nStatus);
		//for message only
		CBotManager::instance.Add(m_pBot);
		//m_pBot->
	}
	else
	{
		m_pBot->SaveConfig(lpszPathName, m_nStatus);
		CBotManager::instance.RefreshView(m_pBot);
	}
	SetModifiedFlag(FALSE);
	POSITION pos = GetFirstViewPosition();
	while (pos != NULL)
	{
		CView* pView = GetNextView(pos);
		pView->GetParentFrame()->PostMessage(WM_CLOSE);
	}
	CBotManager::instance.PostBotAction(m_pBot, m_nStatus);
	return TRUE;
}
void CWMultiDocument::OnCloseDocument()
{
	CDocument::OnCloseDocument();
}

BOOL CWMultiDocument::SaveModified()
{
	if (!IsModified())
		return TRUE;        // ok to continue

	// get name/title of document
	TCHAR strTitle[_MAX_PATH] = {0};
	_tcscpy(strTitle, GetTitle());
	if (_tcslen(strTitle) > 0 && strTitle[_tcslen(strTitle) - 1] == _T('*'))
		strTitle[_tcslen(strTitle) - 1] = 0;

	CString prompt;
	AfxFormatString1(prompt, AFX_IDP_ASK_TO_SAVE, strTitle);
	switch (AfxMessageBox(prompt, MB_YESNOCANCEL, AFX_IDP_ASK_TO_SAVE))
	{
	case IDCANCEL:
		return FALSE;       // don't continue

	case IDYES:
		// If so, either Save or Update, as appropriate
		if (!DoFileSave())
			return FALSE;       // don't continue
		break;

	case IDNO:
		// If not saving changes, revert the document
		break;

	default:
		ASSERT(FALSE);
		break;
	}
	return TRUE;    // keep going
}


BOOL AFXAPI AfxFullPath(_Pre_notnull_ _Post_z_ LPTSTR lpszPathOut, LPCTSTR lpszFileIn);
BOOL CWMultiDocument::DoFileSave()
{
	if (!m_bModified)
		return TRUE;
	CString strFile, strSection, strOperation;
	if (m_strPathName.GetLength() == 0)
		strFile.LoadString(IDS_DEFAULT_CONFIG);
	else if (!CBotManager::ParseBotName(m_strPathName, strFile, strSection, strOperation))
		return FALSE;
	DWORD dwAttrib = GetFileAttributes(strFile);
	if (dwAttrib & FILE_ATTRIBUTE_READONLY)	
	{
		LPCTSTR lpszLast = _tcsrchr(strFile, '\\');
		CString directory;
		if (lpszLast == NULL)
			lpszLast = _tcsrchr(strFile, '/');
		if (lpszLast != NULL)
		{
			directory.Append(strFile, lpszLast - (LPCTSTR)strFile);
			CreateDirectory(directory, NULL);
		}
	}
	TCHAR szPath[_MAX_PATH];	
	if (strFile.GetLength() > 0)
	{
		AfxFullPath(szPath, strFile);
		strFile = szPath;
	}
	if (!DoSave(strFile, FALSE))
	{
		TRACE(traceAppMsg, 0, "Warning: File save failed.\n");
		return FALSE;
	}
	if (m_strPathName.GetLength() == 0)
	{
		m_strPathName = m_pBot->ToString();
		TCHAR szTitle[_MAX_FNAME] = {0};
		AfxGetFileTitle(m_pBot->m_config.m_strIniFile, szTitle, _MAX_FNAME);
		SetTitle((CString)(szTitle) + _T("-[") + m_pBot->m_config.m_strSection + _T("]"));
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////////
////
////////////////////////////////////////////////////////////////////////

int CWMultiDocument::GetAccounts(CString *strAccounts, int len)
{
	char data[0x800] = {0};
	LPSTR accounts[20] = {NULL};
	for (int i = 0; i < 20; i ++)
		accounts[i] = data + i * 0x40;
	int num = m_pBot->m_pNet->GetGameAccounts(accounts, 20);
	wchar_t display[0x40] = {0};
	for (int i = 0; i < num; i ++)
	{
		MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)accounts[i], -1, display, sizeof(display));
		strAccounts[i] = display;
	}
	return num;
}

int CWMultiDocument::GetCharacters(CString *strCharacters, int len)
{
	PlayerEnum characters[20] = {0};
	int num = m_pBot->m_pGame->ListCharacters(characters, 20);
	if (len < num)
		return 0;
	for (int i = 0; i < num; i ++)
	{
		TCHAR strCharacter[0x40] = {0};
		MultiByteToWideChar(CP_UTF8, 0, characters[i].m_name.c_str(), -1, strCharacter, sizeof(strCharacter));
		strCharacters[i] = strCharacter;
	}
	return num;
}
int CWMultiDocument::GetRealms(RealmInfo realms[], int nLen)
{
	int result = m_pBot->m_pNet->GetRealms(realms, nLen);
	int min = result > nLen ? nLen : result;
	for (int i = 0; i < min; i ++)
	{
		TCHAR realm[0x40] = {0};
		MultiByteToWideChar(CP_UTF8, 0, realms[i].name, -1, realm, sizeof(realm));
		_tcscpy((PTCHAR)realms[i].name, realm);
	}
	return result;
}