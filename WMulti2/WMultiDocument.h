#pragma once

#include "Bot.h"

class CWMultiDocument : public CDocument
{
public:
	DECLARE_DYNCREATE(CWMultiDocument)

	CWMultiDocument(void);
	~CWMultiDocument(void);

	virtual void SetModifiedFlag(BOOL bModified = TRUE);
	virtual BOOL OnNewDocument();
	virtual BOOL OnOpenDocument(LPCTSTR strSection);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	virtual void OnCloseDocument();
	virtual BOOL DoFileSave();
	virtual BOOL SaveModified();

	virtual void SetPathName(LPCTSTR lpszPathName, BOOL bAddToMRU = TRUE);

	int GetAccounts(CString *accounts, int len);
	int GetCharacters(CString *strCharacters, int len);
	int GetRealms(RealmInfo realms[], int nLen);
	int GetCharacterCount(RealmInfo *realm) { return m_pBot->m_pNet->GetCharacterCount(realm); };

	CBot *m_pBot;
	int m_nStatus;

protected:

	DECLARE_MESSAGE_MAP()
};
