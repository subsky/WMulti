#pragma once
#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include <list>
#include "../ActionState.h"
#include "../Item.h"

using namespace std;

enum GossipOptionIcon
{
	GOSSIP_ICON_CHAT = 0,                    //white chat bubble
	GOSSIP_ICON_VENDOR = 1,                    //brown bag
	GOSSIP_ICON_TAXI = 2,                    //flight
	GOSSIP_ICON_TRAINER = 3,                    //book
	GOSSIP_ICON_INTERACT_1 = 4,                    //interaction wheel
	GOSSIP_ICON_INTERACT_2 = 5,                    //interaction wheel
	GOSSIP_ICON_MONEY_BAG = 6,                    //brown bag with yellow dot
	GOSSIP_ICON_TALK = 7,                    //white chat bubble with black dots
	GOSSIP_ICON_TABARD = 8,                    //tabard
	GOSSIP_ICON_BATTLE = 9,                    //two swords
	GOSSIP_ICON_DOT = 10,                   //yellow dot
	GOSSIP_ICON_MAX
};

class CGame;
struct ToBuyItem
{
	ItemInstance item;
	uint32 count = 0;;
	uint32 muid = 0;
	uint32 slot = 0;
	uint32 type = 0;
	ToBuyItem() {};
	ToBuyItem(ItemInstance& i, uint32 c, uint32 m, uint32 s, uint32 t) : item(i), count(c), muid(m), slot(s), type(t) {};
}; 
class NPC : public IMessageHandler
{
public:
	NPC(CGame &game);
	~NPC(void);
	void RegisterMessageHandler(CGame &game);

	int Start(const WoWGUID &npc, bool repair, bool sell, uint32 tobuy = 0, uint32 buycount = 0);
	int Open(const WoWGUID &npc, uint32 value, CActionState::ActionType type);
	int Sell(const WoWGUID &npc, const WoWGUID &item);
	uint32 Buy(const WoWGUID& npc, const ItemInstance& item, uint32 Quantity, uint32 muid, uint32 slot, uint32 type);
	int Repair(const WoWGUID &npc);
	int TrainSpell(const WoWGUID& npc);
	int TrainWeapon(const WoWGUID& npc);
	int TrainProfession(const WoWGUID& npc);
	int BindHearthStone(const WoWGUID& npc);
	int GossipNpc(const WoWGUID &npc, uint32 npctype, list<LPCTSTR> &msgs, bool quest, uint8 icon = GOSSIP_ICON_CHAT);
	void CloseSession(const WoWGUID& npc);

	int ListInventory(const WoWGUID &target);

	void OnGossipMessage(OpcodeServer cmd, ByteBuffer& packet);
	void OnGossipComplete(OpcodeServer cmd, ByteBuffer& packet);
	void OnGossipNpcInteraction(OpcodeServer cmd, ByteBuffer& packet);

	void OnListInventory(OpcodeServer cmd, ByteBuffer &packet);
	void OnSellItem(OpcodeServer cmd, ByteBuffer &packet);
	void OnBuySucceed(OpcodeServer cmd, ByteBuffer& packet);
	void OnPetitionShowList(OpcodeServer cmd, ByteBuffer &packet);
	void OnTrainerList(OpcodeServer cmd, ByteBuffer& packet);
	void OnTrainerBuyFailed(OpcodeServer cmd, ByteBuffer& packet);

	void BuySpell(WoWGUID& npc, uint32 trainerId, uint32 spell);

private:
	int Train(const WoWGUID& npc, CActionState::ActionType type);

	CGame &m_game;
	char message_display[256];

	std::list<ToBuyItem> _toBuyItems;
	uint32 _needBuyItem;
	uint32 _needBuyCount;
};

