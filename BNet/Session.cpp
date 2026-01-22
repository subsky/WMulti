#include "Session.h"
#include "Services/ServiceDispatcher.h"
#include "Services/GameUtilitiesService.h"
#include "zlib/zlib.h"
#pragma comment(lib, "zlib.lib")
#include "Log.h"

#include "ByteConverter.h"
#include "BoostInitial.h"

#include "services/ConnectionService.h"
#include "services/AuthenticationService.h"
#include "services/GameUtilitiesService.h"
#include "proto/RealmList/RealmList.pb.h"
#include "proto/Login/Login.pb.h"
#include "JSON/ProtobufJSON.h"
#include "Cryptography/BigNumber.h"

#include <cpprest/http_client.h>
#include <cpprest/filestream.h>
#include <cpprest/json.h>
#include <tchar.h>

#pragma comment(lib, "zlib.lib")
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "cpprest.lib")

using namespace web;                        // Common features like URIs.
using namespace web::http;                  // Common HTTP functionality
using namespace web::http::client;          // HTTP client features



uint32 fourcc(const char* data)
{
	uint32 value = 0u;
	int num = 0;
	while (data[num] && num < 4)
	{
		value = ((value << 8) | ((uint8)(data[num])));
		num++;
	}
	return value;
}


Battlenet::Session::Session(LPLog log)
	: _socket(NULL),
	_requestToken(0),
	_log(log),
	_event(::CreateEvent(0, 0, 0, 0)),
	_queue(::CreateEvent(0, 0, 0, 0))
{

}
Battlenet::Session::~Session()
{
	CloseSocket();
	CloseHandle(_event);
	CloseHandle(_queue);
}


bool Battlenet::Session::Lock(uint32 mili)
{
	return ::WaitForSingleObject(_event, mili) == WAIT_OBJECT_0;
}
void Battlenet::Session::Unlock()
{
	::SetEvent(_event);
}
void Battlenet::Session::UnlockQueue()
{
	::SetEvent(_queue);
}

void Battlenet::Session::start(const char* strBattlenet, unsigned long port)
{
	char strPort[16];
	_ltoa(port, strPort, 10);

	boost::asio::ip::tcp::resolver resolver(BoostInitial::instance._io_service);
	boost::asio::ip::tcp::resolver::query query(strBattlenet, strPort);
	//boost::asio::ip::tcp::resolver::query query("127.0.0.1", "1119");
	boost::asio::ip::tcp::resolver::iterator iterator = resolver.resolve(query);


	::ResetEvent(_event);
	BoostInitial::instance._io_service.post([this, iterator]()
		{
			if (_socket)
				delete _socket;
			_socket = new ssl_socket(BoostInitial::instance._io_service, BoostInitial::instance._context);
			_socket->set_verify_mode(boost::asio::ssl::verify_peer);
			_socket->set_verify_callback(
				boost::bind(&Session::verify_server_certificate, this, _1, _2));
			_socket->lowest_layer().async_connect(iterator->endpoint(), boost::bind(&Session::connect_handler, this, boost::asio::placeholders::error));
		});
	::WaitForSingleObject(_event, INFINITE);
}
void Battlenet::Session::connect_handler(const boost::system::error_code& error)
{
	if (error.value() != 0)
	{
		_log->Format(2, "connecting failed %d", error.value());
		::SetEvent(_event);
		return;
	}
	_socket->async_handshake(boost::asio::ssl::stream_base::client, boost::bind(&Session::hannshake_handler, this, boost::asio::placeholders::error));
}
void Battlenet::Session::hannshake_handler(const boost::system::error_code& error)
{
	if (error.value() != 0)
		_log->Format(2, "handshake failed %d", error.value());
	else
		_socket->async_read_some(boost::asio::buffer(_data, max_length),
			boost::bind(&Session::handle_read, this,
				boost::asio::placeholders::error,
				boost::asio::placeholders::bytes_transferred));
	::SetEvent(_event);
}

/////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////

bool Battlenet::Session::verify_server_certificate(bool preverified,
	boost::asio::ssl::verify_context& ctx)
{
	// The verify callback can be used to check whether the certificate that is  
	// being presented is valid for the peer. For example, RFC 2818 describes  
	// the steps involved in doing this for HTTPS. Consult the OpenSSL  
	// documentation for more details. Note that the callback is called once  
	// for each certificate in the certificate chain, starting from the root  
	// certificate authority.  

	// In this example we will simply print the certificate's subject name.  
	char subject_name[256];
	X509* cert = X509_STORE_CTX_get_current_cert(ctx.native_handle());
	X509_NAME_oneline(X509_get_subject_name(cert), subject_name, 256);
	std::cout << "Verifying " << subject_name << "\n";

	return true;
}

void Battlenet::Session::handle_read(const boost::system::error_code& error,
	size_t bytes_transferred)
{
	if (!error)
	{
		int nlen = bytes_transferred;
		OnPacket(_data, nlen);

		_socket->async_read_some(boost::asio::buffer(_data, max_length),
			boost::bind(&Session::handle_read, this,
				boost::asio::placeholders::error,
				boost::asio::placeholders::bytes_transferred));
	}
	else
	{
		_log->Log(2, "bnet closed");
		_socket->lowest_layer().close();
		delete _socket;
		_socket = NULL;
		_requestToken = 0;
		_allSites.clear();
		_allRealms.clear();
		_characterCounts.clear();
		_responseCallbacks.clear();
		_pending_responses.clear();
		_gameAccounts.clear();
		::SetEvent(_event);
	}
}

void Battlenet::Session::LogPacket(char* packet, int len, BOOL sent)
{
	CHAR msg[100] = { 0 };
	string strHeader = sent ? "Bnet Send:" : "Bnet Received:";
	int nHeader = strHeader.length();
	CHAR* lpszMsg = msg;
	for (int i = 0; i < len; i++)
	{
		if (i % 16 == 0)
		{
			if (i > 0)
				_log->Log(5, msg);
			strcpy(msg, strHeader.c_str());
			lpszMsg = msg + nHeader;
		}
		unsigned char c = ((unsigned char)packet[i]) >> 4;
		*lpszMsg++ = c > 9 ? 'A' + c - 10 : '0' + c;
		c = ((unsigned char)packet[i]) & 0x0F;
		*lpszMsg++ = c > 9 ? 'A' + c - 10 : '0' + c;
		*lpszMsg++ = ' ';
		*lpszMsg = 0;
	}
	_log->Log(5, msg);
}
void Battlenet::Session::OnPacket(char* packet, int &nlen)
{
	int len = nlen;
	char* original = packet;
	LogPacket(packet, len, FALSE);
	while (len > 0)
	{
		if (len < 2)
			return;
		int header_size_ = (packet[0] << 8) | packet[1]; // header size.
		if (len < header_size_ + 2)
			return;
		bgs::protocol::Header header;
		google::protobuf::io::CodedInputStream input_stream((const uint8*)packet + 2, (int)header_size_);
		header.ParseFromCodedStream(&input_stream);
		if ((len -= (2 + header_size_ + header.size())) < 0)
			return;
		MessageBuffer mb(header.size());
		mb.Write(packet + 2 + header_size_, header.size());
		packet += 2 + header_size_ + header.size();

		_log->Format(2, _T("Got server packet service:%x hash:%x token:%x method:%d"), header.service_id(), header.service_hash(), header.token(), header.method_id());

		if (header.service_id() != 0xFE)
		{
			Battlenet::ServiceDispatcher::Instance().Dispatch(this, header.service_hash(), header.token(), header.method_id(), std::move(mb));
		}
		else
		{
			auto itr = _responseCallbacks.find(header.token());
			if (itr != _responseCallbacks.end())
			{
				itr->second(std::move(mb));
				_responseCallbacks.erase(header.token());
			}
			else
			{
				_log->Log(1, _T("not found the response handler!!!"));
			}
		}
	}
}

void Battlenet::Session::SendResponse(uint32 token, ::google::protobuf::Message const* response)
{
	_pending_responses[token] = response->New();
}
void Battlenet::Session::SendResponse(uint32 token, uint32 status)
{
	_pending_responses[token] = new ::bgs::protocol::NO_RESPONSE();
}

void Battlenet::Session::SendRequest(uint32 serviceHash, uint32 methodId, ::google::protobuf::Message const* request, std::function<void(MessageBuffer)> callback)
{
	_responseCallbacks[_requestToken] = std::move(callback);
	SendRequest(serviceHash, methodId, request);
}

void Battlenet::Session::SendRequest(uint32 serviceHash, uint32 methodId, ::google::protobuf::Message const* request)
{
	Header header;
	header.set_service_id(0);
	header.set_service_hash(serviceHash);
	header.set_method_id(methodId);
	header.set_size(request->ByteSize());
	header.set_token(_requestToken++);

	uint16 headerSize = header.ByteSize();
	EndianConvertReverse(headerSize);

	MessageBuffer packet(sizeof(headerSize) + header.GetCachedSize() + request->GetCachedSize());
	packet.Write(&headerSize, sizeof(headerSize));
	uint8* ptr = packet.GetWritePointer();
	packet.WriteCompleted(header.GetCachedSize());
	header.SerializeToArray(ptr, header.GetCachedSize());
	ptr = packet.GetWritePointer();
	packet.WriteCompleted(request->GetCachedSize());
	request->SerializeToArray(ptr, request->GetCachedSize());
	Send(packet);
}
void Battlenet::Session::Send(MessageBuffer& buff)
{
	BoostInitial::instance._io_service.post([this, buff]()
		{
			if (_socket)
			{
				LogPacket((char*)(*(MessageBuffer*)&buff).GetBasePointer(), buff.GetBufferSize(), TRUE);
				boost::system::error_code ec;
				_socket->write_some(boost::asio::buffer((*(MessageBuffer *)&buff).GetReadPointer(), buff.GetActiveSize()), ec);
			}
		});
}
///////////////////////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////
	//
	////////////////////////////////////////////////////////////////////
bool Battlenet::Session::Connect()
{
	PayloadType() = "";
	PayloadUrl() = "";


	::bgs::protocol::connection::v1::ConnectRequest request;
	request.set_use_bindless_rpc(true);


	Battlenet::Services::Connection(this).Connect(&request, std::bind(&Battlenet::Session::ConnectResponse, this, std::placeholders::_1));

	::ResetEvent(_event);
	::ResetEvent(_queue);
	HANDLE locks[2] = { _event, _queue };
	unsigned long wait = WAIT_FAILED;
	while ((wait = WaitForMultipleObjects(2, locks, false, 20 * 1000)) == (WAIT_OBJECT_0 + 1));
	if (wait == WAIT_TIMEOUT)
		return IBNet::CONNECT_FAILED_TIMEOUT;
	if (!PayloadUrl().length() || !PayloadType().length())
		return false;
	return ExternalChallenge() ? IBNet::CONNECT_SUCCEED : IBNet::CONNECT_FAILED_UNKNOWN;
}
void Battlenet::Session::ConnectResponse(::bgs::protocol::connection::v1::ConnectResponse const* response)
{
	if (response->has_client_id() || response->has_server_id())
	{
		::bgs::protocol::authentication::v1::LogonRequest request;
		request.set_program(m_program);//"WoW"
		request.set_platform(m_platform);//Wn64
		request.set_locale(m_locale);//enUS
		request.set_version(m_versionString);//""
		request.set_application_version(m_nAppVersionBuild);//35000
		request.set_allow_logon_queue_notifications(true);

		//https://www.unknowncheats.me/forum/c-and-c-/404493-hwid.html
		/*RGKY":xxx, // RtlGenRandom (Identify)
			"CPGE":xxx, // GetACP
			"ULNG" : xxx, // GetUserDefaultLangID
			"SLNG" : xxx, // GetSystemDefaultLangID
			"CNME" : xxx, // GetComputerNameW
			"UNME" : xxx, // GetUserNameW
			"UTCO" : xxx, // GetTimeZoneInformation
			"CARC" : xxx, // wProcessorArchitecture
			"CREV" : xxx, // wProcessorRevision
			"CLVL" : xxx, // wProcessorLevel
			"PMEM" : xxx, // lpMinimumApplicationAddress >> 20 ?!
			"PSZE" : xxx, // dwActiveProcessorMask >> 20 ?!
			"OVER" : xxx, // cpuid start
			"CVRA" : xxx, .
			"CFTC" : xxx, .
			"CFTD" : xxx, .
			"CEFC" : xxx, .
			"CEFD" : xxx, .
			"CBRD" : xxx, // cpuid end
			"CVEN" : xxx, // RtlGetVersion (%d.%d.%d.%d %s)
			"ANME" : xxx, // GetAdaptersInfo.AdapterName
			"ADSC" : xxx, // GetAdaptersInfo.Description
			"MAC" : xxx // GetAdaptersInfo.Address*/
		//request.set_device_id("{\"MAC\" : 1656745723}");
		//request.set_device_id(m_deviceId);

		Battlenet::Services::Authentication(this).Logon(&request, [](::bgs::protocol::NoData const* nodata) {});
	}
}
bool Battlenet::Session::ExternalChallenge()
{
	BnetLoginTicket() = "";

	uri tmp = uri(utility::conversions::utf8_to_utf16(PayloadUrl()));

	http_client_config config;
	config.set_validate_certificates(false);
	config.set_guarantee_order(true);
	http_client client(tmp, config);

	utf8string path = "";
	utf8string contenttype = "application/json;charset=utf-8";


	/*client.request(methods::GET).then([this](http_response response) -> pplx::task<utility::string_t> {
		//if (response.status_code() == status_codes::OK) {
			return response.extract_string();
		//}
			pplx::task_from_result(utility::string_t());
		})
		.then([this](pplx::task<utility::string_t> previousTask) {
			try {
				utility::string_t const& v = previousTask.get();
				string utf8v = utility::conversions::utf16_to_utf8(v);
			}
			catch (http_exception const& e) {
				printf("Error exception:%s\n", e.what());
			}
			})
			.wait();*/

	Battlenet::JSON::Login::LoginForm loginForm;
	loginForm.set_version("1.0");
	loginForm.set_platform_id(m_platform);
	loginForm.set_program_id(m_program);
	Battlenet::JSON::Login::FormInputValue* input = loginForm.add_inputs();
	input->set_input_id("account_name");
	input->set_value(m_strBNetAccount);
	input = loginForm.add_inputs();
	input->set_input_id("password");
	input->set_value(m_strPassword);

	http_request request(methods::POST);
	//request.set_request_uri(::utility::conversions::to_string_t(path));
	request.headers().add(header_names::accept_language, L"en-US");
	request.headers().add(header_names::accept, L"application/json;charset=utf-8");
	request.headers().add(L"Cookie", L"JSESSIONID=");
	request.headers().add(L"Device-Id", utility::conversions::utf8_to_utf16(m_deviceId));
	request.headers().add(header_names::user_agent, L"Mozilla/4.0");
	request.set_body(::JSON::Serialize(loginForm), contenttype);

	BnetLoginTicket() = m_strLoginTicket;
	if (m_strLoginTicket.length() == 0)
	{
		client.request(request)
			.then([this](http_response response) -> pplx::task<utility::string_t> {
			//if (response.status_code() == status_codes::OK) {
			return response.extract_string();
			//}
			pplx::task_from_result(utility::string_t());
				})
			.then([this](pplx::task<utility::string_t> previousTask) {
					try {
						utility::string_t const& v = previousTask.get();
						string utf8v = utility::conversions::utf16_to_utf8(v);
						Battlenet::JSON::Login::LoginResult loginResult;
						if (::JSON::Deserialize(utf8v.c_str(), &loginResult) && loginResult.authentication_state() == Battlenet::JSON::Login::DONE)
						{
							if (loginResult.has_login_ticket())
								this->BnetLoginTicket() = loginResult.login_ticket();
						}
						//this->BnetLoginTicket() = "KR-bb1ac465944a2809a696a7ad1b11e7e9-1405028261";
#ifdef WLK
					//this->BnetLoginTicket() = "CN-4b9f9bb8e485174dae214d9c6afb605d-167384930";
#endif
					}
					catch (http_exception const& e) {
						printf("Error exception:%s\n", e.what());
					}
				})
					.wait();
	}
			if (BnetLoginTicket().length() > 0)
			{
				::bgs::protocol::authentication::v1::VerifyWebCredentialsRequest request;
				request.set_web_credentials(BnetLoginTicket().c_str());
				Battlenet::Services::Authentication(this).VerifyWebCredentials(&request, [](::bgs::protocol::NoData const* nodata) {});
				return Lock(5000);
			}
			else
				return false;
}

////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////
bool Battlenet::Session::RealmTicket()
{
	::bgs::protocol::game_utilities::v1::ClientRequest request;
	::bgs::protocol::Attribute* attr = request.add_attribute();
#ifdef ERA
	attr->set_name("Command_RealmListTicketRequest_v1_c1");
#elif defined WLK
	attr->set_name("Command_RealmListTicketRequest_v1_wotlk1");
#endif
	attr->mutable_value()->Clear();
	//Param_Identity
	::JSON::RealmList::RealmListTicketIdentity identity;
	identity.set_gameaccountid(SelectedGameAccount().low());
	identity.set_gameaccountregion((SelectedGameAccount().high() >> 32) & 0x0FF);
	attr = request.add_attribute();
	attr->set_name("Param_Identity");
	std::string blob = "JSONRealmListTicketIdentity:" + ::JSON::Serialize(identity);
	attr->mutable_value()->set_blob_value(blob.c_str(), blob.length() + 1);
	//Param_ClientInfo
	::JSON::RealmList::RealmListTicketClientInformation clientInfo;
	::JSON::RealmList::ClientInformation* information = clientInfo.mutable_info();
	information->set_platform(fourcc(m_platform.c_str()));//Wn64
	information->set_currenttime(time(NULL));
	information->set_clientarch(fourcc(m_osArch.c_str()));//x64
	information->set_systemarch(fourcc(m_osArch.c_str()));
	information->set_systemversion(m_osVersion);
	information->set_buildvariant(m_osBuildVariant);
	information->set_timezone(m_timeZone);
	information->set_versiondatabuild(m_nVersionDataBuild);
	information->set_audiolocale(fourcc(m_locale.c_str()));//enUS
	information->set_textlocale(fourcc(m_locale.c_str()));
	information->set_type(fourcc(m_program.c_str()));//WoW
	information->set_platformtype(fourcc(m_platformType.c_str()));//Win
	::JSON::RealmList::ClientVersion* version = information->mutable_version();
	version->set_versionmajor(m_nAppVersionMajor);
	version->set_versionminor(m_nAppVersionMinor);
	version->set_versionrevision(m_nAppVersionRevision);
	version->set_versionbuild(m_nAppVersionBuild);
	BigNumber secret;
	secret.SetRand(8 * 32);
	memcpy(GetClientSecret().data(), secret.AsByteArray(32).get(), 32);
	information->set_secret(secret.AsByteArray(32).get(), 32);
	attr = request.add_attribute();
	attr->set_name("Param_ClientInfo");
	blob = "JSONRealmListTicketClientInformation:" + ::JSON::Serialize(clientInfo);
	attr->mutable_value()->set_blob_value(blob.c_str(), blob.length() + 1);
	Battlenet::Services::GameUtilities(this).ProcessClientRequest(&request, std::bind(&Battlenet::Session::RealmListTicketResponse, this, std::placeholders::_1));

	if (!Lock(5000))
		return false;
	return true;
}
void Battlenet::Session::RealmListTicketResponse(::bgs::protocol::game_utilities::v1::ClientResponse const* response)
{
	for (int i = 0; i < response->attribute_size(); i++)
	{
		if (response->attribute(i).name() == "Param_RealmListTicket")
		{
			_log->Format(2, _T("Got RealmListTicket length:%x"), response->attribute(i).value().blob_value().size());
			RealmListTicket().resize(response->attribute(i).value().blob_value().size());
			memcpy(RealmListTicket().data(), response->attribute(i).value().blob_value().c_str(), RealmListTicket().size());

			::bgs::protocol::game_utilities::v1::GetAllValuesForAttributeRequest request;
#ifdef ERA
			request.set_attribute_key("Command_RealmListRequest_v1_c1");
#elif defined WLK
			request.set_attribute_key("Command_RealmListRequest_v1_wotlk1");
#endif
			Battlenet::Services::GameUtilities(this).GetAllValuesForAttribute(&request, 
				std::bind(&Battlenet::Session::AllValuesForAttributeResponse, 
					this, 
#ifdef ERA
					"Command_RealmListRequest_v1_c1",
#elif defined WLK
					"Command_RealmListRequest_v1_wotlk1",
#endif
					std::placeholders::_1));
		}
	}
}
void Battlenet::Session::AllValuesForAttributeResponse(const char* key, ::bgs::protocol::game_utilities::v1::GetAllValuesForAttributeResponse const* response)
{
	//
#ifdef ERA
	if (std::string("Command_RealmListRequest_v1_c1") == key)
#elif defined WLK
	if (std::string("Command_RealmListRequest_v1_wotlk1") == key)
#endif	
	{
		for (int i = 0; i < response->attribute_value_size(); i++)
		{
			AllSites().push_back(response->attribute_value(i).string_value());
		}
		Unlock();
	}
}

bool Battlenet::Session::LastCharPlayed()
{
	_completedRequests = 0;
	for (int i = 0; i < AllSites().size(); i++)
	{
		::bgs::protocol::game_utilities::v1::ClientRequest request;
		::bgs::protocol::Attribute* attr = request.add_attribute();
#ifdef ERA
		attr->set_name("Command_LastCharPlayedRequest_v1_c1");
#elif defined WLK
		attr->set_name("Command_LastCharPlayedRequest_v1_wotlk1");
#endif	
		attr->mutable_value()->set_string_value(AllSites()[i].c_str());
		attr = request.add_attribute();
		attr->set_name("Param_RealmListTicket");
		attr->mutable_value()->set_blob_value(RealmListTicket().data(), RealmListTicket().size());
		Battlenet::Services::GameUtilities(this).ProcessClientRequest(&request, std::bind(&Battlenet::Session::LastCharPlayedResponse, this, AllSites()[i].c_str(), std::placeholders::_1));
	}
	return AllSites().size() ? Lock(5000) : true;
}
void Battlenet::Session::LastCharPlayedResponse(const char* key, ::bgs::protocol::game_utilities::v1::ClientResponse const* response)
{
	for (int i = 0; i < response->attribute_size(); i++)
	{
		if (response->attribute(i).name() == "Param_RealmEntry")
		{
			CHAR dest[4096];
			ULONG destlen = sizeof(dest);
			uncompress((Bytef*)dest, &destlen, (Bytef*)response->attribute(i).value().blob_value().c_str() + 4, response->attribute(i).value().blob_value().size() - 4);

			::JSON::RealmList::RealmEntry realmEntry;
			if (::JSON::Deserialize(strlen("JamJSONRealmEntry:") + dest, &realmEntry))
			{
			}
		}
		else if (response->attribute(i).name() == "Param_CharacterName")
		{
			response->attribute(i).value().string_value();
		}
		else if (response->attribute(i).name() == "Param_CharacterGUID")
		{
			response->attribute(i).value().blob_value();//  guid
		}
		else if (response->attribute(i).name() == "Param_LastPlayedTime")
		{
			response->attribute(i).value().int_value();
		}
	}
	if (++_completedRequests == AllSites().size())
		Unlock();
}
bool Battlenet::Session::ListRealm()
{
	_completedRequests = 0;
	for (int i = 0; i < AllSites().size(); i++)
	{
		::bgs::protocol::game_utilities::v1::ClientRequest request;
		::bgs::protocol::Attribute* attr = request.add_attribute();
#ifdef ERA
		attr->set_name("Command_RealmListRequest_v1_c1");
#elif defined WLK
		attr->set_name("Command_RealmListRequest_v1_wotlk1");
#endif	
		attr->mutable_value()->set_string_value(AllSites()[i].c_str());
		//realm ticket
		attr = request.add_attribute();
		attr->set_name("Param_RealmListTicket");
		attr->mutable_value()->set_blob_value(RealmListTicket().data(), RealmListTicket().size());
		Battlenet::Services::GameUtilities(this).ProcessClientRequest(&request, std::bind(&Battlenet::Session::RealmListResponse, this, AllSites()[i].c_str(), std::placeholders::_1));
	}
	return AllSites().size() ? Lock(5000) : true;
}

void Battlenet::Session::RealmListResponse(const char* key, ::bgs::protocol::game_utilities::v1::ClientResponse const* response)
{
	for (int i = 0; i < response->attribute_size(); i++)
	{
		if (response->attribute(i).name() == "Param_RealmList")
		{
			uLongf enflatelen = *(uint32*)response->attribute(i).value().blob_value().c_str();
			char* dest = new char[enflatelen];
			uncompress((Bytef*)dest, &enflatelen, (Bytef*)response->attribute(i).value().blob_value().c_str() + 4, response->attribute(i).value().blob_value().size() - 4);

			::JSON::RealmList::RealmListUpdates realmList;
			if (::JSON::Deserialize(strlen("JSONRealmListUpdates:") + dest, &realmList))
			{
				for (int i = 0; i < realmList.updates_size(); i++)
				{
					const ::JSON::RealmList::RealmState& state = realmList.updates(i);
					AllRealms().push_back(RealmInfo(state.update().name().c_str(), state.update().flags(), state.update().wowrealmaddress(), key));
					AllRealms().rbegin()->timezone = state.update().cfgtimezonesid();
					AllRealms().rbegin()->population = state.update().populationstate();
					Log()->Format(4, "%s:realm address:%x flags:%x", state.update().name().c_str(), state.update().wowrealmaddress(), state.update().flags());
				}
			}
			delete[] dest;
		}
		else if (response->attribute(i).name() == "Param_CharacterCountList")
		{
			CHAR dest[4096];
			ULONG destlen = sizeof(dest);
			uncompress((Bytef*)dest, &destlen, (Bytef*)response->attribute(i).value().blob_value().c_str() + 4, response->attribute(i).value().blob_value().size() - 4);

			::JSON::RealmList::RealmCharacterCountList realmCharacterCounts;
			if (::JSON::Deserialize(strlen("JSONRealmCharacterCountList:") + dest, &realmCharacterCounts))
			{
				for (int i = 0; i < realmCharacterCounts.counts_size(); i++)
				{
					CharacterCounts().push_back(RealmCharacterCount(realmCharacterCounts.counts(i).wowrealmaddress(), realmCharacterCounts.counts(i).count()));
				}
			}
		}
	}
	if (++_completedRequests == AllSites().size())
		Unlock();
}
////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////
RealmId Battlenet::Session::JoinRealm(const char* name)
{
	RealmId result;
	RealmInfo* realm = 0;
	for (int i = 0; i < AllRealms().size(); i++)
	{
		if (strcmp(AllRealms()[i].name, name) == 0)
		{
			realm = &AllRealms()[i];
			break;
		}
	}
	if (realm == 0)
		return result;
	::bgs::protocol::game_utilities::v1::ClientRequest request;
	::bgs::protocol::Attribute* attr = request.add_attribute();
#ifdef ERA
	attr->set_name("Command_RealmJoinRequest_v1_c1");
#elif defined WLK
	attr->set_name("Command_RealmJoinRequest_v1_wotlk1");
#endif	
	attr->mutable_value()->set_string_value(realm->siteKey);
	//realm address
	attr = request.add_attribute();
	attr->set_name("Param_RealmAddress");
	attr->mutable_value()->set_uint_value(realm->id);
	//realm ticket
	attr = request.add_attribute();
	attr->set_name("Param_RealmListTicket");
	attr->mutable_value()->set_blob_value(RealmListTicket().data(), RealmListTicket().size());
	//bnet sessionkey
	attr = request.add_attribute();
	attr->set_name("Param_BnetSessionKey");
	attr->mutable_value()->set_blob_value(SessionKey().data(), SessionKey().size());

	Battlenet::Services::GameUtilities(this).ProcessClientRequest(&request, std::bind(&Battlenet::Session::RealmJoinResponse, this, std::placeholders::_1));
	if (!Lock(5000))
		return result;
	result = RealmId(realm->id);
	return result;
}
void Battlenet::Session::RealmJoinResponse(::bgs::protocol::game_utilities::v1::ClientResponse const* response)
{
	for (int i = 0; i < response->attribute_size(); i++)
	{
		if (response->attribute(i).name() == "Param_RealmJoinTicket")
		{
			RealmJoinTicket().resize(response->attribute(i).value().blob_value().size());
			memcpy(RealmJoinTicket().data(), response->attribute(i).value().blob_value().data(), RealmJoinTicket().size());
		}
		else if (response->attribute(i).name() == "Param_ServerAddresses")
		{
			CHAR dest[4096];
			ULONG destlen = sizeof(dest);
			uncompress((Bytef*)dest, &destlen, (Bytef*)response->attribute(i).value().blob_value().c_str() + 4, response->attribute(i).value().blob_value().size() - 4);

			::JSON::RealmList::RealmListServerIPAddresses serverAddresses;
			if (::JSON::Deserialize(strlen("JSONRealmListServerIPAddresses:") + dest, &serverAddresses))
			{
				ServerAddress() = serverAddresses.families(0).addresses(0).ip();
				ServerPort() = serverAddresses.families(0).addresses(0).port();
			}

		}
		else if (response->attribute(i).name() == "Param_JoinSecret")
		{
			memcpy(GetServerSecret().data(), response->attribute(i).value().blob_value().c_str(), GetServerSecret().size());
		}
	}
	if (response->attribute_size() > 0)
		Unlock();
}


