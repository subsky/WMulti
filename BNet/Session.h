#pragma once
#include "MessageBuffer.h"
#include "Define.h"
#include <cstdlib>  
#include <iostream>  
#include <boost/bind.hpp>  
#include <boost/asio.hpp>  
#include <boost/asio/ssl.hpp>  
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/message.h>
#include <unordered_map>
#include <map>

#include "BoostInitial.h"

#include "proto/entity_types.pb.h"
#include "proto/connection_service.pb.h"
#define WOWNETEXPORT __declspec(dllexport)
#include "IBNet.h"
#include "ILog.h"

typedef boost::asio::ssl::stream<boost::asio::ip::tcp::socket> ssl_socket;

namespace bgs
{
	namespace protocol
	{
		class Variant;

		namespace account
		{
			namespace v1
			{
				class GetAccountStateRequest;
				class GetAccountStateResponse;
				class GetGameAccountStateRequest;
				class GetGameAccountStateResponse;
			}
		}

		namespace authentication
		{
			namespace v1
			{
				class LogonRequest;
				class VerifyWebCredentialsRequest;
			}
		}

		namespace game_utilities
		{
			namespace v1
			{
				class ClientRequest;
				class ClientResponse;
				class GetAllValuesForAttributeRequest;
				class GetAllValuesForAttributeResponse;
			}
		}
	}
}

using namespace bgs::protocol;

struct GameAccount
{
	::bgs::protocol::EntityId accountId;
	std::string name;
	GameAccount(const ::bgs::protocol::EntityId& id) : accountId(id) {}
	GameAccount() {}
};

struct RealmCharacterCount
{
	RealmCharacterCount() : realm(0), count(0) { };
	RealmCharacterCount(uint32 r, uint32 c) : realm(r), count(c) { };

	uint32 realm;
	uint32 count;
};

namespace Battlenet
{
	class Session
	{
	public:
		Session(LPLog log);
		virtual ~Session();

		bool Lock(uint32 mili);
		void Unlock();
		void UnlockQueue();

		void SetLog(ILog* log) { _log = log; }
		ILog* Log() { return _log; }

		bool IsConnected()
		{
			return _socket && _socket->lowest_layer().is_open();
		}

		void start(const char* strBattlenet, unsigned long port);

		/////////////////////////////////////////////////////////
		//
		/////////////////////////////////////////////////////////
		void connect_handler(const boost::system::error_code& error);
		void hannshake_handler(const boost::system::error_code& error);

		bool verify_server_certificate(bool preverified,
			boost::asio::ssl::verify_context& ctx);

		void handle_read(const boost::system::error_code& error,
			size_t bytes_transferred);

		void LogPacket(char* packet, int len, BOOL sent);
		void OnPacket(char* packet, int &len);

		void Send(MessageBuffer& buff);


		void SendResponse(uint32 token, ::google::protobuf::Message const* response);
		void SendResponse(uint32 token, uint32 status);

		void SendRequest(uint32 serviceHash, uint32 methodId, ::google::protobuf::Message const* request, std::function<void(MessageBuffer)> callback);

		void SendRequest(uint32 serviceHash, uint32 methodId, ::google::protobuf::Message const* request);


		void CloseSocket()
		{
			::ResetEvent(_event);
			BoostInitial::instance._io_service.post([this]()
			{
				if (_socket)
				{
					if (_socket->lowest_layer().is_open())
					{
						_socket->lowest_layer().cancel();
						return;
					}
					delete _socket;
					_socket = NULL;
				}
				::SetEvent(_event);
			});
			::WaitForSingleObject(_event, INFINITE);
		}

		std::string GetAddress() { return _server_address; }
		uint32 GetPort() { return _server_port; }

		std::array<uint8, 32>& GetClientSecret() { return _clientSecret; };
		std::array<uint8, 32>& GetServerSecret() { return _serverSecret; };

		std::string& BnetLoginTicket()
		{
			return _bnetLoginTicket;
		}
		::bgs::protocol::EntityId& BnetAccount()
		{
			return _accountId;
		}
		std::vector<GameAccount>& GameAccounts()
		{
			return _gameAccounts;
		}
		::bgs::protocol::EntityId& SelectedGameAccount()
		{
			return _selectedGameAccount;
		}
		std::string& ClientId()
		{
			return _clientId;
		}
		std::string& BattleTag()
		{
			return _battleTag;
		}
		std::array<uint8, 64>& SessionKey()
		{
			return _sessionKey;
		}
		int& ConnectedRegion()
		{
			return _connectedRegion;
		}
		std::vector<uint8>& RealmListTicket()
		{
			return _realmListTicket;
		}
		std::vector<uint8>& RealmJoinTicket()
		{
			return _realmJoinTicket;
		}
		std::vector<std::string>& AllSites()
		{
			return _allSites;
		}
		std::vector<RealmInfo>& AllRealms()
		{
			return _allRealms;
		}
		std::vector<RealmCharacterCount>& CharacterCounts()
		{
			return _characterCounts;
		}

		std::string& ServerAddress()
		{
			return _server_address;
		}
		uint32& ServerPort()
		{
			return _server_port;
		}

		std::string& PayloadUrl()
		{
			return _payloadUrl;
		}
		std::string& PayloadType()
		{
			return _payloadType;
		}

	/// <summary>
	/// 
	/// </summary>
		bool Connect();
		bool ExternalChallenge();
		bool RealmTicket();
		bool LastCharPlayed();
		bool ListRealm();
		RealmId JoinRealm(const char* realm);

		//server response
		void ConnectResponse(::bgs::protocol::connection::v1::ConnectResponse const* response);
		void RealmListTicketResponse(::bgs::protocol::game_utilities::v1::ClientResponse const* response);
		void RealmListResponse(const char* key, ::bgs::protocol::game_utilities::v1::ClientResponse const* response);
		void AllValuesForAttributeResponse(const char* key, ::bgs::protocol::game_utilities::v1::GetAllValuesForAttributeResponse const* response);
		void LastCharPlayedResponse(const char* key, ::bgs::protocol::game_utilities::v1::ClientResponse const* response);
		void RealmJoinResponse(::bgs::protocol::game_utilities::v1::ClientResponse const* response);

		std::string m_bnetGateway;
		uint32 m_port;

		std::string m_platform;
		std::string m_program;
		std::string m_platformType;
		std::string m_locale;
		std::string m_versionString;
		uint32 m_nVersionDataBuild;
		uint32 m_nAppVersionBuild;
		uint32 m_nAppVersionMajor;
		uint32 m_nAppVersionMinor;
		uint32 m_nAppVersionRevision;
		std::string m_osArch;
		std::string m_osVersion;
		std::string m_osBuildVariant;
		std::string m_timeZone;

		std::string m_deviceId;

		std::string m_strBNetAccount;
		std::string m_strPassword;
		std::string m_strLoginTicket;

	private:
		enum { max_length = 8192 };
		
		ssl_socket *_socket;
		char _data[max_length];

		std::unordered_map<uint32, std::function<void(MessageBuffer)>> _responseCallbacks;
		
		std::string _payloadUrl;
		std::string _payloadType;

		uint32 _requestToken;

		//game server info
		std::string _server_address;
		uint32 _server_port;

		//map<short, Battlenet::Service*> m_pending_services;
		std::map<uint32, google::protobuf::Message*> _pending_responses;
		//map<short, uint32_t> m_pending_method_ids;

		std::array<uint8, 32> _clientSecret;
		std::array<uint8, 32> _serverSecret;

		::bgs::protocol::EntityId _accountId;
		std::vector<GameAccount> _gameAccounts;

		::bgs::protocol::EntityId _selectedGameAccount;

		std::vector<uint8> _realmListTicket;
		std::vector<uint8> _realmJoinTicket;

		std::string _bnetLoginTicket;
		std::string _clientId;
		std::string _battleTag;
		std::array<uint8, 64> _sessionKey;
		int _connectedRegion;
		std::vector<std::string> _allSites;
		std::vector<RealmInfo> _allRealms;
		std::vector<RealmCharacterCount> _characterCounts;

		int _completedRequests;

		ILog* _log;

		HANDLE _event;
		HANDLE _queue;

	};

}
