#pragma once

#include "IBotListener.h"
#include "IWoWDKClient.h"
#include "IBotConfig.h"
#include "BNetFactory.h"

#pragma warning( disable : 4251 )

class WOWDKEXPORT CWoWDK
{
public:

	IBotListener *CreateGDK(IBotConfig *pConfig, ILog *pSystemLog, ILog *pLog, IGameTunnel *tunnel);
	ISystemInitialListener *GetSystemListener();
	void RealeaseGDK(IBotListener *pGDK);

	IWoWDKClient *CreateClient(HMODULE hClient, IBotConfig *pConfig, IGamePlay *pGame);
	void ReleaseClient(HMODULE hClient, IWoWDKClient *);

	static CWoWDK instance;

	virtual ~CWoWDK();

private:
	CWoWDK();

	CString m_strD2Path;

};
