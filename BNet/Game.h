#pragma once

#define WOWNETEXPORT __declspec(dllexport)

#include "Opcodes.h"
#include "IGame.h"
#include "IBNet.h"
#include "Log.h"
#include <list>
#include "zlib/zlib.h"
#include "ITickGenerator.h"
#include "BNetFactory.h"
#include "Cryptography/Authentication/WorldPacketCrypt.h"
#include "Cryptography/BigNumber.h"
#include "Cryptography/SHA256.h"
#include <boost/asio.hpp>  
#include <tchar.h>
#include <afxmt.h>

#include <boost/enable_shared_from_this.hpp>


#define GAME_AUTH_IN_PROGRESS 0x01000000
#define GAME_AUTH_IN_QUEUE 0x02000000
#define GAME_CHAR_LOGIN_IN_PROGRESS 0x04000000
#define GAME_REDIRECT_IN_PROGRESS 0x08000000
#define GAMESERVER_SWITCH_IN_PROGRESS 0x10000000
#define ACTION_RESULT 0x00FFFFFF
#define ACTION_TYPE 0xFF000000

struct PacketHeader
{
	uint32 Size;
	uint8 Tag[12];

	bool IsValidSize() { return Size < 0x10000; }
};
enum class ConnectToSerial : uint32
{
	None = 0,
	Realm = 14,
	WorldAttempt1 = 17,
	WorldAttempt2 = 35,
	WorldAttempt3 = 53,
	WorldAttempt4 = 71,
	WorldAttempt5 = 89
};
enum AddressType : uint8
{
	IPv4 = 1,
	IPv6 = 2,
	NamedSocket = 3 // not supported by windows client
};
union ConnectToKey
{
	struct
	{
		uint64 AccountId : 32;
		uint64 ConnectionType : 1;
		uint64 Key : 31;
	} Fields;

	uint64 Raw;
};

class CGameImpl;
class CGameSocket 
{
public:
	CGameSocket(CGameImpl& g, LPCSTR n);
	void connect(const char* ip, uint16 port);
	void disconnect();
	void close(uint32 reason);
	int send(const char* buf, int len);
	void handle_read(const boost::system::error_code& error,
		size_t bytes_transferred);

	enum { max_length = 65536 };
	char _data[max_length];
	uint32 _lastLeft;
	boost::asio::ip::tcp::socket _socket;
	string _name;

	uint32 _reason;

	WorldPacketCrypt _authCrypt;
	z_stream d_stream;

	CGameImpl &game;
};

#define HMACSHA HmacSha512
#define SHAHASH SHA512Hash
#define DIGEST_LENGTH 32

class CGameImpl
{
public:
	void Reset()
	{

		m_nPing = 0;
		m_nPingSequence = 0;
		m_nPingTick.QuadPart = 0;

		memset(_keyData, 0, sizeof(_keyData));
		//use keydata zero to reset _sessionKey
		_sessionKey.SetBinary(_keyData, 40);
		memset(_encryptKey, 0, sizeof(_encryptKey));
		m_pRealmJoinTicket = NULL;

		m_region = 0;
		m_site = 0;
		m_index = 0;

		_cKey.Raw = 0;;
		_psocket = NULL;
	}

	void RegisterMessages();

	int Connect(const char* ip, uint16 port);
	void SetGameInfo(const char* strProtocal, unsigned char* keydata, std::vector<uint8>* pTicket, uint32 region, uint32 site, uint32 index);

	void BindListener(IGameListener *pListener)
	{
		m_pListener = pListener;
	};

	void SetSessionKey(uint8* session)
	{
		_sessionKey.SetBinary(session, 40);
		//m_warden.SetSessonKey(session);
	}

	void Format(LPCSTR header, const unsigned char *buf, int nLen);

	void OnClose(CGameSocket* from, int nErrorCode);
	void OnConnect(CGameSocket* from, int errorcode);
	virtual void OnPacket(CGameSocket *from, uint8 *buf, int nLen);
	virtual int GetPacketLength(CGameSocket* from, uint8 *buf, int nLen);
	virtual unsigned long GetTimeout() {return 60;};//in seconds
	virtual int SendPacket(OpcodeClient cmd, ByteBuffer &packet);

	void KeepAlive(uint32 late);

	void OnAuthChallenge(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);
	void OnEnableEncryption(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);

	void OnConnectTo(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);
	void OnResumeConction(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);


	void OnSuspendConnection(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);
	void OnAuthResponse(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);
	void OnCompressedOpcodes(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);
	void OnCompositeOpcodes(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);
	void OnPong(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);

	void DeliverPacket(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet);

	
protected:
	friend class CGameSocket;

	CGameImpl(ILog* log, void* e, uint32* state, LPCSTR pname);
	~CGameImpl();
	void Disconnect();

	void AuthHash(const int value, uint32&low, uint32&high, SHAHASH &original);
	int _SendPacket(CGameSocket* from, OpcodeClient cmd, ByteBuffer& packet);

	typedef void (CGameImpl::*Handler)(CGameSocket *from, OpcodeServer cmd, ByteBuffer& packet);
	map<uint32, Handler> m_handlers;

	IGameListener *m_pListener;

	uint32 m_nPing;
	uint32 m_nPingSequence;
	LARGE_INTEGER m_nPingTick;

	friend class CGame;
	uint8 _keyData[64];
	BigNumber _sessionKey;
	uint8 _encryptKey[DIGEST_LENGTH];
	std::vector<uint8>* m_pRealmJoinTicket;

	uint32 m_region, m_site, m_index;

	ConnectToKey _cKey;

	ILog *m_pLog;

	HANDLE m_lock;
	uint32 *m_state;

	CGameSocket _socket1;
	CGameSocket _socket2;
	CGameSocket*_psocket;
	CGameSocket* GetAnotherSocket(CGameSocket*cur)
	{
		if (cur == NULL || cur == &_socket2)
			return &_socket1;
		if (cur == &_socket1)
			return &_socket2;
		return NULL;
	}

};

class CGame : public IGame, IGameListener, boost::enable_shared_from_this<CGame>, CTickListener
{
public:
	enum
	{
		GAME_REQUEST_SUCCEED,
		GAME_REQUEST_FAILED,
		GAME_REQUEST_TIMEOUT,
	};

	int ListCharacters(PlayerEnum charaters[], int nLen, bool refresh = true);
	bool LogonCharater(const char* character, WoWGUID &id);
	int GenerateRandomName(char* name, uint8 race, uint8 sex, int nLen);
	int CreateCharacter(const char* character,
		unsigned char race, unsigned char klass,
    	unsigned char gender, 
		unsigned char skin, unsigned char face, 
		unsigned char hairStyle, unsigned char hairColor, unsigned char facialHair, 
		unsigned char outfitId = 0);
	bool DeleteCharacter(const char* character);
	
	virtual int OnWardenPacket(unsigned char *buf, int nLen);


protected:
	void OnWardenData(OpcodeServer cmd, ByteBuffer& packet);
	void OnUndeleteCDStatusResponse(OpcodeServer cmd, ByteBuffer& packet);
	void OnConnectionDone();
	void OnPurchaseListResponse(OpcodeServer cmd, ByteBuffer& packet);
	void OnDisplayPromotion(OpcodeServer cmd, ByteBuffer& packet);
	//void OnTutorialFlags(uint16 cmd, ByteBuffer& packet);
	void OnAuthQueue(OpcodeServer cmd, ByteBuffer& packet);
	void OnCharList(OpcodeServer cmd, ByteBuffer& packet);
	void OnGenerateRandomName(OpcodeServer cmd, ByteBuffer& packet);
	void OnVerifyWorld(OpcodeServer cmd, ByteBuffer& packet);
	void OnLoginFailed(OpcodeServer cmd, ByteBuffer& packet);
	void OnCharLogout(OpcodeServer cmd, ByteBuffer& packet);
	void OnCharCreate(OpcodeServer cmd, ByteBuffer& packet);
	void OnCharDelete(OpcodeServer cmd, ByteBuffer& packet);
	void OnTriggerCinematic(OpcodeServer cmd, ByteBuffer& packet);

	void EnumCharacters();

	void OnTick()
	{
		m_game.KeepAlive(latency);
		m_realm.KeepAlive(latency);
	};


protected:

private:	
	list<PlayerEnum> m_chars;

	ILog *m_pLog;

	HANDLE m_lock;
	HANDLE m_eTime;

	uint32 m_state;
	string m_randonName;


	typedef void (CGame::*Handler)(OpcodeServer cmd, ByteBuffer& packet);
	map<uint32, Handler> m_handlers;
public:
	CGame(ILog *log);
	~CGame()
	{
		Disconnect();
	};
	void Disconnect()
	{
		//
		//
		m_realm.Disconnect();
		m_game.Disconnect();
		m_chars.clear();
	};

	int SendGamePacket(OpcodeClient cmd, ByteBuffer &packet)
	{
		m_cs.Lock();
		int result = 0;
		/*if (m_state & GAMESERVER_SWITCH_IN_PROGRESS)
		{
			//m_sendingQueued.push_back(QueuedPacket(cmd, packet));
			//result = packet.size();
		}
		else*/
		{
			result = m_game.SendPacket(cmd, packet);
		}
		m_cs.Unlock();
		return result;
	}
	int SendAssistPacket(OpcodeClient cmd, ByteBuffer& packet)
	{
		m_cs.Lock();
		int result = m_realm.SendPacket(cmd, packet);
		m_cs.Unlock();
		return result;
	}

	void BindListener(IGameListener *pListener)
	{
		m_pListener = pListener;
	};
	
	int Connect(const char* strProtocal, const char* ip, uint16 port, unsigned char *keydata, std::vector<uint8>* pTicket, uint32 region, uint32 site, uint32 index);
	//////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////
	void ConnectToPlayServer(OpcodeServer cmd, ByteBuffer &packet)
	{
		/*if (m_state & GAME_AUTH_IN_PROGRESS)
			pGame = m_pAssistantGame;
		else if (m_state & GAME_CHAR_LOGIN_IN_PROGRESS)
			pGame = m_pPlayingGame;
		else //chaning area
		{
			pGame = m_pPlayingGame;
			m_pLog->Format(2, "connctiong to new game server while chaning area!");
		}*/
		m_game.SetSessionKey(m_realm._sessionKey.AsByteArray().get());
		m_game.SetGameInfo((LPCSTR)m_strProtocal, m_realm._keyData, m_pRealmJoinTicket, m_realm.m_region, m_realm.m_site, m_realm.m_index);
		m_game.OnConnectTo(m_game._psocket, cmd, packet);
	};

	void OnEnter()
	{
		//CBNetFactory::instance.GetTickGenerator().AddListener(&m_realm);
		//CBNetFactory::instance.GetTickGenerator().AddListener(&m_game);
		if (m_pListener)
			m_pListener->OnEnter();;
	};
	void OnLeave()
	{
		if (m_pListener)
			m_pListener->OnLeave();
	};
	void OnGameClose(int code)
	{
		CBNetFactory::instance.GetTickGenerator().RemoveListener(this);
		//CBNetFactory::instance.GetTickGenerator().RemoveListener(&m_realm);
		//CBNetFactory::instance.GetTickGenerator().RemoveListener(&m_game);
		m_pLog->Format(2, _T("on game close:%x."), code);
		//only accept connctingGame close
		if (code == IBNet::CONNECT_FORCE_CLOSED)
			return;
		if (m_pListener)
			m_pListener->OnGameClose(code);;
	};
	void OnPing(unsigned long nPing)
	{
		latency = nPing;
		if (m_pListener)
			m_pListener->OnPing(nPing);
	};
	void OnAuthQueue(unsigned long pos)
	{
		if (m_pListener)
			m_pListener->OnAuthQueue(pos);
		//reset the lock time
		if (pos > 0)
			m_state |= GAME_AUTH_IN_QUEUE;
		::SetEvent(m_eTime);
	};
	void OnAuthQueueComplete(OpcodeServer cmd, ByteBuffer &packet)
	{
		m_state &= (~GAME_AUTH_IN_QUEUE);
		::SetEvent(m_lock);
	};
	void OnRealmNameList(list<RealmNameInfo> &ri)
	{
		if (m_pListener)
			m_pListener->OnRealmNameList(ri);
	};
	void OnServerSwitching()
	{
		if (!(m_state & (GAME_AUTH_IN_PROGRESS | GAME_CHAR_LOGIN_IN_PROGRESS)))
		{
			//m_cs.Lock();
			m_state |= GAMESERVER_SWITCH_IN_PROGRESS;
			//m_cs.Unlock();
			if (m_pListener)
				m_pListener->OnServerSwitching();
		}
	}
	void OnServerSwitched()
	{
		//m_cs.Lock();
		m_state &= ~(GAMESERVER_SWITCH_IN_PROGRESS);
		//m_cs.Unlock();
		/*for (list<QueuedPacket>::iterator i = m_sendingQueued.begin(); i != m_sendingQueued.end(); i ++)
			m_pGame->SendPacket((*i).cmd, (*i).packet);
		m_sendingQueued.clear();*/
		if (m_pListener)
			m_pListener->OnServerSwitched();
	}
	void OnSessionStarted()
	{
	};
	void OnSessionEnded()
	{
	};

	void OnPacket(OpcodeServer cmd, ByteBuffer &packet);
	
	class CAssistantGameListener : public IGameListener
	{
public:
		CAssistantGameListener(CGame *game): m_pGame(game)
		{
		};
		void OnEnter()
		{
			m_pGame->OnEnter();
		};
		void OnLeave()
		{
			m_pGame->OnLeave();
		};
		void OnGameClose(int code)
		{
			//m_pGame->m_queued.clear();
		};
		void OnPacket(OpcodeServer cmd, ByteBuffer &packet)
		{
			m_pGame->OnPacket(cmd, packet);
		};
		void OnPing(unsigned long nPing)
		{
			m_pGame->OnPing(nPing);
		}
		void OnAuthQueue(unsigned long pos)
		{
			m_pGame->OnAuthQueue(pos);
		};
		void OnRealmNameList(list<RealmNameInfo> &ri)
		{
		};
		void OnServerSwitching()
		{
			//m_pGame->OnServerSwitching();
		};
		void OnServerSwitched()
		{
			//m_pGame->OnServerSwitched();
		};
		void OnSessionStarted()
		{
			if (m_pGame->m_pListener)
				m_pGame->m_pListener->OnSessionStarted();
		};
		void OnSessionEnded()
		{
			if (m_pGame->m_pListener)
				m_pGame->m_pListener->OnSessionEnded();
		};

		CGame *m_pGame;
	} m_assistGameListener;;
	friend class CAssistantGameListener;
private:
	CGameImpl m_realm;
	CGameImpl m_game;
	uint32 latency;
	uint8 m_strProtocal[64];
	IGameListener *m_pListener;

	std::vector<uint8>* m_pRealmJoinTicket;


	/*typedef struct QueuedPacket
	{
		unsigned long cmd;
		ByteBuffer packet;
		QueuedPacket(unsigned long c, ByteBuffer &p) : cmd(c), packet(p)
		{
		};
	} QueuedPacket;
	list<QueuedPacket> m_queued;
	list<QueuedPacket> m_sendingQueued;*/
	CCriticalSection m_cs;
};

