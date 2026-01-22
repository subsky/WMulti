#include "../stdafx.h"
#include "PetMgr.h"
#include "../Game.h"

PetMgr::PetMgr(CGame &game) : m_game(game)
{
}


PetMgr::~PetMgr(void)
{

}
void PetMgr::Reset()
{
}

void PetMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_PET_GUIDS, this, static_cast<MessageFunc>(&PetMgr::OnPetGUID));
}

void PetMgr::PetAction(uint32 spell, uint32 flag, const WoWGUID &target, const WoWPoint *pos)
{
	WoWGUID pet = m_game.HasGuardianPet();
	if (pet.IsEmpty())
		return;
	ByteBuffer bb;
	bb << pet;
	bb << (uint32(spell) | (uint32(flag) << 24));
	bb << target;
	if (pos == NULL)
	{
		bb << 0.f << 0.f << 0.f;
	}
	else
		bb << pos->x << pos->y << pos->z;
	m_game.m_action.Reset(CActionState::_PET_ACTION);
	m_game.SendPacket(CMSG_PET_ACTION, bb);
	m_game.m_action.Lock();
}

void PetMgr::OnPetGUID(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 count;
	packet >> count;
	if (count == 0)//dismiss
		m_game.m_action.Unlock(CActionState::_PET_ACTION, 0);
}
