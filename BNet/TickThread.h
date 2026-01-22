#ifndef TRACTOR_TICKTHREAD_H
#define TRACTOR_TICKTHREAD_H

#pragma once

#include "ITickGenerator.h"

class CTickThread : public ITickGenerator
{
public:

	//static CTickThread g_instance;
	CTickThread();
	CTickThread(unsigned long nResolution);
	virtual ~CTickThread();

	void Start();
	void Stop();


	void AddListener(CTickListener *pListener);
	void RemoveListener(CTickListener *pListener);

protected:
	HANDLE m_hThread;
	CTickListener *m_pHead;

	unsigned long m_nResolution;

	HANDLE m_end;

	CRITICAL_SECTION m_critical;

	BOOL ContainsListener(CTickListener *pListener);

	static unsigned long TickProc(CTickThread *pThis);

private:
};

#endif
