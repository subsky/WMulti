#pragma once
#include <boost/asio.hpp>  
#include <boost/asio/ssl.hpp>  

class BoostInitial
{
public:
	virtual ~BoostInitial();

	boost::asio::ssl::context _context;
	boost::asio::io_service _io_service;

	static BoostInitial instance;

	static void BoostIoService(BoostInitial* initial);
private:
	BoostInitial();
	HANDLE _boostThread;
	boost::asio::io_service::work* _work;

};