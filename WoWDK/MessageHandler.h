#pragma once

#include "ByteBuffer.h"
#include "Opcodes.h"

class IMessageHandler
{
public:

	IMessageHandler(void)
	{
	}

	virtual ~IMessageHandler(void)
	{
	}


};
typedef void (IMessageHandler::*MessageFunc)(OpcodeServer cmd, ByteBuffer &packet);