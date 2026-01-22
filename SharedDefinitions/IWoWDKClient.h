#pragma once

#include "IBotConfig.h"
#include "IGamePlay.h"

class IWoWDKClient  
{
public:
	IWoWDKClient(IBotConfig *pConfig) {};
	virtual ~IWoWDKClient() {};

	virtual void OnGameCreate(IGamePlay *pGame) = 0;
	virtual void OnGameEnd() = 0;
	virtual void OnMessage(IGamePlay *pGame, int nType, const WoWGUID &player, LPCTSTR strMsg) = 0;
	virtual void OnPlayerJoinGame(LPCTSTR user, int nClass, int nLevel) = 0;
	virtual void OnPlayerLeaveGame(LPCTSTR user) = 0;
	virtual void OnPlayerSlained(LPCTSTR user, LPCTSTR slainer) = 0;

	virtual DWORD Run() = 0;
	virtual void Reset(bool changingarea) = 0;

	virtual void OnInternalMessage(IGamePlay *pGame, int nType, const WoWGUID &player, LPCTSTR strMsg, LPVOID data) = 0;

};
typedef IWoWDKClient *LPWoWDKClient;

typedef IWoWDKClient *(__cdecl *CREATE_CLIENT)(IBotConfig *pConfig, IGamePlay *pGame);
typedef void (__cdecl *RELEASE_CLIENT)(IWoWDKClient *);
