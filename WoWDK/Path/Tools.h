#ifndef _TOOLS_H
#define _TOOLS_H

#include <math.h>
#include <string>
#include "Define.h"

#define M_SETBIT(var,bit) ( (var)|=(1<<(bit)) )
#define M_UNSETBIT(var,bit) ( (var)&=(~(1<<(bit))) )
#define M_HASBIT(var,bit) ( (var)&(1<<(bit)) )

uint32 GetFileSize(const char*);
std::string _PathToFileName(std::string);
std::string NormalizeFilename(std::string);

#endif
