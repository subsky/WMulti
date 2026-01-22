#ifndef ADTFILE_H
#define ADTFILE_H

#include <set>

#define CHUNKS_PER_TILE 256

#include "ADTFileStructs.h"
#ifndef WOWNETEXPORT
#define WOWNETEXPORT __declspec(dllimport)
#endif
#pragma comment(lib, "../Debug/WowNet.lib")
#include "../../WoWNet/MPQ.h"
#include "../IGameLog.h"

class ADTFile
{
public:
	ADTFile(IGameLog *log) : m_log(log) {};
	virtual ~ADTFile() {};
    bool Load(CMPQ *mpq, HANDLE handle);

    ADTMapChunk _chunks[CHUNKS_PER_TILE]; // 16x16
    std::vector<std::string> _textures;
    std::vector<std::string> _wmos;
    std::vector<std::string> _models;
    std::vector<MDDF_chunk> _doodadsp;
    std::vector<MODF_chunk> _wmosp;
    std::vector<MCSE_chunk> _soundemm;
    MHDR_chunk mhdr;
    MCIN_chunk mcin[CHUNKS_PER_TILE];
    uint32 _version;

	IGameLog *m_log;
};


#endif
