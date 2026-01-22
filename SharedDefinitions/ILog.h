#ifndef ILOG_H
#define ILOG_H

#pragma once

class ILog  
{
public:
	virtual bool WillLog(int nLevel) = 0;
#ifdef UNICODE
	virtual void Log(int nLevel, LPCTSTR lpszMsg) = 0;
	virtual void Format(int nLevel, LPCTSTR lpszFormat, ...) = 0;
#endif
	virtual void Log(int nLevel, const char* lpszMsg) = 0;
	virtual void Format(int nLevel, const char* lpszFormat, ...) = 0;
	virtual void WriteLog(int nLevel, const wchar_t* info) = 0;
};

typedef ILog *LPLog;

#endif