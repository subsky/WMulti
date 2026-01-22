#pragma once

#include "ByteBuffer.h"
#include "../MessageHandler.h"
#include "Spell.h"
#include "PlayerInfo.h"
#include <list>

using namespace std;

enum AttackSwingErr
{
	NotInRange = 0,
	BadFacing = 1,
	CantAttack = 2,
	DeadTarget = 3
};

class Unit;
struct CalcDamageInfo
{
	Unit  *attacker;             // Attacker
	Unit  *target;               // Target for damage
	SpellSchoolMask damageSchoolMask;
	uint32 damage;
	uint32 OriginalDamage;
	uint32 overDamage;
	uint32 absorb;
	uint32 resist;
	uint32 blocked_amount;
	uint32 HitInfo;
	uint32 AttackerState;
	uint32 MeleeSpellID;
	uint8 TargetState;
	// Helper
	WeaponAttackType attackType; //
	uint32 procAttacker;
	uint32 procVictim;
	uint32 procEx;
	uint32 cleanDamage;          // Used only for rage calculation
	uint32 rageGained;
	MeleeHitOutcome hitOutCome;  // TODO: remove this field (need use TargetState)
};

class CGame;
class Combat : public IMessageHandler
{
public:
	Combat(CGame &game);
	~Combat(void);
	void Reset()
	{
		m_attacked = 0;
		m_nextSwingTick = 0;
	}

	void RegisterMessageHandler(CGame &game);

	void StartAttack(const WoWGUID &target);
	BOOL Hit(const WoWGUID& target, uint32 minHealth);
	void SetSheathState(uint8 state);
	void ClearAttacked() 
	{ 
		if (!m_attacked.IsEmpty())
		{
			m_attacked = 0;
			SetSheathState(SHEATH_STATE_UNARMED);
		}
	}
	void SetSelection(const WoWGUID &target);
	void StopAttack();

	void ReadSpellCastLogData(ByteBuffer &packet);
	void OnAttackStateUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnAttackStopped(OpcodeServer cmd, ByteBuffer &packet);
	void OnAttackStart(OpcodeServer cmd, ByteBuffer &packet);
	void OnAttackSwingError(OpcodeServer cmd, ByteBuffer &packet);
	void OnCombatEventFailed(OpcodeServer cmd, ByteBuffer &packet);
	void OnThreatUpdate(OpcodeServer cmd, ByteBuffer& packet);
	void OnThreatClear(OpcodeServer cmd, ByteBuffer& packet);


	DWORD m_nextSwingTick;
	WoWGUID m_attacked;
private:
	CGame &m_game;
};

