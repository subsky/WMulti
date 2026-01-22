#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <fstream>
#include <errno.h>
#include "tools.h"

#if PLATFORM == PLATFORM_WIN32
#   include <windows.h>
#   include <mmsystem.h>
#   include <time.h>
#   include <direct.h>
#else
#   include <sys/dir.h>
#   include <sys/stat.h>
#   if defined(__FreeBSD__) || defined(__APPLE_CC__)
#       include <time.h>
#   endif
#   include <sys/timeb.h>
#   include <unistd.h>
#endif

#ifndef MAX_PATH
#define MAX_PATH 1024
#endif

uint32 GetFileSize(const char* sFileName)
{
    if(!sFileName || !*sFileName)
        return 0;
    std::ifstream f;
    f.open(sFileName, std::ios_base::binary | std::ios_base::in);
    if (!f.good() || f.eof() || !f.is_open()) { return 0; }
    f.seekg(0, std::ios_base::beg);
    std::ifstream::pos_type begin_pos = f.tellg(), end_pos;
    f.seekg(0, std::ios_base::end);
    end_pos = f.tellg();
    f.close();
    return end_pos - begin_pos;
}

// extracts the file name from a given path
std::string _PathToFileName(std::string str)
{
    uint32 pathend = str.find_last_of("/\\");
    if(pathend != std::string::npos)
    {
        return str.substr(pathend+1);
    }
    return str;
}

std::string NormalizeFilename(std::string s)
{
    uint32 p;
    while( (p = s.find('\\')) != std::string::npos)//Replace \ by /
    {
        s.replace(p,1,"/");
    }
    while( (p = s.find(' ')) != std::string::npos)//Replace space by _
    {
        s.replace(p,1,"_");
    }
    std::transform(s.begin(), s.end(), s.begin(), tolower);
    return s;
}
