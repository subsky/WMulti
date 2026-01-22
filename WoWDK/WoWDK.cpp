#include "stdafx.h"
#include "WoWDK.h"
#include "Game.h"

/////////////////////////////////////////////////////////////////////////////
// CWoWDK construction

CWoWDK::CWoWDK()
{
}

CWoWDK::~CWoWDK()
{
}

IBotListener *CWoWDK::CreateGDK(IBotConfig *pConfig, ILog *pSystemLog, ILog *pLog, IGameTunnel *tunnel)
{
	return new CGame(pConfig, pSystemLog, pLog, tunnel);
}
ISystemInitialListener *CWoWDK::GetSystemListener()
{
	return &CSystemListener::g_systemListener;
}

void CWoWDK::RealeaseGDK(IBotListener *pGDK)
{
	delete pGDK;
}

IWoWDKClient *CWoWDK::CreateClient(HMODULE hClient, IBotConfig *pConfig, IGamePlay *pGame)
{
	if (hClient)
	{
		CREATE_CLIENT create_client = (CREATE_CLIENT)GetProcAddress(hClient, "CreateClient");
		if (create_client)
			return create_client(pConfig, pGame);
	}
	return NULL;
}

void CWoWDK::ReleaseClient(HMODULE hClient, IWoWDKClient *pClient)
{
	if (hClient)
	{
		RELEASE_CLIENT release_client = (RELEASE_CLIENT)GetProcAddress(hClient, "ReleaseClient");
		if (release_client)
			release_client(pClient);
	}
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CD2GDK object

CWoWDK CWoWDK::instance;
