#pragma once
#include <string>
class BattleNetAuthenticator
{
public:
	BattleNetAuthenticator();
	~BattleNetAuthenticator();
	void UpdateRegion(LPCTSTR serial);

	virtual void Sync();
	bool Restore(LPCTSTR serial, LPCTSTR restoreCode);
	int GetSecretKeyHexString(LPTSTR result, int len);
	void GetSecretKeyFromHexString(LPCTSTR hex);
	std::string CalculateCode(bool resync = false, long interval = -1);
	long long GetCurrentTime();

	char SecretKey[20];
	int key_len;

	char region[3];

	long ServerTimeDiff;
	long _lastSyncTick;
};

