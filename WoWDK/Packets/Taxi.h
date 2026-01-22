#pragma once
#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <vector>
class CGame;
class Taxi : public IMessageHandler
{
public:
	Taxi(CGame& game);

    void Load();
    void Reset();
	void RegisterMessageHandler(CGame& game);

    bool EnableNode(uint32 nodeId);
    void FlyTo(uint32 fromId, uint32 toId);

    bool IsTaxiNodeKnown(uint32 nodeidx) const;
    bool SetTaxiNode(uint32 nodeidx);

    WoWGUID taxiNpc;

private:
    WoWGUID RunTo(uint32 nodeId);

    bool EnableTaxiNode(WoWGUID& npc);
    void ActivateTaxi(WoWGUID& npc, uint32 dest);

    void OnNewTaxiPath(OpcodeServer cmd, ByteBuffer& packet);
    void OnTaxiNodeStatus(OpcodeServer cmd, ByteBuffer& packet);
    void OnShowTaxiNodes(OpcodeServer cmd, ByteBuffer& packet);
    void OnActivateTaxiReply(OpcodeServer cmd, ByteBuffer& packet);

	std::vector<uint8> m_availableNodes;


	CGame& m_game;
};

