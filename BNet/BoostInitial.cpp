#include "BoostInitial.h"

BoostInitial BoostInitial::instance;
BoostInitial::BoostInitial() : _context(boost::asio::ssl::context::sslv23), _work(new boost::asio::io_service::work(_io_service))
{
	_boostThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)BoostInitial::BoostIoService, this, 0, NULL);
}
BoostInitial::~BoostInitial()
{
	delete _work;
	_io_service.stop();
	::WaitForSingleObject(_boostThread, -1);
	CloseHandle(_boostThread);
}
void BoostInitial::BoostIoService(BoostInitial* initial)
{
	initial->_io_service.run();
}