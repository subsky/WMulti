#pragma once


// CCharPage dialog

class CCharPage : public CPropertyPage
{
	DECLARE_DYNAMIC(CCharPage)

public:
	CCharPage();
	virtual ~CCharPage();

	void ListCharacters();

// Dialog Data
	enum { IDD = IDD_CHAR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnSetActive();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCreatenewchar();
	afx_msg void OnBnClickedButtonRandomname();
	virtual BOOL OnWizardFinish();
	afx_msg void OnCbnSelchangeComboClass();
	afx_msg void OnLvnItemchangedListCharacters(NMHDR *pNMHDR, LRESULT *pResult);
};
