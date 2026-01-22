#ifndef ITICKGENERATOR_H
#define ITICKGENERATOR_H
#pragma once

class WOWNETEXPORT CTickListener {
public:
	CTickListener() : m_pNext(NULL), m_nTickCount(NULL), m_nPeriod(0) {};
	virtual void OnTick() {};
	void Reset() {m_pNext = NULL; m_nTickCount = 0; m_nPeriod = 0;};

	CTickListener *m_pNext;
	unsigned long m_nTickCount;
	unsigned long m_nPeriod;
};
class WOWNETEXPORT ITickGenerator 
{
public:
	virtual ~ITickGenerator() {};

	virtual void Start() = 0;
	virtual void Stop() = 0;


	virtual void AddListener(CTickListener *pListener) = 0;
	virtual void RemoveListener(CTickListener *pListener) = 0;


};

#endif