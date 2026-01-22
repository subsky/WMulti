#include "stdafx.h"
#include "LogImpl.h"
#include "Bot.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLog::CLog(CBot *pBot) : m_nLevel(0), m_hLog(NULL), m_pBot(pBot)
{
	
}

void CLog::Set(LPCTSTR lpfile, int nLevel)
{
	m_strFileName.Format(_T("%s.log"), lpfile);
	if (m_hLog)
		CloseHandle(m_hLog);
	DeleteFile(m_strFileName);
	m_hLog = CreateFile(m_strFileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, /*FILE_FLAG_WRITE_THROUGH*/0, NULL);//_tfopen(m_strFileName, _T("w+"));
	m_nLevel = nLevel;
}
void CLog::Set(int nLevel)
{
	m_nLevel = nLevel;
}

CLog::~CLog()
{
	if (m_hLog)
		CloseHandle(m_hLog);
}

#ifdef UNICODE
void CLog::Log(int nLevel, LPCTSTR lpszLog)
{
	TCHAR szDisplay[0x4096] = {0};
	CommonInfo(szDisplay);
	int len = _tcslen(szDisplay);
	int sourcelen = _tcslen(lpszLog);
	memcpy(szDisplay + len, lpszLog, sourcelen << 1);
	_writeLog(nLevel, szDisplay, len + sourcelen, lpszLog);
}
void CLog::Format(int nLevel, LPCTSTR lpszFormat, ...)
{
	TCHAR szString[0x4096] = _T("");
	va_list args;
	va_start(args, lpszFormat);
	_vsntprintf(szString, sizeof(szString), lpszFormat, args);
	va_end(args);

	WriteLog(nLevel, szString);
}
void CLog::CommonInfo(LPTSTR msg)
{
	SYSTEMTIME datetime;
	GetLocalTime(&datetime);
	_stprintf(msg, _T("%04d/%02d/%02d %02d:%02d:%02d:%03d "), datetime.wYear,
		datetime.wMonth,
		datetime.wDay,
		datetime.wHour,
		datetime.wMinute,
		datetime.wSecond,
		datetime.wMilliseconds);
}
#endif

void CLog::Log(int nLevel, const char* lpszLog)
{
	CHAR szDisplay[0x4096] = { 0 };
	CommonInfo(szDisplay);
	int len = strlen(szDisplay);
	int sourcelen = strlen(lpszLog);
	strncpy(szDisplay + len, lpszLog, sourcelen);
	len += sourcelen + 3;
	szDisplay[len - 3] = 0x0D;
	szDisplay[len - 2] = 0x0A;
	szDisplay[len - 1] = 0;
	_writeLog(nLevel, szDisplay, len, lpszLog);
}
void CLog::Format(int nLevel, const char* lpszFormat, ...)
{
	CHAR szString[0x4096] = "";
	va_list args;
	va_start(args, lpszFormat);
	_vsnprintf(szString, sizeof(szString), lpszFormat, args);
	va_end(args);

	Log(nLevel, szString);
}
void CLog::CommonInfo(char* msg)
{
	SYSTEMTIME datetime;
	GetLocalTime(&datetime);
	sprintf(msg, "%04d/%02d/%02d %02d:%02d:%02d:%03d ", datetime.wYear,
		datetime.wMonth,
		datetime.wDay,
		datetime.wHour,
		datetime.wMinute,
		datetime.wSecond,
		datetime.wMilliseconds);
}
bool CLog::WillLog(int nLevel)
{
	return m_nLevel >= nLevel;
}

void CLog::WriteLog(int nLevel, const wchar_t* info)
{
	TCHAR szDisplay[0x4096] = {0};
	CommonInfo(szDisplay);
	int len = _tcslen(szDisplay);
#ifdef UNICODE
	int strlen = _tcslen(info);
	_tcsncpy(szDisplay + len, info, strlen);
	len += strlen + 3;
	szDisplay[len - 3] = 0x0D;
	szDisplay[len - 2] = 0x0A;
	szDisplay[len - 1] = 0;
#else
	len += WideCharToMultiByte(CP_UTF8, 0, info, -1, szDisplay + len, sizeof(szDisplay) - len - 1, NULL, NULL);
#endif
	_writeLog(nLevel, szDisplay, len, info);		
}

#ifdef UNICODE
void CLog::_writeLog(int nLevel, LPCTSTR info, int nlen, LPCTSTR tinfo)
{
	if (nLevel <= 3 && m_pBot)
		m_pBot->PrintGameInfo(tinfo);
	if (m_nLevel >= nLevel)
	{
		DWORD nWriten = 0;
		CHAR szDisplay[0x4096] = { 0 };
		int len = WideCharToMultiByte(CP_UTF8, 0, info, -1, szDisplay, sizeof(szDisplay) - 1, NULL, NULL);
		WriteFile(m_hLog, szDisplay, len - 1, &nWriten, NULL);

#ifdef _DEBUG
		//TRACE(tinfo);
		//TRACE("\n");
#endif
	}
}
#endif
void CLog::_writeLog(int nLevel, LPCSTR info, int nlen, LPCSTR tinfo)
{
	if (nLevel <= 3 && m_pBot)
	{
#ifdef UNICODE
		TCHAR tszDisplay[0x4096] = _T("");
		MultiByteToWideChar(CP_UTF8, 0, (LPCSTR)tinfo, -1, tszDisplay, sizeof(tszDisplay));
		m_pBot->PrintGameInfo(tszDisplay);
#else
		m_pBot->PrintGameInfo(tinfo);
#endif
	}
	if (m_nLevel >= nLevel)
	{
		DWORD nWriten = 0;
		WriteFile(m_hLog, info, nlen - 1, &nWriten, NULL);
	}
}

