#include "stdafx.h"
#include "BattleNetAuthenticator.h"
#include <string>
#include "ByteBuffer.h"
#include <map>
#include "Auth/AuthCrypt.h"
#include "Wininet.h"
#pragma comment(lib,"Wininet.lib") 

using namespace std;

std::string REGION_US = "US";
std::string REGION_EU = "EU";
std::string REGION_KR = "KR";
std::string REGION_CN = "CN";
static map<std::string, std::string> MOBILE_URLS = map<std::string, std::string>
{
	{ REGION_US, "mobile-service.blizzard.com" },
	{ REGION_EU, "mobile-service.blizzard.com" },
	{ REGION_KR, "mobile-service.blizzard.com" },
	{ REGION_CN, "mobile-service.battlenet.com.cn" }
};

static string ENROLL_PATH = "enrollment/enroll2.htm";
static string SYNC_PATH = "enrollment/time.htm";
static string RESTORE_PATH = "enrollment/initiatePaperRestore.htm";
static string RESTOREVALIDATE_PATH = "enrollment/validatePaperRestore.htm";

const int RESPONSE_BUFFER_SIZE = 64;
const int RESTOREINIT_BUFFER_SIZE = 32;
const int RESTOREVALIDATE_BUFFER_SIZE = 20;

const string ENROLL_MODULUS =
string("955e4bd989f3917d2f15544a7e0504eb9d7bb66b6f8a2fe470e453c779200e5e") +
"3ad2e43a02d06c4adbd8d328f1a426b83658e88bfd949b2af4eaf30054673a14" +
"19a250fa4cc1278d12855b5b25818d162c6e6ee2ab4a350d401d78f6ddb99711" +
"e72626b48bd8b5b0b7f3acf9ea3c9e0005fee59e19136cdb7c83f2ab8b0a2a99";



/// <summary>
/// Public key exponent used to encrypt our data
/// </summary>
const string ENROLL_EXPONENT =
"0101";

string GetMobileUrl(string region)
{
	if (MOBILE_URLS.find(region) != MOBILE_URLS.end())
	{
		return MOBILE_URLS[region];
	}
	else
	{
		return MOBILE_URLS[REGION_US];
	}
}

char ConvertRestoreCodeCharToByte(char c)
{
	if (c >= '0' && c <= '9')
	{
		return (char)(c - '0');
	}
	else
	{
		char index = (char)(c + 10 - 65);
		if (c >= 'I')
		{
			index--;
		}
		if (c >= 'L')
		{
			index--;
		}
		if (c >= 'O')
		{
			index--;
		}
		if (c >= 'S')
		{
			index--;
		}

		return index;
	}
}

char* CreateOneTimePad(int length)
{
	char *result = new char[length];
	char *randomblock = result;
	srand(GetTickCount());

	Sha1Hash digest;
	do
	{
		unsigned char hashBlock[128];
		for (int i = 0; i < 128; i ++)
			hashBlock[i] = rand();

		digest.UpdateData(hashBlock, 128);
		digest.Finalize();
		uint8 *key = digest.GetDigest();
		int cpy = min(digest.GetLength(), length);
		memcpy(randomblock, key, cpy);

		length -= cpy;
		if (length == 0)
			break;
	} while (true);

	return result;
}


void HttpRequest(LPCSTR lpHostName, short sPort, LPCSTR lpUrl, LPCSTR lpMethod, LPCSTR lpPostData, int nPostDataLen, ByteBuffer &result)
{
	HINTERNET hInternet, hConnect, hRequest;

	BOOL bRet;

	std::string strResponse;

	hInternet = (HINSTANCE)InternetOpenA("User-Agent", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	if (!hInternet)
		goto Ret0;

	hConnect = (HINSTANCE)InternetConnectA(hInternet, lpHostName, sPort, NULL, "HTTP/1.1", INTERNET_SERVICE_HTTP, 0, 0);
	if (!hConnect)
		goto Ret0;

	hRequest = (HINSTANCE)HttpOpenRequestA(hConnect, lpMethod, lpUrl, "HTTP/1.1", NULL, NULL, INTERNET_FLAG_RELOAD, 0);
	if (!hRequest)
		goto Ret0;
	if (nPostDataLen)
	{
		LPCSTR lpHeader = "Content-Type: application/octet-stream";
		bRet = HttpAddRequestHeadersA(hRequest, lpHeader, strlen(lpHeader), HTTP_ADDREQ_FLAG_REPLACE | HTTP_ADDREQ_FLAG_ADD);
		if (!bRet)
			goto Ret0;  
	}
	bRet = HttpSendRequest(hRequest, NULL, 0, (LPVOID)lpPostData, nPostDataLen);
	while (TRUE)
	{
		char cReadBuffer[4096];
		unsigned long lNumberOfBytesRead;
		bRet = InternetReadFile(hRequest, cReadBuffer, sizeof(cReadBuffer) - 1, &lNumberOfBytesRead);
		if (!bRet || !lNumberOfBytesRead)
			break;
		result.append(cReadBuffer, lNumberOfBytesRead);
	}
	Ret0:
	if (hRequest)
		InternetCloseHandle(hRequest);
	if (hConnect)
		InternetCloseHandle(hConnect);
	if (hInternet)
		InternetCloseHandle(hInternet);
}


BattleNetAuthenticator::BattleNetAuthenticator() : key_len(0), ServerTimeDiff(0), _lastSyncTick(0)
{
}


BattleNetAuthenticator::~BattleNetAuthenticator()
{
}
void BattleNetAuthenticator::UpdateRegion(LPCTSTR lpszserial)
{
	char serial[0x40] = { 0 };
	int serial_len = WideCharToMultiByte(CP_UTF8, 0, lpszserial, -1, serial, sizeof(serial) - 1, NULL, NULL) - 1;
	region[0] = serial[0];
	region[1] = serial[1];
	region[2] = 0;
}

void BattleNetAuthenticator::Sync()
{
	// check if data is protected
	if (key_len == 0)
	{
		return;
	}

	// don't retry for 5 minutes
	if (_lastSyncTick + 60 * 60 * 1000 >= GetTickCount())
	{
		return;
	}
	// create a connection to time sync server

	ByteBuffer response;
	HttpRequest(GetMobileUrl(region).c_str(), INTERNET_DEFAULT_HTTP_PORT, SYNC_PATH.c_str(), "GET", NULL, 0, response);
	if (response.size() == 0)
	{
		return;
	}

	// return data:
	// 00-07 server time (Big Endian)
	long long servertime;
	char *tmp = (char *)&servertime;
	int index = 0;
	for (int i = 8 - 1; i >= 0; i--)
	{
		tmp[index ++] = response.contents()[i];
	}
	_lastSyncTick = GetTickCount();
	ServerTimeDiff = (long)(servertime - GetCurrentTime());
}

bool BattleNetAuthenticator::Restore(LPCTSTR lpszserial, LPCTSTR lpszrestoreCode)
{
	// get the serial data
	char serial[0x40] = { 0 };
	char restoreCode[0x40] = { 0 };
	int serial_len = WideCharToMultiByte(CP_UTF8, 0, lpszserial, -1, serial, sizeof(serial) - 1, NULL, NULL) - 1;
	int restoreCode_len = WideCharToMultiByte(CP_UTF8, 0, lpszrestoreCode, -1, restoreCode, sizeof(restoreCode) - 1, NULL, NULL) - 1;

	// send the request to the server to get our challenge
	ByteBuffer response;
	region[0] = serial[0];
	region[1] = serial[1];
	region[2] = 0;
	HttpRequest(GetMobileUrl(string(region)).c_str(), INTERNET_DEFAULT_HTTP_PORT, RESTORE_PATH.c_str(), "POST", serial, serial_len, response);
	if (response.size() != RESTOREINIT_BUFFER_SIZE)
		return false;

	// only take the first 10 bytes of the restore code and encode to byte taking count of the missing chars
	char restoreCodeBytes[10];
	for (int i = 0; i < 10; i++)
	{
		restoreCodeBytes[i] = ConvertRestoreCodeCharToByte(restoreCode[i]);
	}

	// build the response to the challenge
	HmacHash hmac(sizeof(restoreCodeBytes), (uint8 *)restoreCodeBytes);
	char *hashdata = new char[serial_len + response.size()];
	memcpy(hashdata, serial, serial_len);
	memcpy(hashdata + serial_len, response.contents(), response.size());
	hmac.UpdateData((uint8 *)hashdata, serial_len + response.size());
	hmac.Finalize();
	delete hashdata;

	// create a random key
	char *oneTimePad = CreateOneTimePad(20);
	char *hashkey = new char[hmac.GetLength() + 20];
	//memcpy(hashkey, hmac.GetDigest(), hmac.GetLength());
	//memcpy(hashkey + hmac.GetLength(), oneTimePad, 20);
	int index = 0;
	for (int i = 0; i < 20; i++)
		hashkey[index++] = oneTimePad[20 - i - 1];
	int hmaclength = hmac.GetLength();
	uint8 *hmac_digest = hmac.GetDigest();
	for (int i = 0; i < hmaclength; i++)
		hashkey[index++] = hmac_digest[hmaclength - i - 1];

	BigNumber bnBlob, bnExp, bnModulus;
	bnBlob.SetBinary((uint8 *)hashkey, hmac.GetLength() + 20);
	bnExp.SetHexStr(ENROLL_EXPONENT.c_str());
	bnModulus.SetHexStr(ENROLL_MODULUS.c_str());
	BigNumber bnRet = bnBlob.ModExp(bnExp, bnModulus);
	delete hashkey;

	uint8 *tmp = bnRet.AsByteArray();
	int encrypted_len = bnRet.GetNumBytes();
	uint8 *encrypted = new uint8[encrypted_len];
	index = 0;
	for (int i = encrypted_len - 1; i >= 0; i--)
		encrypted[index++] = tmp[i];
	// prepend the serial to the encrypted data
	char *postbytes = new char[serial_len + encrypted_len];
	memcpy(postbytes, serial, serial_len);
	memcpy(postbytes + serial_len, encrypted, encrypted_len);
	// send the challenge response back to the server
	response.clear();
	HttpRequest(GetMobileUrl(string(region)).c_str(), INTERNET_DEFAULT_HTTP_PORT, RESTOREVALIDATE_PATH.c_str(), "POST", postbytes, serial_len + encrypted_len, response);
	delete postbytes;
	delete encrypted;
	//read data to secretKey
	// xor the returned data key with our pad to get the actual secret key
	if (response.size() != 20)
		return false;
	memcpy(SecretKey, response.contents(), 20);
	for (int i = 20 - 1; i >= 0; i--)
	{
		SecretKey[i] ^= oneTimePad[i];
	}
	key_len = 20;
	delete oneTimePad;

	ServerTimeDiff = 0L;
	Sync();
	return true;
}

int BattleNetAuthenticator::GetSecretKeyHexString(LPTSTR result, int len)
{
	BigNumber bn;
	bn.SetBinary((uint8 *)SecretKey, sizeof(SecretKey));
	const char * hex = bn.AsHexStr();
	return MultiByteToWideChar(CP_UTF8, 0, hex, -1, result, len);
}

void BattleNetAuthenticator::GetSecretKeyFromHexString(LPCTSTR hex)
{
	char key[0x40] = { 0 };
	int len = WideCharToMultiByte(CP_UTF8, 0, hex, -1, key, sizeof(key) - 1, NULL, NULL);
	BigNumber bn;
	bn.SetHexStr(key);
	if (bn.GetNumBytes() != 20)
		return;
	memcpy(SecretKey, bn.AsByteArray(), 20);
	key_len = 20;
}

long long BattleNetAuthenticator::GetCurrentTime()
{
	//return Convert.ToInt64((DateTime.UtcNow - new DateTime(1970, 1, 1)).TotalMilliseconds);
	FILETIME now;
	GetSystemTimeAsFileTime(&now);
	ULARGE_INTEGER llnow;
	llnow.LowPart = now.dwLowDateTime;
	llnow.HighPart = now.dwHighDateTime;
	return ((llnow.QuadPart - 116444736000000000LL) / 10000LL);
}

string BattleNetAuthenticator::CalculateCode(bool resync, long interval)
{
	long long CurrentTime = GetCurrentTime();
	// sync time if required
	if (resync == true || ServerTimeDiff == 0)
	{
		if (interval > 0)
		{
			ServerTimeDiff = (interval * 30000L) - CurrentTime;
		}
		else
		{
			Sync();
		}
	}

	HmacHash hmac(sizeof(SecretKey), (uint8 *)SecretKey);
	long long CodeInterval = (CurrentTime + ServerTimeDiff) / 30000L;
	uint8 buf[8];
	int index = 0;
	for (int i = 8 - 1; i >= 0; i--)
	{
		buf[index++] = ((uint8 *)(&CodeInterval))[i];
	}

	hmac.UpdateData(buf, 8);
	hmac.Finalize();

	// the last 4 bits of the mac say where the code starts (e.g. if last 4 bit are 1100, we start at byte 12)
	int start = hmac.GetDigest()[19] & 0x0f;

	// extract those 4 bytes
	uint8 bytes[4];
	memcpy(bytes, hmac.GetDigest() + start, 4);
	index = 0;
	for (int i = 4 - 1; i >= 0; i--)
	{
		buf[index++] = bytes[i];
	}
	uint32 fullcode = (*(uint32 *)(buf)) & 0x7fffffff;

	// we use the last 8 digits of this code in radix 10
	uint32 codemask = (uint32)pow(10, 8);
	char code[9] = { 0 };
	sprintf(code, "%00000000d", (fullcode % codemask));

	return string(code);
}
