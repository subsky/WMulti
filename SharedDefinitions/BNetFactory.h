#ifndef BNETFACTORY
#define BNETFACTORY

#pragma once

#include "IBNet.h"
#include "ITickGenerator.h"
#include "ILog.h"


class WOWNETEXPORT ISystemInitialListener
{
public:
	virtual void OnMPQInitialized(LPCTSTR path, LPCTSTR local) = 0;
};

class WOWNETEXPORT CBNetFactory
{
public:
	static const CBNetFactory instance;

	LPBNet CreateBNet(ILog* log) const;

	void Release(LPBNet pNet) const;

	void Initialize(LPCTSTR strPath, LPCTSTR locale, ISystemInitialListener* listener, map<string, string>& warden_patch_entries) const;

	ITickGenerator& GetTickGenerator() const;

	virtual ~CBNetFactory();


private:
	CBNetFactory();

};

#endif
