#include "StdAfx.h"
#include "Config.h"
#include "ActionState.h"
#include "Player.h"

int CActionState::g_nDefaultWaitTicks = 5000;

CConfig::CConfig()
{
}

CConfig::~CConfig()
{

}

void CConfig::Load()
{
	TCHAR buf[512];
	LPCTSTR strIniFile = _T("conf\\Game.ini");
	if (GetPrivateProfileString(_T("Common"), _T("Default Wait Ticks"), NULL, buf, sizeof(buf), strIniFile))
		CActionState::g_nDefaultWaitTicks = (DWORD)_tcstol(buf, NULL, 10);

	if (GetPrivateProfileString(_T("Common"), _T("Food"), NULL, buf, sizeof(buf), strIniFile))
		m_strFood = buf;
	if (GetPrivateProfileString(_T("Common"), _T("Water"), NULL, buf, sizeof(buf), strIniFile))
		m_strWater = buf;
	if (GetPrivateProfileString(_T("Common"), _T("Bandage"), NULL, buf, sizeof(buf), strIniFile))
		m_bandage = buf;
	if (GetPrivateProfileString(_T("Common"), _T("FlyMount"), NULL, buf, sizeof(buf), strIniFile))
		m_flymount = buf;
	if (GetPrivateProfileString(_T("Common"), _T("LandMount"), NULL, buf, sizeof(buf), strIniFile))
		m_normalmount = buf;
}

void CConfig::Load(IBotConfig *pConfig)
{
	m_strSection = pConfig->m_strSection;
	m_file = pConfig->m_strIniFile;

	m_nFoodKeepCount = 40;
	m_nWaterKeepCount = 40;
	m_nBandageKeepCount = 40;

	TCHAR buf[4096];
	if (GetPrivateProfileString(pConfig->m_strSection, _T("Food"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_strFood = buf;
	else
		m_strFood = instance.m_strFood;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("FoodKeepCount"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_nFoodKeepCount = _tcstol(buf, NULL, 10);

	if (GetPrivateProfileString(pConfig->m_strSection, _T("Water"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_strWater = buf;
	else
		m_strWater = instance.m_strWater;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("WaterKeepCount"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_nWaterKeepCount = _tcstol(buf, NULL, 10);

	if (GetPrivateProfileString(pConfig->m_strSection, _T("Bandage"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_bandage = buf;
	else
		m_bandage = instance.m_bandage;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("BandageKeepCount"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_nBandageKeepCount = _tcstol(buf, NULL, 10);

	if (GetPrivateProfileString(pConfig->m_strSection, _T("FlyMount"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_flymount = buf;
	else
		m_flymount = instance.m_flymount;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("LandMount"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_normalmount = buf;
	else
		m_normalmount = instance.m_normalmount;

	if (GetPrivateProfileString(pConfig->m_strSection, _T("MailReceiver"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_strMailReceiver = buf;
	m_nKeepGold = 0;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("MailKeepGold"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_nKeepGold = _tcstol(buf, NULL, 10);
	m_nStartSendGold = 0;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("MailStartSendGold"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_nStartSendGold = _tcstol(buf, NULL, 10);

	m_nextTrainerLevel = 0;
	if (GetPrivateProfileString(pConfig->m_strSection, _T("Next Train Level"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_nextTrainerLevel = _tcstol(buf, NULL, 10);

	if (GetPrivateProfileString(pConfig->m_strSection, _T("Taxi Nodes"), NULL, buf, sizeof(buf), pConfig->m_strIniFile))
		m_strTaxiNodes = buf;
}

void CConfig::Save()
{
	TCHAR number[16];
	WritePrivateProfileString(m_strSection, _T("Next Train Level"), _ltot(m_nextTrainerLevel, number, 10), m_file);
	WritePrivateProfileString(m_strSection, _T("Taxi Nodes"), m_strTaxiNodes, m_file);
	//WritePrivateProfileString(NULL, NULL, NULL, NULL); // Flush
	//WritePrivateProfileString(NULL, NULL, NULL, m_file); // Flush
}

