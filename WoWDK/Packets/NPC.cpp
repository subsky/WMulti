#include "../stdafx.h"
#include "NPC.h"
#include "../Game.h"
#include "../Fight.h"


NPC::NPC(CGame &game) : m_game(game)
{
}


NPC::~NPC(void)
{

}

void NPC::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_GOSSIP_MESSAGE, this, static_cast<MessageFunc>(&NPC::OnGossipMessage));
	game.RegisterMessageHandler(SMSG_GOSSIP_COMPLETE, this, static_cast<MessageFunc>(&NPC::OnGossipComplete));
	game.RegisterMessageHandler(SMSG_VENDOR_INVENTORY, this, static_cast<MessageFunc>(&NPC::OnListInventory));
	game.RegisterMessageHandler(SMSG_SELL_RESPONSE, this, static_cast<MessageFunc>(&NPC::OnSellItem));
	game.RegisterMessageHandler(SMSG_PETITION_SHOW_LIST, this, static_cast<MessageFunc>(&NPC::OnPetitionShowList));
	game.RegisterMessageHandler(SMSG_TRAINER_LIST, this, static_cast<MessageFunc>(&NPC::OnTrainerList));
	game.RegisterMessageHandler(SMSG_TRAINER_BUY_FAILED, this, static_cast<MessageFunc>(&NPC::OnTrainerBuyFailed));
	
	game.RegisterMessageHandler(SMSG_BUY_SUCCEEDED, this, static_cast<MessageFunc>(&NPC::OnBuySucceed));
	game.RegisterMessageHandler(SMSG_GOSSIP_OPTION_NPC_INTERACTION, this, static_cast<MessageFunc>(&NPC::OnGossipNpcInteraction));

}


int NPC::Open(const WoWGUID &npc, uint32 value, CActionState::ActionType type)
{
	message_display[0] = 0;
	if (m_game.m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_GOSSIP))
	{
		ByteBuffer packet;
		WritePackedGuid(packet, npc);
		message_display[0] = 0;
		m_game.m_action.Reset64(CActionState::_NPCGOSSIP, 0);
		m_game.m_action.m_nMagic = value;
		m_game.m_action.m_nMagicGuid = npc;
		m_game.SendPacket(CMSG_TALK_TO_GOSSIP, packet);
		if (!m_game.m_action.Lock() || m_game.m_action.m_nMagic == -1)//not found the option
			return -1;
		packet.clear();
		WritePackedGuid(packet, npc);
		packet << (uint32)m_game.m_action.m_nMagic64;//Gossip Id
		packet << (uint32)m_game.m_action.m_nMagic;//Menu Id
		packet << (uint8)0;//box text length;
		//packet.write_string if have box text
		m_game.m_action.Reset128(type, npc);
		m_game.SendPacket(CMSG_GOSSIP_SELECT_OPTION, packet);
		if (!m_game.m_action.Lock())
			return 2;
	}
	return 0;
}
void NPC::CloseSession(const WoWGUID& npc)
{
	ByteBuffer packet;
	WritePackedGuid(packet, npc);
	m_game.SendPacket(CMSG_CLOSE_INTERACTION, packet);
}

int NPC::Start(const WoWGUID &npc, bool repair, bool sell, uint32 tobuy, uint32 buycount)
{
	_toBuyItems.clear();
	_needBuyItem = tobuy;
	_needBuyCount = buycount;
	m_game.SetSelection(npc);
	int result = 0;
	if (m_game.m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_GOSSIP))
	{
		if ((result = Open(npc, GOSSIP_ICON_VENDOR, CActionState::_LISTINVENTROY)) != 0)
		{
			CloseSession(npc);
			return result;
		}
	}
	else if (!m_game.m_object.IsNpcHasFlag(npc, (NPCFlags)(UNIT_NPC_FLAG_VENDOR | UNIT_NPC_FLAG_VENDOR_AMMO | UNIT_NPC_FLAG_VENDOR_FOOD | UNIT_NPC_FLAG_VENDOR_POISON | UNIT_NPC_FLAG_VENDOR_POISON | UNIT_NPC_FLAG_REPAIR)))
		return result;
	else if ((result = ListInventory(npc)) != 0)
	{
		CloseSession(npc);
		return result;
	}
	if (sell)
	{
		m_game.Log(2, _T("Start Sell items..."));
		result = m_game.m_player.m_itemmanager.Sell(npc, *this);
	}
	if (repair)
	{
		m_game.Log(2, _T("Start repair items..."));
		result = Repair(npc);
	}
	for (std::list<ToBuyItem>::iterator i = _toBuyItems.begin(); i != _toBuyItems.end(); )
	{
		int j = 0;
		for (; j < i->count; j++)
		{
			result = Buy(npc, i->item, 1, i->muid, i->slot, i->type);
			if (result == EQUIP_ERR_INV_FULL)
			{
				if (!m_game.m_player.m_itemmanager.MakeSpace())
				{
					m_game.Log(2, _T("Buy item: make space failed!"));
					break;
				}
				else
					continue;
			}
		}
		i++;
	}
	CloseSession(npc);
	return result;

}
int NPC::GossipNpc(const WoWGUID &npc, uint32 npctype, list<LPCTSTR> &msgs, bool quest, uint8 icon)
{
	ByteBuffer packet;
	WritePackedGuid(packet, npc);
	m_game.m_action.m_nMagic = icon;
	for (list<LPCTSTR>::iterator i = msgs.begin(); i != msgs.end();)
	{
#ifdef UNICODE
		WideCharToMultiByte(CP_UTF8, 0, *i, -1, message_display, sizeof(message_display) - 1, NULL, NULL);
#else
		strcpy(message_display, *i);
#endif
		if (i == msgs.begin())
		{
			m_game.m_action.Reset64(CActionState::_NPCGOSSIP,  (uint64)quest);
			m_game.SendPacket(CMSG_TALK_TO_GOSSIP, packet);
			if (!m_game.m_action.Lock() || m_game.m_action.m_nMagic64 == -1)//not found the option
				return 2;
		}
		packet.clear();
		WritePackedGuid(packet, npc);
		packet << (uint32)m_game.m_action.m_nMagic64;
		packet << (uint32)m_game.m_action.m_nMagic;
		packet << (uint8)0;
		m_game.m_action.m_nMagic = icon;
		m_game.m_action.Reset64(++i == msgs.end() ? CActionState::_ENDGOSSIP : CActionState::_NPCGOSSIP, (uint64)quest);
		m_game.m_action.m_nMagicGuid = npc;
		m_game.SendPacket(CMSG_GOSSIP_SELECT_OPTION, packet);
		if (!m_game.m_action.Lock() || m_game.m_action.m_nMagic64 == -1)
			return 2;
	}

	return 0;
}

int NPC::ListInventory(const WoWGUID &target)
{
	ByteBuffer packet(8);
	packet << target;
	m_game.m_action.Reset128(CActionState::_LISTINVENTROY, target);
	m_game.SendPacket(CMSG_LIST_INVENTORY, packet);
	return m_game.m_action.Lock() ? 0 : 2;
}

int NPC::Sell(const WoWGUID &npc, const WoWGUID &item)
{
	ByteBuffer packet(20);
	WritePackedGuid(packet, npc);
	WritePackedGuid(packet, item);
	packet << (uint32)0;//count
	m_game.m_action.Reset128(CActionState::_SELL, item);
	m_game.SendPacket(CMSG_SELL_ITEM, packet);
	return m_game.m_action.Lock() ? 0 : 2;
}
enum ItemVendorType
{
	ITEM_VENDOR_TYPE_NONE = 0,
	ITEM_VENDOR_TYPE_ITEM = 1,
	ITEM_VENDOR_TYPE_CURRENCY = 2,
	ITEM_VENDOR_TYPE_SPELL = 3,
	ITEM_VENDOR_TYPE_MAW_POWER = 4
};
uint32 NPC::Buy(const WoWGUID& npc, const ItemInstance& item, uint32 Quantity, uint32 muid, uint32 slot, uint32 type)
{
	ByteBuffer packet;
	packet << npc;
	packet << WoWGUID(0);
	packet << Quantity;
	packet << slot;
	packet << muid;
	packet << type;
	packet << item;
	//packet.WriteBits(type, 3);
	//spacket.FlushBits();
	m_game.m_action.Reset(CActionState::_BUY, item.ItemID);
	m_game.SendPacket(CMSG_BUY_ITEM, packet);
	return m_game.m_action.Lock() ? 0 : m_game.m_action.m_nMagic;
}

int NPC::Repair(const WoWGUID &npc)
{
	ByteBuffer packet(17);
	packet << npc;
	packet << WoWGUID();//item id
	packet.WriteBit(0);//use guild bank
	packet.FlushBits();
	m_game.m_action.Reset128(CActionState::_REPAIR, npc);
	m_game.SendPacket(CMSG_REPAIR_ITEM, packet);
	return m_game.m_action.Lock() ? 0 : 2;
}
int NPC::Train(const WoWGUID& npc, CActionState::ActionType type)
{
	m_game.SetSelection(npc);
	int result = 0;
	if (m_game.m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_GOSSIP))
	{
		result = Open(npc, GOSSIP_ICON_TRAINER, type);
		CloseSession(npc);
		return result;
	}
	return result;
}

int NPC::TrainSpell(const WoWGUID& npc)
{
	return Train(npc, CActionState::_TRAIN_SPELL);
}
int NPC::TrainWeapon(const WoWGUID& npc)
{
	return Train(npc, CActionState::_TRAINER_WEAPON);
}
int NPC::TrainProfession(const WoWGUID& npc)
{
	return Train(npc, CActionState::_TRAINER_PROFESSION);
}

int NPC::BindHearthStone(const WoWGUID& npc)
{
	m_game.SetSelection(npc);
	int result = 0;
	if (m_game.m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_GOSSIP))
	{
		result = Open(npc, GOSSIP_ICON_INTERACT_2, CActionState::_SETHOME);
		CloseSession(npc);
		return result;
	}
	return result;
}

void NPC::OnGossipMessage(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID guid;
	uint32 menuid, titleTextId, gossipcount, questcount, FriendshipFactionID, textId, lfgDungeonsId;
	packet >> guid >> menuid;
#ifdef ERA
	packet >> lfgDungeonsId;
#endif
	packet >> FriendshipFactionID >> gossipcount >> questcount;
	bool hasBroadcastTextID = packet.ReadBit();
	bool hasBroadcastTextID2 = packet.ReadBit();
	packet.ResetBits();

	bool bquest = (bool)m_game.m_action.m_nMagic64;
	uint32 magic = m_game.m_action.m_nMagic;
	LPCSTR msg = message_display;
	bool found = false;
	//m_game.m_action.m_nMagic = -1;
	for (uint32 i = 0; i < gossipcount; i ++)
	{
		uint32 index, OptionCost, Language;
		string text, comfirm;
		uint8 OptionNPC, OptionFlags;//like password etc.
		packet >> index >> OptionNPC >> OptionFlags >> OptionCost >> Language;
		uint32 flags, optionId;
		packet >> flags >> optionId;
		uint32 text_len, comfirm_len;
		text_len = packet.ReadBits(12);
		comfirm_len = packet.ReadBits(12);
		
		//9.0
		uint32 Status = packet.ReadBits(2);
		bool hasSpellId = packet.ReadBit();
		bool hasOverrideIconId = packet.ReadBit();
#ifdef ERA
		uint32 failureDescriptionLength = packet.ReadBits(8);
#endif
		packet.ResetBits();
		uint32 rewardsCount = 0;
		packet >> rewardsCount;
		for (uint32 j = 0; j < rewardsCount; ++j)
		{
			bool type = packet.ReadBit();
			packet.ResetBits();
			uint32 ID, Quantity;
			packet >> ID >> Quantity;
		}

		packet.read_string(text, text_len);
		packet.read_string(comfirm, comfirm_len);

		//9.0
		if (hasSpellId)
		{
			uint32 SpellID;
			packet >> SpellID;
		}
		if (hasOverrideIconId)
		{
			uint32 OverrideIconID;
			packet >> OverrideIconID;
		}
#ifdef ERA
		if (failureDescriptionLength > 1)
		{
			std::string failure;
			packet.read_string(failure, failureDescriptionLength);
		}
#endif

		if (!found && (strlen(msg) > 0 ? text.compare(msg) == 0 : ((uint32)OptionNPC == magic)))
		{
			m_game.m_action.m_nMagic = index;
			found = true;
		}
	}
	if (hasBroadcastTextID)
		packet >> titleTextId;
	if (hasBroadcastTextID2)
		packet >> titleTextId;


	m_game.m_quest.OnGossipQuest(guid, questcount, packet);
	m_game.m_action.Unlock64(CActionState::_NPCGOSSIP, found ? menuid : -1);
}
void NPC::OnGossipComplete(OpcodeServer cmd, ByteBuffer& packet)
{
	m_game.m_action.Unlock(CActionState::_ENDGOSSIP);
}
void NPC::OnGossipNpcInteraction(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID guid;
	packet >> guid;
	uint32 GossipNpcOptionID = packet.read<uint32>();
	bool hasFriendshipFactionID = packet.ReadBit();
	packet.ResetBits();

	//if (GossipNpcOptionID == 0x09645 || GossipNpcOptionID == 0x0963c)
	if (m_game.m_action.m_type == CActionState::_SETHOME)
		m_game.m_world.SetHome(guid);
}
void NPC::OnPetitionShowList(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID unit;
	uint32 price;
	packet >> unit >> price;
	m_game.m_action.Unlock(CActionState::_ENDGOSSIP);
}

void NPC::OnListInventory(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID VendorGUID;// = ReadPackedGuid(packet);
	packet >> VendorGUID;
	uint8 reason;
	uint32 VendorItems;
	packet >> reason >> VendorItems;
	uint8 level = m_game.GetLevel();
	uint32 projectile = m_game.GetProjectileType();
	uint32 projectileCount = 0;
	if (projectile)
		projectileCount = m_game.NeedProjectileCount(projectile);
	ToBuyItem tobuyprojectile;
	ItemProto* lastprojectile = NULL;
    for (uint32 i = 0; i < VendorItems; ++i)
    {
		uint64 Price;
		uint32 slot, type, Quantity;
		uint32 Durability, StackCount, ExtendedCostID, PlayerConditionFailed;
		packet >> Price >> slot >> type >> Durability >> StackCount >> Quantity >> ExtendedCostID >> PlayerConditionFailed;
		//type = packet.ReadBits(3);
		bool locked = packet.ReadBit();
		bool IgnoreFiltering = packet.ReadBit();
		bool Refundable = packet.ReadBit();
		packet.ResetBits();
		ItemInstance item;
		packet >> item;


		uint32 questcount = m_game.m_questMgr.IsQuestNeeded(item.ItemID);
		if (questcount && VendorGUID == m_game.m_action.m_nMagicGuid)//buy quest item
			_toBuyItems.emplace_back(ToBuyItem(item, questcount, 0x0FF, slot, type));
		else if (_needBuyItem == item.ItemID)
			_toBuyItems.emplace_back(ToBuyItem(item, _needBuyCount, 0x0FF, slot, type));
		else
		{
			ItemProto* proto = m_game.m_player.m_itemmanager.GetItemProto(item.ItemID);
			if (proto && proto->Class == ITEM_CLASS_PROJECTILE && proto->SubClass == projectile)
			{
				if (level >= proto->RequiredLevel && (lastprojectile == NULL || proto->RequiredLevel > lastprojectile->RequiredLevel))
				{
					tobuyprojectile.slot = slot;
					tobuyprojectile.type = type;
					tobuyprojectile.item = item;
					lastprojectile = proto;
				}
			}
		}
		//Buy(VendorGUID, item, questcount, 0x0FF, slot, type);
		
        //bool DoNotFilterOnVendor = packet.ReadBit();
		//bool Refundable = packet.ReadBit();
		//packet.ResetBits();
	}
	if (lastprojectile)
	{
		tobuyprojectile.muid = 0x0FF;
		tobuyprojectile.count = (projectileCount + 200) / 200;
		_toBuyItems.emplace_back(tobuyprojectile);
	}

	if (VendorGUID == m_game.m_action.m_nMagicGuid)
		m_game.m_action.Unlock(CActionState::_LISTINVENTROY);
}
/**
*public enum SellResult
    {
        Ok             = 0,
        CantFindItem   = 1,
        CantSellItem   = 2,
        CantFindVendor = 3,
        DoNotOwnItem   = 4,
        Unk            = 5,
        OnlyEmptyBag   = 6
    } 
*/
void NPC::OnSellItem(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID npcid, itemid;
	uint32 count, msg;
	packet >> npcid >> count >> msg;
	for (int i = 0; i < count; i++)
	{
		packet >> itemid;
		if (itemid == m_game.m_action.m_nMagicGuid)
			m_game.m_action.Unlock(CActionState::_SELL);
	}
}

void NPC::OnBuySucceed(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID npcid;
	uint32 slot, muid, count;
	packet >> npcid >> slot >> muid >> count;
	m_game.m_action.Unlock(CActionState::_BUY);
}

#include "../WeaponMaster.h"
void NPC::OnTrainerList(OpcodeServer cmd, ByteBuffer& packet)
{
	ObjectGuid guid = ReadPackedGuid(packet);
	enum TrainerType
	{
		Class = 0,
		Mounts = 1,
		Tradeskills = 2,
		Pets = 3
	};
	uint32 type = packet.read<uint32>();
	uint32 trainerId = packet.read<uint32>();

	uint32 count = packet.read<uint32>();

	list<LearningSkill> leaningSkills;
	for (int i = 0; i < count; ++i)
	{
		uint32 spellId = packet.read<uint32>();
		uint32 cost = packet.read<uint32>();
		
		uint32 ReqSkillLine = packet.read<uint32>();
		uint32 ReqSkillRank = packet.read<uint32>();
		for (int j = 0; j < 3; j++)
			uint32 ReqAbility = packet.read<uint32>();
#ifdef ERA
		uint32 Unk440 = packet.read<uint32>();
#endif
		enum SpellState : uint8
		{
			Known = 0,
			Available = 1,
			Unavailable = 2
		};
		uint8 Usable = packet.read<uint8>();
		uint8 ReqLevel = packet.read<uint8>();
		if (Usable == SpellState::Available)
		{
			_SpellEntry* entry = &DBStore::g_instance.m_spells[spellId];
			leaningSkills.push_back(LearningSkill(spellId, cost, entry));
		}
	}
	uint32 greetingLength = packet.ReadBits(11);
	std::string greeting;
	packet.read_string(greeting, greetingLength);


	if (m_game.m_action.m_type == CActionState::_TRAIN_SPELL)
	{
		ByteBuffer tosend(25);
		WritePackedGuid(tosend, guid);
		tosend << trainerId;
		uint32 spellpos = tosend.wpos();
		tosend << (uint32)0;
		if (type == TrainerType::Class || type == TrainerType::Pets)
		{
			if (leaningSkills.size() > 0)
			{
				m_game.m_fight->OrderLearningSkill(leaningSkills);
				uint32 money = m_game.GetCoinage();
				for (std::list< LearningSkill>::iterator i = leaningSkills.begin(); i != leaningSkills.end(); i++)
				{
					if (!(i->cost & 0x080000000))
						break;
					i->cost &= 0x7FFFFFFF;
					if (money > i->cost)
					{
						money -= i->cost;
						tosend.put<uint32>(spellpos, i->spell);
						m_game.SendPacket(CMSG_TRAINER_BUY_SPELL, tosend);
					}
					else
						m_game.Log(2, _T("out of money to buy spell:%s"), i->entry->strDisplayName);
				}
			}
		}

		if (guid == m_game.m_action.m_nMagicGuid)
			m_game.m_action.Unlock(CActionState::_TRAIN_SPELL);
	}
	else if (m_game.m_action.m_type == CActionState::_TRAINER_WEAPON)
	{
		CWeaponMaster::instance.Train(m_game, guid, trainerId, leaningSkills);
		m_game.m_action.Unlock(CActionState::_TRAINER_WEAPON);
	}
	else if (m_game.m_action.m_type == CActionState::_TRAINER_PROFESSION)
	{
		m_game.m_profession.Train(m_game, guid, trainerId, leaningSkills);
		m_game.m_action.Unlock(CActionState::_TRAINER_PROFESSION);
	}
}
void NPC::OnTrainerBuyFailed(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID npc;
	uint32 spellid, reason;
	packet >> npc >> spellid >> reason;
	if (m_game.m_action.m_type == CActionState::_TRAINER_PROFESSION)
		m_game.m_action.Unlock(CActionState::_TRAINER_PROFESSION);
	else if (m_game.m_action.m_type == CActionState::_TRAIN_SPELL)
		m_game.m_action.Unlock(CActionState::_TRAIN_SPELL);
	else if (m_game.m_action.m_type == CActionState::_TRAINER_WEAPON)
		m_game.m_action.Unlock(CActionState::_TRAINER_WEAPON);

}


void NPC::BuySpell(WoWGUID& npc, uint32 trainerId, uint32 spell)
{
	ByteBuffer tosend(25);
	WritePackedGuid(tosend, npc);
	tosend << trainerId;
	tosend << spell;
	m_game.SendPacket(CMSG_TRAINER_BUY_SPELL, tosend);
}
