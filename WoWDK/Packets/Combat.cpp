#include "../stdafx.h"
#include "Combat.h"
#include "../Game.h"


Combat::Combat(CGame &game) : m_game(game)
{
}


Combat::~Combat(void)
{

}

void Combat::RegisterMessageHandler(CGame &game)
{
   	game.RegisterMessageHandler(SMSG_ATTACKER_STATE_UPDATE, this, static_cast<MessageFunc>(&Combat::OnAttackStateUpdate));
    game.RegisterMessageHandler(SMSG_ATTACK_START, this, static_cast<MessageFunc>(&Combat::OnAttackStart));
    game.RegisterMessageHandler(SMSG_ATTACK_STOP, this, static_cast<MessageFunc>(&Combat::OnAttackStopped));
    game.RegisterMessageHandler(SMSG_ATTACK_SWING_ERROR, this, static_cast<MessageFunc>(&Combat::OnAttackSwingError));
    game.RegisterMessageHandler(SMSG_COMBAT_EVENT_FAILED, this, static_cast<MessageFunc>(&Combat::OnCombatEventFailed));
	game.RegisterMessageHandler(SMSG_THREAT_UPDATE, this, static_cast<MessageFunc>(&Combat::OnThreatUpdate));
	game.RegisterMessageHandler(SMSG_HIGHEST_THREAT_UPDATE, this, static_cast<MessageFunc>(&Combat::OnThreatUpdate));
	game.RegisterMessageHandler(SMSG_THREAT_CLEAR, this, static_cast<MessageFunc>(&Combat::OnThreatClear));
}

void Combat::StartAttack(const WoWGUID &target)
{
	if (m_attacked != target)
	{
		m_game.Dismount();
		m_attacked = target;
		ByteBuffer packet(9);
		packet << target;
		m_game.SendPacket(CMSG_ATTACK_SWING, packet);
		//packet.clear();
		//packet << (uint32)SHEATH_STATE_MELEE;//we need define the player class
		//packet.WriteBit(0);//has more data
		//packet.FlushBits();
		//m_game.SendPacket(CMSG_SETSHEATHED, packet);
	}
}
BOOL Combat::Hit(const WoWGUID& target, uint32 minHealth)
{
	m_game.m_action.Reset(CActionState::_HIT);
	StartAttack(target);
	DWORD start = GetTickCount();
	while (!m_game.m_action.Lock(0))
	{
		if (GetTickCount() > start + 5000)
			return FALSE;
		if (m_game.GetHealthPercentage() < minHealth)
			return FALSE;
	}
	return TRUE;
}

void Combat::SetSheathState(uint8 state)
{
	ByteBuffer packet;
	packet << (uint32)state;//we need define the player class
	packet.WriteBit(0);//has more data
	packet.FlushBits();
	m_game.SendPacket(CMSG_SET_SHEATHED, packet);
}
void Combat::SetSelection(const WoWGUID &target)
{
	if (m_game.m_player.GetTarget() != target)
	{
		ByteBuffer packet;
		packet << target;//we need define the player class
		m_game.SendPacket(CMSG_SET_SELECTION, packet);

		m_game.SetGridTarget(target);
		if (target.IsEmpty())
			ClearAttacked();
	}
}

void Combat::StopAttack()
{
	m_attacked = 0;
	ByteBuffer packet;
	m_game.SendPacket(CMSG_ATTACK_STOP, packet);
}

void Combat::ReadSpellCastLogData(ByteBuffer &packet)
{
	uint64 Health;
	uint32 AttackPower, SpellPower, SpellLogPowerData, Armor;
	packet >> Health >> AttackPower >> SpellPower >> Armor;
	SpellLogPowerData = packet.ReadBits(9);
	packet.ResetBits();
    // SpellLogPowerData
    for (uint32 i = 0; i < SpellLogPowerData; ++i)
    {
		uint32 PowerType, Amount, cost;
		packet >> PowerType >> Amount >> cost;
    }
}

void Combat::OnAttackStateUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	/*bool HasLogData = packet.ReadBit();
	packet.ResetBits();
	if (HasLogData)
		ReadSpellCastLogData(packet);*/
	if (packet.ReadBit())
	{
		uint8 unk;
		packet >> unk;
	}
	packet.ResetBits();

	uint32 size;
	packet >> size;
	if (size == 0)
		return;

	CalcDamageInfo info;
	packet >> info.HitInfo;
	WoWGUID Attacker = ReadPackedGuid(packet);
	WoWGUID Target = ReadPackedGuid(packet);
	packet >> info.damage >> info.OriginalDamage >> info.overDamage;
	bool HasSubDmg;
	packet >> HasSubDmg;
	if (HasSubDmg)
	{
		uint32 IntDamage;
		float FloatDamage;
		packet >> *(uint32*)&info.damageSchoolMask >> FloatDamage >> IntDamage;

		if (info.HitInfo & (HITINFO_PARTIAL_ABSORB | HITINFO_FULL_ABSORB))
			packet >> info.absorb;
		if (info.HitInfo & (HITINFO_PARTIAL_RESIST | HITINFO_FULL_RESIST))
			packet >> info.resist;
	}
	packet >> info.TargetState >> info.AttackerState >> info.MeleeSpellID;
	if (info.HitInfo & HITINFO_BLOCK)
		packet >> info.blocked_amount;
	if (info.HitInfo & HITINFO_RAGE_GAIN)
		packet >> info.rageGained;
	if (info.HitInfo & HITINFO_UNK1)
	{
		uint32 iunknow;
		float funknown;
		packet >> iunknow;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> funknown;
		packet >> iunknow;
	}
	if (info.HitInfo & (HITINFO_BLOCK | HITINFO_UNK12))
	{
		float unk;
		packet >> unk;
	}
	ContentTuningParams ContentTuning;
	packet >> (uint8&)ContentTuning.Type;
	packet >> ContentTuning.TargetLevel;
	packet >> ContentTuning.Expansion;
	packet >> ContentTuning.TargetMinScalingLevel;
	packet >> ContentTuning.TargetMaxScalingLevel;
	packet >> ContentTuning.PlayerLevelDelta;
	packet >> (uint8&)ContentTuning.TargetScalingLevelDelta;
	packet >> ContentTuning.PlayerItemLevel;
	//packet >> ContentTuning.TargetItemLevel;
	packet >> ContentTuning.ScalingHealthItemLevelCurveID;
	packet >> (uint8&)ContentTuning.ScalesWithItemLevel;

	if (Attacker != m_game.GetID())
	{
		m_game.Lock();
		WoWObject* object = m_game.m_object.Find(Attacker);
		if (object && (object->IsUnit() || object->IsPlayer()))
			((Unit*)object)->attackTime = GetWoWTickCount();
		m_game.Unlock();
		return;
	}
	m_nextSwingTick = GetTickCount() + 4000;

	CActionState::ActionType aa = m_game.m_action.m_type;
	if (m_game.m_action.m_nMagicGuid == Attacker)
	{
		if (info.TargetState == VICTIMSTATE_EVADES)
		{
			m_game.Log(2, _T("Target:%x%x is in Evade mode!"), Attacker);
			if (aa == CActionState::_ATTACK)
				m_game.m_action.Unlock(CActionState::_ATTACK, -1);
			//check evade state...
			uint32 flag, flag2;
			if (m_game.m_object.GetUnitFlag(Attacker, flag, flag2))
				m_game.Log(4, _T("Target has flag:%x and flag2:%x"), flag, flag2);
		}
	}
	if (aa == CActionState::_HIT)
		m_game.m_action.Unlock(CActionState::_HIT);
}

void Combat::OnAttackStart(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID from, to;
	from = ReadPackedGuid(packet);
	to = ReadPackedGuid(packet);

	if (to == m_game.m_action.m_nMagicGuid && from == m_game.GetID())
	{
		m_game.m_action.Unlock(CActionState::_ATTACK, cmd);
	}
	else
	{
		m_game.Lock();
		Unit *unit = (Unit *)m_game.m_object.Find(from);
		if (unit)
			unit->OnStartAttack();
		m_game.Unlock();
	}
}

void Combat::OnAttackStopped(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID attacker = ReadPackedGuid(packet);
	WoWGUID victim = ReadPackedGuid(packet);
	bool dead = packet.ReadBit();
	packet.ResetBits();
	if (attacker == m_game.GetID() && m_game.m_action.m_nMagicGuid == victim && dead == 1)
	{
		StopAttack();
		//m_game.m_action.Unlock(CActionState::_ATTACK, cmd);
	}
}

void Combat::OnAttackSwingError(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 error = packet.ReadBits(3);
	packet.ResetBits();
	m_game.m_action.m_nMagic64 = error;
	if (!m_game.m_action.Unlock(CActionState::_ATTACK, cmd))
		m_game.m_action.Unlock(CActionState::_CAST, cmd);
} 
void Combat::OnCombatEventFailed(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID attacker = ReadPackedGuid(packet);
	WoWGUID victim = ReadPackedGuid(packet);
	if (attacker == m_game.GetID() && m_game.m_action.m_nMagicGuid == victim)
	{
		m_game.m_action.Unlock(CActionState::_ATTACK, cmd);
	}
}
void Combat::OnThreatUpdate(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID unit, highest;
	packet >> unit;
	if (cmd == SMSG_HIGHEST_THREAT_UPDATE)
		packet >> highest;
	uint32 count;
	packet >> count;
	WoWGUID me = m_game.GetID();
	for (int i = 0; i < count; i++)
	{
		WoWGUID target;
		packet >> target;
		uint64 threat;
		packet >> threat;
		if (target == me)
		{
			m_game.Lock();
			Unit* punit = (Unit*)m_game.m_object.Find(unit);
			if (punit)
				punit->inThreatList = true;
			m_game.Unlock();
			return;
		}
	}
	m_game.Lock();
	Unit* punit = (Unit*)m_game.m_object.Find(unit);
	if (punit)
		punit->inThreatList = false;;
	m_game.Unlock();
}
void Combat::OnThreatClear(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID unit;
	packet >> unit;
	m_game.Lock();
	Unit* punit = (Unit*)m_game.m_object.Find(unit);
	if (punit)
		punit->inThreatList = false;
	m_game.Unlock();
}