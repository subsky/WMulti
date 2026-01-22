#include "../stdafx.h"
#include "Taxi.h"
#include "../Game.h"
#include <sstream>

void HexStrToByteArray(CString const& str, uint8* out, bool reverse /*= false*/)
{
	// string must have even number of characters
	if (str.GetLength() & 1)
		return;

	int32 init = 0;
	int32 end = int32(str.GetLength());
	int8 op = 1;

	if (reverse)
	{
		init = int32(str.GetLength() - 2);
		end = -2;
		op = -1;
	}

	uint32 j = 0;
	for (int32 i = init; i != end; i += 2 * op)
	{
		TCHAR buffer[3] = { str[i], str[i + 1], '\0' };
		out[j++] = uint8(_tcstoul(buffer, nullptr, 16));
	}
}
CString ByteArrayToHexStr(uint8 const* bytes, size_t arrayLen, bool reverse /* = false */)
{
	int32 init = 0;
	int32 end = arrayLen;
	int8 op = 1;

	if (reverse)
	{
		init = arrayLen - 1;
		end = -1;
		op = -1;
	}
	basic_ostringstream<TCHAR> ss;
	for (int32 i = init; i != end; i += op)
	{
		TCHAR buffer[4];
		_stprintf(buffer, _T("%02X"), bytes[i]);
		ss << buffer;
	}
	return ss.str().c_str();
}

Taxi::Taxi(CGame& game) : m_game(game)
{

}
void Taxi::Load()
{
	if (m_game.m_config.m_strTaxiNodes.GetLength() > 0)
	{
		m_availableNodes.resize(m_game.m_config.m_strTaxiNodes.GetLength() >> 1);
		HexStrToByteArray(m_game.m_config.m_strTaxiNodes, m_availableNodes.data(), false);
	}
}

void Taxi::Reset()
{

}


void Taxi::RegisterMessageHandler(CGame& game)
{
	game.RegisterMessageHandler(SMSG_NEW_TAXI_PATH, this, static_cast<MessageFunc>(&Taxi::OnNewTaxiPath));
	game.RegisterMessageHandler(SMSG_TAXI_NODE_STATUS, this, static_cast<MessageFunc>(&Taxi::OnTaxiNodeStatus));
	game.RegisterMessageHandler(SMSG_SHOW_TAXI_NODES, this, static_cast<MessageFunc>(&Taxi::OnShowTaxiNodes));
	game.RegisterMessageHandler(SMSG_ACTIVATE_TAXI_REPLY, this, static_cast<MessageFunc>(&Taxi::OnActivateTaxiReply));
}
bool Taxi::IsTaxiNodeKnown(uint32 nodeidx) const
{
	uint8 race = m_game.GetRace();
	if (race == RACE_HUMAN)//human and stormwind
	{
		if(nodeidx == 2)
			return TRUE;
	}
	else if (race == RACE_DWARF || race == RACE_GNOME)// Dwarves, Gnomes
	{
		if (nodeidx == 6)//ironforge
			return TRUE;
	}
	else if (race == RACE_NIGHTELF)//night elf
	{
		if (nodeidx == 27)//Rut'theran Village
			return TRUE;
	}
	else if (race == RACE_DRAENEI)//Draenei
	{

	}
	else if (race == RACE_ORC || race == RACE_TROLL)
	{
		if (nodeidx == 23)//Orgrimmar
			return TRUE;
	}
	else if (race == RACE_TAUREN)//Tauren
	{
		if (nodeidx == 22)//Thunder Bluff
			return TRUE;
	}
	else if (race == RACE_UNDEAD_PLAYER)//Undead
	{
		if (nodeidx == 11)//Undercity
			return TRUE;
	}
	else if (race == RACE_BLOODELF)//Blood Elves
	{
	}

	uint32 field = uint32((nodeidx - 1) / 8);
	if (field >= m_availableNodes.size())
		return FALSE;
	uint32 submask = 1 << ((nodeidx - 1) % 8);
	return (m_availableNodes[field] & submask) == submask;
}


bool Taxi::SetTaxiNode(uint32 nodeidx)
{
	uint32 field = uint32((nodeidx - 1) / 8);
	if (field >= m_availableNodes.size())
	{
		for (int i = m_availableNodes.size(); i <= field; i++)
			m_availableNodes.push_back(0);
	}
	uint32 submask = 1 << ((nodeidx - 1) % 8);
	if ((m_availableNodes[field] & submask) != submask)
	{
		m_availableNodes[field] |= submask;
		m_game.m_config.m_strTaxiNodes = ByteArrayToHexStr(m_availableNodes.data(), m_availableNodes.size(), false);
		m_game.Log(2, _T("Save config files:%s, section:%s"), m_game.m_config.m_file, m_game.m_config.m_strSection);
		m_game.m_config.Save();
		return true;
	}
	else
		return false;
}

void Taxi::OnNewTaxiPath(OpcodeServer cmd, ByteBuffer& packet)
{
	m_game.m_action.Unlock(CActionState::_TAXI_ENABLE);
}

void Taxi::OnTaxiNodeStatus(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID npc;
	TaxiNodeStatus status;
	packet >> npc;
	status = (TaxiNodeStatus)packet.ReadBits(2);//TaxiNodeStatus


}
void Taxi::OnShowTaxiNodes(OpcodeServer cmd, ByteBuffer& packet)
{
	bool windowInfo = packet.ReadBit();
	packet.ResetBits();
	uint32 landSize, useSize;
	packet >> landSize >> useSize;
	if (windowInfo)
	{
		WoWGUID windowGuid;
		uint32 currentNode;
		packet >> windowGuid >> currentNode;
	}
	m_availableNodes.resize(landSize * 8);
	packet.read(&m_availableNodes[0], landSize * 8);
	m_game.m_config.m_strTaxiNodes = ByteArrayToHexStr(m_availableNodes.data(), m_availableNodes.size(), false);
	m_game.m_config.Save();
	//land and use always same

	m_game.m_action.Unlock(CActionState::_TAXI_NODELIST);
}
void Taxi::OnActivateTaxiReply(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 reply = packet.ReadBits(4);
	if (reply != ERR_TAXIOK)
	{
		taxiNpc = 0;
		m_game.m_action.Unlock(CActionState::_TAXI_ACTIVATE, reply);
	}
	else
	{
		ByteBuffer data;
		data << taxiNpc;
		m_game.SendPacket(CMSG_CLOSE_INTERACTION, data);
	}
}

bool Taxi::EnableTaxiNode(WoWGUID& npc)
{
	ByteBuffer packet;
	packet << npc;
	m_game.m_action.Reset(CActionState::_TAXI_ENABLE);
	m_game.SendPacket(CMSG_ENABLE_TAXI_NODE, packet);
	return m_game.m_action.Lock();
}
void Taxi::ActivateTaxi(WoWGUID& npc, uint32 dest)
{
	ByteBuffer packet;
	packet << npc;
	packet << dest;
	packet << (uint32)0;//GroundMountID
	packet << (uint32)0;//FlyingMountID
	m_game.m_action.Reset(CActionState::_TAXI_ACTIVATE);
	m_game.m_action.m_nMagicGuid = npc;
	taxiNpc = npc;
	m_game.SendPacket(CMSG_ACTIVATE_TAXI, packet);
	m_game.m_action.Lock(10 * 60000);//10mins
	if (m_game.m_action.m_nMagic != 0)
		m_game.Log(2, _T("Activate Taxi failed:%d"), m_game.m_action.m_nMagic);
	taxiNpc = 0;
}

WoWGUID Taxi::RunTo(uint32 nodeId)
{
	const TaxiNodesEntry* entry = DBStore::g_instance.m_TaxiNodesStore.LookupEntry(nodeId);

	WoWGUID npc;
	do {
		m_game.RunTo(entry->Pos[0], entry->Pos[1], entry->Pos[2], 1.f, 3.f);
		npc = m_game.m_object.GetSpecialMerchant(UNIT_NPC_FLAG_FLIGHTMASTER);
		if (!npc)
		{
			m_game.Log(2, _T("run to node not found fly master:%d!"), nodeId);
			Sleep(200);
		}
		if (m_game.IsGameEnd() || m_game.IsDead())
			return npc;
	} while (!npc);
	WorldPosition wpos;
	if (m_game.m_object.GetUnitPosition(npc, wpos, NULL, 0, false))
		m_game.RunTo(wpos.x, wpos.y, wpos.z, 1.f, 3.f);
	return npc;

}


bool Taxi::EnableNode(uint32 nodeId)
{
	const TaxiNodesEntry *entry = DBStore::g_instance.m_TaxiNodesStore.LookupEntry(nodeId);
	if (!entry)
	{
		m_game.Log(2, _T("taxi node not exist!"));
		return false;
	}
	if (IsTaxiNodeKnown(nodeId))
	{
		m_game.Log(2, _T("taxi node already enabled!"));
		return true;
	}
	if (m_game.GetMapID() != entry->ContinentID)
	{
		m_game.Log(2, _T("taxi node:%s not at this map:%d!"), entry->Name.Str[0], m_game.GetMapID());
		return false;
	}
	WoWGUID npc = RunTo(nodeId);
	if (npc.IsEmpty())
		return false;
	if (EnableTaxiNode(npc))
	{
		SetTaxiNode(nodeId);
		return true;
	}
	m_game.m_npc.Open(npc, GOSSIP_ICON_TAXI, CActionState::_TAXI_NODELIST);
	return false;
}

void Taxi::FlyTo(uint32 fromId, uint32 toId)
{
	/*if (m_availableNodes.size() > 0 && !IsTaxiNodeKnown(toId))
	{
		m_game.Log(2, _T("taxi Node not known:%d!"), toId);
		return;
	}*/
	const TaxiNodesEntry* from = DBStore::g_instance.m_TaxiNodesStore.LookupEntry(fromId);
	if (!from)
	{
		m_game.Log(2, _T("from node not exist:%d!"), fromId);
		return;
	}
	const TaxiNodesEntry* to = DBStore::g_instance.m_TaxiNodesStore.LookupEntry(toId);
	if (!to)
	{
		m_game.Log(2, _T("to node not exist:%d!"), toId);
		return;
	}
	if (from->ContinentID != m_game.GetMapID())
	{
		m_game.Log(2, _T("from/to not at current map!"));
		return;
	}

	WoWGUID npc = RunTo(fromId);
	if (npc.IsEmpty())
		return;
	if (m_game.m_npc.Open(npc, GOSSIP_ICON_TAXI, CActionState::_TAXI_NODELIST) == 0)
	{
		ActivateTaxi(npc, toId);
	}

}
