#ifndef IGAMELOG_H
#define IGAMELOG_H

#pragma once

class IGameLog
{
public:

	IGameLog(void)
	{
	}

	virtual ~IGameLog(void)
	{
	}

	virtual void Log(int nLevel, LPCTSTR lpszFormat, ...) = 0;

};
#endif

