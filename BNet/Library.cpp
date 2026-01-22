// Library.cpp: implementation of the CLibrary class.
//
//////////////////////////////////////////////////////////////////////

#include <Windows.h>
#define WOWNETEXPORT __declspec(dllexport)
#include "Library.h"
#include <tchar.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CLibrary CLibrary::g_instance;

CLibrary::CLibrary() : m_strDiablo(_T("Diablo III.exe")), m_bInitialized(FALSE)
{
	m_hBattleNet = NULL;
	InitializeCriticalSection(&m_cs);

}

CLibrary::~CLibrary()
{
	if (m_hBattleNet)
		FreeLibrary(m_hBattleNet);
	if (m_hDiablo)
		FreeLibrary(m_hDiablo);
}

void CLibrary::Initialize(LPCTSTR path, LPCTSTR locale, ISystemInitialListener* listener)
{
	if (m_bInitialized)
		return;
	EnterCriticalSection(&m_cs);
	if (!m_bInitialized)
	{
		//
		if (listener)
			listener->OnMPQInitialized(path, locale);
	}
	LeaveCriticalSection(&m_cs);
}

//////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////
HMODULE CLibrary::GetModuleHandleA(const char *lpModuleName)
{
	if (lpModuleName == 0)
		return m_hDiablo;
	return ::GetModuleHandleA(lpModuleName);
}
HMODULE CLibrary::GetModuleHandleW(const WCHAR *lpModuleName)
{
	if (lpModuleName == 0)
		return m_hDiablo;
	return ::GetModuleHandleW(lpModuleName);
}
SIZE_T CLibrary::VirtualQueryEx(HANDLE hprocess, LPVOID addr, PMEMORY_BASIC_INFORMATION mbi, SIZE_T size)
{
	SIZE_T ret = ::VirtualQueryEx(hprocess, addr, mbi, size);
	if (mbi->Type == MEM_IMAGE)
	{
		if (m_diabloModules.find((HMODULE)mbi->AllocationBase) == m_diabloModules.end())
			mbi->Type = 0;
	}
	return ret;
}

