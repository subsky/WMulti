#pragma once

#include "IBotConfig.h"


class CConfig
{
public:
	CConfig();
	virtual ~CConfig();

	void Load();
	void Load(IBotConfig *pConfig);
	void Save();

	CString m_strFood;
	int m_nFoodKeepCount;
	CString m_strWater;
	int m_nWaterKeepCount;
	CString m_bandage;
	int m_nBandageKeepCount;
	CString m_normalmount;
	CString m_flymount;

	CString m_strMailReceiver;
	int m_nKeepGold;
	int m_nStartSendGold;

	int m_nextTrainerLevel;
	CString m_strTaxiNodes;
	CString m_strSection;
	CString m_file;

	static CConfig instance;
};
