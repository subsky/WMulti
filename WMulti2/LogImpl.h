#pragma once

#include <afx.h>

#include "ILog.h"

class CBot;
class CLog : public ILog
{
public:

	virtual ~CLog();
	CLog(CBot *pBot);

	virtual bool IsInitialized() {return m_hLog != NULL;};
#ifdef UNICODE
	virtual void Log(int nLevel, LPCTSTR lpszMsg);
	virtual void Format(int nLevel, LPCTSTR lpszFormat, ...);
	void CommonInfo(LPTSTR msg);
#endif
	virtual void Log(int nLevel, const char* lpszMsg);
	virtual void Format(int nLevel, const char* lpszFormat, ...);
	void CommonInfo(char* msg);
	virtual bool WillLog(int nLevel);

	void Set(int nLevel);
	void Set(LPCTSTR strFile, int nLevel);
	void WriteLog(int nLevel, const wchar_t* info);
	LPCTSTR GetFileName() {return m_strFileName;};

protected:
#ifdef UNICODE
	void _writeLog(int nLevel, LPCTSTR info, int nlen, LPCTSTR tinfo);
#endif
	void _writeLog(int nLevel, LPCSTR info, int nlen, LPCSTR tinfo);

	CString m_strFileName;
	HANDLE m_hLog;
	int m_nLevel;
	CBot *m_pBot;
};
