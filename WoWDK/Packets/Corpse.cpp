#include "../stdafx.h"
#include "Corpse.h"
#include "../Game.h"

CorpseMgr::CorpseMgr(CGame &game) : m_game(game)
{
	m_corpseDelay = 0;
}


CorpseMgr::~CorpseMgr(void)
{

}
void CorpseMgr::Reset()
{
	m_corpseDelay = 0;
}

void CorpseMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_CORPSE_LOCATION, this, static_cast<MessageFunc>(&CorpseMgr::OnCorpseQuery));
	game.RegisterMessageHandler(SMSG_CORPSE_RECLAIM_DELAY, this, static_cast<MessageFunc>(&CorpseMgr::OnCorpseDelay));
	game.RegisterMessageHandler(SMSG_FORCED_DEATH_UPDATE, this, static_cast<MessageFunc>(&CorpseMgr::OnDeathUpdate));
}

int CorpseMgr::PickCorpse()
{
	ByteBuffer packet;
	packet << m_corpse.guid;
	m_game.m_action.Reset(CActionState::_PICKUPCORPSE);//keep in mine this action is different with resurrect in dungeon
	m_game.SendPacket(CMSG_RECLAIM_CORPSE, packet);
	return m_game.m_action.Lock(10000) ? m_game.m_action.m_nMagic : 2;
}
	
int CorpseMgr::CorpseQuery(bool wait)
{
	m_corpse.ghostMap = -1;
	ByteBuffer packet;
	packet << m_game.m_player.GetID();
	m_game.m_action.Reset(CActionState::_CORPSEQUERY);
	m_game.SendPacket(CMSG_QUERY_CORPSE_LOCATION_FROM_CLIENT, packet, false);
	if (wait && !m_game.m_action.Lock() && m_corpse.ghostMap == -1)
		return 2;
	return 0;
}
int CorpseMgr::RepopRequest()
{
	ByteBuffer packet;	
	m_corpse.ghostMap = -1;
	packet.WriteBit(0);// CheckInstance
	packet.FlushBits();
	m_game.m_action.Reset(CActionState::_RELEASESPIRIT);
	m_game.SendPacket(CMSG_REPOP_REQUEST, packet);
	return (!m_game.m_action.Lock(10000)) ? 2 : 0;//sometime we release the spirit and teleport to new place, the loading map cost to mush times
}

void CorpseMgr::OnCorpseQuery(OpcodeServer cmd, ByteBuffer &packet)
{
	bool found = packet.ReadBit();
	packet.ResetBits();
	if (!found)
	{
		m_corpse.Reset();
		if (m_game.m_action.m_type == CActionState::_PICKUPCORPSE)
		{
		}
		return;
	}
#ifdef ERA
	packet >> m_corpse.guid;
	packet >> m_corpse.corpseMap;
	packet >> m_corpse.ghostMap;
	WoWGUID Transport;
	packet >> Transport;
	packet >> m_corpse.x >> m_corpse.y >> m_corpse.z;

#else
	packet >> m_corpse.guid;
	packet >> m_corpse.corpseMap;
	packet >> m_corpse.x >> m_corpse.y >> m_corpse.z;
	packet >> m_corpse.ghostMap;
	WoWGUID Transport;
	packet >> Transport;
#endif
	WorldPosition pos = m_game.m_player.GetPosition();
	m_game.Log(3, _T("corpse at: x=%f, y=%f, z=%f, player at:x=%f, y=%f, z=%f"), m_corpse.x, m_corpse.y, m_corpse.z, pos.x, pos.y, pos.z);
	m_game.m_action.Unlock(CActionState::_CORPSEQUERY);
	//if (m_game.GetMapID() == m_corpse.ghostMap)//we are at the ghost map, let client do it
	//	m_game.m_action.Unlock(CActionState::_CORPSEQUERY);
	//otherwise we come from some instances, the event will be reset in special item query

}
void CorpseMgr::OnCorpseDelay(OpcodeServer cmd, ByteBuffer &packet)
{
	packet >> m_corpseDelay;
	if (m_corpseDelay)
		m_corpseDelay += GetWoWTickCount();
}

void CorpseMgr::OnDeathUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	m_game.m_action.Unlock(CActionState::_RELEASESPIRIT, cmd);
	//else
	//	m_game.QuerySpeicalItem();
}
