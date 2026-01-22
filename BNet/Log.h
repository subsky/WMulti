#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include "ILog.h"
#include <string>



enum LogLevel
{
	LOG_LEVEL_DISABLED = 6,
	LOG_LEVEL_TRACE = 5,
	LOG_LEVEL_DEBUG = 4,
	LOG_LEVEL_INFO = 3,
	LOG_LEVEL_WARN = 2,
	LOG_LEVEL_ERROR = 1,
	LOG_LEVEL_FATAL = 0,

	NUM_ENABLED_LOG_LEVELS = 6
};

#define TC_LOG_MESSAGE_BODY(filterType__, level__, ...)                 \
            //CLog::Instance().Format(level__, __VA_ARGS__);

#define TC_LOG_ERROR(filterType__, ...) \
    TC_LOG_MESSAGE_BODY(filterType__, LOG_LEVEL_ERROR, __VA_ARGS__)
#define TC_LOG_DEBUG(filterType__, ...) \
    TC_LOG_MESSAGE_BODY(filterType__, LOG_LEVEL_DEBUG, __VA_ARGS__)



