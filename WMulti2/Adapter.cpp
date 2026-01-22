// Adapter.cpp: implementation of the CAdapter class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Adapter.h"
#include <Ras.h>

#pragma warning(disable:4996)

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
DWORD (__stdcall *_GetAdaptersInfo)(PIP_ADAPTER_INFO pAdapterInfo, PULONG pOutBufLen) = NULL;

CAdapter::CAdapter()
{
	m_hInstance = LoadLibrary(_T("Iphlpapi.DLL"));
	if (m_hInstance) {
		*(FARPROC *)&_GetAdaptersInfo = GetProcAddress(m_hInstance, "GetAdaptersInfo");
	} else {
		_GetAdaptersInfo = NULL;
	}
}

CAdapter::~CAdapter()
{
	if (m_hInstance)
		FreeLibrary(m_hInstance);
}

DWORD CAdapter::GetAdaptersInfo(PIP_ADAPTER_INFO pAdapterInfo, PULONG pOutBufLen)
{
	if (_GetAdaptersInfo)
		return _GetAdaptersInfo(pAdapterInfo, pOutBufLen);
	return 0;
}


int CAdapter::GetIPAddress(LPCTSTR lpszAdapter, PCHAR buf, int &nLength)
{
	if (_GetAdaptersInfo == NULL || lpszAdapter == NULL || _tcslen(lpszAdapter) == 0) {
		nLength = 0;
		return 0;
	}
	
	RASCONN rac_buf[20]={
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)},
		{sizeof(RASCONN)}
	};
	USES_CONVERSION;
	DWORD dwSize = 20*sizeof(RASCONN),dwConns = 0;
	RasEnumConnections(rac_buf,&dwSize,&dwConns);
	for (DWORD i = 0; i < dwConns; i ++) {
		if (_tcscmp(lpszAdapter, rac_buf[i].szEntryName) == 0) {
			RASPPPIP info = {sizeof(RASPPPIP)};
			DWORD nByteToRead = sizeof(RASPPPIP);
			if (RasGetProjectionInfo(rac_buf[i].hrasconn, RASP_PppIp, &info, &nByteToRead) == 0) {
				char *ip = T2A(info.szIpAddress);
				nLength = strlen(ip) + 1;
				strcpy(buf, ip);
				return 0;
			} else {
				nLength = 0;
				return 1;
			}
		}
	}

	IP_ADAPTER_INFO protocals[0x20] = {0};
	DWORD nBytesToWrite = sizeof(protocals);
	if (GetAdaptersInfo(protocals, &nBytesToWrite) == ERROR_SUCCESS) {
		PIP_ADAPTER_INFO pInfo = &protocals[0];
		while (pInfo != NULL) {
			if (/*pInfo->Type != MIB_IF_TYPE_PPP && */strcmp(pInfo->Description, T2A(lpszAdapter)) == 0 && strcmp("0.0.0.0", pInfo->IpAddressList.IpAddress.String) != 0) {
				if (nLength > sizeof(IP_ADDRESS_STRING))
					nLength = sizeof(IP_ADDRESS_STRING);
				memcpy(buf, pInfo->IpAddressList.IpAddress.String, nLength);
				return 0;
			}
			pInfo = pInfo->Next;
		}
	}
	nLength = 0;
	return 1;
}

void CAdapter::GetAdapterNames(list<CString> &buf)
{
	RASENTRYNAME rac_buf[20]={
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)},
		{sizeof(RASENTRYNAME)}
	};
	DWORD dwSize = 20*sizeof(RASENTRYNAME),dwConns = 0;
	RasEnumEntries(NULL, NULL, rac_buf,&dwSize,&dwConns);
	for (DWORD i  = 0; i < dwConns; i ++)
		buf.push_back(CString(rac_buf[i].szEntryName));

	IP_ADAPTER_INFO protocals[0x20] = {0};
	DWORD nBytesToWrite = sizeof(protocals);

	if (GetAdaptersInfo(protocals, &nBytesToWrite) == ERROR_SUCCESS) {
		PIP_ADAPTER_INFO pInfo = &protocals[0];
		while (pInfo != NULL) {
			//if (pInfo->Type != MIB_IF_TYPE_PPP)
				buf.push_back(CString(pInfo->Description));
				
			pInfo = pInfo->Next;
		}
	}
}


//////////////////////////////////////////////////////////////////////
// Global instance
CAdapter CAdapter::instance;