
// stdafx.cpp : 只包括标准包含文件的源文件
// WMulti.pch 将作为预编译头
// stdafx.obj 将包含预编译类型信息

#include "stdafx.h"


DWORD GetWoWTickCount()
{
	LARGE_INTEGER now = {0};
	QueryPerformanceCounter(&now);
	LARGE_INTEGER freq={0};
	QueryPerformanceFrequency(&freq); 

	return (DWORD)((now.QuadPart * 1000)/freq.QuadPart);
};

