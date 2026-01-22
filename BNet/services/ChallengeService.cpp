
#include "ChallengeService.h"
#include "Session.h"
#include "BattlenetRpcErrorCodes.h"
#include "Log.h"


Battlenet::Services::Challenge::Challenge(Session* session) : ChallengeService(session)
{
}

uint32 Battlenet::Services::Challenge::HandleOnExternalChallenge(::bgs::protocol::challenge::v1::ChallengeExternalRequest const* request)
{
	_session->PayloadType() = request->payload_type();
	_session->PayloadUrl() = request->payload();
	_session->Unlock();
	return ERROR_OK;
}

uint32 Battlenet::Services::Challenge::HandleOnExternalChallengeResult(::bgs::protocol::challenge::v1::ChallengeExternalResult const* request)
{
	return ERROR_OK;
}
