#pragma once
#include <afx.h>
#include <string>
#include <map>
#include <list>
#include "Opcodes.h"

class CGame;
class LogMsgCallback;
class LogReader
{
public:
	LogReader(LPCTSTR file, CGame &game);
	inline void RetrieveGameHeader(CHAR* buff, SYSTEMTIME& datetime, CHAR* opcode);
	inline int RetrieveGameData(CHAR* buff, CHAR* data);
    inline void RetrieveRealmHeader(CHAR* buff, SYSTEMTIME& datetime, CHAR* opcode);
    std::list<LogMsgCallback*> callbacks;
};


class MyOpcodeTable
{
public:
    MyOpcodeTable() 
    {
        Initialize();
    };
    ~MyOpcodeTable() {};

    OpcodeServer ServeCode(std::string& name)
    {
        std::map<std::string, OpcodeServer>::iterator i = servers.find(name);
        if (i != servers.end())
            return i->second;
        return SMSG_NULL;
    }
    OpcodeClient ClientCode(std::string& name)
    {
        std::map<std::string, OpcodeClient>::iterator i = clients.find(name);
        if (i != clients.end())
            return i->second;
        return CMSG_NULL;
    }

    static MyOpcodeTable instance;
private:
    void Initialize();
    void ValidateAndSetClientOpcode(OpcodeClient opcode, char const* name);
    void ValidateAndSetServerOpcode(OpcodeServer opcode, char const* name);

    std::map<std::string, OpcodeServer> servers;
    std::map<std::string, OpcodeClient> clients;
};
