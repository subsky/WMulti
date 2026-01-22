#define WOWNETEXPORT __declspec(dllexport)
#include "BNetFactory.h"
#include "BNet.h"
#include "Library.h"
#include "TickThread.h"


CTickThread tickThread;

const CBNetFactory CBNetFactory::instance;

CBNetFactory::CBNetFactory(void)
{
	tickThread.Start();
}

CBNetFactory::~CBNetFactory(void)
{
}

void CBNetFactory::Initialize(LPCTSTR strPath, LPCTSTR locale, ISystemInitialListener* listener, map<string, string>& warden_patch_entries) const
{
	CLibrary::g_instance.Initialize(strPath, locale, listener);
}
LPBNet CBNetFactory::CreateBNet(ILog* log) const
{
	return new Battlenet::CBNet(log);
}

void CBNetFactory::Release(LPBNet pNet) const
{
	delete pNet;
}

ITickGenerator& CBNetFactory::GetTickGenerator() const
{
	return tickThread;
}
/*
void CBNetFactory::IoRun()
{
	ClientImpl::_io_service.run();
}
*/

