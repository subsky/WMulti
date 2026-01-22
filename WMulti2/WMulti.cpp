
// WMulti.cpp : 定义应用程序的类行为。
//

#include "stdafx.h"
#include "afxwinappex.h"
#include "WMulti.h"
#include "MainFrm.h"
#include "ChildFrm.h"
#include "WMultiDocument.h"
#include "WMultiView.h"
#include "BotManager.h"
#include "RealmView.h"
#include "WoWDK.h"
#include "BotManageView.h"
#include "NewAccountWizard.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CWMultiApp

BEGIN_MESSAGE_MAP(CWMultiApp, CWinAppEx)
	ON_COMMAND(ID_APP_ABOUT, &CWMultiApp::OnAppAbout)
	// 基于文件的标准文档命令
	ON_COMMAND(ID_FILE_NEW, &CWMultiApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, &CWinAppEx::OnFileOpen)
	// 标准打印设置命令
	ON_COMMAND(ID_FILE_PRINT_SETUP, &CWinAppEx::OnFilePrintSetup)
	ON_COMMAND(ID_MANAGEMENT, &CWMultiApp::OnManagement)
END_MESSAGE_MAP()


// CWMultiApp 构造

CWMultiApp::CWMultiApp()
{
	m_hThread = NULL;

	m_bHiColorIcons = TRUE;

	// TODO: 在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
}
CWMultiApp::~CWMultiApp()
{
}

// 唯一的一个 CWMultiApp 对象

CWMultiApp theApp;

class CWMultiDocManager : public CDocManager
{
public:
void OnFileNew()
{
	CDocTemplate* pTemplate = (CDocTemplate*)m_templateList.GetHead();
	pTemplate->OpenDocumentFile(NULL);
};
};

void CWMultiApp::OnMPQInitialized(LPCTSTR path, LPCTSTR local)
{
	CWoWDK::instance.GetSystemListener()->OnMPQInitialized(path, local);
};


// CWMultiApp 初始化
BOOL CWMultiApp::InitInstance()
{
	//char display[256] = {0};
	//WideCharToMultiByte(CP_UTF8, 0, L"白银之手", -1, display, sizeof(display) - 1, NULL, NULL);


	// 如果一个运行在 Windows XP 上的应用程序清单指定要
	// 使用 ComCtl32.dll 版本 6 或更高版本来启用可视化方式，
	//则需要 InitCommonControlsEx()。否则，将无法创建窗口。
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// 将它设置为包括所有要在应用程序中使用的
	// 公共控件类。
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();

	// 初始化 OLE 库
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}
	AfxEnableControlContainer();
	// 标准初始化
	// 如果未使用这些功能并希望减小
	// 最终可执行文件的大小，则应移除下列
	// 不需要的特定初始化例程
	// 更改用于存储设置的注册表项
	// TODO: 应适当修改该字符串，
	// 例如修改为公司或组织名
	SetRegistryKey(_T("应用程序向导生成的本地应用程序"));
	LoadStdProfileSettings(4);  // 加载标准 INI 文件选项(包括 MRU)

	InitContextMenuManager();

	InitKeyboardManager();

	InitTooltipManager();
	CMFCToolTipInfo ttParams;
	ttParams.m_bVislManagerTheme = TRUE;
	theApp.GetTooltipManager()->SetTooltipParams(AFX_TOOLTIP_TYPE_ALL,
		RUNTIME_CLASS(CMFCToolTipCtrl), &ttParams);

	if (m_pDocManager == NULL)
		m_pDocManager = new CWMultiDocManager();
	//document templates
	CMultiDocTemplate *pDocTemplate = new CMultiDocTemplate(IDR_WOPENTYPE,
		RUNTIME_CLASS(CWMultiDocument),
		RUNTIME_CLASS(CChildFrame), // 自定义 MDI 子框架
		RUNTIME_CLASS(CWMultiView));
	AddDocTemplate(pDocTemplate);
	pDocTemplate = new CMultiDocTemplate(IDR_WACCOUNTTYPE,
		RUNTIME_CLASS(CWMultiDocument),
		RUNTIME_CLASS(CChildFrame), // 自定义 MDI 子框架
		RUNTIME_CLASS(CWMultiView));
	AddDocTemplate(pDocTemplate);
	pDocTemplate = new CMultiDocTemplate(IDR_WCHARACTERTYPE,
		RUNTIME_CLASS(CWMultiDocument),
		RUNTIME_CLASS(CChildFrame), // 自定义 MDI 子框架
		RUNTIME_CLASS(CWMultiView));
	AddDocTemplate(pDocTemplate);
	pDocTemplate = new CMultiDocTemplate(IDR_WREALMTYPE,
		RUNTIME_CLASS(CWMultiDocument),
		RUNTIME_CLASS(CChildFrame), // 自定义 MDI 子框架
		RUNTIME_CLASS(CRealmView));
	AddDocTemplate(pDocTemplate);


	CConfig::instance.Load();
	//initialize mpq etc
	map<string, string> entries;
	USES_CONVERSION;
	for (map<CString, CString>::iterator i = CConfig::instance.m_wardenMemPatch.begin(); i != CConfig::instance.m_wardenMemPatch.end(); i++)
	{
		entries[string(T2A(i->first))] = string(T2A(i->second));
	}
	CBNetFactory::instance.Initialize(CConfig::instance.m_strAppPath,
										CConfig::instance.m_strLocale,
										this,
										entries);

	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
	{
		delete pMainFrame;
		return FALSE;
	}
	m_pMainWnd = pMainFrame;

	// 分析标准外壳命令、DDE、打开文件操作的命令行
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);
	if (cmdInfo.m_nShellCommand == CCommandLineInfo::FileNew && CBotManager::instance.Count() > 0)
	{
		cmdInfo.m_nShellCommand = CCommandLineInfo::FileNothing;
	}

	// 调度在命令行中指定的命令。如果
	// 用 /RegServer、/Register、/Unregserver 或 /Unregister 启动应用程序，则返回 FALSE。
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	//((CMainFrame *)m_pMainWnd)->LoadFrame(IDR_MAINFRAME);
	// 唯一的一个窗口已初始化，因此显示它并对其进行更新
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();
	
	return TRUE;
}



// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 对话框数据
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

// 用于运行对话框的应用程序命令
void CWMultiApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

void CWMultiApp::OnFileNew()
{
	// TODO: Add your command handler code here
	CNewAccountWizard wizard(_T("New Account"), m_pMainWnd, 0);
	wizard.SetWizardMode();
	wizard.DoModal();
}

void CWMultiApp::OnManagement()
{
	// TODO: Add your command handler code here
	CBotManagerFrame *frame = new CBotManagerFrame();
	CRect rect(0, 0, 500, 350);
	frame->LoadFrame(IDR_MENU_BOTMANAGE, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, m_pMainWnd);
	frame->ShowWindow(SW_SHOW);
}

// CWMultiApp 自定义加载/保存方法

void CWMultiApp::PreLoadState()
{
	BOOL bNameValid;
	CString strName;
	bNameValid = strName.LoadString(IDS_EDIT_MENU);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EDIT);
}

void CWMultiApp::LoadCustomState()
{
}

void CWMultiApp::SaveCustomState()
{
}

// CWMultiApp 消息处理程序

///////////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////////