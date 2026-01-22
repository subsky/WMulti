#pragma once

#include "Service.h"
#include "challenge_service.pb.h"

namespace Battlenet
{
	class Session;
	namespace Services
	{
		class Challenge : public Service<challenge::v1::ChallengeListener>
		{
			typedef Service<challenge::v1::ChallengeListener> ChallengeService;

		public:
			Challenge(Session* session);

			virtual uint32 HandleOnExternalChallenge(::bgs::protocol::challenge::v1::ChallengeExternalRequest const* request);
			virtual uint32 HandleOnExternalChallengeResult(::bgs::protocol::challenge::v1::ChallengeExternalResult const* request);

		};
	}

}
