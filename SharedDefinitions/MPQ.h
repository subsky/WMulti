#ifndef MPQ_H
#define MPQ_H

#pragma once

#define _COMMON_NO_THREADS
#include "ByteBuffer.h"
#include <list>
#include <Windows.h>
#include <synchapi.h>

#pragma warning( disable : 4251 )

using namespace std;

class CMPQ
{
public:
    CMPQ();
	virtual ~CMPQ();
	virtual bool Open(LPCTSTR);
    virtual  bool IsOpen(void) { return m_storage != NULL; }
    virtual ByteBuffer ReadFile(HANDLE fh);
	virtual void EnumFiles();
    virtual int ReadFile(HANDLE fh, unsigned char *buf, int len);
    virtual uint32 GetFileSize(HANDLE fh);
	virtual bool SOpenPatchArchive(LPCTSTR*);
    virtual HANDLE OpenFile(LPCTSTR);
	virtual uint32 Seek(HANDLE fh, uint32 low, uint32 hi, uint32 method);
	virtual int64 GetPointer(HANDLE fh) const;
	virtual void Close(void);
	virtual void Close(HANDLE fh);

protected:
	HANDLE m_storage;
	CRITICAL_SECTION m_cs;

};

class Old_CMPQ : public CMPQ
{
public:
    Old_CMPQ(LPCTSTR);
	virtual ~Old_CMPQ();
    ByteBuffer ReadFile(HANDLE fh);
    int ReadFile(HANDLE fh, unsigned char *buf, int len);
    uint32 GetFileSize(HANDLE fh);
	uint32 Seek(HANDLE fh, uint32 low, uint32 hi, uint32 method);
	bool SOpenPatchArchive(LPCTSTR);
    HANDLE OpenFile(LPCTSTR);
	virtual void Close(void);
	void Close(HANDLE fh);

	static Old_CMPQ g_map;

private:

};


class CMPQHelper
{
public:
	CMPQHelper() {};
    ~CMPQHelper();
	void Open(LPCTSTR, LPCTSTR locale);
	virtual void EnumFiles();
	ByteBuffer ExtractFile(LPCTSTR);
    CMPQ *FileExists(LPCTSTR, HANDLE &fh);
private:
    //list<CMPQ*> m_files;
	CMPQ m_mpq;
};

#endif
