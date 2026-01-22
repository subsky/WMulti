#include "../stdafx.h"
#include "LootMgr.h"
#include "../Game.h"


LootMgr::LootMgr(CGame &game) : m_game(game)
{
}


LootMgr::~LootMgr(void)
{

}

void LootMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_LOOT_RESPONSE, this, static_cast<MessageFunc>(&LootMgr::OnLootResponse));
	game.RegisterMessageHandler(SMSG_LOOT_REMOVED, this, static_cast<MessageFunc>(&LootMgr::OnLootRemove));
	game.RegisterMessageHandler(SMSG_LOOT_RELEASE, this, static_cast<MessageFunc>(&LootMgr::OnLootRelease));
	game.RegisterMessageHandler(SMSG_COIN_REMOVED, this, static_cast<MessageFunc>(&LootMgr::OnCoinRemove));
	game.RegisterMessageHandler(SMSG_START_LOOT_ROLL, this, static_cast<MessageFunc>(&LootMgr::OnStartRoll));
	game.RegisterMessageHandler(SMSG_INVENTORY_CHANGE_FAILURE, this, static_cast<MessageFunc>(&LootMgr::OnInventoryChangeFailed));
	game.RegisterMessageHandler(SMSG_AE_LOOT_TARGETS, this, static_cast<MessageFunc>(&LootMgr::OnLootTargets));
	game.RegisterMessageHandler(SMSG_AE_LOOT_TARGET_ACK, this, static_cast<MessageFunc>(&LootMgr::OnLootTargetAck));
}
void LootMgr::Roll(const WoWGUID &session, uint8 index, bool need)
{
	ByteBuffer packet;
	packet << session;
    /*ROLL_PASS         = 0,
    ROLL_NEED         = 1,
	ROLL_GREED        = 2,
    ROLL_DISENCHANT   = 3,
    MAX_ROLL_TYPE     = 4*/
	packet << index;
	packet << (uint8)(need ? 1 : 2);//greed
	m_game.SendPacket(CMSG_LOOT_ROLL, packet);
}

int LootMgr::Start(const WoWGUID &target, int gameobject)
{
	m_game.Log(2, _T("Start Looting"));
	m_game.m_player.Dismount();

	int result = 2;
	m_target = target;
	ByteBuffer packet(8);
	WritePackedGuid(packet, m_target);
	
	m_game.Lock();
	m_lootCount = 0;
	m_lootgold = 0;
	m_loots.clear();
	m_rollitems.clear();
	m_game.Unlock();

	m_game.m_action.Reset(CActionState::_START_LOOT, -1);
	m_game.m_action.m_nMagicGuid = target;
	if (gameobject == 1)
	{
		m_game.SendPacket(CMSG_GAME_OBJ_USE, packet);
		m_game.SendPacket(CMSG_GAME_OBJ_REPORT_USE, packet);
	}
	else if (gameobject == 2)
	{
		m_game.m_player.OpenGameObject(target, false);
	}
	else if (gameobject == 3)
	{
		uint8 bag = (uint8)target._high;
		uint8 slot = (uint8)target._low;
		
		packet.clear();
		packet << bag << slot;
		m_game.SendPacket(CMSG_OPEN_ITEM, packet);
	}
	else
		m_game.SendPacket(CMSG_LOOT_UNIT, packet);
	if (m_game.m_action.Lock(gameobject == 2 ? 10000 : CActionState::g_nDefaultWaitTicks))
	{
		if (gameobject == 2)
		{
			if (m_game.m_action.m_nMagic == SMSG_CAST_FAILED)
			{
				m_game.Log(2, _T("open failed: %d!"), m_game.m_action.m_nMagic64);
				return result;
			}
		}

		if (m_lootgold)
		{
			packet.clear();
			packet.WriteBit(0);//IsSoftInteract
			packet.FlushBits();
			m_game.m_action.Reset(CActionState::_LOOT_MONEY, -1);
			m_game.SendPacket(CMSG_LOOT_MONEY, packet);//response is SMSG_COIN_REMOVED
			m_game.m_action.Lock();
		}
		m_game.m_player.m_itemmanager.MakeSpace(m_loots);
		m_game.m_action.Reset(CActionState::_LOOT_ITEM, -1);
		m_game.m_action.m_nMagicGuid = target;
		m_game.Lock();
		//below maybe set actiontype to _QUERYITEM
		int count = 0;//m_loots.size();
		packet.clear();
		size_t count_pos = packet.wpos();
		packet << (uint32)0;
		for (list<LootItem>::iterator i = m_loots.begin(); i != m_loots.end(); i ++)
		{
			if (!m_game.m_player.m_itemmanager.IsItemPick(i->ItemID, false))
				continue;
			/*
			enum LootMethod
			{
			    FREE_FOR_ALL      = 0,
			    ROUND_ROBIN       = 1,
			    MASTER_LOOT       = 2,
			    GROUP_LOOT        = 3,
			    NEED_BEFORE_GREED = 4
			};
			*/;
			if (i->slot_type == LOOT_SLOT_TYPE_ALLOW_LOOT || i->slot_type == LOOT_SLOT_TYPE_OWNER)
			{
				count ++;
				packet.clear();
				packet << (uint32)1;
				WritePackedGuid(packet, i->session);
				packet << i->index;
				packet << (uint8)0;
				m_game.m_action.m_nMagicGuid = target;
				m_game.SendPacket(CMSG_LOOT_ITEM, packet);
			}
		}

		for (list<RollItem>::iterator i = m_rollitems.begin(); i != m_rollitems.end(); i ++)
		{
			if (!m_game.m_player.m_itemmanager.IsItemPick(i->ItemID, false))
				continue;
			count ++;
			Roll(i->session, i->index, false);
		}
		m_game.Unlock();
		//waiting for all item removed
		result = 1;
		//we may set actiontype to _QUERYITEM before, should set it back to _LOOT
		m_game.m_action.Reset(CActionState::_LOOT_ITEM);
		if (count == 0 || m_game.m_action.Lock())
			result = 0;
		//if (m_game.m_action.m_nMagic == (SMSG_INVENTORY_CHANGE_FAILURE | (EQUIP_ERR_INVENTORY_FULL << 16)))
		//	result = EQUIP_ERR_INVENTORY_FULL;
		if ((m_game.m_action.m_nMagic & 0x0FFFF) == SMSG_INVENTORY_CHANGE_FAILURE)
			result = m_game.m_action.m_nMagic >> 16;
		//no matter success or not, we always release loot
		packet.clear();
		WritePackedGuid(packet, m_target);
		//m_game.m_action.Reset128(CActionState::_LOOT, m_target);
		m_game.SendPacket(CMSG_LOOT_RELEASE, packet);//nothing response
		if (result == 0 || result == EQUIP_ERR_INV_FULL || result == EQUIP_ERR_ITEM_MAX_COUNT)//set monster looted
		{
			if (!m_session.IsEmpty() && target.IsCreature())
			{
				m_game.Lock();
				Unit* unit = (Unit*)m_game.m_object.Find(target);
				if (unit)
					unit->looted = true;
				m_game.Unlock();
			}
		}
		if (m_session.IsEmpty())
			result = SMSG_LOOT_RESPONSE | (((uint32)m_LootError) << 16);
	}
	return result;
}

ByteBuffer& operator >> (ByteBuffer& packet, ItemPacket& ip)
{
	packet >> ip.itemId >> ip.randomid >> ip.suffix;
	bool hasBonuses = packet.ReadBit();//unk
	bool hasModifications = packet.ReadBit();//unk
	packet.ResetBits();
	if (hasBonuses)
	{
		uint8 context;
		uint32 bonusCount;
		packet >> context >> bonusCount;
        for (uint32 i = 0; i < bonusCount; ++i)
		{
			uint32 bonus;
			packet >> bonus;
		}
	}
    if (hasModifications)
    {
		uint32 mask;
		packet >> mask;
        for (uint32 i = 1; i <= 8; ++i)
		{
            if ((mask & (1u << (i - 1))) != 0)
			{
				uint32 modifier;
				packet >> modifier;
			}
		}
    }
	return packet;
}
ByteBuffer& operator>>(ByteBuffer& data, ItemBonusInstanceData& itemBonusInstanceData)
{
	uint32 bonusListIdSize;

	itemBonusInstanceData.Context = data.read<uint8>();
	data >> bonusListIdSize;

	for (uint32 i = 0u; i < bonusListIdSize; ++i)
	{
		uint32 bonusId;
		data >> bonusId;
		itemBonusInstanceData.BonusListIDs.push_back(bonusId);
	}
	return data;
}

ByteBuffer& operator>>(ByteBuffer& data, ItemInstance& itemInstance)
{
	data >> itemInstance.ItemID;
	data >> itemInstance.RandomPropertiesSeed >> itemInstance.RandomPropertiesID;

	bool hasItemBonus = data.ReadBit();
	data.ResetBits();//changed since 9.0.1
	uint32 modificationCount = data.ReadBits(6);
	data.ResetBits();

	for(int i = 0; i < modificationCount; i ++)
	{
		//itemInstance.Modifications.emplace();
		//data >> *itemInstance.Modifications;
		uint32 value;
		data >> value;
		uint8 mod;
		data >> mod;
		//data[mod] = value;
	}

	if (hasItemBonus)
	{
		itemInstance.ItemBonus.emplace();
		data >> *itemInstance.ItemBonus;
	}

	return data;
}

ByteBuffer& operator<<(ByteBuffer& data, ItemBonusInstanceData const & itemBonusInstanceData)
{
	uint32 bonusListIdSize;

	data << itemBonusInstanceData.Context;
	data << (uint32)itemBonusInstanceData.BonusListIDs.size();

	for (uint32 i = 0u; i < itemBonusInstanceData.BonusListIDs.size(); ++i)
		data << (uint32)itemBonusInstanceData.BonusListIDs[i];
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, ItemInstance const& itemInstance)
{
	data << itemInstance.ItemID;
	data << itemInstance.RandomPropertiesSeed << itemInstance.RandomPropertiesID;
	data.WriteBit(itemInstance.ItemBonus.is_initialized());
	data.FlushBits();
	data.WriteBits(itemInstance.Modifications.is_initialized() ? itemInstance.Modifications->GetSize() : 0, 6);
	data.FlushBits();

	if (itemInstance.Modifications.is_initialized())
	{
		for (int i = 0; i < itemInstance.Modifications->GetSize(); i++)
		{
			//itemInstance.Modifications.emplace();
			//data >> *itemInstance.Modifications;
			uint32 value = 0;
			uint8 mod = 0;
			data << value << mod;
			//data[mod] = value;
		}
	}
	if (itemInstance.ItemBonus.is_initialized())
		data << *itemInstance.ItemBonus;
	return data;
}
ByteBuffer& operator >> (ByteBuffer& packet, ItemEnchantData& itemEnchantData)
{
	packet >> int32(itemEnchantData.ID);
	packet >> uint32(itemEnchantData.Expiration);
	packet >> int32(itemEnchantData.Charges);
	packet >> uint8(itemEnchantData.Slot);
	return packet;
}


ByteBuffer& operator >> (ByteBuffer& packet, sItem& item)
{
	packet >> (uint32)item.itemid;// >> (uint32)item.randomid >> (uint32)item.suffix;
	bool hasBonuses = packet.ReadBit();//unk
	bool hasModifications = packet.ReadBit();//unk
	packet.ResetBits();
	if (hasBonuses)
	{
		uint8 context;
		uint32 bonusCount;
		packet >> context >> bonusCount;
        for (uint32 i = 0; i < bonusCount; ++i)
		{
			uint32 bonus;
			packet >> bonus;
		}
	}
    if (hasModifications)
    {
		uint32 mask;
		packet >> mask;
        for (uint32 i = 1; i <= 8; ++i)
		{
            if ((mask & (1u << (i - 1))) != 0)
			{
				uint32 modifier;
				packet >> modifier;
			}
		}
    }
	return packet;
}
ByteBuffer& operator >> (ByteBuffer& packet, LootItem& li)
{
	li.item_type = packet.ReadBits(2);
	li.slot_type = (uint8)packet.ReadBits(3);
	li.canTradeToTapList = packet.ReadBit();
	packet.ResetBits();
	packet >> (ItemInstance&)li;
	packet >> (uint32)li.icount >> (uint8)li.permissionId >> (uint8)li.index;
	return packet;
}
ByteBuffer& operator >> (ByteBuffer& packet, RollItem& li)
{
	packet >> li.timelimit >> li.rollVoteMask >> li.totalPlayerRolling;
	packet >> (LootItem&)li;
	return packet;
}

ByteBuffer& operator<<(ByteBuffer& data, ItemGemData const& itemGemData)
{
	data << uint8(itemGemData.Slot);
	data << itemGemData.Item;
	return data;
}

ByteBuffer& operator>>(ByteBuffer& data, ItemGemData& itemGemData)
{
	data >> itemGemData.Slot;
	data >> itemGemData.Item;
	return data;
}


void LootMgr::OnLootTargets(OpcodeServer cmd, ByteBuffer &packet)
{
	packet >> m_lootCount;
}
void LootMgr::OnLootTargetAck(OpcodeServer cmd, ByteBuffer &packet)
{
	m_lootCount --;
	if (m_lootCount == 0)
		m_game.m_action.Unlock(CActionState::_START_LOOT);
}
void LootMgr::OnLootResponse(OpcodeServer cmd, ByteBuffer &packet)
{
	//m_game.m_action.m_nMagic = result;
	WoWGUID target;
	//uint32 gold;
	uint8 LootMethod, Threshold, AcquireReason;
	uint32 count, currency;
	target = ReadPackedGuid(packet);
	m_session = ReadPackedGuid(packet);
	packet >> m_LootError >> AcquireReason >> LootMethod >> Threshold;
	packet >> m_lootgold >> count >> currency;
	bool Acquired, AELooting;
	Acquired = packet.ReadBit();
	AELooting = packet.ReadBit();
	packet.ResetBits();

	//for open item
	m_target = target;

	if (m_session == 0)
	{
		m_game.m_action.Unlock(CActionState::_START_LOOT);
		return;
	}
	m_game.Lock();
	for (int i = 0; i < count; i ++)
	{
		//slot type:0 get, 1 look only, 2 master
		LootItem item;
		packet >> item;
		m_game.Log(5, _T("loot item type:%d, slot type:%d, can trade to tap:%d"), item.item_type, item.slot_type, item.canTradeToTapList);
		item.session = m_session;
		m_loots.push_back(item);
	}
	//also should currency info, but not clear yet
	m_game.Unlock();
	if (m_lootCount == 0)
		m_game.m_action.Unlock(CActionState::_START_LOOT);
}
void LootMgr::OnLootRemove(OpcodeServer cmd, ByteBuffer &packet)
{
	uint8 index;
	WoWGUID guid, lootGuid;
	guid = ReadPackedGuid(packet);
	lootGuid = ReadPackedGuid(packet);
	packet >> index;
	m_game.Lock();
	list<LootItem>::iterator i = m_loots.begin();
	for (; i != m_loots.end(); i ++)
	{
		if (i->index == index && i->session == lootGuid)
		{
			m_loots.erase(i);
			break;
		}
	}
	i = m_loots.begin();
	for (; i != m_loots.end(); i ++)
	{
		if (m_game.m_player.m_itemmanager.IsItemPick(i->index, false) &&
			(i->slot_type == LOOT_SLOT_TYPE_ALLOW_LOOT || i->slot_type == LOOT_SLOT_TYPE_OWNER))
			break;
	}
	if (i == m_loots.end())
		m_game.m_action.Unlock(CActionState::_LOOT_ITEM);
	m_game.Unlock();
}
void LootMgr::OnCoinRemove(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	//if (guid == m_session)
	//	m_game.m_action.Unlock(CActionState::_LOOT_MONEY);
}
void LootMgr::OnLootRelease(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid, lootGuid;
	packet >> guid >> lootGuid;
	if (guid == m_game.m_action.m_nMagicGuid)
	{
		list<LootItem>::iterator i = m_loots.begin();
		for (; i != m_loots.end(); i ++)
		{
			if (m_game.m_player.m_itemmanager.IsItemPick(i->ItemID, false))
				break;
		}
		if (!m_session.IsEmpty() && i == m_loots.end())
		{
			m_game.Lock();
			Unit *unit = (Unit *)m_game.m_object.Find(guid);
			if (unit)
				unit->looted = true;
			m_game.Unlock();
		}
		m_game.m_action.Unlock(CActionState::_LOOT_ITEM);
	}
}

/*
2015/03/01 14:29:28:467 [Playing Game 0 Received - unknown cmd:1a1]:27 E0 82 B1 72 2C 34 0B 38    00 00 00 00    
																	90    01 00 00 00    00    01    DA 11 00 00    00 3D 8F 1C    AF FF FF FF  00
2015/03/01 14:29:28:467 [Playing Game 0 Received - unknown cmd:1a1]:60 EA 00 00    07   03 */
void LootMgr::OnStartRoll(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	uint32 map;
	packet >> guid >> map;
	//if (guid == m_game.m_action.m_nMagic64)
	{
		uint8 unk;
		RollItem item;
		packet >> item;
		item.session = guid;
		m_game.Lock();
		//m_rollitems.push_back(item);
		m_game.Unlock();
		if (!m_game.m_player.m_itemmanager.IsItemPick(item.ItemID, false))
			return;
#ifndef _830
		int index = m_game.m_player.IsPlayerSecure() ? m_game.m_player.m_itemmanager.IsBetter(m_game.m_player.GetLevel(), m_game.m_player.GetClass(), m_game.m_player.GetCurrentSpec(), m_game.GetItemDamageScale(), m_game.GetItemModScale(), item.ItemID, /*item.suffix, item.randomid*/0, 0) : -1;
#else
		int index = m_game.m_player.IsPlayerSecure() ? m_game.m_player.m_itemmanager.IsBetter(m_game.m_player.GetLevel(), m_game.m_player.GetClass(), m_game.m_player.GetCurrentSpec(), m_game.GetItemDamageScale(), m_game.GetItemModScale(), m_game.m_player.m_itemmanager.GetItemProto(item.ItemID, true) , item.ItemBonus->BonusListIDs) : -1;
#endif
		Roll(item.session, item.index, index != -1);
	}
}

void LootMgr::OnInventoryChangeFailed(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID item[2];
	uint8 ContainerBSlot, msg;
	packet >> msg >> item[0] >> item[1] >> ContainerBSlot;
	if (msg != EQUIP_ERR_INV_FULL && m_game.m_action.m_type == CActionState::_LOOT_ITEM)//except full, we mark this monster looted
	{
		m_game.Lock();
		if (msg == EQUIP_ERR_ITEM_MAX_COUNT)
		{
			Unit *unit = (Unit *)m_game.m_object.Find(m_game.m_action.m_nMagicGuid);
			if (unit)
				unit->looted = true;
		}
		m_game.Unlock();
	}
	if (msg == EQUIP_ERR_INV_FULL && m_game.m_action.m_type == CActionState::_CAST)
		m_game.m_action.Unlock(CActionState::_CAST, EQUIP_ERR_INV_FULL);
	if (m_game.m_action.m_type == CActionState::_LOOT_ITEM)
		m_game.m_action.Unlock(CActionState::_LOOT_ITEM, cmd | (((uint32)msg) << 16));
	else if (m_game.m_action.m_type == CActionState::_BUY)
		m_game.m_action.Unlock(CActionState::_BUY, msg);
	else if (m_game.m_action.m_type == CActionState::_SWAPITEM)
		m_game.m_action.Unlock(CActionState::_SWAPITEM, cmd | (((uint32)msg) << 16));
}
