#pragma once


// CNewAccountInfoDlg dialog

class CNewAccountInfoDlg : public CPropertyPage
{
	DECLARE_DYNAMIC(CNewAccountInfoDlg)

public:
	CNewAccountInfoDlg();
	virtual ~CNewAccountInfoDlg();

// Dialog Data
	enum { IDD = IDD_NEWACCOUNTINFODLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardNext();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnEnKillfocusEditAccount();
};
