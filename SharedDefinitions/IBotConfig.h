#pragma once
class IBotConfig
{
public:

	IBotConfig(void) {}

	virtual ~IBotConfig(void) {}


	CString m_strIniFile;
	CString m_strSection;


	CString m_strClientDll;
	CString m_strClientParameter;
};

