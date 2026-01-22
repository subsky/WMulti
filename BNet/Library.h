#ifndef LIBRARY_H
#define LIBRARY_H

#pragma once

#include <map>
#include <string>
#include "BNetFactory.h"

using namespace std;

class CLibrary  
{
public:
	void Initialize(LPCTSTR path, LPCTSTR locale, ISystemInitialListener* listener);

	virtual ~CLibrary();

	CRITICAL_SECTION m_cs;
	static CLibrary g_instance;


	//CMPQHelper *GetMpqHelper(const char *path, const char *locale);
	HMODULE m_hBattleNet;
	HMODULE m_hDiablo;

	LPVOID m_diabloBase;

	tstring m_path;
	tstring m_strDiablo;


	//map<string, CMPQHelper *> m_helps;
	map<HMODULE, HMODULE> m_diabloModules;
	HMODULE GetModuleHandleA(const char *lpModuleName);
	HMODULE GetModuleHandleW(const WCHAR *lpModuleName);
	SIZE_T VirtualQueryEx(HANDLE hprocess, LPVOID addr, PMEMORY_BASIC_INFORMATION mbi, SIZE_T size);



private:

	BOOL m_bInitialized;
	CLibrary();


};

#endif
