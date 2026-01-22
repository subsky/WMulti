#include "Game.h"
#include "BNet.h"
#include "BNetFactory.h"
#include "Library.h"
#include "Opcodes.h"
#include "Hard_Address.h"
#include <Errors.h>
#pragma comment(lib, "zlib.lib")

#include "Cryptography/HmacHash.h"
#include "Cryptography/SessionKeyGeneration.h"
#include "Cryptography/RSA.h"

#include "BoostInitial.h"
#include "BattlenetRpcErrorCodes.h"
#include "SharedDefines.h"
#include <tchar.h>

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif

uint32 GetWoWTickCount()
{
	LARGE_INTEGER now = { 0 };
	QueryPerformanceCounter(&now);
	LARGE_INTEGER freq = { 0 };
	QueryPerformanceFrequency(&freq);

	return (DWORD)((now.QuadPart * 1000) / freq.QuadPart);
};

uint8 const AuthCheckSeed[32] = { 0xDE, 0x3A, 0x2A, 0x8E, 0x6B, 0x89, 0x52, 0x66, 0x88, 0x9D, 0x7E, 0x7A, 0x77, 0x1D, 0x5D, 0x1F,
	0x4E, 0xD9, 0x0C, 0x23, 0x9B, 0xCD, 0x0E, 0xDC, 0xD2, 0xE8, 0x04, 0x3A, 0x68, 0x64, 0xC7, 0xB0 };
uint8 const SessionKeySeed[32] = { 0xE8, 0x1E, 0x8B, 0x59, 0x27, 0x62, 0x1E, 0xAA, 0x86, 0x15, 0x18, 0xEA, 0xC0, 0xBF, 0x66, 0x8C,
	0x6D, 0xBF, 0x83, 0x93, 0xBC, 0xAA, 0x80, 0x52, 0x5B, 0x1E, 0xDC, 0x23, 0xA0, 0x12, 0xB7, 0x50 };
uint8 const ContinuedSessionSeed[32] = { 0x56, 0x5C, 0x61, 0x9C, 0x48, 0x3A, 0x52, 0x1F, 0x61, 0x5D, 0x05, 0x49, 0xB2, 0x9A, 0x39, 0xBF,
	0x4B, 0x97, 0xB0, 0x1B, 0xF9, 0x6C, 0xDE, 0xD6, 0x80, 0x1D, 0xAB, 0x26, 0x02, 0xA9, 0x9B, 0x9D };
uint8 const EncryptionKeySeed[32] = { 0x71, 0xC9, 0xED, 0x5A, 0xA7, 0x0E, 0x4D, 0xFF, 0x4C, 0x36, 0xA6, 0x5A, 0x3E, 0x46, 0x8A, 0x4A,
	0x5D, 0xA1, 0x48, 0xC8, 0x30, 0x47, 0x4A, 0xDE, 0xF6, 0x0D, 0x6C, 0xBE, 0x6F, 0xE4, 0x55, 0x73 };

//uint8 constexpr EnableEncryptionSeed[16] = { 0x7F, 0xD0, 0x1D, 0xA1, 0x24, 0xB7, 0x85, 0x7D, 0x47, 0xF7, 0x8D, 0xA5, 0xE6, 0xFA, 0x00, 0x9B };

//uint8 const ClientTypeSeed_36035[16] = { 0xB6, 0x76, 0x09, 0x71, 0xEB, 0x54, 0xC4, 0xF6, 0xAF, 0x7C, 0x3A, 0x7C, 0xA5, 0xEA, 0xFD, 0x58 };
//classic 1.13.5 36325
//uint8 const ClientTypeSeed_Wn64[16] = { 0xFB, 0x0C, 0x67, 0x04, 0xDC, 0x90, 0x95, 0x7E, 0x41, 0x13, 0xF3, 0xC9, 0x57, 0x15, 0xE1, 0xE8 };
//classic 1.13.6 36714
//uint8 const ClientTypeSeed_Wn64[16] = { 0x2D, 0xAF, 0x66, 0x54, 0xC1, 0xD0, 0x4B, 0x74, 0x71, 0xA4, 0xE4, 0xAE, 0x98, 0xE7, 0x2F, 0x40 };
//classic 1.13.6 36935
//uint8 const ClientTypeSeed_Wn64[16] = { 0x6A, 0x05, 0xDA, 0x35, 0x39, 0xE9, 0x4C, 0x82, 0x2F, 0x47, 0xE0, 0x78, 0xFE, 0xA8, 0xCB, 0x45 };
//classic 1.13.6 37497
//uint8 const ClientTypeSeed_Wn64[16] = { 0xC7, 0x1E, 0x22, 0xD3, 0x7A, 0x26, 0x5E, 0xCD, 0x8A, 0x2C, 0x7E, 0x17, 0x3B, 0x1B, 0xC3, 0x0A };
//tbc 38757
//uint8 const ClientTypeSeed_Wn64[16] = { 0x38, 0x3c, 0x5F, 0x6F, 0x0E, 0x5C, 0x21, 0x0B, 0x81, 0x33, 0xCE, 0xD3, 0x64, 0x66, 0x4A, 0xFB };
//tbc 38892
//uint8 const ClientTypeSeed_Wn64[16] = {0x78, 0x22, 0x6D, 0xAB, 0xB4, 0x02, 0x87, 0x6F, 0x6E, 0x2F, 0xA1, 0x04, 0xDB, 0x0A, 0x48, 0x94};
//tbc 38988
//#define KEY_DATA (0x7FF654A3F7A8 - 0x7FF651C90000)
//uint8 const ClientTypeSeed_Wn64[16] = { 0x57, 0x95, 0xB9, 0x65, 0xE2, 0x73, 0xC1, 0x9A, 0xDD, 0x21, 0x64, 0xD0, 0x98, 0xF0, 0x59, 0x5A };
//wotlk 46368
#ifdef ERA
#define KEY_DATA (0x7FF75B3672E0 - 0x7FF756BC0000)
uint8 const ClientTypeSeed_Wn64[16] = { 0x0E, 0x42, 0x79, 0x07, 0xA6, 0x4D, 0x16, 0x3B, 0x42, 0xD3, 0xAD, 0x0A, 0xD4, 0x2C, 0xE7, 0xC0 };

#elif defined WLK
#define KEY_DATA (0x7FF7AEFA12F8 - 0x7FF7AB0F0000)
uint8 const ClientTypeSeed_Wn64[16] = { 0x4A, 0x6F, 0xEC, 0xFF, 0xB2, 0xA7, 0xD7, 0x0D, 0x8C, 0xD5, 0x05, 0x29, 0xA6, 0xF9, 0x0C, 0x82 };
#endif


std::string const ServerConnectionInitialize("WORLD OF WARCRAFT CONNECTION - SERVER TO CLIENT - V2");
std::string const ClientConnectionInitialize("WORLD OF WARCRAFT CONNECTION - CLIENT TO SERVER - V2");

//////////////////////////////////////////////////////////////////////
// initial routines
/////////////////////////////////////////////////////////////////////
CGameSocket::CGameSocket(CGameImpl& g, LPCSTR n) : game(g), _name(n), _lastLeft(0), _socket(BoostInitial::instance._io_service), _reason(-1)
{
}

void CGameSocket::connect(const char* ip, uint16 port)
{
	boost::asio::ip::tcp::endpoint ep(boost::asio::ip::address::from_string(ip), port);
	boost::system::error_code ec;

	_reason = -1;
	_socket.connect(ep, ec);

	BoostInitial::instance._io_service.post([this, ec]()
		{
			game.OnConnect(this, ec.value());
			_socket.async_read_some(boost::asio::buffer(_data, max_length),
				boost::bind(&CGameSocket::handle_read, this,
					boost::asio::placeholders::error,
					boost::asio::placeholders::bytes_transferred));
		});
}
void CGameSocket::disconnect()
{
	if (_socket.is_open())
	{
		::ResetEvent(game.m_lock);
		close(IBNet::CONNECT_FORCE_CLOSED);
		::WaitForSingleObject(game.m_lock, INFINITE);
	}
}
void CGameSocket::close(uint32 reason)
{
	_reason = reason;
	BoostInitial::instance._io_service.post([this, reason]()
		{
			if (_socket.is_open())
			{
				//_socket.shutdown(::boost::asio::socket_base::shutdown_both);
				_socket.close();
			}
		});
}
void CGameSocket::handle_read(const boost::system::error_code& error,
	size_t bytes_transferred)
{
	if (!error)
	{
		int nlen = bytes_transferred + _lastLeft;
		ASSERT(nlen <= max_length);
		_lastLeft = 0;
		uint8* buff = (uint8*)_data;
		while (nlen)
		{
			int nLength = game.GetPacketLength(this, buff, nlen);
			if (nLength > nlen)
			{
				game.m_pLog->Format(2, _T("this packet need %x data, current length is %x!"), nLength, nlen);
				if (buff != (uint8*)_data)
				{
					if (((uint8*)_data + nlen) <= buff)// not overlapped
					{
						memcpy(_data, buff, nlen);
					}
					else
					{
						uint8* lastdata = new uint8[nlen];
						memcpy(lastdata, buff, nlen);
						memcpy(_data, lastdata, nlen);
						delete[] lastdata;
					}
				}
				_lastLeft = nlen;
				break;
			}
			else
			{
				game.OnPacket(this, buff, nLength);
				buff += nLength;
				nlen -= nLength;
			}
		}
		_socket.async_read_some(boost::asio::buffer(_data + _lastLeft, max_length - _lastLeft),
			boost::bind(&CGameSocket::handle_read, this,
				boost::asio::placeholders::error,
				boost::asio::placeholders::bytes_transferred));
	}
	else
	{
		_socket.close();
		game.OnClose(this, error.value());
	}
}
int CGameSocket::send(const char* buf, int len)
{
	try
	{
		_socket.write_some(boost::asio::buffer(buf, len));
		return len;
	}
	catch (exception e)
	{
		return 0;
	}

}

/////////////////////////////////////////////////////////////////////

CGameImpl::CGameImpl(ILog* log, void* e, uint32* state, LPCSTR pname) : m_pLog(log), m_lock((HANDLE)e), m_state(state)
, _socket1(*this, (string(pname) + " 1").c_str()), _socket2(*this, (string(pname) + " 2").c_str())
{
	m_pListener = NULL;
	_psocket = &_socket1;
	RegisterMessages();
}

CGameImpl::~CGameImpl()
{
	Disconnect();
}

void CGameImpl::RegisterMessages()
{
	m_handlers[SMSG_AUTH_CHALLENGE] = &CGameImpl::OnAuthChallenge;
	m_handlers[SMSG_ENTER_ENCRYPTED_MODE] = &CGameImpl::OnEnableEncryption;
	m_handlers[SMSG_AUTH_RESPONSE] = &CGameImpl::OnAuthResponse;
	m_handlers[SMSG_COMPRESSED_PACKET] = &CGameImpl::OnCompressedOpcodes;
	m_handlers[SMSG_MULTIPLE_PACKETS] = &CGameImpl::OnCompositeOpcodes;
	m_handlers[SMSG_PONG] = &CGameImpl::OnPong;
	m_handlers[SMSG_SUSPEND_COMMS] = &CGameImpl::OnSuspendConnection;
	//m_handlers[SMSG_CONNECT_TO] = &CGameImpl::OnConnectTo;
	m_handlers[SMSG_RESUME_COMMS] = &CGameImpl::OnResumeConction;
}

//before this call, ensure everything is ok
void CGameImpl::SetGameInfo(const char* strProtocal, unsigned char* keydata, std::vector<uint8>* pTicket, uint32 region, uint32 site, uint32 index)
{
	memcpy(_keyData, keydata, sizeof(_keyData));
	m_pRealmJoinTicket = pTicket;
	m_region = region;
	m_site = site;
	m_index = index;
}
//realm connection
int CGameImpl::Connect(const char* ip, uint16 port)
{
	LPCSTR strIP = inet_ntoa(*(struct in_addr*)(&ip));
	if (m_pLog)
		m_pLog->Format(2, "connctiong to game server %s!", strIP);

	_psocket->connect(ip, port);

	return 0;
}
void CGameImpl::Disconnect()
{
	//boost::system::error_code shutdownError;
	//_socket.shutdown(boost::asio::socket_base::shutdown_both);
	//_psocket->disconnect();
	_socket1.disconnect();
	_socket2.disconnect();
}


void CGameImpl::OnConnect(CGameSocket* from, int errorcode)
{
	int err = 0;
	from->d_stream.zalloc = (alloc_func)0;
	from->d_stream.zfree = (free_func)0;
	from->d_stream.opaque = (voidpf)0;

	from->d_stream.next_in = 0;
	from->d_stream.avail_in = (uInt)0;

	from->d_stream.avail_out = (uInt)0;
	from->d_stream.total_out = 0;
	err = inflateInit2(&from->d_stream, 0xFFFFFFF1);
	from->_authCrypt.Reset();
	m_nPing = 100;
	m_nPingSequence =  1;
	//if (!errorcode)
	//	CBNetFactory::instance.GetTickGenerator().AddListener(this);
}

void CGameImpl::OnClose(CGameSocket* from, int nErrorCode)
{
	//CBNetFactory::instance.GetTickGenerator().RemoveListener(this);

	int err = inflateEnd(&from->d_stream);
	//reset here is not working, client could still send packets
	//from->_authCrypt.Reset();
	//if (_socket.is_open())
	//	_socket.close();
	if (m_pLog)
		m_pLog->Format(2, "%s Socket closed with code %x", from->_name.c_str(), nErrorCode);
	if (m_pListener)
	{
		if (!GetAnotherSocket(from)->_socket.is_open()) //all closed
		{
			m_pListener->OnGameClose(nErrorCode);
			m_pListener->OnSessionEnded();
		}
	}
	if (from->_reason == IBNet::CONNECT_FORCE_CLOSED)
		::SetEvent(m_lock);

	/* changed @3.4.2
	else if (*m_state == GAME_AUTH_IN_PROGRESS)
	{
		*m_state = IBNet::CONNECT_FAILED_UNKNOWN;
		::SetEvent(m_lock);
	}*/
}

/**
Every 30 seconds
*/
void CGameImpl::KeepAlive(uint32 late)
{
	ByteBuffer packet;
	QueryPerformanceCounter(&m_nPingTick);
	packet << m_nPingSequence ++;
	packet << late;
	SendPacket(CMSG_PING, packet);
}

void CGameImpl::OnPong(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	//packet >> m_nPing;
	LARGE_INTEGER now = {0};
	QueryPerformanceCounter(&now);
	LARGE_INTEGER freq={0};
	QueryPerformanceFrequency(&freq); 

	m_nPing =(uint32)(((now.QuadPart - m_nPingTick.QuadPart) * 1000)/freq.QuadPart);
	if (m_pListener)
		m_pListener->OnPing(m_nPing);
}
int CGameImpl::GetPacketLength(CGameSocket* from, uint8* buf, int len)
{
	if (!from->_authCrypt.IsInitialized())
	{
		if (memcmp(ServerConnectionInitialize.data(), buf, min(len, ServerConnectionInitialize.size())) == 0)
			return ServerConnectionInitialize.size() + 1;
	}
	else if (len < 16)
		return 16;
	PacketHeader* header = reinterpret_cast<PacketHeader*>(buf);
	return header->Size + sizeof(PacketHeader);
}
void CGameImpl::OnPacket(CGameSocket *from, uint8* buf, int len)
{
	if (!from->_authCrypt.IsInitialized())
	{
		if (memcmp(ServerConnectionInitialize.data(), buf, min(len, ServerConnectionInitialize.size())) == 0)
		{
			from->_socket.write_some(boost::asio::buffer(ClientConnectionInitialize.c_str(), ClientConnectionInitialize.size()));
			CHAR line[1] = {'\n'};
			from->_socket.write_some(boost::asio::buffer(line, sizeof(line)));
			return;
		}
	}

	PacketHeader* header = reinterpret_cast<PacketHeader*>(buf);
	if (!from->_authCrypt.DecryptRecv((uint8*)buf + sizeof(PacketHeader), header->Size, header->Tag))
	{
		m_pLog->Format(1, _T("WorldSocket::ReadHeaderHandler(): client %s failed to decrypt packet (size: %u)"), _T(""), header->Size);
		return;
	}
	OpcodeServer cmd = *(OpcodeServer*)((uint8*)buf + sizeof(PacketHeader));

	ByteBuffer info(header->Size);
	info.append((uint8*)buf + sizeof(PacketHeader) + sizeof(OpcodeServer), header->Size - sizeof(OpcodeServer));
	DeliverPacket(from, cmd, info);
}

void CGameImpl::DeliverPacket(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	//Opcodes cmd = serverOpcodeTable.GetOpcodeByNumber(number);
	if (cmd > MAX_OPCODE)
		return;
	packet.rpos(0);
	int loglevel = (cmd == SMSG_MULTIPLE_PACKETS || cmd == SMSG_COMPRESSED_PACKET) ? 10 : 5;
	{
		if (m_pLog->WillLog(loglevel))
		{
			const ServerOpcodeHandler* handler = opcodeTable[(OpcodeServer)cmd];
			LPCSTR msg = handler != NULL ? handler->Name : NULL;
			CHAR strHeader[128] = { 0 };
			if (msg == NULL)
				sprintf(strHeader, "[%s Received - unknown cmd:%x]:", from->_name.c_str(), cmd);
			else
				sprintf(strHeader, "[%s Received - %s]:", from->_name.c_str(), msg);
			Format(strHeader, packet.size() == 0 ? NULL : packet.contents(), packet.size());
		}
	}

	if (cmd == NULL_OPCODE)
		return;
	if (cmd == SMSG_CONNECT_TO)
	{
		if (*m_state & GAME_AUTH_IN_PROGRESS)
			OnConnectTo(from, cmd, packet);
		else
			m_pListener->OnPacket(cmd, packet);
	}
	else if (m_handlers[cmd])
		(this->*m_handlers[cmd])(from, cmd, packet);
	else if (m_pListener)
		m_pListener->OnPacket(cmd, packet);

}

void CGameImpl::OnCompositeOpcodes(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	uint8* out = (uint8*)packet.contents();
	uint32 len = packet.size();
	const int HEADER_LEN = sizeof(unsigned short) + sizeof(OpcodeServer);

	while (len >= HEADER_LEN)
	{
		uint16 length = *(uint16*)out;
		OpcodeServer cmd = *(OpcodeServer*)(out + sizeof(unsigned short));
		ByteBuffer p;
		p.append(out + HEADER_LEN, length);
		len -= (HEADER_LEN + length);
		out += HEADER_LEN + length;
		DeliverPacket(from, cmd, p);
	}
}
/*
 packet data:
	+0 decompressed length
	+4 after decompress crc
	+8 before decompress crc
*/
void CGameImpl::OnCompressedOpcodes(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 inflatedlength, crcValue, decompressCRC, compressedCRC;
	packet >> inflatedlength >> decompressCRC >> compressedCRC;
	unsigned char* data = new unsigned char[inflatedlength];
	int err = 0;

	from->d_stream.next_in = (Bytef*)packet.contents() + 12;
	from->d_stream.avail_in = (uInt)(packet.size() - 12);

	from->d_stream.avail_out = (uInt)inflatedlength;//sizeof(data);
	from->d_stream.total_out = 0;

	if ((crcValue = adler32(0x09827D8F1, from->d_stream.next_in, from->d_stream.avail_in)) != compressedCRC)
	{
		m_pLog->Format(1, _T("ERROR: adler32 before decompress, adler32:%x read:%x"), crcValue, compressedCRC);
		return;
	}
	while (from->d_stream.avail_in > 0 && err == 0)
	{
		from->d_stream.next_out = data + from->d_stream.total_out;            /* discard the output */
		err = inflate(&from->d_stream, Z_SYNC_FLUSH);
		//CLog::Instance().Format(2, "err:%x, inflate.total_out:%x", err, d_stream.total_out);
		if (err == Z_STREAM_END) break;
	}
	if ((crcValue = adler32(0x09827D8F1, data, inflatedlength)) != decompressCRC)
	{
		m_pLog->Format(1, _T("ERROR: adler32 after decompressed, adler32:%x read:%x"), crcValue, decompressCRC);
		return;
	}

	int len = from->d_stream.total_out;
	unsigned char* out = data;
	ByteBuffer p;
	cmd = *(OpcodeServer*)out;
	p.append(out + sizeof(OpcodeServer), len - sizeof(OpcodeServer));
	DeliverPacket(from, cmd, p);

	delete data;
}
int CGameImpl::SendPacket(OpcodeClient cmd, ByteBuffer& packet)
{
	return _SendPacket(_psocket, cmd, packet);
}
int CGameImpl::_SendPacket(CGameSocket* from, OpcodeClient cmd, ByteBuffer &packet)
{
	if (m_pLog->WillLog(5))
	{
		const ClientOpcodeHandler* handler = opcodeTable[(OpcodeClient)cmd];
		LPCSTR msg = handler != NULL ? handler->Name : NULL;
		CHAR strHeader[128] = { 0 };
		if (msg == NULL)
			sprintf(strHeader, "[%s Sent - unknown cmd:%x]:", from->_name.c_str(), cmd);
		else
			sprintf(strHeader, "[%s Sent - %s]:", from->_name.c_str(), msg);
		Format(strHeader, packet.size() > 0 ? packet.contents() : NULL, packet.size());
	}

	PacketHeader header;
	header.Size = packet.size() + 2;
	ByteBuffer info(sizeof(PacketHeader) + header.Size);
	info.wpos(sizeof(PacketHeader));
	info.append(cmd);
	if (packet.size() > 0)
		info.append(packet.contents(), packet.size());

	if (!from->_authCrypt.EncryptSend((uint8*)info.contents() + sizeof(PacketHeader), header.Size, header.Tag))
	{
		m_pLog->Format(1, _T("WorldSocket::ReadHeaderHandler(): client failed to decrypt packet (size: %u)"), header.Size);
		return 0;
	}

	info.wpos(0);
	info.append(header);

	return from->send((const char*)info.contents(), info.size());

}
void CGameImpl::Format(LPCSTR header, const unsigned char *buf, int nLen)
{
	int nHeader = strlen(header);
	CHAR message[256] = {0};
	strcpy(message, header);
	CHAR* lpszMsg = message + nHeader;
	for(int i = 0; i < nLen; i++)
	{
		if (i % 16 == 0)
		{
			if (i > 0)
			{
				m_pLog->Log(5, message);
				lpszMsg = message + nHeader;
			}
		}
		UCHAR c = buf[i] >> 4;
		*lpszMsg ++ = c > 9 ? 'A' + c - 10 : '0' + c;
		c = buf[i] & 0x0F;
		*lpszMsg ++ = c > 9 ? 'A' + c - 10 : '0' + c;
		*lpszMsg ++ = ' ';
		*lpszMsg = 0;
	}
	m_pLog->Log(5, message);
}


//////////////////////////////////////////////////////////////////////
// Authorization
//////////////////////////////////////////////////////////////////////
void CGameImpl::OnAuthChallenge(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	std::array<uint8, DIGEST_LENGTH> serverChallenge;
	std::array<uint8, 32> DosChallenge;
	uint8 DosZeroBits;

	packet.read(DosChallenge.data(), DosChallenge.size());
	packet.read(serverChallenge.data(), serverChallenge.size());
	packet >> DosZeroBits;

	BigNumber LocalChallenge;
	LocalChallenge.SetRand(8 * DIGEST_LENGTH);


	if (_cKey.Raw != 0)
	{
		HMACSHA hmac(40, _sessionKey.AsByteArray(40).get());
		hmac.UpdateData((uint8*)&_cKey.Raw, sizeof(_cKey.Raw));
		hmac.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
		hmac.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
		hmac.UpdateData(ContinuedSessionSeed, DIGEST_LENGTH);
		hmac.Finalize();

		HMACSHA encryptKeyGen(40, _sessionKey.AsByteArray(40).get());
		encryptKeyGen.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
		encryptKeyGen.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
		encryptKeyGen.UpdateData(EncryptionKeySeed, DIGEST_LENGTH);
		encryptKeyGen.Finalize();

		// only first 16 bytes of the hmac are used
		memcpy(_encryptKey, encryptKeyGen.GetDigest(), DIGEST_LENGTH);

		SHAHASH digest1;
		digest1.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
		digest1.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
		//different here with normal connection //digest1.UpdateData(hmac.GetDigest(), DigestLength);
		digest1.UpdateData(_sessionKey.AsByteArray(40).get(), 40);
		digest1.UpdateData(DosChallenge.data(), DosChallenge.size());
		uint32 nlow = 0;
		uint32 nhigh = 0;
		AuthHash(DosZeroBits, nlow, nhigh, digest1);


		ByteBuffer authSession;
		authSession << nlow << nhigh;
		authSession << _cKey.Raw;
		authSession.append(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
		authSession.append(hmac.GetDigest(), 24);

		_SendPacket(from, CMSG_AUTH_CONTINUED_SESSION, authSession);
		return;
	}

	SHAHASH digestKeyHash;
	digestKeyHash.UpdateData(_keyData, sizeof(_keyData));
	digestKeyHash.UpdateData(ClientTypeSeed_Wn64, sizeof(ClientTypeSeed_Wn64));

	digestKeyHash.Finalize();

	HMACSHA hmac(digestKeyHash.GetLength(), digestKeyHash.GetDigest());
	hmac.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
	hmac.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
	hmac.UpdateData(AuthCheckSeed, DIGEST_LENGTH);
	hmac.Finalize();

	SHAHASH keyData;
	keyData.UpdateData(_keyData, sizeof(_keyData));
	keyData.Finalize();

	HMACSHA sessionKeyHmac(keyData.GetLength(), keyData.GetDigest());
	sessionKeyHmac.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
	sessionKeyHmac.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
	sessionKeyHmac.UpdateData(SessionKeySeed, sizeof(SessionKeySeed));
	sessionKeyHmac.Finalize();

	uint8 sessionKey[40];
	SessionKeyGenerator<SHA512Hash> sessionKeyGenerator(sessionKeyHmac.GetDigest(), sessionKeyHmac.GetLength());
	sessionKeyGenerator.Generate(sessionKey, 40);

	_sessionKey.SetBinary(sessionKey, 40);

	HMACSHA encryptKeyGen(40, sessionKey);
	encryptKeyGen.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
	encryptKeyGen.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
	encryptKeyGen.UpdateData(EncryptionKeySeed, sizeof(EncryptionKeySeed));
	encryptKeyGen.Finalize();

	// only first 16 bytes of the hmac are used
	memcpy(_encryptKey, encryptKeyGen.GetDigest(), DIGEST_LENGTH);

	SHAHASH digest1;
	digest1.UpdateData(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
	digest1.UpdateData(serverChallenge.data(), DIGEST_LENGTH);
	digest1.UpdateData(hmac.GetDigest(), DIGEST_LENGTH);
	digest1.UpdateData(DosChallenge.data(), DosChallenge.size());
	uint32 nlow = 0;
	uint32 nhigh = 0;
	AuthHash(DosZeroBits, nlow, nhigh, digest1);

	ByteBuffer authSession;
	authSession << nlow << nhigh; 
	authSession << (uint32)m_region;
	authSession << (uint32)m_site;
	authSession << (uint32)m_index;
	authSession.append(LocalChallenge.AsByteArray(DIGEST_LENGTH).get(), DIGEST_LENGTH);
	authSession.append(hmac.GetDigest(), 24);
	authSession.WriteBit(0);//not use ipv6
	authSession.FlushBits();
	authSession << (uint32)m_pRealmJoinTicket->size();
	authSession.append(m_pRealmJoinTicket->data(), m_pRealmJoinTicket->size());


	_SendPacket(from, CMSG_AUTH_SESSION, authSession);
	if (m_pListener)
		m_pListener->OnSessionStarted();
}

void CGameImpl::AuthHash(const int value, uint32&low, uint32&high, SHAHASH &original)
{
	__int64 index = 0;
	while(1)
	{
		SHAHASH digest(original);
		digest.UpdateData((unsigned char *)&index, sizeof(__int64));
		digest.Finalize();
		unsigned char *hash = digest.GetDigest();

		for (int i = 0; i < 0x20; i ++)
		for (int j = 0; j < 8; j ++)
		{
			if (hash[i] & (1 << j))
			{
				if ((i * 8 + j) >= value)
				{
					low = index;
					high = *(unsigned long *)((char *)&index + 4);
					return;
				}
				goto LAST;
			}
		}
LAST:
		index ++;
	}
}
void CGameImpl::OnEnableEncryption(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	ByteBuffer p;
	_SendPacket(from, CMSG_ENTER_ENCRYPTED_MODE_ACK, p);

	from->_authCrypt.Init(_encryptKey);

	//CBNetFactory::instance.GetTickGenerator().AddListener(this);

}

void CGameImpl::OnAuthResponse(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 errcode;
    uint8 ActiveExpansionLevel, AccountExpansionLevel; 
	uint32 BillingTimeRemaining, BillingTimeRested, QueuePos = 0, WaitTime = 0, TimeSecondsUntilPCKick;
	uint32 BillingPlan, Unk_V7_3_5;
	uint64 Time;

    packet >> errcode;                             // Auth response ?
	bool ok = packet.ReadBit();
	bool queued = packet.ReadBit();
	if (ok)
	{
		//AvailableRaces
		uint32 VirtualRealmAddress, realms, AvailableClasses, Templates, AccountCurrency;
		packet >> VirtualRealmAddress >> realms >> BillingTimeRested;
		packet >> ActiveExpansionLevel >> AccountExpansionLevel;
		packet >> TimeSecondsUntilPCKick >> AvailableClasses >> Templates >> AccountCurrency;
		packet >> Time;
		//8.3.0
		/*for (int i = 0; i < AvailableClasses; i++)
		{
			uint8 RaceID;
			uint32 classesForRace;
			packet >> RaceID >> classesForRace;
			for (int j = 0; j < classesForRace; ++j)
			{
				uint8 ClassID, ActiveExpansionLevel, AccountExpansionLevel;
				packet >> ClassID >> ActiveExpansionLevel >> AccountExpansionLevel;
			}
		}*/
		for (int i = 0; i < AvailableClasses; ++i)
		{
			uint8 Class = packet.read<uint8>();
			uint32 classesForRace;
			packet >> classesForRace;
			for (int j = 0; j < classesForRace; j++)
			{
				uint8 ClassID, ActiveExpansionLevel, AccountExpansionLevel, MinActiveExpansionLevel;
				packet >> ClassID >> ActiveExpansionLevel >> AccountExpansionLevel;
				//3.4.3
				packet >> MinActiveExpansionLevel;
			}
		}
		packet.ResetBits();
		bool Trial = packet.ReadBit();
		bool ForceCharacterTemplate = packet.ReadBit();
		bool horde = packet.ReadBit(); // NumPlayersHorde
		bool alliance = packet.ReadBit(); // NumPlayersAlliance
		bool IsVeteranTrial = packet.ReadBit();
		//3.4.3
		bool hasNewBuildKeys = packet.ReadBit();

		packet.ResetBits();
		packet >> BillingPlan >> BillingTimeRemaining >> Unk_V7_3_5;
		bool InGameRoom = packet.ReadBit();
		InGameRoom = packet.ReadBit();
		InGameRoom = packet.ReadBit();

		uint16 numplayers;
		if (horde)
			packet >> numplayers;
		if (alliance)
			packet >> numplayers;

		if (IsVeteranTrial)
		{
			uint64 ExpansionTrialExpiration;
			packet >> ExpansionTrialExpiration;
		}
		if (hasNewBuildKeys)
		{
			for (int i = 0; i < 16; i++)
			{
				uint8 newBuildKey, someKey;
				packet >> newBuildKey >> someKey;
			}
		}

        for (int i = 0; i < realms; ++i)
        {
			packet >> VirtualRealmAddress;
            packet.ResetBits();
            bool IsLocal = packet.ReadBit();
            bool IsInternalRealm = packet.ReadBit();
			//if (ClientVersion.AddedInVersion(ClientVersionBuild.V8_1_0_28724) && ClientVersion.RemovedInVersion(ClientVersionBuild.V8_1_5_29683))
			//	bitsCount = 9;
			uint32 nameLen1 = packet.ReadBits(8);
            uint32 nameLen2 = packet.ReadBits(8);
			string name1, name2;
			packet.read_string(name1, nameLen1);//about 大服务器
			packet.read_string(name2, nameLen2);//about 大服务器
        }
		for (int i = 0; i < Templates; ++i)
		{
			uint32 TemplateSetId, templateClasses;
			packet >> TemplateSetId >> templateClasses;
			for (int j = 0; j < templateClasses; ++j)
			{
				uint8 Class, FactionGroup;
				packet >> Class >> FactionGroup;
			}
			packet.ResetBits();
			uint32 nameLen = packet.ReadBits(7);
			uint32 descLen = packet.ReadBits(10);
			string name, Description;
			packet.read_string(name, nameLen);
			packet.read_string(Description, descLen);
		}
	}

    if (queued)
	{
		packet >> QueuePos;
		packet >> WaitTime;
		packet.ResetBits();
		bool HasFCM = packet.ReadBit();
	}
    if(errcode != ERROR_OK)
	{
		if (errcode == ERROR_NO_AUTH)
			*m_state = IBNet::CONNECT_REALM_AUTHFAILED;
		else
			*m_state = IBNet::CONNECT_FAILED_NOMOREMESSAGE;
		::SetEvent(m_lock);
		return;
	}
	if (errcode == 0x1B)
	{
	}
	if (errcode == ERROR_OK)
	{
		if (QueuePos)
			m_pListener->OnAuthQueue(QueuePos);
		else
	// TODO: add data to generic_text.scp and use the strings here
			*m_state = (*m_state & ACTION_TYPE) + IBNet::CONNECT_SUCCEED;
	//bypass the next evnet as we always do direct game
	//m_lock.SetEvent();

	}
	if (m_pListener)
	{
		//account info, CBot new this message to get account time left
		packet.rpos(0);
		packet.ResetBits();
		m_pListener->OnPacket(cmd, packet);
	}
}

void CGameImpl::OnSuspendConnection(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
#ifdef _DUPE
	if (m_pListener)
		m_pListener->OnServerSwitched();
#endif

	uint32 token;
	packet >> token;
	ByteBuffer tosend;
	tosend << token << (uint32)GetWoWTickCount();//this is a performace value i dont know, @sub_A70F86  5.4.8 b 18414
	_SendPacket(from, CMSG_SUSPEND_COMMS_ACK, tosend);
}

void CGameImpl::OnConnectTo(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	CGameSocket* another = GetAnotherSocket(from);
	uint8 addressType;
	uint8 Signature[256];
	uint32 dstIp;
	uint16 dstPort;
	ConnectToSerial conSerial;
	uint8 con;

	packet.read(Signature, sizeof(Signature));
	packet >> addressType >> dstIp >> dstPort >> (uint32&)conSerial >> con >> _cKey.Raw;
	string ip = inet_ntoa(*(struct in_addr*)(&dstIp));

	if (*m_state & GAME_AUTH_IN_PROGRESS)
	{
		*m_state |= GAME_REDIRECT_IN_PROGRESS;//only logging progress need keep packet to  new connction(like warden packets)
	}
	else if (*m_state & GAME_CHAR_LOGIN_IN_PROGRESS)//connecting to playing game
	{
	}
	else //chaning area
	{
		//m_cs.Lock();
		m_pListener->OnServerSwitching();
		//assert(m_pPlayingGame != NULL)
		//m_cs.Unlock();
	}
	another->connect(ip.c_str(), dstPort);
}

void CGameImpl::OnResumeConction(CGameSocket* from, OpcodeServer cmd, ByteBuffer& packet)
{
	*m_state &= (~GAME_REDIRECT_IN_PROGRESS);
	_psocket = from;

	ByteBuffer tosend2;
	tosend2 << (uint32)0x0B;
	//after m_connectingGame closed the socket, this function only called by the switched socket, it thread safe now.
	//we update m_currentGame in connecting thread
	//if (m_currentGame == &m_loggingGame)
	if (*m_state & GAME_CHAR_LOGIN_IN_PROGRESS)
	{
		tosend2.clear();
		tosend2 << (uint8)2;
		_SendPacket(_psocket, CMSG_VIOLENCE_LEVEL, tosend2);
		//tosend2.clear();
		//m_pPlayingGame->SendPacket(CMSG_REQUEST_CEMETERY_LIST, tosend2);
		//the action state will update on verifyworld function/msg
		tosend2.clear();
		tosend2 << GetWoWTickCount();
		_SendPacket(_psocket, CMSG_QUEUED_MESSAGES_END, tosend2);
		/*for (list<QueuedPacket>::iterator i = m_queued.begin(); i != m_queued.end(); i ++)
			OnPacket((*i).cmd, (*i).packet);
		m_queued.clear();*/
	}
	else //game change regions
	{
		//if (*m_state & GAME_AUTH_IN_PROGRESS)
		//	::SetEvent(m_eTime);

		_SendPacket(GetAnotherSocket(from), CMSG_LOG_DISCONNECT, tosend2);
		GetAnotherSocket(from)->close(IBNet::CONNECT_SUCCEED);

		tosend2.clear();
		tosend2 << GetWoWTickCount();
		_SendPacket(from, CMSG_QUEUED_MESSAGES_END, tosend2);
		/*for (list<QueuedPacket>::iterator i = m_queued.begin(); i != m_queued.end(); i ++)
			OnPacket((*i).cmd, (*i).packet);
		m_queued.clear();*/
		if (!(*m_state & GAME_AUTH_IN_PROGRESS))
		{
			if (*m_state == IBNet::CONNECT_SUCCEED)
				::SetEvent(m_lock);

			m_pListener->OnServerSwitched();
		}
	}
}


///////////////////////////////////////////////////////////////////////////
// realm implementations
///////////////////////////////////////////////////////////////////////////
//2010/05/07 12:15:38:608 [Game Received - SMSG_CHARACTER_LOGIN_FAILED]:02
//charater already in the world
CGame::CGame(ILog* log) : m_lock(CreateEvent(0, 0, 0, 0)), m_eTime(CreateEvent(0, 0, 0, 0)),
	m_pListener(NULL), m_pLog(log), m_assistGameListener(this),
	m_realm(log, m_lock, &m_state, "Realm"), m_game(log, m_lock, &m_state, "Game")
{
	m_realm.BindListener(&m_assistGameListener);
	m_game.BindListener(this);


	m_handlers[SMSG_WARDEN3_DATA] = &CGame::OnWardenData;
	m_handlers[SMSG_WAIT_QUEUE_UPDATE] = &CGame::OnAuthQueue;
	m_handlers[SMSG_WAIT_QUEUE_FINISH] = &CGame::OnAuthQueueComplete;
	//m_handlers[SMSG_REDIRECT_CLIENT] = &CGame::OnRedirectClient;
	//m_handlers[SMSG_FORCE_SEND_QUEUED_PACKETS] = &CGame::OnSendQueuedPackets;
	m_handlers[SMSG_ENUM_CHARACTERS_RESULT] = &CGame::OnCharList;
	m_handlers[SMSG_GENERATE_RANDOM_CHARACTER_NAME_RESULT] = &CGame::OnGenerateRandomName;
	//m_handlers[SMSG_LOGIN_VERIFY_WORLD] = &CGame::OnVerifyWorld;//pass this to wowdk packet, mapmgr need this mapid.
	m_handlers[SMSG_CHARACTER_LOGIN_FAILED] = &CGame::OnLoginFailed;
	//m_handlers[SMSG_INIT_WORLD_STATES] = &CGame::OnInitWorld;
	m_handlers[SMSG_LOGOUT_COMPLETE] = &CGame::OnCharLogout;
	m_handlers[SMSG_CREATE_CHAR] = &CGame::OnCharCreate;
	m_handlers[SMSG_DELETE_CHAR] = &CGame::OnCharDelete;
	//m_handlers[SMSG_TRIGGER_CINEMATIC] = &CGame::OnTriggerCinematic;
};
int CGame::Connect(const char* strProtocal, const char* ip, uint16 port, unsigned char* keydata, std::vector<uint8>* pTicket, uint32 region, uint32 site, uint32 index)
{
	m_pRealmJoinTicket = pTicket;

	m_state = GAME_AUTH_IN_PROGRESS;

	if (strProtocal == NULL)
		m_strProtocal[0] = 0;
	else
		strcpy((char*)m_strProtocal, strProtocal);

	ASSERT(!m_realm._socket1._socket.is_open());
	ASSERT(!m_realm._socket2._socket.is_open());
	ASSERT(!m_game._socket1._socket.is_open());
	ASSERT(!m_game._socket2._socket.is_open());

	m_realm.Reset();
	m_game.Reset();

	m_nPeriod = 30;
	m_nTickCount = 0;
	latency = 0;
	CBNetFactory::instance.GetTickGenerator().AddListener(this);

	m_realm._psocket = &m_realm._socket1;
	//let game connect via socket1 first
	m_game._psocket = &m_game._socket2;

	::ResetEvent(m_lock);
	::ResetEvent(m_eTime);
	m_realm.SetGameInfo(strProtocal, keydata, pTicket, region, site, index);
	int result = m_realm.Connect(ip, port);
	if (result != 0)
		return result;
	HANDLE locks[2] = { m_lock, m_eTime };
	unsigned long wait = WAIT_FAILED;
	while ((wait = WaitForMultipleObjects(2, locks, false, 30 * 1000)) == (WAIT_OBJECT_0 + 1));
	if (wait == WAIT_TIMEOUT)
		m_state = IBNet::CONNECT_FAILED_TIMEOUT;
	return m_state & (~GAME_AUTH_IN_PROGRESS);
};
bool CGame::LogonCharater(const char* user, WoWGUID &id)
{
	//m_pLog->Format(2, "Wait warden initialized");
	//m_warden.WaitTillInitialized();
	m_pLog->Format(2, _T("Logining character"));
	list<PlayerEnum>::iterator i = m_chars.begin();
	for (; i != m_chars.end(); i ++)
	{
		if (strcmp(user, i->m_name.c_str()) == 0 || id == i->m_guid)
		{
			id = i->m_guid;
			break;
		}
	}
	if (!id.IsEmpty())
	{
		//if (!m_warden.WaitTillInitialized())
		{
			//m_pLog->Format(2, "Warden is not initialized after some seconds..."); 
			//return FALSE;
		}
		m_pLog->Format(2, "Logining the selected character:%s...", user);
		m_state |= GAME_CHAR_LOGIN_IN_PROGRESS;
		::ResetEvent(m_lock);
		ByteBuffer packet;
		if (i != m_chars.end())
		{
		}
		WritePackedGuid(packet, id);
		packet << (float)1600.0f;
		//packet << i->m_guid;
		//unsigned char flag = 0;//removed @3.4.0
		//packet << flag;

		SendAssistPacket(CMSG_PLAYER_LOGIN, packet);

		if (::WaitForSingleObject(m_lock, 300 * 1000) != WAIT_OBJECT_0 || m_state != GAME_REQUEST_SUCCEED)//prevent ban?
		{
			m_state &= (~GAME_CHAR_LOGIN_IN_PROGRESS);
			return FALSE;
		}
		return TRUE;
	}
	else
		m_pLog->Format(2, _T("character:%s not found"), user);
	return FALSE;
}

void CGame::OnCharLogout(OpcodeServer cmd, ByteBuffer& packet)
{
	if (m_pListener)
	{
		m_pListener->OnLeave();
		m_pListener->OnPacket(cmd, packet);

		//disconnect assitant game
		ByteBuffer packet;
		packet << (uint32)0x0E;
		//SendAssistPacket(CMSG_LOG_DISCONNECT, packet);
		//if (m_pAssistantGame)
		//	m_pAssistantGame->Close();
	}
}

void CGame::OnVerifyWorld(OpcodeServer cmd, ByteBuffer& packet)
{
	//uint8 reason;
	//packet >> reason;
	m_state = (m_state & (~GAME_CHAR_LOGIN_IN_PROGRESS)) + GAME_REQUEST_SUCCEED;//login succeed
	::SetEvent(m_lock);
	OnEnter();//call onEnter now
}
void CGame::OnLoginFailed(OpcodeServer cmd, ByteBuffer& packet)
{
	uint8 reason;
	packet >> reason;
	m_state = (m_state & (~GAME_CHAR_LOGIN_IN_PROGRESS)) + reason;
	::SetEvent(m_lock);
}

int CGame::ListCharacters(PlayerEnum characters[], int nLen, bool refresh)
{
	if (refresh)
	{
		m_pLog->Log(2, _T("Listing Characters..."));
		m_chars.clear();
		m_state = GAME_REQUEST_FAILED;
		::ResetEvent(m_lock);

		BoostInitial::instance._io_service.post(std::bind(&CGame::EnumCharacters, this));

		if (::WaitForSingleObject(m_lock, 10 * 1000) != WAIT_OBJECT_0)
		{
			m_pLog->Log(2, _T("Listing Character timeout"));
			m_state = GAME_REQUEST_TIMEOUT;
			return 0;
		}
	}
	int result = 0;
	for (list<PlayerEnum>::iterator i = m_chars.begin(); result < nLen && i != m_chars.end(); i++)
		characters[result++] = *i;
	return result;
}
void CGame::EnumCharacters()
{
	m_pLog->Log(2, _T("enum Characters..."));
	if ((m_state & GAME_REDIRECT_IN_PROGRESS) == 0)
	{
		ByteBuffer packet;
		SendAssistPacket(CMSG_ENUM_CHARACTERS, packet);
	}
	else
		BoostInitial::instance._io_service.post(std::bind(&CGame::EnumCharacters, this));
}

struct CharInfo
{
	int namelength;
	bool firstlogin;
};
#ifdef ERA
ByteBuffer& operator >> (ByteBuffer& packet, PlayerEnum& player)
{
	player.m_guid = ReadPackedGuid(packet);

	uint32 VirtualRealmAddress;
	packet >> VirtualRealmAddress;
	packet >> player.m_ListPosition >> player.m_race >> player.m_gender >> player.m_class;
	uint16 specId;
	packet >> specId;
	uint32 customizationCount = 0;
	packet >> customizationCount;
	packet >> player.m_level;
	packet >> (uint32&)player.m_mapId >> (uint32&)player.m_zoneId >> player.m_x >> player.m_y >> player.m_z;
	uint64 GuildClubMemberID = 0;
	packet >> GuildClubMemberID;
	player.m_guild = ReadPackedGuid(packet);

	packet >> (uint32&)player.m_flags >> (uint32&)player.m_flags2 >> (uint32&)player.m_flags3;
	uint8 UnkWod61x;
	packet >> UnkWod61x;
	packet >> (uint32&)player.m_petInfoId >> (uint32&)player.m_petLevel >> (uint32&)player.m_petFamilyId;
	for (int inv = 0; inv < 19; ++inv)
	{
		packet >> (uint32&)player.m_items[inv].displayId >> player.m_items[inv].inventorytype >> (uint32&)player.m_items[inv].enchantId;
		uint8 Subclass;
		packet >> Subclass;
		uint32 ItemModifiedAppearanceID, ItemID, TransmogrifiedItemID;
		packet >> ItemModifiedAppearanceID >> ItemID >> TransmogrifiedItemID;
	}

	uint64 LastPlayedTime;
	uint32 Unknown703, InterfaceVersion, Flags4;
	packet >> Unknown703 >> LastPlayedTime >> InterfaceVersion;// >> Flags4;
	//CustomTabardInfo
	uint32 EmblemStyle, EmblemColor, BorderStyle, BorderColor, BackgroundColor;
	packet >> EmblemStyle >> EmblemColor >> BorderStyle >> BorderColor >> BackgroundColor;
	packet >> (uint32&)player.m_profession1 >> (uint32&)player.m_profession2;

	uint32 TimerunningSeasonID, OverrideSelectScreenFileDataID;
	packet >> TimerunningSeasonID >> OverrideSelectScreenFileDataID;

	for (int j = 0u; j < customizationCount; ++j)
	{
		uint32 ChrCustomizationOptionID, ChrCustomizationChoiceID;
		packet >> ChrCustomizationOptionID >> ChrCustomizationChoiceID;
	}
	uint32 nameLength = packet.ReadBits(6);
	bool FirstLogin = packet.ReadBit();
	packet.ResetBits();
	packet.read_string(player.m_name, nameLength);

	bool BoostInProgress = packet.ReadBit();
	bool RpeResetAvailable = packet.ReadBit();
	bool RpeResetQuestClearAvailable = packet.ReadBit();
	packet.ResetBits();
	uint32 flag4;
	packet >> flag4;

	//this section is not for sure
	uint32 mailSenderLengths, mailSenderTypes;
	packet >> mailSenderLengths >> mailSenderTypes;

	for (int j = 0; j < mailSenderTypes; ++j)
	{
		uint32 MailSenderType;
		packet >> MailSenderType;
	}
	uint32* mailSenderdata = NULL;
	if (mailSenderLengths)
		mailSenderdata = new uint32[mailSenderLengths];
	for (int j = 0; j < mailSenderLengths; j++)
		mailSenderdata[j] = packet.ReadBits(6);
	packet.ResetBits();

	for (int j = 0; j < mailSenderLengths; j++)
	{
		string name;
		if (mailSenderdata[j] > 1)
			packet.read_string(name, mailSenderdata[j]);
	}
	if (mailSenderdata)
		delete[] mailSenderdata;
	return packet;
}
#endif
#ifdef WLK
ByteBuffer& operator >> (ByteBuffer& packet, PlayerEnum& player)
{
	player.m_guid = ReadPackedGuid(packet);
	uint64 GuildClubMemberID = 0;
	packet >> GuildClubMemberID;
	packet >> player.m_ListPosition >> player.m_race >> player.m_class >> player.m_gender;
	//packet >> player.m_skin >> player.m_face >> player.m_hairStyles >> player.m_hairColor;
	//packet >> player.m_facialHair;
	uint32 customizationCount = 0;
	packet >> customizationCount;


	packet >> player.m_level;
	packet >> (uint32&)player.m_zoneId >> (uint32&)player.m_mapId >> player.m_x >> player.m_y >> player.m_z;

	player.m_guild = ReadPackedGuid(packet);

	packet >> (uint32&)player.m_flags >> (uint32&)player.m_flags2 >> (uint32&)player.m_flags3;
	packet >> (uint32&)player.m_petInfoId >> (uint32&)player.m_petLevel >> (uint32&)player.m_petFamilyId;
	packet >> (uint32&)player.m_profession1 >> (uint32&)player.m_profession2;

	for (int inv = 0; inv < 34; ++inv)//strange here not 35 in WowPacketParser
	{
		uint32 ItemModifiedAppearanceID;
		packet >> (uint32&)player.m_items[inv].displayId >> (uint32&)player.m_items[inv].enchantId >> ItemModifiedAppearanceID >> player.m_items[inv].inventorytype;
		uint8 Subclass;
		packet >> Subclass;
	}

	uint64 LastPlayedTime;
	uint32 Unknown703, InterfaceVersion, Flags4;
	uint16 SpecID;
	packet >> LastPlayedTime >> SpecID >> Unknown703 >> InterfaceVersion >> Flags4;

	//this section is not for sure
	uint32 mailSenderLengths, mailSenderTypes, OverrideSelectScreenFileDataID;
	packet >> mailSenderLengths >> mailSenderTypes >> OverrideSelectScreenFileDataID;

	for (int j = 0u; j < customizationCount; ++j)
	{
		uint32 ChrCustomizationOptionID, ChrCustomizationChoiceID;
		packet >> ChrCustomizationOptionID >> ChrCustomizationChoiceID;

	}

	for (int j = 0; j < mailSenderTypes; ++j)
	{
		uint32 MailSenderType;
		packet >> MailSenderType;
	}

	uint32 nameLength = packet.ReadBits(6);
	bool FirstLogin = packet.ReadBit();
	bool BoostInProgress = packet.ReadBit();
	uint32 UnkWod61x = packet.ReadBits(5);
	uint32 Unk = packet.ReadBits(2);
	bool RpeResetAvailable = packet.ReadBit();
	bool RpeResetQuestClearAvailable = packet.ReadBit();

	uint32* mailSenderdata = NULL;
	if (mailSenderLengths)
		mailSenderdata = new uint32[mailSenderLengths];
	for (int j = 0; j < mailSenderLengths; j++)
		mailSenderdata[j] = packet.ReadBits(6);
	packet.ResetBits();

	for (int j = 0; j < mailSenderLengths; j++)
	{
		string name;
		if (mailSenderdata[j] > 1)
			packet.read_string(name, mailSenderdata[j]);
	}
	if (mailSenderdata)
		delete[] mailSenderdata;

	packet.read_string(player.m_name, nameLength);
	return packet;
}
#endif
void CGame::OnCharList(OpcodeServer cmd, ByteBuffer& packet)
{
#ifdef WLK
	uint32 num, MaxCharacterLevel, raceUnlockCount;
	bool Success = packet.ReadBit();
	bool IsDeletedCharacters = packet.ReadBit();
	bool IsNewPlayerRestrictionSkipped = packet.ReadBit();
	bool IsNewPlayerRestricted = packet.ReadBit();
	bool IsNewPlayer = packet.ReadBit();
	bool IsTrialAccountRestricted = packet.ReadBit();
	bool hasDisabledClassesMask = packet.ReadBit();
	//bool IsAlliedRacesCreationAllowed = packet.ReadBit();

	packet.ResetBits();

	packet >> num >> MaxCharacterLevel >> raceUnlockCount;

	uint32 unlockedConditionalAppearanceCount = 0;
	packet >> unlockedConditionalAppearanceCount;
	uint32 raceLimitDisablesCount = 0;
	packet >> raceLimitDisablesCount;

	if (hasDisabledClassesMask)
	{
		uint32 DisabledClassesMask;
		packet >> DisabledClassesMask;
	}
	for (int i = 0; i < unlockedConditionalAppearanceCount; i++)
	{
		uint32 AchievementId, Unused;
		packet >> AchievementId >> Unused;
	}
	for (int i = 0; i < raceLimitDisablesCount; i++)
	{
		uint32 RaceID, BlockReason;
		packet >> RaceID >> BlockReason;
	}

	CharInfo *charinfo = NULL;
	if (num)
		charinfo = new CharInfo[num];
	for (int i = 0; i < num; ++i)
	{
		PlayerEnum player;
		packet >> player;
		m_chars.push_back(player);
    }

    for (int i = 0; i < raceUnlockCount; ++i)
    {
		uint32 RaceID;
		packet >> RaceID;
		bool HasExpansion = packet.ReadBit();
		bool HasAchievement = packet.ReadBit();
		bool HasHeritageArmor = packet.ReadBit();
		packet.ResetBits();
	}
#elif defined(ERA)
	uint32 num, MaxCharacterLevel, raceUnlockCount;

	bool Success = packet.ReadBit();
	bool IsDeletedCharacters = packet.ReadBit();
	bool IsNewPlayerRestrictionSkipped = packet.ReadBit();
	bool IsNewPlayerRestricted = packet.ReadBit();
	bool IsNewPlayer = packet.ReadBit();
	bool IsTrialAccountRestricted = packet.ReadBit();
	bool hasDisabledClassesMask = packet.ReadBit();
	//bool IsAlliedRacesCreationAllowed = packet.ReadBit();
	bool Realmless = packet.ReadBit();
	bool DontCreateCharacterDisplays = packet.ReadBit();

	packet.ResetBits();

	packet >> num;
	uint32 RegionwideCharactersCount;
	packet >> RegionwideCharactersCount;
	packet >> MaxCharacterLevel >> raceUnlockCount;
	uint32 unlockedConditionalAppearanceCount = 0;
	packet >> unlockedConditionalAppearanceCount;
	uint32 raceLimitDisablesCount = 0;
	packet >> raceLimitDisablesCount;
	uint32 WarbandGroupsCount;
	packet >> WarbandGroupsCount;

	if (hasDisabledClassesMask)
	{
		uint32 DisabledClassesMask;
		packet >> DisabledClassesMask;
	}
	for (int i = 0; i < unlockedConditionalAppearanceCount; i++)
	{
		uint32 AchievementId, Unused;
		packet >> AchievementId >> Unused;
	}
	for (int i = 0; i < raceLimitDisablesCount; i++)
	{
		uint32 RaceID, BlockReason;
		packet >> RaceID >> BlockReason;
	}
	for (int i = 0u; i < WarbandGroupsCount; ++i)
	{
		uint64 GroupID;
		uint8 Unknown_1100;
		uint32 Flags, memberCount;
		packet >> GroupID >> Unknown_1100 >> Flags >> memberCount;
		for (int j = 0; j < memberCount; j++)
		{
			int32 WarbandScenePlacementID, Type;
			packet >> WarbandScenePlacementID >> Type;
			WoWGUID guid;
			if (Type == 0)
				packet >> guid;
		}
	}

	CharInfo* charinfo = NULL;
	if (num)
		charinfo = new CharInfo[num];
	for (int i = 0; i < num; ++i)
	{
		PlayerEnum player;
		packet >> player;
		m_chars.push_back(player);
	}
	for (int i = 0; i < RegionwideCharactersCount; ++i)
	{
		PlayerEnum player;
		packet >> player;
		///////////////////////////

		uint64 Money;
		float CurrentSeasonMythicPlusOverallScore;
		uint32 CurrentSeasonBestPvpRating;
		uint8 PvpRatingBracket;
		int16 PvpRatingAssociatedSpecID;
		packet >> Money >> CurrentSeasonMythicPlusOverallScore >> CurrentSeasonBestPvpRating;
		packet >> PvpRatingBracket >> PvpRatingAssociatedSpecID;
	}

	for (int i = 0; i < raceUnlockCount; ++i)
	{
		uint32 RaceID;
		packet >> RaceID;
		bool HasExpansion = packet.ReadBit();
		bool HasAchievement = packet.ReadBit();
		bool HasHeritageArmor = packet.ReadBit();
		packet.ResetBits();
	}
#endif

	m_state = GAME_REQUEST_SUCCEED;
	::SetEvent(m_lock);
	if (charinfo)
		delete[] charinfo;
}

int CGame::GenerateRandomName(char* name, uint8 race, uint8 sex, int nLen)
{
	m_randonName = "";
	ByteBuffer packet;
	packet << race << sex;
	SendAssistPacket(CMSG_GENERATE_RANDOM_CHARACTER_NAME, packet);

	if (::WaitForSingleObject(m_lock, 10 * 1000) != WAIT_OBJECT_0)
	{
		m_pLog->Log(2, _T("generate random name timeout"));
		m_state = GAME_REQUEST_TIMEOUT;
		return 0;
	}
	int result = min(m_randonName.length(), nLen);
	if (result)
		memcpy(name, m_randonName.c_str(), result);
	return result;
}
void CGame::OnGenerateRandomName(OpcodeServer cmd, ByteBuffer& packet)
{
	bool success = packet.ReadBit();
	uint32 len = packet.ReadBits(6);
	packet.read_string(m_randonName, len);
	m_state = GAME_REQUEST_SUCCEED;
	::SetEvent(m_lock);
}

int CGame::CreateCharacter(const char* character,
		unsigned char race, unsigned char klass,
    	unsigned char gender, 
		unsigned char skin, unsigned char face, 
		unsigned char hairStyle, unsigned char hairColor, unsigned char facialHair, 
		unsigned char outfitId)
{
	ByteBuffer packet(30);
	packet.WriteBits(strlen(character), 6);
	packet.WriteBit(0);//hasTemplateSet
	packet.WriteBit(0);//IsTrialBoost
	packet.WriteBit(1);//UseNPE
	packet.FlushBits();
	packet << race << klass << gender;// << skin << face << hairStyle << hairColor << facialHair << outfitId;
	packet << (uint32)0;//customizationCount
	packet.write_string((string)character);
	m_state = GAME_REQUEST_TIMEOUT;
	::ResetEvent(m_lock);
	SendAssistPacket(CMSG_CREATE_CHARACTER, packet);
	if (::WaitForSingleObject(m_lock, 5 * 1000) != WAIT_OBJECT_0 && m_state == CHAR_CREATE_SUCCESS)
	{
		//PlayerEnum characters[]
		ListCharacters(NULL, 0, true);
		return CHAR_CREATE_SUCCESS;
	}
	return m_state;
}

void CGame::OnCharCreate(OpcodeServer cmd, ByteBuffer& packet)
{
	uint8 response;
	packet >> response;
	WoWGUID guid = ReadPackedGuid(packet);
	m_state = response;
	::SetEvent(m_lock);
}

bool CGame::DeleteCharacter(const char* character)
{
	list<PlayerEnum>::iterator i = m_chars.begin();
	for (; i != m_chars.end(); i++)
	{
		if (strcmp(character, i->m_name.c_str()) == 0)
			break;
	}
	if (i != m_chars.end())
	{
		ByteBuffer packet;
		WritePackedGuid(packet, i->m_guid);
		SendAssistPacket(CMSG_CHAR_DELETE, packet);
		if (::WaitForSingleObject(m_lock, 5 * 1000) != WAIT_OBJECT_0 && m_state == CHAR_DELETE_SUCCESS)
			return TRUE;
	}
	return FALSE;
}
void CGame::OnCharDelete(OpcodeServer cmd, ByteBuffer& packet)
{
	uint8 response;
	packet >> response;
	m_state = response;
	::SetEvent(m_lock);
}
void CGame::OnTriggerCinematic(OpcodeServer cmd, ByteBuffer& packet)
{
	ByteBuffer result;
	SendGamePacket(CMSG_COMPLETE_CINEMATIC, result);
}

////////////////////////////////////////////////////////////////////////
////
///////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////
// IGame implementations
///////////////////////////////////////////////////////////////////////////
int CGame::OnWardenPacket(unsigned char *buf, int nLen)
{
	ByteBuffer p(nLen + 4);
	if (nLen > 0)
		p << (int32)nLen;
	p.append(buf, nLen);
	return SendAssistPacket(CMSG_WARDEN3_DATA, p);;
}
//////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////
void CGame::OnPacket(OpcodeServer cmd, ByteBuffer &packet)
{
	if (cmd == SMSG_CONNECT_TO)
		ConnectToPlayServer(cmd, packet);
	else if (cmd == SMSG_DISPLAY_PROMOTION)
		OnDisplayPromotion(cmd, packet);
	//else if (cmd == SMSG_REFRESH_COMPONENT)
	//	OnDisplayPromotion(cmd, packet);
	else if (cmd == SMSG_UNDELETE_COOLDOWN_STATUS_RESPONSE)
		OnUndeleteCDStatusResponse(cmd, packet);
	else if (cmd == SMSG_BATTLE_PAY_GET_PURCHASE_LIST_RESPONSE)
		OnPurchaseListResponse(cmd, packet);
	else if (m_state & GAME_REDIRECT_IN_PROGRESS)
	{
		//m_cs.Lock();
		//m_queued.push_back(QueuedPacket(cmd, packet));
		//m_cs.Unlock();
	}
	else
	{
		if (cmd == SMSG_LOGIN_VERIFY_WORLD)//ensure m_handlers didnt include this message anymore
			OnVerifyWorld(cmd, packet);

		if (m_handlers[cmd])
			(this->*m_handlers[cmd])(cmd, packet);
		else if (m_pListener)
			m_pListener->OnPacket(cmd, packet);
	}
}

void CGame::OnWardenData(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 length = 0;
	packet >> length;
	if (packet.size() == length + 4)
	{
		ByteBuffer warden(length);
		warden.append(packet.contents() + 4, length);
		//m_warden.OnWardenData(warden);
	}
}
void CGame::OnAuthQueue(OpcodeServer cmd, ByteBuffer& packet)
{

	uint32 pos = 0, time = 0;
	bool HasFCM = 0;
	packet >> pos >> time;
	HasFCM = packet.ReadBit();
	packet.ResetBits();
	OnAuthQueue(pos);
}

void CGame::OnConnectionDone()
{
	if (m_state & GAME_AUTH_IN_PROGRESS)
	{
		m_state = ((m_state & (~GAME_AUTH_IN_PROGRESS)) & ACTION_TYPE) + IBNet::CONNECT_SUCCEED;
		if (m_state == IBNet::CONNECT_SUCCEED)//otherwise means queue
			::SetEvent(m_lock);
	}
}

/*void CGame::OnTutorialFlags(uint16 cmd, ByteBuffer& packet)
{
	ByteBuffer tosend;
	SendAssistPacket(CMSG_GET_UNDELETE_CHARACTER_COOLDOWN_STATUS, tosend);
}*/
void CGame::OnDisplayPromotion(OpcodeServer cmd, ByteBuffer& packet)
{
	if (m_state & GAME_AUTH_IN_QUEUE)
		return;
	ByteBuffer tosend;
	SendAssistPacket(CMSG_GET_UNDELETE_CHARACTER_COOLDOWN_STATUS, tosend);
}
void CGame::OnUndeleteCDStatusResponse(OpcodeServer cmd, ByteBuffer& packet)
{
	ByteBuffer tosend;
	SendAssistPacket(CMSG_BATTLE_PAY_GET_PURCHASE_LIST, tosend);
}
void CGame::OnPurchaseListResponse(OpcodeServer cmd, ByteBuffer& packet)
{
	OnConnectionDone();
}
