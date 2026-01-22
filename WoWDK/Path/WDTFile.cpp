#include <fstream>
#include "WDTFile.h"
#include "Tools.h"

char * wdtGetPlainName(char * FileName)
{
	char * szTemp;

	if ((szTemp = strrchr(FileName, '\\')) != NULL)
		FileName = szTemp + 1;
	return FileName;
}
void FixNameCase(char* name, size_t len)
{
	char* ptr = name + len - 1;

	//extension in lowercase
	for (; *ptr != '.'; --ptr)
		*ptr |= 0x20;

	for (; ptr >= name; --ptr)
	{
		if (ptr > name && *ptr >= 'A' && *ptr <= 'Z' && isalpha(*(ptr - 1)))
			*ptr |= 0x20;
		else if ((ptr == name || !isalpha(*(ptr - 1))) && *ptr >= 'a' && *ptr <= 'z')
			*ptr &= ~0x20;
	}
}
inline void flipcc(uint8 *fcc)
{
    char t;
    t=fcc[0];
    fcc[0]=fcc[3];
    fcc[3]=t;
    t=fcc[1];
    fcc[1]=fcc[2];
    fcc[2]=t;
}

bool WDTFile::Load(ByteBuffer& buf)
{
    uint8 *fourcc = new uint8[5];
    fourcc[4] = 0;
    uint32 size;

    while(buf.rpos() < buf.size())
    {
        buf.read(fourcc,4); flipcc(fourcc); 
		if (buf.rpos() == buf.size())
			break;
        buf >> size;

        if(!strcmp((char*)fourcc,"MVER"))
        {
            _mver = buf.read<WDT_MVER_Chunk>();
        }
        else if(!strcmp((char*)fourcc,"MPHD"))
        {
            _mphd = buf.read<WDT_MPHD_Chunk>();
        }
        else if(!strcmp((char*)fourcc,"MAIN"))
        {
            _main = buf.read<WDT_MAIN_Chunk>();
        }
        else if(!strcmp((char*)fourcc,"MWMO"))
        {
			// global map objects
			if (size)
			{
				char *pbuf = new char[size];
				buf.read((int8 *)pbuf, size);
				char *p = pbuf;
				while (p < pbuf + size)
				{
					char* s = wdtGetPlainName(p);
					FixNameCase(s, strlen(s));
					p = p + strlen(p) + 1;
					gWmoInstansName.push_back(s);
				}
				delete[] pbuf;
			}
		}
        else if(!strcmp((char*)fourcc,"MODF"))
        {
			if (size)
			{
                uint32 gnWMO = size / sizeof(MODF);
				for (int i = 0; i < gnWMO; ++i)
				{
                    MODF mapObjDef;
                    buf.read((uint8*)&mapObjDef, sizeof(MODF));
					//WMOInstance inst(buf, gWmoInstansName[id].c_str(), 65, 65);
				}
			}
		}
    }
    delete [] fourcc;
    return true;
}

void WDTFile::_DebugDump(void)
{
    std::string out;
    for(uint32 i=0; i<64; i++)
    {
        for(uint32 j=0; j<64; j++)
        {
            out += (_main.tiles[i*64+j]->flag & 0x1 ? "1" : "0");
        }
        out += "\n";
    }
    printf("WDT DEBUG DUMP, 64x64 TILES:\n");
    printf(out.c_str());
}

