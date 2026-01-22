// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include "targetver.h"

#define WOWNETEXPORT __declspec(dllimport)
#define WOWDKEXPORT __declspec(dllexport)

#include <afxwin.h>         // MFC core and standard components

extern DWORD GetWoWTickCount();
