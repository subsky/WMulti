// SocketThread.cpp: implementation of the CSocketThread class.
//
//////////////////////////////////////////////////////////////////////
#include <Windows.h>
#define WOWNETEXPORT __declspec(dllexport)
#include "TickThread.h"

bool Lock(HANDLE hevent, unsigned long miliseconds)
{
	unsigned long dwRet = ::WaitForSingleObject(hevent, miliseconds);
	if (dwRet == WAIT_OBJECT_0 || dwRet == WAIT_ABANDONED)
		return TRUE;
	else
		return FALSE;
}

//CTickThread CTickThread::g_instance;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
unsigned long CTickThread::TickProc(CTickThread *pThis)
{
	unsigned long waitresult = 0;
	do {
		EnterCriticalSection(&pThis->m_critical);
		CTickListener *pTemp = pThis->m_pHead;
		while (pTemp != 0) {
			if (++pTemp->m_nTickCount == pTemp->m_nPeriod) {
				pTemp->OnTick();
				pTemp->m_nTickCount = 0;
			}
			pTemp = pTemp->m_pNext;
		}
		LeaveCriticalSection(&pThis->m_critical);
	} while (!Lock(pThis->m_end, pThis->m_nResolution));
	return 0;
}

CTickThread::CTickThread() : m_pHead(0), m_nResolution(1000), m_hThread(0)
{
	//Initialize();
	InitializeCriticalSection(&m_critical);
	m_end = ::CreateEvent(0, 0,	0, 0);

}
CTickThread::CTickThread(unsigned long nResolution) : m_pHead(0), m_nResolution(nResolution), m_hThread(0)
{
	//Start();
}
void CTickThread::Start()
{
	if (!m_hThread)
	{
		::ResetEvent(m_end);
		m_hThread = CreateThread(0,
								0,
								(LPTHREAD_START_ROUTINE)TickProc,
								this,
								NULL,
								NULL);
	}
}

void CTickThread::Stop()
{
	if (m_hThread)
	{
		::SetEvent(m_end);
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread = NULL;
	}
}

CTickThread::~CTickThread()
{
	Stop();
	DeleteCriticalSection(&m_critical);
	CloseHandle(m_end);
}

BOOL CTickThread::ContainsListener(CTickListener *pListener)
{
	CTickListener *pTemp = m_pHead;
	while (pTemp != NULL) {
		if (pTemp == pListener)
			return TRUE;
		pTemp = pTemp->m_pNext;
	}
	return FALSE;
}
void CTickThread::AddListener(CTickListener *pListener)
{
	if (pListener == NULL)
		return;
	EnterCriticalSection(&m_critical);
	if (!ContainsListener(pListener)) {
		pListener->m_pNext = m_pHead;
		pListener->m_nTickCount = 0;
		m_pHead = pListener;
	}
	LeaveCriticalSection(&m_critical);
}

void CTickThread::RemoveListener(CTickListener *pListener)
{
	EnterCriticalSection(&m_critical);
	CTickListener **pReplace = &m_pHead;
	CTickListener *pTemp = m_pHead;
	while (pTemp != NULL) {
		if (pTemp == pListener) {
			*pReplace = pTemp->m_pNext;
			break;
		}
		pReplace = &pTemp->m_pNext;
		pTemp = *pReplace;
	}
	pListener->m_pNext = NULL;
	LeaveCriticalSection(&m_critical);
}
