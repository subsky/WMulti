#include "StdAfx.h"
#include "Player.h"
#include "Game.h"
#include "Fight.h"

#define SEARCH_RADIUS 40.f

static RuneType runeSlotTypes[MAX_RUNES] =
{
    /*0*/ RUNE_BLOOD,
    /*1*/ RUNE_BLOOD,
    /*2*/ RUNE_UNHOLY,
    /*3*/ RUNE_UNHOLY,
    /*4*/ RUNE_FROST,
    /*5*/ RUNE_FROST
};

Player::Player(MovementInfo *mi) : Unit(), m_mi(mi)
{
	/*_type |= TYPE_PLAYER | TYPE_ACTIVE_PLAYER;
	_typeid = TYPEID_ACTIVE_PLAYER;
	_valuescount = ACTIVE_PLAYER_END;*/
	m_mi->pos = (WorldPosition*)&GetPosition();
};


CPlayer::CPlayer(CGame &game) : m_game(game), m_itemmanager(game), m_lastcastick(0), m_strength(true), m_protectOther(true),
	m_movement(m_game), m_lootMgr(game), m_spellMgr(game), m_combat(m_game), m_mailMgr(m_game), m_groupMgr(m_game), m_corpseMgr(m_game), m_tradeMgr(m_game)
{
}

CPlayer::~CPlayer(void)
{
}

void CPlayer::Reset(bool changingarea)
{
	m_spellcatalogCD.clear();
	m_itemCD.clear();
	m_lastcastick = 0;
	m_player = NULL;
	m_movement.m_mi.pos = NULL;
	m_strength = true;
	m_protectOther = true;
	m_autoLoot = true;
	m_excludesCallback = 0;

	m_bJustCreated = false;

	m_currentMirrorTimer = m_maxMirrorTimer = DEFAULT_MIRROR_TIMER;

	m_movement.Reset();
	m_itemmanager.Reset(changingarea);
	m_groupMgr.Reset(changingarea);
	m_corpseMgr.Reset();
	m_spellMgr.Reset();
	m_combat.Reset();

	//reset all rune is available
    m_runes.runeState = 0x3F;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
		m_runes.runes[i].BaseRune = runeSlotTypes[i];
		m_runes.runes[i].CurrentRune = runeSlotTypes[i];
		m_runes.runes[i].Cooldown = -1;
    }
	for (int i = 0; i < 6; i++)
		m_lastPowerUpdateTick[i] = 0;

	m_desiredSpec = 0;
	//currentTalentIndex = 0;
	//m_talentInfo.clear();
	memset(talents, 0, sizeof(talents));
	UnspentTalentPoints = 0;
	m_bDualWield = false;
	m_canEquipItems.clear();
	m_itemmanager.AddKeepItem(m_game.m_config.m_strFood, m_game.m_config.m_nFoodKeepCount);
	m_itemmanager.AddKeepItem(m_game.m_config.m_strWater, m_game.m_config.m_nWaterKeepCount);
	m_itemmanager.AddKeepItem(m_game.m_config.m_bandage, m_game.m_config.m_nBandageKeepCount);

}
void CPlayer::UpdatePlayer(Player *p)
{
	m_player = p;
	m_movement.m_mi.pos = (WorldPosition*)&p->GetPosition();
}

void CPlayer::RegisterMessageHandler(CGame &game)
{
	m_itemmanager.RegisterMessageHandler(game);
	m_lootMgr.RegisterMessageHandler(game);
	m_spellMgr.RegisterMessageHandler(game);
	m_combat.RegisterMessageHandler(game);
	m_mailMgr.RegisterMessageHandler(game);
	m_groupMgr.RegisterMessageHandler(game);
	m_corpseMgr.RegisterMessageHandler(game);
	m_tradeMgr.RegisterMessageHandler(game);

	game.RegisterMessageHandler(SMSG_UPDATE_TALENT_DATA, this, static_cast<MessageFunc>(&CPlayer::OnTalentData));
	game.RegisterMessageHandler(SMSG_POWER_UPDATE, this, static_cast<MessageFunc>(&CPlayer::OnPowerUpdate));
   	game.RegisterMessageHandler(SMSG_RESYNC_RUNES, this, static_cast<MessageFunc>(&CPlayer::OnResyncRunes));
	game.RegisterMessageHandler(SMSG_HEALTH_UPDATE, this, static_cast<MessageFunc>(&CPlayer::OnHealthUpdate));

	game.RegisterMessageHandler(SMSG_DISMOUNT_RESULT, this, static_cast<MessageFunc>(&CPlayer::OnDismount));
	game.RegisterMessageHandler(SMSG_DISMOUNT, this, static_cast<MessageFunc>(&CPlayer::OnDismount));

	game.RegisterMessageHandler(SMSG_CONTROL_UPDATE, this, static_cast<MessageFunc>(&CPlayer::OnClientControlUpdate));

	game.RegisterMessageHandler(SMSG_MOVE_KNOCK_BACK, this, static_cast<MessageFunc>(&CPlayer::OnKnockBack));

	game.RegisterMessageHandler(SMSG_CHAT, this, static_cast<MessageFunc>(&CPlayer::OnMsgChat));
	game.RegisterMessageHandler(SMSG_RESURRECT_REQUEST, this, static_cast<MessageFunc>(&CPlayer::OnRecurrectRequest));
	game.RegisterMessageHandler(SMSG_TRIGGER_CINEMATIC, this, static_cast<MessageFunc>(&CPlayer::OnTriggerCinematic));
	game.RegisterMessageHandler(SMSG_START_MIRROR_TIMER, this, static_cast<MessageFunc>(&CPlayer::OnStartMirrorTimer));
	game.RegisterMessageHandler(SMSG_STOP_MIRROR_TIMER, this, static_cast<MessageFunc>(&CPlayer::OnStopMirrorTimer));

}
BOOL CPlayer::IsMelee()
{
	//if (m_unitData.Flags2._value & UNIT_FLAG2_REGENERATE_POWER)
	//	return TRUE;
	Powers powers = m_player->GetPowerType();
	if (powers != POWER_MANA)
		return TRUE;
	//return GetClass() == CLASS_PALADIN;
	return FALSE;
}

SpellInfo *CPlayer::GetSpell(LPCTSTR strSpell)
{
	return m_spellMgr.GetSpell(strSpell);
}

void CPlayer::UpdateTransportPosition(WorldPosition &pos)
{
	m_movement.UpdateTransportPos(pos);
}
void CPlayer::ChangeTransport(const WoWGUID &transport, uint8 seat, WorldPosition &pos, uint32 mtime, uint32 transTime)
{
	m_movement.ChangeTransportManual(transport, seat, pos, mtime, transTime);
}

void CPlayer::MarkPlayerReady(bool initial)
{
	m_movement.MarkPlayerReady(initial, m_player->m_nSplineId, 0);
	m_player->m_nSplineId = 0;
}

void CPlayer::FallLand(uint32 current)
{
	m_movement.FallLand(current);
}

BOOL CPlayer::AttackingMeIsDangerous(uint32* enemyHealth, uint32* mine)
{
	uint32 eh = m_game.m_object.GetMonsterAttackMeThreat(m_player->GetTarget());
	uint32 health = GetHealth();
	if (enemyHealth)
		*enemyHealth = eh;
	if (mine)
		*mine = health;
	return Unit::IsDangerous(eh, health);;
}

WoWGUID CPlayer::RunTo(const WoWGUID &unit, bool fixZ, float distance, bool fight_mode, bool pull_mode, bool direct, bool check_timeout, bool check_danger)
{
	return m_movement.RunTo(unit, fixZ, distance, fight_mode, pull_mode, direct, check_timeout, check_danger, m_excludesCallback);
}
WoWGUID CPlayer::RunTo(list<uint32> *lids, list<LPCTSTR> *monsters, int nMinLevel, int nMaxLevel, float x, float y, float z, float speed, float distance, bool corpse, bool direct_to_pos, bool check_timeout, RunningCallback *callback)
{
	return m_movement.RunTo(lids, monsters, nMinLevel, nMaxLevel, m_excludesCallback, x, y, z, speed, distance, corpse, direct_to_pos, check_timeout, callback);
}
void CPlayer::SetFace(float x, float y, float o)
{
	m_movement.SetFace(x, y, o);
}
float CPlayer::GetDistance2d(const WoWGUID &object, bool playersize, bool objectsize)
{
	float result = 0.f;
	m_game.Lock();
	WoWObject *o = m_game.m_object.Find(object);
	float osize = 0.f;
	if (o)
	{
		if (objectsize)
			osize = o->GetObjectSize();
		if (o->GetTypeId() == TYPEID_UNIT)
		{
			WorldPosition upos = ((Unit *)o)->GetRealPosition(m_game, 0, false);
			WorldPosition pos = m_player->GetPosition();
			float dx = fabs(pos.x - upos.x);
			float dy = fabs(pos.y - upos.y);
			result = sqrt((dx*dx) + (dy*dy));
			if (result > osize)
				result -= osize;
		}
		else
			result = m_player->GetTrueDistance2d((WorldObject *)o);
	}
	m_game.Unlock();
	float psize = playersize ? m_player->GetObjectSize() : 0.f;
	result = result - osize - psize;
	return result > 0.f ? result : 0.f;
}
float CPlayer::GetDistance(const WoWGUID &object)
{
	float result = 0.f;
	m_game.Lock();
	WorldObject *o = dynamic_cast<WorldObject *>(m_game.m_object.Find(object));
	if (o)
	{
		WorldPosition pos;
		if (o->GetTypeId() == TYPEID_UNIT)
		{
			//cant update _wpos, but not update monstergrid
			//((Unit*)o)->UpdateRealPosition(GetWoWTickCount(), pos);
			WorldPosition upos = ((Unit*)o)->GetRealPosition(m_game, 0, false);
			WorldPosition pos = m_player->GetPosition();
			float dx = fabs(pos.x - upos.x);
			float dy = fabs(pos.y - upos.y);
			float dz = fabs(pos.z - upos.z);
			result = sqrt((dx * dx) + (dy * dy) + (dz * dz)) - m_player->GetObjectSize() + o->GetObjectSize();
			if (result < 0.f)
				result = 0.f;
		}
		else
			result = m_player->GetDistance(o);
	}
	m_game.Unlock();
	return result;
}

////////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////////
bool CPlayer::IsInAvoidLines(float x, float y, float z)
{
	for (list<LineAvoid>::iterator i = m_avoidLines.begin(); i != m_avoidLines.end(); i++)
	{
		float x1 = x - i->start.x;
		float x2 = x - i->end.x;
		float y1 = y - i->start.y;
		float y2 = y - i->end.y;
		if (fabs(x1) < i->width && fabs(y1) < i->width)
			return true;
		if (fabs(x2) < i->width && fabs(y2) < i->width)
			return true;
		if ((x1 > 0.f && x2 > 0.f) || (x1 < 0.f && x2 < 0.f) || (y1 > 0.f && y2 > 0.f) || (y1 < 0.f && y2 < 0.f))
			continue;
		float dx = i->start.x - i->end.x;
		float dy = i->start.y - i->end.y;
		float value = 0.f;
		if (fabs(dx) > fabs(dy))
		{
			if (fabs(y - ((x - i->end.x) * dy / dx + i->end.y)) < i->width)
				return true;
		}
		else
		{
			if (fabs(x - ((y - i->end.y) * dx / dy + i->end.x)) < i->width)
				return true;
		}
	}
	return false;
}
bool CPlayer::IsInAvoidSpellArea(const WoWGUID &unit, uint32 spell)
{
	const WorldPosition &pos = GetPosition();
	WorldPosition upos;
	float size;
	if (m_game.m_object.GetUnitPosition(unit, upos, &size, 0, true))
	{
		const _SpellEntry *entry = &DBStore::g_instance.m_spells[spell];
		if (entry->spell_entry)
		{
			float spellRadius = entry->RadiusMax;
			m_game.Log(5, _T("IsInAvoidSpellArea, current x:%f y:%f z:%f, targetX:%f targetY:%f targetZ:%f targetO:%f,  spellRadius:%f"), pos.x, pos.y, pos.z, upos.x, upos.y, upos.z, upos.o, spellRadius);
			float spellAngle = /*(entry->ImplicitTarget == TARGET_UNIT_CONE_ENEMY_24 || entry->ImplicitTarget == TARGET_UNIT_CONE_ENEMY_104) ? M_PI / 2 : M_PI*/M_PI / 2;
			float o = atan2f(pos.y - upos.y, pos.x - upos.x);
			if (o < 0)
				o += float(2 * M_PI);
			else if (o > 2 * M_PI)
				o -= float(2 * M_PI);
			float min_target = upos.o - spellAngle / 2;
			float max_target = upos.o + spellAngle / 2;
			if ((o >= min_target && o <= max_target) || ((o + M_PI * 2) >= min_target && (o + M_PI * 2) <= max_target))
			{
				float dx = upos.x - pos.x;
				float dy = upos.y - pos.y;
				float distance = dx * dx + dy * dy;
				if (distance < spellRadius * spellRadius)
					return true;
			}
		}
	}
	return false;
}
bool CPlayer::IsInUnitRadius(const WoWGUID &unit, uint32 spell)
{
	const WorldPosition &pos = GetPosition();
	return (m_avoidUnit.size() > 0 && m_game.m_object.IsInUnitRadius(pos.x, pos.y, pos.z, m_avoidUnit, unit, spell));
}
bool CPlayer::IsOnAvoidGroundEffect(const WoWGUID &at)
{
	const WorldPosition &pos = GetPosition();
	return m_avoidGroundEffect.size() > 0 && m_game.m_object.IsOnGroundEffect(pos.x, pos.y, pos.z, m_avoidGroundEffect, at);
}
bool CPlayer::IsUnitAtAvoidState(const WoWGUID &unit, uint32 entry, list<string> &auras)
{
	map<uint32, list<UnitSpellAvoid>>::iterator i = m_avoidUnit.find(entry);
	if (i == m_avoidUnit.end())
		return false;
	float d = GetDistance2d(unit, false, false);
	if (d == 0.f)
	{
		m_game.Log(2, _T("check unit distance failed"));
		return false;
	}
	for (list<UnitSpellAvoid>::iterator j = i->second.begin(); j != i->second.end(); j++)
	{
		if (!j->aura)
			continue;
		for (list<string>::iterator k = auras.begin(); k != auras.end(); k++)
		{
			if (strcmp(k->c_str(), j->spell.c_str()) == 0 && d < j->radius)
			{
				m_game.Log(2, _T("unit is at special state and the player is close to it!"));
				return true;
			}
		}
	}
	return false;
}

bool CPlayer::FindNewGround(float &x, float &y, float &z, float max_radius, float targetx, float targety, float targetz, float targeto, float spellRadius, float spellAngle, float minToBoss, float &search_radius)
{
	m_game.Log(10, _T("check new place, current x:%f y:%f z:%f, distance required:%f, targetX:%f targetY:%f targetZ:%f targetO:%f,  spellRadius:%f, spellAngle:%f, minToBoss:%f"), x, y, z, max_radius, targetx, targety, targetz, targeto, spellRadius, spellAngle, minToBoss);
	if (fabs(z - targetz) > 10.f)
	{
		//
		m_game.Log(5, _T("we are at the different height, use the target position instead"));
		x = targetx;
		y = targety;
		z = targetz;
		return true;
	}
	uint32 count = 1;
	float double_radius = max_radius * max_radius;
	float double_spellRadius = spellRadius * spellRadius;
	float double_minToBoss = minToBoss * minToBoss;
	float current_o = atan2f(targety - y, targetx - x);
	float best_distance = FLT_MAX;
	float result_x = 0.f;
	float result_y = 0.f;
	float result_z = 0.f;
	for (float r = 0.f; r <= search_radius; r += 1.f, count++)
	{
		//if (best_distance != FLT_MAX && r > max_radius * 2)//we cant get any better solutions.
		//	break;
		if (r == 1.f)
			count = 4;
		float angle = 2 * M_PI / count;
		for (uint32 j = 0; j < count; j ++)
		{
			float o = (j % 2) == 0 ? current_o + ((uint32)(j / 2)) * angle : current_o - ((uint32)(j / 2) + 1) * angle;
			float newx = r * cos(o) + x;
			float newy = r * sin(o) + y;
			float dx = newx - targetx;
			float dy = newy - targety;
			float distance = dx * dx + dy * dy;
			//spellangle == 0 means tank
			if (distance > best_distance)
				continue;
			if (minToBoss != 0.f && distance < double_minToBoss)
				continue;
			if (targeto != 0.f && spellAngle != 0.f && distance < double_spellRadius)
			{
				float o = atan2f(dy, dx);
				if(o < 0)
					o += float(2 * M_PI);
				else if(o > 2 * M_PI)
					o -= float(2 * M_PI);
				float min_target = targeto - spellAngle/2;
				float max_target = targeto + spellAngle/2;
				if (min_target < 0)
				{
					min_target += M_PI *  2;
					max_target += M_PI *  2;
				}
				if ((o >= min_target && o <= max_target) || ((o + M_PI *  2) >= min_target && (o + M_PI *  2) <= max_target))
					continue;
			}
			float newz = m_game.m_map.GetHeight(newx, newy, z, DEFAULT_FROM_HEIGHT, DEFAULT_HEIGHT_SEARCH, false);
			if (fabs(newz - z) > 10.f)
				continue;
			if (m_avoidLines.size() > 0 && IsInAvoidLines(newx, newy, newz))
				continue;
			if (m_avoidGroundEffect.size() > 0 && m_game.m_object.IsOnGroundEffect(newx, newy, newz, m_avoidGroundEffect))
				continue;
			if (m_avoidUnit.size() > 0 && m_game.m_object.IsInUnitRadius(newx, newy, newz, m_avoidUnit))
				continue;
			if (distance < double_radius)
			{
				x = newx;
				y = newy;
				z = newz;
				//0.f means the same position
				m_game.Log(10, _T("Found New Place, x:%f y:%f z:%f, radius:%f, distance:%f"), x, y, z, r, distance);
				search_radius = r;
				return true;
			}
			if (distance < best_distance)
			{
				best_distance = distance;
				result_x = newx;
				result_y = newy;
				result_z = newz;
			}
		}
	}
	if (best_distance != FLT_MAX)
	{
		x = result_x;
		y = result_y;
		z = result_z;
		m_game.Log(5, _T("Found New Place with best distance result, x:%f y:%f z:%f, best distance:%f"), x, y, z, best_distance);
		return true;
	}
	m_game.Log(5, _T("Found New Place not found new place"));
	return false;
}
struct CallbackParam
{
	CallbackParam(const WoWGUID &guid) : target(guid)
	{
	};
	const WoWGUID target;
};
void CPlayer::AddAvoidUnit(uint32 entry, LPCSTR spell, bool aura, float radius)
{
	m_game.Lock();
	m_avoidUnit[entry].push_back(UnitSpellAvoid(aura, spell, radius));
	m_game.Unlock();
};
void CPlayer::ResetAvoidUnit()
{
	m_game.Lock();
	m_avoidUnit.clear();
	m_game.Unlock();
};
bool CPlayer::IsNoThreatMonster(const WoWGUID &monster)
{
	if (m_noThreatMonsters.size() == 0)
		return false;
	LPCSTR name = m_game.m_object.GetObjectName_singlechar(monster);
	for (list<string>::iterator i = m_noThreatMonsters.begin(); i != m_noThreatMonsters.end(); i++)
	{
		if (strcmp(name, i->c_str()) == 0)
			return true;
	}
	return false;
}

bool CPlayer::GetNewDestination(float &x, float &y, float &z, const WoWGUID &unit)
{
	Group &group = m_game.GetWorkingGroup();
	m_game.Lock();
	WoWGUID tank = group.GetTank();
	WoWGUID healer = group.GetHealer();
	m_game.Unlock();
	WorldPosition upos;
	const WorldPosition &pos = GetPosition();

	uint32 castingSpell = 0;
	uint32 startCastingTime = 0;
	uint32 endCastingTime = 0;
	uint32 flag = 0;
	if (m_game.GetUnitHealth(unit) == 0)
	{
		m_game.Log(2, _T("unit is dead or disappeared, quit running callback"));
		x = pos.x;
		y = pos.y;
		z = pos.z;
		return true;
	}
	if (castingSpell = m_game.m_object.GetCastingSpell(unit, startCastingTime, endCastingTime))
	{
		if (IsInterruptSpell(castingSpell) && m_spellMgr.m_interruptSpell != NULL)
			m_spellMgr.Cast(m_spellMgr.m_interruptSpell, unit, WoWGUID(), NULL, TARGET_FLAG_UNIT, TRUE);
	}
	bool bTank = m_game.GetRole() & PLAYER_ROLE_TANK || m_game.GetGroup().id.IsEmpty() || m_game.GetUnitTarget(unit) == GetID() || m_game.IsDead(tank);
	bool avoidCasting = IsAvoidCastingSpell(castingSpell);
	//if (avoidCasting != m_avoidCastingSpell.end() || m_avoidGroundEffect.size() > 0)
	//healer always behind the boss
	//if ((!bTank &&) || avoidCasting)
	{
		float bosssize;
		if (m_game.m_object.GetUnitPosition(unit, upos, &bosssize, 0, true))
		{
			float size = m_player->GetObjectSize() + bosssize;
			bool isMoving = m_game.m_object.IsUnitMoving(unit);
			const _SpellEntry *entry = NULL;
			if (avoidCasting)
			{
				entry = &DBStore::g_instance.m_spells[castingSpell];
				if (entry->spell_entry)
					m_game.Log(5, _T("target is casting spell:%s"), entry->strDisplayName);
			}
			float x1 = x;
			float y1 = y;
			float z1 = z;
			float search_radius = 0.f;
			if (isMoving || !FindNewGround(x1, y1, z1,
				m_game.m_fight->m_range + size,
				upos.x, upos.y, upos.z,
				!avoidCasting && bTank ? 0.f : upos.o,
				entry == NULL ? FLT_MAX : entry->RadiusMax,
				entry != NULL ? ((entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_24 || entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_104) ? M_PI / 2 : M_PI) :
				(bTank ? 0 : M_PI),
				bosssize,
				search_radius))
			{
				float x1 = pos.x;
				float y1 = pos.y;
				float z1 = pos.z;
				search_radius = SEARCH_RADIUS;
				if (FindNewGround(x1, y1, z1,
					m_game.m_fight->m_range + size,
					upos.x, upos.y, upos.z,
					!avoidCasting && bTank ? 0.f : upos.o,
					entry == NULL ? FLT_MAX : entry->RadiusMax,
					entry != NULL ? ((entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_24 || entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_104) ? M_PI / 2 : M_PI) :
					(bTank ? 0 : M_PI),
					bosssize,
					search_radius) && search_radius > 0.f)
				{
					if (fabs(x1 - pos.x) < 0.5 && fabs(y1 - pos.y) < 0.5)
					{
						m_game.Log(5, _T("FoundNewPos Callback found same place:%f %f %f"), x1, y1, z1);
						return false;
					}
					x = x1;
					y = y1;
					z = z1;
					//m_game.Log(5, "FoundNewPos Callback found new place:%f %f %f", x, y, z);
					return true;
				}
			}
		}
	}
	m_game.Log(10, _T("FoundNewPos Callback not found new place"));
	return false;
}

struct HealthInfo
{
	WoWGUID guid;
	uint32 role;
	uint32 health;
	HealthInfo(WoWGUID id, uint32 r, uint32 h) : guid(id), role(r), health(h) {};
};
class NewPositionCallback : public RunningCallback
{
private:
	CPlayer *m_pPlayer;
	WoWGUID m_unit;
public:
	NewPositionCallback(CPlayer *pPlayer, WoWGUID unit) : m_pPlayer(pPlayer), m_unit(unit) {};
	bool Callback(float &x, float &y, float &z)
	{
		return m_pPlayer->GetNewDestination(x, y, z, m_unit);
	};


};
int CPlayer::Heal(const WoWGUID &unit, IGamePlay::StopAttack stop)
{
	uint32 health;
	const float MAX_FIGHT_DISTANCE = 28.f;
	Group &group = m_game.GetWorkingGroup();
	m_game.Lock();
	WoWGUID tank = group.GetTank();
	WoWGUID healer = group.GetHealer();
	m_game.Unlock();
	WoWGUID target;
	uint32 flag = 0;
	WorldPosition upos;
	const WorldPosition &pos = GetPosition();
	//clear the old combat flag
	m_game.m_action.m_nMagic = 0;
	while (m_game.m_object.GetUnitHealth(unit, health) && health > 0 && m_game.IsAttackable(unit) && !m_game.m_action.IsActionEnd())
	{
		if (stop && stop(&m_game, unit))
		{
			m_game.Log(2, _T("attack stopped by callback function"));
			return 0;
		}
		if (!target.IsEmpty() && !m_game.IsDead(target) && m_game.m_action.m_nMagic != SPELL_FAILED_INTERRUPTED)//we have last target and happened some problems(facing, too far), fix them
		{
			m_game.Log(5, _T("last target is not empty, try to heal him"));
			if (m_game.m_action.m_nMagic == -1)
				return 1;
			else if (m_game.m_action.m_nMagic == SPELL_FAILED_OUT_OF_RANGE)
			{
				m_game.m_action.Reset(CActionState::_ATTACK);
				RunTo(target, false, MAX_FIGHT_DISTANCE, false, false, !m_protectOther, false, false);
			}
				//RunTo(unit->GetX(), unit->GetY(), unit->GetZ());
			else if (m_game.m_action.m_nMagic == SPELL_FAILED_UNIT_NOT_INFRONT)
			{
				m_game.m_action.Reset(CActionState::_ATTACK);
				if (m_game.m_object.GetUnitPosition(target, upos, NULL, 0, false))
					SetFace(upos.x, upos.y);
			}
			else if (m_game.m_action.m_nMagic == SPELL_FAILED_LINE_OF_SIGHT || m_game.m_action.m_nMagic == SPELL_FAILED_EVADE)//3.3 SPELL_FAILED_LINE_OF_SIGHT
			{
				m_game.m_action.Reset(CActionState::_ATTACK);
				RunTo(target, false, 0, false, false, !m_protectOther, false, false);
			}
			else if (m_game.m_action.m_nMagic == SPELL_FAILED_TARGET_FRIENDLY)//unit friendly?
			{
				m_game.Log(2, _T("target is friendly, quit kill"));
			}
			if (!m_game.IsAttackable(target))
				m_game.m_fight->Heal(m_game, target);
			target.Clear();
			continue;
		}
		m_game.m_action.m_nMagic = 0;
		target.Clear();
		m_game.CheckAuras();
		m_game.Log(5, _T("defense player"));
		if (!tank.IsEmpty() && m_id != tank && !m_game.IsDead(tank))
		{
			if (m_game.m_fight->Defense(m_game, tank))
			{
				m_game.Log(5, _T("defending tank successfully"));
				continue;
			}
		}
		if (m_game.m_fight->Defense(m_game, m_id))
		{
			m_game.Log(5, _T("defending self successfully"));
			continue;
		}
		uint32 lowestHealth = 100;
		int healthPercentage = 100;
		list<HealthInfo> healthInfoes;
		list<HealthInfo> massHeal;
		m_game.Lock();
		for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i ++)
		{
			if (m_game.IsDead(i->guid))
				continue;
			healthPercentage = m_game.m_object.GetUnitHealthPercentage(i->guid);
			HealthInfo info(i->guid, i->roles, healthPercentage);
			m_game.Log(2, _T("%s health:%d"), (LPCTSTR)i->name, healthPercentage);
			if (i->roles & PLAYER_ROLE_TANK)
				healthInfoes.push_front(info);
			else
				healthInfoes.push_back(info);
			if (healthPercentage >= m_game.m_fight->m_dangerHealth && healthPercentage <= m_game.m_fight->m_massHealHealth)
				massHeal.push_back(info);
		}
		m_game.Unlock();

		//for dangerous health
		for (list<HealthInfo>::iterator i = healthInfoes.begin(); i != healthInfoes.end(); i ++)
		{
			if (i->health < m_game.m_fight->m_dangerHealth)
			{
				if (i->role & PLAYER_ROLE_TANK)
				{
					target = i->guid;
					break;
				}
				if (i->health < lowestHealth)
				{
					lowestHealth = i->health;
					target = i->guid;
				}
			}
		}

		float d = 100.f;
		if (!target.IsEmpty())
		{
			m_game.Log(2, _T("heal dangerous player"));
			if (m_game.m_object.GetUnitPosition(target, upos, NULL, 0, false))
				d = m_player->GetTrueDistance2d(upos.x, upos.y);
			if (d > MAX_FIGHT_DISTANCE)
				RunTo(target, false, MAX_FIGHT_DISTANCE, d > 28.f, false, !m_protectOther, false, false);
			if (m_game.m_fight->Heal(m_game, target) || m_game.m_action.m_nMagic == SPELL_FAILED_INTERRUPTED)
			{
				target.Clear();
				continue;
			}
		}
		target.Clear();
		uint32 castingSpell = 0;
		uint32 startCastingTime = 0;
		uint32 endCastingTime = 0;
		m_game.Log(5, _T("check player position"));
		if (castingSpell = m_game.m_object.GetCastingSpell(unit, startCastingTime, endCastingTime))
		{
			if (IsInterruptSpell(castingSpell) && m_spellMgr.m_interruptSpell != NULL)
				m_spellMgr.Cast(m_spellMgr.m_interruptSpell, unit, WoWGUID(), NULL, TARGET_FLAG_UNIT, TRUE);
		}
		bool bTank = m_game.GetRole() & PLAYER_ROLE_TANK || m_game.GetGroup().id.IsEmpty() || m_game.GetUnitTarget(unit) == GetID() || m_game.IsDead(tank);
		bool avoidCasting = IsAvoidCastingSpell(castingSpell);
		//if (avoidCasting != m_avoidCastingSpell.end() || m_avoidGroundEffect.size() > 0)
		//healer always behind the boss
		{
			float bosssize;
			if (m_game.m_object.GetUnitPosition(unit, upos, &bosssize, 0, true))
			{
				float size = m_player->GetObjectSize() + bosssize;
				float x = pos.x;
				float y = pos.y;
				float z = pos.z;
				const _SpellEntry *entry = NULL;
				if (avoidCasting)
				{
					entry = &DBStore::g_instance.m_spells[castingSpell];
					if (entry->spell_entry)
						m_game.Log(5, _T("target is casting spell:%s"), entry->strDisplayName);
				}
				float search_radius = SEARCH_RADIUS;
				if (FindNewGround(x, y, z,
					MAX_FIGHT_DISTANCE + size,
					upos.x, upos.y, upos.z,
					((m_game.m_fight->m_range > 5 && m_avoidCastingSpell.size() == 0) || (!avoidCasting && bTank)) ? 0.f : upos.o,
					entry == NULL ? FLT_MAX : entry->RadiusMax,
					entry != NULL ? ((entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_24 || entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_104) ? M_PI / 2 : M_PI) :
					(bTank ? 0 : M_PI),
					bosssize,
					search_radius) && search_radius > 0.f)
				{
					m_game.Log(2, _T("avoid some spells, running to new place"));
					uint32 beforeRun = GetWoWTickCount();
					NewPositionCallback callbackParam(this, unit);
					m_movement.RunTo(0, 0, -1, -1, 0, x, y, z, 1.f, 0.f, false, false, false, &callbackParam);
					if ((GetWoWTickCount() - beforeRun) > 150)
						continue;
				}
			}
		}
		//check if they's some magic to dispel
		if (m_dispelSpells.size() > 0 && m_spellMgr.m_dispelSpell != NULL)
		{
			int displeresult = -1;
			for (list<HealthInfo>::iterator i = healthInfoes.begin(); i != healthInfoes.end(); i++)
			{
				//list<Aura> auras;
				Aura auras[128];
				int count = m_game.GetAuras(i->guid, auras, 128);
				for (int i = 0; i < count; i++)
				{
					for (map<string, uint32>::iterator j = m_dispelSpells.begin(); j != m_dispelSpells.end(); j++)
					{
						if (strncmp(auras[i].entry->strSpellName, j->first.c_str(), j->second) == 0)
							displeresult = m_spellMgr.Cast(m_spellMgr.m_dispelSpell, auras[i].guid, WoWGUID(), NULL, TARGET_FLAG_UNIT, TRUE);
						if (displeresult == SPELL_FAILED_SUCCESS)
							break;
					}
					if (displeresult == SPELL_FAILED_SUCCESS)
						break;
				}
				if (displeresult == SPELL_FAILED_SUCCESS)
					break;
			}
			if (displeresult == SPELL_FAILED_SUCCESS)
			{
				m_game.Log(2, _T("dispel magic from player successfully"));
				continue;
			}
		}
		//check massive heal
		m_game.Log(5, _T("massheal if possible"));
		WoWGUID massHealTarget;
		if (massHeal.size() >= m_game.m_fight->m_massHealCount)
		{
			list<HealthInfo>::iterator i = massHeal.begin();
			for (; i != massHeal.end(); i ++)
			{
				int count = 0;
				d = 0.f;
				WoWPoint pos; 
				m_game.GetUnitPosition(i->guid, pos, NULL);
				for (list<HealthInfo>::iterator j = massHeal.begin(); j != massHeal.end() && i != j; j ++)
				{
					float dd = m_game.m_object.GetObjectDistance2D(i->guid, j->guid);
					if (dd > d)
						d = dd;
				}
				if (m_game.m_fight->MassHeal(m_game, i->guid, pos, d) || m_game.m_action.m_nMagic == SPELL_FAILED_INTERRUPTED)
					break;
			}
			if (i != massHeal.end())
				continue;
		}

		//for normal health
		m_game.Log(5, _T("normal heal"));
		lowestHealth = 100;
		for (list<HealthInfo>::iterator i = healthInfoes.begin(); i != healthInfoes.end(); i ++)
		{
			if (i->health < m_game.m_fight->m_startHeal)
			{
				if (i->role & PLAYER_ROLE_TANK)
				{
					target = i->guid;
					break;
				}
				if (i->health < lowestHealth)
				{
					lowestHealth = i->health;
					target = i->guid;
				}
			}
		}
		if (!target.IsEmpty())
		{
			if (m_game.m_object.GetUnitPosition(target, upos, NULL, 0, false))
				d = m_player->GetTrueDistance2d(upos.x, upos.y);
			if (d > MAX_FIGHT_DISTANCE)
				RunTo(target, false,  MAX_FIGHT_DISTANCE, d > 28.f, false, !m_protectOther, false, false);
			if (m_game.m_fight->Heal(m_game, target) || m_game.m_action.m_nMagic == SPELL_FAILED_INTERRUPTED)
			{
				target.Clear();
				continue;
			}
		}
		target.Clear();

		//now fight the enemy
		m_game.Log(5, _T("fight now"));
		if (!m_game.m_object.GetUnitPosition(unit, upos, NULL, 0, false))
			return 2;
		if ((d = m_player->GetDistance2d(upos.x, upos.y)) > MAX_FIGHT_DISTANCE)
		{
		}
		else
		{
			float o = m_movement.CalculateOrientation(pos.x, pos.y, upos.x, upos.y, false) - pos.o;
			if (o > 0.5f || o < -0.5f)
				SetFace(upos.x, upos.y);
		}
		if (!m_game.m_fight->Fight(m_game, unit, d))
		{
			target = unit;
			Sleep(100);
		}
	}
	return 0;
}
void CPlayer::SetFaceToTarget(const WoWGUID &target)
{
	WorldPosition upos;
	if (m_game.m_object.GetUnitPosition(target, upos, NULL, 0, false))
	{
		const WorldPosition &pos = GetPosition();
		float o = m_movement.CalculateOrientation(pos.x, pos.y, upos.x, upos.y, false) - pos.o;
		if (o > 0.5f || o < -0.5f)
			SetFace(upos.x, upos.y);
	}
}
//0 success
//1 evade
//2 other reason
int CPlayer::Attack(const WoWGUID &unit, bool forceKill, float rdistance, IGamePlay::StopAttack stop)
{
	if (m_game.m_object.Find(unit) == NULL)
	{
		m_game.Log(2, _T("Not found the desired monster"));
		return ATTACK_RESULT_SUCCEED;
	}
	CreatureTemplate *ct = m_game.m_object.GetCreatureTemplate(unit.GetEntry());
	if (!ct)
		m_game.Log(3, _T("start attack  at %I64x %I64x."), unit._high, unit._low);
	else
		m_game.Log(3, _T("start attack %s at %I64x %I64x."), (LPCTSTR)ct->strName, unit._high, unit._low);
	const WorldPosition &pos = GetPosition();
	WorldPosition upos;
	uint32 health;
	float unitsize = 0.f;
	float playersize = m_player->GetObjectSize();
	/*if (!m_game.m_object.GetUnitPosition(unit, upos, &unitsize, 0, false))
		return 2;
	float o = m_movement.CalculateOrientation(pos.x, pos.y, upos.x, upos.y) - pos.o;
	if (o > 0.5f || o < -0.5f)
		SetFace(upos.x, upos.y);*/
	SetFaceToTarget(unit);
	uint32 badfacingCount = 0;
	float distance = rdistance;
	//clear attack state
	if (GetClass() != CLASS_HUNTER)
	{
		//m_game.m_action.Reset128(CActionState::_ATTACK, unit);
		m_combat.StartAttack(unit);
		//m_game.m_action.Lock(CActionState::_ATTACK);
	}
	bool meleer = m_game.IsMeleer(unit);
	m_game.Lock();
	WoWGUID tank = m_game.GetGroup().GetTank();
	WoWGUID healer = m_game.GetGroup().GetHealer();
	m_game.Unlock();
	//clear the old combat flag
	m_game.m_action.m_nMagic = 0;

	uint32 startHealth = GetHealthPercentage();
	if (startHealth < 50)
		startHealth = 50;
	uint64 startTick = GetTickCount64();
	uint32 enemyStartHealth = 0;
	m_game.m_object.GetUnitHealth(unit, enemyStartHealth);
	uint32 enemyMaxHealth = m_game.m_object.GetUnitMaxHealth(unit);

	//uint32 lastPosCheck = 0;

	uint32 maxAttackingCount = 0;
	uint32 moveToSafe = 0;
	uint32 monsterLevel = m_game.m_object.GetUnitLevel(unit);
	uint32 lowestHp = -1;
	uint64 lowestTick = 0;

	while (m_game.m_object.GetUnitHealth(unit, health) && health > 0 && m_game.IsAttackable(unit) && !m_game.m_action.IsActionEnd())
	{

		if (!m_assistingNpc.IsEmpty())
		{
			//current target is not attack assistant npc, and we are too far away to npc
			if (m_game.m_object.GetUnitTarget(unit) != m_assistingNpc && IsFarawayFromAssist())
			{
				m_game.Log(2, _T("Tooo far away from the assisting npc"));
				return ATTACK_RESULT_FARAWAY_FROM_ASSISTING;
			}
		}

		if (health < lowestHp)
		{
			lowestHp = health;
			lowestTick = GetTickCount64();
		}
		else if (GetTickCount64() > lowestTick + 15000)
		{
			return ATTACK_RESULT_CANT_ATTACK;
		}

		//m_game.UpdateMonstersPositions();
		if (monsterLevel > 4 && !m_game.m_object.IsFleeing(unit) && (meleer ? GetWoWTickCount() > (moveToSafe + 500) : m_game.m_object.IsUnitAtMelee(unit)))
		{
			//lastPosCheck = m_game.m_monsterGrid.GetLastMonsterCloseTick();
			//when @group or escort, sometimes unit may not targeting us
			//use 12.f is for range/physical attacks, the function will -8.f
			if (GetDistance2d(unit, true, true) < m_game.m_fight->m_range && m_game.m_object.GetUnitTarget(unit) == m_id && m_movement.MoveToSafeFightGround(unit, meleer ? 6.f : 2.5f, 40.f, true, !meleer, true))//will call UpdateMonstersPositions again
			{
				SetFaceToTarget(unit);
				moveToSafe = GetWoWTickCount();
			}
		}

		uint32 enemyhealth = 0;
		uint32 myHealth = GetHealthPercentage();
		uint32 curhealth = GetHealth();
		uint32 attackingHealth = 0;
		uint32 attackingCount = m_game.m_object.GetMonsterAttackMeCount(unit, &attackingHealth);
		m_game.Log(3, _T("attack %s health %d max-health %d，my health %d total count:%d total attacking health:%d. forcekill:%d"), ct ? (LPCTSTR)ct->strName : _T(""), health, enemyMaxHealth, curhealth, attackingCount, attackingHealth, forceKill);
		if (!forceKill && attackingHealth > ((curhealth << 1) + curhealth) && (health * 100 / enemyMaxHealth) > 25)
		{
			m_game.Log(3, _T("enemy health is bigger than 3 times of mine!"));
			return ATTACK_RESULT_DANGEROUS;
		}
		if (GetTickCount64() - startTick > 8000)
		{
			if (attackingCount > maxAttackingCount)
				maxAttackingCount = attackingCount;
			if (Unit::IsDangerous(attackingHealth, curhealth))
			{
				//use my estimate data
				//if ((myHealth * 100 / startHealth) < (health * 100 / enemyMaxHealth))
				if ((myHealth * enemyMaxHealth) < (health * startHealth))
				{
					if (!forceKill && attackingHealth > curhealth * 2)
					{
						m_game.Log(3, _T("impossible to kill this monster!"));
						if (m_game.m_fight->m_range > 5.f || m_game.m_object.GetRangeMonsterAttackingme(m_id).IsEmpty())
						{
							return ATTACK_RESULT_DANGEROUS;
						}
					}
					if (forceKill ? (attackingCount > 1 ? myHealth < 30 : myHealth < 15) : (attackingCount > 1 ? myHealth < 60 : myHealth < 40))
					{
						bool drinked = false;
						if (forceKill)
						{
							uint32 needed = (health * startHealth / enemyMaxHealth - myHealth);
							uint32 points = needed * m_player->GetMaxHealth() / 100;
							m_game.Log(3, _T("I need %d more health to beat the monsters!"), points);
							uint8 bag, slot;
							WoWGUID item = m_itemmanager.GetPotion(false, GetLevel(), points, bag, slot);
							if (!item.IsEmpty() && (UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF, 200)))
							{
								drinked = true;
							}
						}
						if (!drinked)
						{
							m_game.Log(3, _T("my health lost faster than enemy!"));
							if (m_game.m_fight->m_range > 5.f || m_game.m_object.GetRangeMonsterAttackingme(m_id).IsEmpty())
							{
								return ATTACK_RESULT_DANGEROUS;
							}
						}
					}
				}
				else
				{
					if (attackingCount > 1 && enemyStartHealth > health)
					{
						int lost = startHealth - myHealth;
						int willlost = lost * health / (enemyStartHealth - health);
						bool dangerous = !forceKill ? ((int)myHealth - willlost) < 40 : ((int)myHealth - willlost) < 20;

						if (dangerous && forceKill)
						{
							m_game.Log(3, _T("after i killed the monster i only left:%d health!"), (int)myHealth - willlost);
							dangerous = false;

							/*uint32 points = (20 + willlost - myHealth) * m_player->GetMaxHealth() / 100;
							m_game.Log(3, _T("I need %d more health before it gonna to be dangerous!"), points);
							uint8 bag, slot;
							WoWGUID item = m_itemmanager.GetPotion(false, GetLevel(), points, bag, slot);
							if (!item.IsEmpty() && (UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF, 200)))
								dangerous = false;*/
						}
						if (dangerous)
						{
							m_game.Log(3, _T("after i killed it, i would at dangerous health level!"));
							if (m_game.m_fight->m_range > 5.f || m_game.m_object.GetRangeMonsterAttackingme(m_id).IsEmpty())
							{
								return ATTACK_RESULT_DANGEROUS;
							}
						}
					}
				}
			}
		}
		else if (forceKill ? myHealth < 30 : myHealth < 50)
		{
			uint32 mmyhealth = 0, eenemyhealth = 0;
			if (AttackingMeIsDangerous(&eenemyhealth, &mmyhealth))
			{
				if (m_game.m_fight->m_range > 5.f || m_game.m_object.GetRangeMonsterAttackingme(m_id).IsEmpty())
				{
					m_game.Log(3, _T("enemy health:%d mine:%d，it is dangerous"), eenemyhealth, mmyhealth);
					return ATTACK_RESULT_DANGEROUS;
				}
				else
					m_game.Log(3, _T("fight till i die"));
			}
			m_game.Log(3, _T("enemy health:%d mine:%d"), eenemyhealth, mmyhealth);
		}


		bool outofrange = false;
		if (stop && stop(&m_game, unit))
		{
			m_game.Log(2, _T("attack stopped by callback function"));
			return ATTACK_RESULT_SUCCEED;
		}
		if (m_game.m_action.m_nMagic == SMSG_ATTACK_SWING_ERROR && m_game.m_action.m_nMagic64 == CantAttack)//SMSG_ATTACKSWING_CANT_ATTACK)
			return ATTACK_RESULT_CANT_ATTACK;
		//if (m_game.m_action.m_nMagic == SMSG_ATTACK_SWING_ERROR && m_game.m_action.m_nMagic64 == )//SMSG_ATTACKSWING_DEADTARGET)
		//	return 2;
		//evade state;
		if (m_game.m_action.m_nMagic == -1)
			return ATTACK_RESULT_EVADE;
		else if ((m_game.m_action.m_nMagic == SMSG_ATTACK_SWING_ERROR && m_game.m_action.m_nMagic64 == NotInRange) ||//SMSG_ATTACKSWING_NOTINRANGE)
			m_game.m_action.m_nMagic == SPELL_FAILED_OUT_OF_RANGE)
		{
			m_game.Log(2, _T("combat:out of range, run to target now!"));
			m_game.m_action.Reset(CActionState::_ATTACK);
			//RunTo(unit, false, distance > 1.f ? distance - 1.f : 0, false, true);
			if (distance > 6.f)
				distance -= 3.f;
			else
				distance = 3.f;
			outofrange = true;
		}
			//RunTo(unit->GetX(), unit->GetY(), unit->GetZ());
		else if ((m_game.m_action.m_nMagic == SMSG_ATTACK_SWING_ERROR && m_game.m_action.m_nMagic64 == BadFacing) || //SMSG_ATTACKSWING_BADFACING)
			m_game.m_action.m_nMagic == SPELL_FAILED_UNIT_NOT_INFRONT)
		{
			m_game.m_action.Reset(CActionState::_ATTACK);
			if (badfacingCount++ < 3)
			{
				/*if (!m_game.m_object.GetUnitPosition(unit, upos, NULL, 0, false))
					return 2;
				m_game.Log(4, "set facing: got unit pos x:%f, y:%f, z:%f", upos.x, upos.y, upos.z);
				SetFace(upos.x, upos.y);*/
				SetFaceToTarget(unit);
			}
			else
			{
				m_game.Log(4, _T("too many bad facings, no computing angle"));
				float o = pos.o + 0.5;
				if (o > (2 * M_PI))
					o -= (2 * M_PI);
				SetFace(pos.x, pos.y, o);
			}
		}
		else if (m_game.m_action.m_nMagic == SPELL_FAILED_LINE_OF_SIGHT)//3.3 SPELL_FAILED_LINE_OF_SIGHT
		{
			m_game.m_action.Reset(CActionState::_ATTACK);
			//if (!m_game.m_object.GetUnitPosition(unit, upos, wrongfacing ++ % 2))
			//	return 2;
			m_game.Log(2, _T("target is out of sight, run to it"));
			//RunTo(unit, false, distance, false, true);
			if (distance > 6.f)
				distance -= 3.f;
			else
				distance = 3.f;
			outofrange = true;
		}
		else if (m_game.m_action.m_nMagic == SPELL_FAILED_TARGET_FRIENDLY)//unit friendly?
		{
			m_game.Log(2, _T("target is friendly, quit kill"));
			m_game.Lock();
			if (Unit * punit = (Unit *)m_game.m_object.Find(unit))
			{
				uint32 flag1 = punit->GetUnitFlag();
				uint32 flag2 = punit->GetUnitFlag2();
				m_game.Log(2, _T("friend target flag1:%x  flag2:%x"), flag1, flag2);
			}
			m_game.Unlock();
			return ATTACK_RESULT_CANT_ATTACK;
		}
		else if (m_game.m_action.m_nMagic == SPELL_FAILED_EVADE)
		{
			m_game.m_action.Reset(CActionState::_ATTACK);
			//if (!m_game.m_object.GetUnitPosition(unit, upos, wrongfacing ++ % 2))
			//	return 2;
			m_game.Log(2, _T("target is evade, run to it"));
			RunTo(unit, false, 0, false, false, !m_protectOther, false, false);
		}
		else
		{
			badfacingCount = 0;
			if (!m_game.m_object.GetUnitPosition(unit, upos, NULL, 0, false))
				return ATTACK_RESULT_CANT_ATTACK;
			if (GetDistance2d(unit, false, true) > distance)
			{
				m_game.Log(2, _T("Out of fight range"));
				outofrange = true;
				if (distance > 6.f)
					distance -= 3.f;
				else
					distance = 3.f;
				//RunTo(unit, false, distance, true, true);
			}
			else
			{
				float o = m_movement.CalculateOrientation(pos.x, pos.y, upos.x, upos.y, false) - pos.o;
				if (o > 0.5f || o < -0.5f)
					SetFace(upos.x, upos.y);
			}
		}

		m_game.m_action.m_nMagic = 0;
		uint32 flag;
		uint32 castingSpell = 0;
		uint32 startCastingTime = 0;
		uint32 endCastingTime = 0;
		if (castingSpell = m_game.m_object.GetCastingSpell(unit, startCastingTime, endCastingTime))
		{
			if (IsInterruptSpell(castingSpell) && m_spellMgr.m_interruptSpell != NULL)
				m_spellMgr.Cast(m_spellMgr.m_interruptSpell, unit, WoWGUID(), NULL, TARGET_FLAG_UNIT, TRUE);
		}
		bool bTank = m_game.GetRole() & PLAYER_ROLE_TANK || m_game.GetGroup().id.IsEmpty() || m_game.GetUnitTarget(unit) == GetID() || m_game.IsDead(tank);
		bool avoidCasting = IsAvoidCastingSpell(castingSpell);
		bool fleeing = false;
		if ((outofrange && (fleeing = m_game.m_object.IsFleeing(unit) || (GetWoWTickCount() - moveToSafe) > 1000)) || avoidCasting || m_avoidGroundEffect.size() > 0 || !bTank)
		{
			if (fleeing)
			{
				float range = m_game.m_fight->m_range - 10.f;
				if (range <= 0.f)
					range = 2.f;
				RunTo(unit, false, range, false, false, !m_protectOther, false, false);
			}
			else
			{
				float bosssize;
				if (m_game.m_object.GetUnitPosition(unit, upos, &bosssize, 0, true))
				{
					float x = pos.x;
					float y = pos.y;
					float z = pos.z;
					float size = /*playersize + */bosssize;
					const _SpellEntry* entry = NULL;
					if (avoidCasting)
					{
						entry = &DBStore::g_instance.m_spells[castingSpell];
						if (entry->spell_entry)
							m_game.Log(5, _T("target is casting spell:%s"), entry->strDisplayName);
					}
					float search_radius = SEARCH_RADIUS;
					if (FindNewGround(x, y, z,
						distance + size,
						upos.x, upos.y, upos.z,
						((m_game.m_fight->m_range > 5 && m_avoidCastingSpell.size() == 0) || (!avoidCasting && bTank)) ? 0.f : upos.o,
						//!avoidCasting && bTank ? 0.f : upos.o, 
						entry == NULL ? FLT_MAX : entry->RadiusMax,
						entry != NULL ? ((entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_24 || entry->ImplicitTarget[0] == TARGET_UNIT_CONE_ENEMY_104) ? M_PI / 2 : M_PI) :
						(bTank ? 0 : M_PI),
						bosssize,
						search_radius) && search_radius > 0.f)
					{
						m_game.Log(2, _T("out of range/avoid some spells, running to new place"));
						NewPositionCallback callbackParam(this, unit);
						m_movement.RunTo(0, 0, -1, -1, 0, x, y, z, 1.f, 0.f, false, true, false, &callbackParam);
						if (GetDistance2d(unit, false, true) < distance)
							SetFaceToTarget(unit);
					}
				}
			}
		}

		m_game.CheckAuras();
		if (!tank.IsEmpty() && m_id != tank && !m_game.IsDead(tank))
		{
			if (m_game.m_fight->Defense(m_game, tank))
				continue;
			if (m_game.m_object.GetUnitHealthPercentage(tank) < m_game.m_fight->m_dangerHealth)
				if (m_game.m_fight->Heal(m_game, tank) || m_game.m_action.m_nMagic == SPELL_FAILED_INTERRUPTED)
					continue;

		}
		if (m_game.m_fight->Defense(m_game, m_id))
			continue;
		if (m_game.m_fight->InstantHeal(m_game, m_id))
			continue;
		uint32 healthPercentage = GetHealthPercentage();
		if (healthPercentage < m_game.m_fight->m_startHeal && (m_game.m_fight->Heal(m_game, m_id) || m_game.m_action.m_nMagic == SPELL_FAILED_INTERRUPTED))
			continue;
		if (healthPercentage < 10)
		{
			uint8 bag, slot;
			WoWGUID item = m_itemmanager.GetPotion(false, GetLevel(), 0, bag, slot);
			if (!item.IsEmpty() && (UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF, 2000)))
			{
			}
		}
		WoWGUID attackother;
		list<float> distances;
		uint32 count = m_game.m_object.GetAttackInfomation(m_id, attackother, pos, distances);
		if ((m_game.GetRole() & PLAYER_ROLE_TANK) && m_protectOther)
		{
			if (!attackother.IsEmpty() && attackother.IsPlayer() && m_game.IsAttackable(unit) && !IsNoThreatMonster(attackother))
			{
				//keep other living
				m_game.Log(2, _T("Protect other players"));
				WorldPosition upos;
				float d = GetDistance2d(attackother, true, true);
				if (d > 30.f && RunTo(attackother, false, 28.f, false, false, !m_protectOther, false, false) != attackother)
				{
					continue;
				}
				SetFaceToTarget(attackother);
				if (m_game.m_fight->Taunt(m_game, attackother, d) || m_game.m_fight->Fight(m_game, attackother, d))
				{
					m_game.m_action.m_nMagic = SMSG_ATTACK_SWING_ERROR;
					m_game.m_action.m_nMagic64 = BadFacing;
					continue;
				}
				else if (d > rdistance && RunTo(attackother, false, rdistance, false, false, !m_protectOther, false, false) == attackother)
				{
					if (m_game.m_fight->Taunt(m_game, attackother, d) || m_game.m_fight->Fight(m_game, attackother, d))
					{
						m_game.m_action.m_nMagic = SMSG_ATTACK_SWING_ERROR;
						m_game.m_action.m_nMagic64 = NotInRange;
					}
					continue;
				}
			}
		}
		//cast some NO-GLOBAL COOLDOWN spells and use items
		if (m_strength)
			m_game.m_fight->Strengthen(m_game, m_id);
		float d = GetDistance2d(unit, true, true);
		if (ct && ct->type == 7)//humanid
		{
			if (m_game.m_fight->PreventFlee(m_game, unit, d))
				continue;
		}
		//fighting spell are always make CD?
		//DWORD ticks = GetWoWTickCount();
		//if (m_lastcastick - ticks > m_game.m_fight->m_fightRestTime)//global cd
		//	Sleep(m_game.m_fight->m_fightRestTime);
		if (forceKill && m_game.m_fight->Boss(m_game, unit, d))
			continue;
		if (count < m_game.m_fight->m_massivecount || !m_game.m_fight->MassFight(m_game, unit, distances))
		{
			if (!m_game.m_fight->Fight(m_game, unit, d) && m_game.m_action.m_nMagic != SPELL_FAILED_INTERRUPTED)
			{
				m_game.Log(5, _T("fight failed, sleep some ticks"));
				Sleep(100);
			}
			else
			{
				distance = rdistance;
			}
		}
		//m_game.m_action.Reset64(CActionState::_ATTACK, unit->GetGUID());
		//m_game.m_action.Lock(CActionState::_ATTACK, 20000);

		/*if (m_game.m_fight->m_range > 5 && !healer.IsEmpty())
		{
			WorldPosition pos;
			if (m_game.m_object.GetUnitPosition(healer, pos, NULL, 0, false) && m_player->GetDistance2d(pos.x, pos.y) > 10.f)
			{
				m_game.Log(2, "Follow healer to new place!");
				Follow(healer);
			}
		}*/
	}
	m_combat.ClearAttacked();
	uint32 attackingHealth = 0;
	int attackingCount = m_game.m_object.GetMonsterAttackMeCount(0, &attackingHealth);
	if (attackingCount == maxAttackingCount)
		attackingCount = maxAttackingCount - 1;
	if (maxAttackingCount > 0 && attackingCount > 0)
	{
		uint32 myHealth = GetHealthPercentage();
		uint32 curhealth = GetHealth();
		int willlost = (startHealth - myHealth) * attackingCount / maxAttackingCount;
		if (myHealth < willlost + 20 && Unit::IsDangerous(attackingHealth, curhealth))
			return ATTACK_RESULT_DANGEROUS;
	}
	return m_game.m_action.IsActionEnd() ? ATTACK_RESULT_FAILED_OTHER : ATTACK_RESULT_SUCCEED;
}


////////////////////////////////////////////////////////////////////
//
//-1 out of time
//0 success
class SpellWaitingCastModule : public AssistModule
{
public:
	SpellWaitingCastModule(WoWGUID t, float r) : target(t), range(r) {};
	virtual ~SpellWaitingCastModule() {};
	void Do(CGame *pGame)
	{
		if (pGame->GetUnitHealth(target) == 0 || pGame->m_player.GetDistance2d(target, false, true) > range)
		{
			pGame->m_player.m_spellMgr.InterruptCurrentCasting();
			return;
		}
	};
	WoWGUID target;
	float range;
};


int CPlayer::CastSpell(const SpellInfo *spell, const WoWGUID &target, const WoWGUID &item, const WoWPoint *pos, uint32 type, BOOL wait)
{
	if (/*m_movement.IsRooted() || !m_movement.AllowMove() || */IsStunned())//some spell sitll can cast
	{
		m_game.Log(3, _T("Player is stunned, cant cast spell right now:%s"), spell->entry->strSpellName);
		return SPELL_FAILED_ROOTED;
	}
	//validate the target
	if (!target.IsEmpty() && m_game.m_object.Find(target) == NULL)
	{
		m_game.Log(2, _T("Not found the desired monster or player"));
		return 0;
	}
	DWORD ticks = GetWoWTickCount();
	uint32 recoveryTime = 0;
	if (spell->startRecoveryTime)//* haste = real GCD
	{
		recoveryTime = spell->startRecoveryTime * m_player->m_unitData.ModCastingSpeed;
		m_game.Log(5, _T("player UNIT_MOD_CAST_SPEED:%f, UNIT_FIELD_MOD_HASTE:%f, startRecoveryTime:%d, recoveryTime:%d"), m_player->m_unitData.ModCastingSpeed, m_player->m_unitData.ModHaste, spell->startRecoveryTime, recoveryTime);
		if (spell->startRecoveryTime >= 1000 && recoveryTime < 1000)
			recoveryTime = 1000;
		if (ticks + m_game.m_fight->m_preCastTicks < m_lastcastick)//global cd
		{
			m_game.m_action.Reset(CActionState::_CAST);
			SpellWaitingCastModule waitingCast(target, m_game.m_fight->m_range);
			m_game.SetAssistModule(&waitingCast);
			if (m_game.m_action.Lock(m_lastcastick - ticks - m_game.m_fight->m_preCastTicks))//the target casting something, must do a react
			{
				m_game.SetAssistModule(NULL);
				return 0;
			}
			//validate the target
			m_game.SetAssistModule(NULL);
			if (!target.IsEmpty() && m_game.m_object.Find(target) == NULL)
			{
				m_game.Log(2, _T("Not found the desired monster or player"));
				return 0;
			}
			ticks = GetWoWTickCount();
		}
	}
	m_game.Log(2, _T("Casting spell %s......"), spell->entry->strDisplayName);
	m_lastcastime = GetWoWTickCount();
	int result = m_spellMgr.Cast(spell, target, item, pos, type, wait);
	if (result == 0)
	{
		/* update when spell cast successfully
		if (spell->cooldown > 0)
			spell->lastcast = ticks + spell->cooldown;
		else
			spell->lastcast = ticks;
		if (spell->category)
			spell->category->lastcast = ticks + spell->category->cooldown;*/
		if (recoveryTime)
			m_lastcastick = m_lastcastime + min(recoveryTime, m_game.m_fight->m_globalCD);//use spell start time
	}
	return result;
}


//2010/03/31 10:57:44:244 [Game Sent - CMSG_SET_SELECTION]:10 FB 01 2B 01 00 30 F1 
//2010/03/31 10:57:44:246 [Game Sent - CMSG_LOOT]:10 FB 01 2B 01 00 30 F1 
//2010/03/31 10:57:44:247 [Game Sent - CMSG_SETSHEATHED]:00 00 00 00 

//2010/03/31 10:57:44:822 [Game Received - SMSG_LOOT_RESPONSE]:
//2010/03/31 10:57:44:836 [Game Sent - CMSG_AUTOSTORE_LOOT_ITEM]:01 
//2010/03/31 10:57:44:837 [Game Sent - CMSG_AUTOSTORE_LOOT_ITEM]:02 

//2010/03/31 10:57:45:413 [Game Received - SMSG_LOOT_REMOVED]:
//2010/03/31 10:57:45:628 [Game Received - SMSG_LOOT_REMOVED]:
//2010/03/31 10:57:45:629 [Game Received - SMSG_ITEM_PUSH_RESULT]:
//2010/03/31 10:57:45:631 [Game Received - SMSG_ITEM_PUSH_RESULT]:
//2010/03/31 10:57:45:638 [Game Sent - CMSG_LOOT_RELEASE]:10 FB 01 2B 01 00 30 F1 
//2010/03/31 10:57:45:639 [Game Sent - CMSG_SET_SELECTION]:00 00 00 00 00 00 00 00 
//2010/03/31 10:57:45:679 [Game Received - SMSG_LOOT_RELEASE_RESPONSE]:
/**
gameobject = 1: normal gameobject
				2:chest
				3:open item
*/
int CPlayer::Loot(const WoWGUID &target, int gameobject)
{
	return m_lootMgr.Start(target, gameobject);
}

uint32 CPlayer::IsOnMount()
{
	/*for (int i = 0; i < m_player->_auraCount; i++)
	{
		if (m_player->_auras[i].has && m_player->_auras[i].id)
		{
			_SpellEntry* entry = m_player->_auras[i].entry;
			if (!entry)
				continue;
			for (int j = 0; j < MAX_SPELL_EFFECT; j++)
			{ 
				if (entry->Effect[j] == 0)
					break;
				if (entry->Effect[j] == SPELL_EFFECT_APPLY_AURA && entry->EffectAura[j] == SPELL_AURA_MOUNTED)
					return m_player->_auras[i].id;
			}
		}
	}
	return 0;
	*/
	return m_player->m_unitData.MountDisplayID;
}
bool CPlayer::CanRide(bool fly)
{
	CProfession* riding = m_game.m_profession.GetRiding();
	if (!riding)
		return false;
	if (*riding->rank == 0)
		return false;
	if (fly && *riding->rank < 225)
		return false;
	return true;
}

bool CPlayer::GetOnMount(BOOL fly)
{
	CProfession* riding = m_game.m_profession.GetRiding();
	if (!riding)
		return false;
	if (*riding->rank == 0)
		return false;
	if (fly && *riding->rank < 225)
		return false;
	uint32 trycount = 0;
	while(IsInCombat() && trycount ++ < 50)
		Sleep(200);
	SpellInfo *spell = GetSpell(fly ? m_game.m_config.m_flymount : m_game.m_config.m_normalmount);
	if (!spell)
		return false;
	bool result = CastSpell(spell, WoWGUID(), WoWGUID(), NULL, TARGET_FLAG_SELF);
	uint64 now = GetTickCount64();
	do {
		if (IsOnMount())
			break;
		Sleep(10);
	} while (GetTickCount64() - now < 1000);
	return result;
}
bool CPlayer::Dismount()
{
	uint32 aura = IsOnMount();
	if (!aura)
		return true;
	ByteBuffer packet;
	m_game.m_action.Reset(CActionState::_DISMOUNT);
	m_game.SendPacket(CMSG_CANCEL_MOUNT_AURA, packet);
	return m_game.m_action.Lock();
}

_ItemSpell *CPlayer::GetItemSpell(const WoWGUID &item)
{
	ItemProto *proto = m_itemmanager.GetItemProto(item);
	if (!proto || proto->Spells[0].SpellTrigger < 0 || proto->Spells[0].SpellTrigger > MAX_SPELLTRIGGER_TYPE)
		return NULL;
	//_ItemSpell *spell = &proto->Spells[proto->Spells[0].SpellId];
	//if (spell->SpellId == 0 && proto->Spells[0].SpellTrigger == 0)
	{
		int i = 0;
		for (; i < MAX_ITEM_PROTO_SPELLS; i ++)
		{
			if (proto->Spells[i].SpellId && proto->Spells[i].SpellTrigger == ITEM_SPELLTRIGGER_ON_USE)
				return &proto->Spells[i];
		}
		i = 0;
		for (; i < MAX_ITEM_PROTO_SPELLS; i++)
		{
			if (proto->Spells[i].SpellId && proto->Spells[i].SpellId < DBStore::g_instance.m_SpellNameStore.GetNumRows())
			{
				const _SpellEntry& entry = DBStore::g_instance.m_spells[proto->Spells[i].SpellId];
				if (entry.Effect[0] == SPELL_EFFECT_LEARN_SPELL)
					return &proto->Spells[i];
			}
		}

	}
	//return spell->SpellId == 0 ? NULL : spell;
	return NULL;
}
uint32 CPlayer::UseItem(uint8 bag, uint8 slot, const WoWGUID &item, const WoWGUID &target, uint32 type, uint32 wait_ticks)
{
	ItemProto *proto = m_itemmanager.GetItemProto(item);
	_ItemSpell *spell = GetItemSpell(item);
	if (!spell || !spell->SpellId)
		return 0;
	uint32 ticks = GetWoWTickCount();
	map<uint32, uint32>::iterator last = m_itemCD.find(spell->SpellId);
	if (last != m_itemCD.end())
	{
		if (/*(last->second + (spell->SpellCooldown ? spell->SpellCooldown : spell->SpellCategoryCooldown))*/last->second > ticks)
		{
			m_game.Log(4, _T("Cant use the item while its in COOLDOWNs"));
			return 0;
		}
	}
	last = m_spellcatalogCD.find(spell->SpellCategory);
	if (last != m_spellcatalogCD.end() && last->second > ticks)
	{
		m_game.Log(4, _T("Cant use the item while its catalog in COOLDOWNs"));
		return 0;
	}
	//check if the item spell in history
	if (!m_spellMgr.IsCatalogCooldown(spell->SpellId))
	{
		m_game.Log(4, _T("Cant use the item while its spell catalog in COOLDOWNs"));
		return 0;
	}

	m_game.Log(3, _T("Using item:%s......"), proto->strName);
	int result = m_spellMgr.UseItem(bag, slot, item, spell->SpellId, target, type, wait_ticks);
	if (result != SPELL_FAILED_SUCCESS)
		return 0;
	ticks = GetWoWTickCount();
	//if (spell->SpellCooldown)
		m_itemCD[spell->SpellId] = ticks + (spell->SpellCooldown ? spell->SpellCooldown : spell->SpellCategoryCooldown);
	if (spell->SpellCategoryCooldown)//different with spell cooldown, catagory may have different cooldowns
									//and we can do this because when load game, catalog cooldown will be reset!
		m_spellcatalogCD[spell->SpellCategory] = ticks + spell->SpellCategoryCooldown;
	return spell->SpellId;
}
void CPlayer::OpenGameObject(LPCTSTR obj, BOOL wait)
{
	WoWGUID guid = m_game.m_object.GetGameObject(obj);
	if (guid.IsEmpty())
	{
		m_game.Log(2, _T("not found game object:%s"), obj);
		return;
	}
	OpenGameObject(guid, wait);
}
void CPlayer::OpenGameObject(const WoWGUID &obj, BOOL wait)
{
	uint32 entry = m_game.m_object.GetObjectEntryId(obj);
	if (!entry)
	{
		m_game.Log(2, _T("not get the GO entry id, open failed!"));
		return;
	}
	m_game.m_action.TakeSnapshot();
	GameObjectTemplate *gotemplate = m_game.m_object.GetGameObjectTemplate(entry, obj, true);
	if (!gotemplate)
	{
		m_game.Log(2, _T("not get the go template, open failed!"));
		m_game.m_action.RestoreSnapShot();
		return;
	}
	m_game.m_action.RestoreSnapShot();
	LockEntry const* lockInfo = NULL;
	uint32 lockId = gotemplate->GetLockId();
	if (lockId == 0 || !(lockInfo = DBStore::g_instance.m_LockStore.LookupEntry(lockId)))
	{
		m_game.Log(2, _T("not get GO lock info, direct use open packet!"));
		ByteBuffer packet(8);
		WritePackedGuid(packet, obj);
		m_game.SendPacket(CMSG_GAME_OBJ_USE, packet);
		m_game.SendPacket(CMSG_GAME_OBJ_REPORT_USE, packet);
		return;
	}
	SpellInfo* openSpell = m_spellMgr.FindLockSpell(lockInfo);
	if (openSpell)
	{
		CastSpell(openSpell, obj, WoWGUID(0), NULL, TARGET_FLAG_OBJECT, wait);
		ByteBuffer packet2(20);
		WritePackedGuid(packet2, obj);
		m_game.SendPacket(CMSG_GAME_OBJ_REPORT_USE, packet2);
		return;
	}
	else
	{
		WoWGUID key;
		uint8 bag, slot;
		for (int j = 0; j < MAX_LOCK_CASE; ++j)
		{
			switch (lockInfo->Type[j])
			{
				case LOCK_KEY_ITEM:
#ifdef ERA
					if (lockInfo->Index[j] && !(key = m_itemmanager.GetItemFromInventory(lockInfo->Index[j], bag, slot)).IsEmpty())
						break;
#else
					if (lockInfo->Index[j] && !(key = m_itemmanager.GetKey(lockInfo->Index[j], bag, slot)).IsEmpty())
						break;
#endif
			}
			if (!key.IsEmpty())
				break;
		}
		if (!key.IsEmpty())
			UseItem(bag, slot, key, obj, TARGET_FLAG_OBJECT, wait ? 5000 : 0);
		else
			m_game.Log(2, _T("cant open the lock, mostly not have the key"));
		return;
	}

}

bool CPlayer::CastBandage()
{
	//SpellInfo *spell = GetSpell(_T("急救"));
	//if (!spell)
	//	return false;
	//if (HasAura(_T("新近包扎")))
	if (HasAura(_T("Recently Bandaged")))
		return false;
	uint8 bag, slot;
	WoWGUID item = m_game.m_config.m_bandage.GetLength() ? 
								m_itemmanager.GetItemInfoFromInventory(m_game.m_config.m_bandage, bag, slot) :
								m_itemmanager.GetBandage(GetMaxHealth(), bag, slot);
	if (item.IsEmpty())
		return false;
	uint32 spell = UseItem(bag, slot, item, m_id, TARGET_FLAG_UNIT);
	if (!spell)
		return false;
	m_game.m_action.Reset(CActionState::_CAST, spell);
	m_game.m_action.Lock(8000);
	return true;
}
bool CPlayer::CastBandage(WoWGUID& bandage, uint8 bag, uint8 slot)
{
	if (HasAura(_T("Recently Bandaged")))
		return false;
	uint32 spell = UseItem(bag, slot, bandage, m_id, TARGET_FLAG_UNIT);
	if (!spell)
		return false;
	m_game.m_action.Reset(CActionState::_CAST, spell);
	m_game.m_action.Lock(8000);
	return true;
}

bool CPlayer::TakeRest(BOOL wait)
{
	if (IsDead() > 0)
		return false;
	if (m_movement.IsSwimming() && m_currentMirrorTimer <= START_PITCH_MIRROR_TIMER)
	{

	}

	uint8 klass = GetClass();
	bool nodrink = (klass == CLASS_WARRIOR || klass == CLASS_ROGUE || klass == CLASS_DEATH_KNIGHT);
	uint32 mana = nodrink ? 0 : Drink();
	uint32 food = 0;
	int health = GetHealthPercentage();
	m_game.Log(2, _T("Taking rest with health %d..."), health);
	uint32 level = GetLevel();
	if (health > (level > 6 ? 65 : 40) && !mana)
		return true;
	if (health > 50 && !mana && CastBandage())
		return true;
	if (!mana)
		m_game.WaitOutofCombat(10000);//2 mins
	if (IsInCombat())
		return false;

	m_movement.MoveToSafeFightGround(0, 30.f, 40.f, false, false, true);
	if (!m_movement.IsSwimming())
	{
		if (health < (level > 6 ? 55 : 30) && (!mana || m_game.m_config.m_strFood.GetLength() == 0 || _tcscmp(m_game.m_config.m_strFood, m_game.m_config.m_strWater) != 0))
		{
			//SpellInfo *spell = GetSpell(_T("进食"));
			//if (!spell && !mana)
			//	return false;
			uint8 bag, slot;
			WoWGUID item = m_game.m_config.m_strFood.GetLength() > 0 ? m_itemmanager.GetItemInfoFromInventory(m_game.m_config.m_strFood, bag, slot) : m_itemmanager.GetFood(true, GetLevel(), bag, slot);
			if (item.IsEmpty() || !(food = UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF)))
			{
				if (!mana && !wait)
					return false;
			}
			//food = spell->id;
		}
	}
	if (!wait)
		return true;
	uint32 start = GetWoWTickCount();
	if (food || mana)
	{
		do 
		{
			m_game.m_action.Reset(CActionState::_WAITAURA_REMOVE, food ? food : mana);
			if (m_game.m_action.Lock(100))
			{
				start = GetWoWTickCount();
				break;
			}
			if (m_game.IsGameEnd() || IsDead() || m_game.IsInCombat())//
				return false;
		} while ((food && GetHealthPercentage() < 100)
			|| (mana && GetManaPercentage() < 100));
	}
	uint8 bag, slot;
	WoWGUID bandage;
	bandage = m_game.m_config.m_bandage.GetLength() ?
		m_itemmanager.GetItemInfoFromInventory(m_game.m_config.m_bandage, bag, slot) :
		m_itemmanager.GetBandage(GetMaxHealth(), bag, slot);

	while (((health = GetHealthPercentage()) < (food ? 100 : 85))
		|| (!nodrink && GetManaPercentage() < (mana ? 100 : 85)))
	{
		if (m_game.IsGameEnd() || IsDead() || IsInCombat())
			return false;
		m_movement.MoveToSafeFightGround(0, 30.f, 40.f, false, false, true);
		if (health < 65 && !bandage.IsEmpty() && CastBandage(bandage, bag, slot))
			continue;
		if (!m_game.m_profession.BuildBandageOnce())
			Sleep(100);
		if (GetWoWTickCount() - start > 30000)//max thirty seconds
			break;
	}
	return true;
}
uint32 CPlayer::Drink()
{
	if (m_movement.IsSwimming())
		return 0;
	int mana = GetManaPercentage();
	if (mana > m_game.m_fight->m_startDrink)
		return 0;
	m_game.WaitOutofCombat();
	if (IsInCombat())
		return 0;
	//SpellInfo *spell = GetSpell(_T("饮水"));
	//if (!spell)
	//	return 0;
	uint8 bag, slot;
	WoWGUID item = m_game.m_config.m_strWater.GetLength() > 0 ? m_itemmanager.GetItemInfoFromInventory(m_game.m_config.m_strWater, bag, slot) : m_itemmanager.GetFood(false, GetLevel(), bag, slot);
	if (item.IsEmpty())
		return 0;
	return UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF);
}
/*
for those pick from dungen:
step 1,RepopRequest(health==1)
step 2,QueryCorpse(QueryCorpse response)
step 3,state change to _RELEASESPIRIT2 and waiting transfer to the outside map and data ready
step 4,run to dungen portal and ChangeArea
*/
bool CPlayer::PickCorpse()
{
	uint32 state = IsDead();
	if (state == 0)
		return true;
	m_corpseMgr.m_corpse.Reset();
	if (state == 1)
	{
		int repop = 0;
		while ((repop = m_corpseMgr.RepopRequest()) != 0)
		{
			if (repop != SMSG_FORCED_DEATH_UPDATE)
			{
				m_game.Log(2, _T("repop error:%d"), repop);
				return false;
			}
			m_game.Log(2, _T("Release Spirit: SMSG_FORCED_DEATH_UPDATE!"));
			Sleep(500);
		}
	}
	if (!m_corpseMgr.m_corpse.IsValid())
	{
		if (m_corpseMgr.CorpseQuery() != 0)
		{
			m_game.Log(2, _T("corpse info error"));
			return false;
		}
	}
	//Sleep(5000);
	if (m_corpseMgr.m_corpse.ghostMap == -1)
	{
		m_game.Log(2, _T("ghost map is not valid"));
		return false;
	}
	if (m_corpseMgr.m_corpse.ghostMap == m_corpseMgr.m_corpse.corpseMap)
	{
		RunTo(0, 0, -1, -1, m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z, 1.f, 25.f, true, true, true, NULL);
		if (m_player->GetDistance(m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z) > 30.f)
		{
			//m_game.Log(2, _T("run to corpse instance failed, using hack mode"));
			//RunTo(0, 0, -1, -1, m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z, 0.f, 0.f, true, true, true, NULL);
		}
		//m_movement.RunToSafeGround(m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z, 30.f, true);
		if (m_corpseMgr.m_corpse.guid.IsEmpty())
			m_corpseMgr.m_corpse.guid = m_game.m_object.GetCorpse(m_game.GetID());
	}
	else if (m_game.m_action.IsPending())//we are not at the ghost map, waiting to change area
	{
		//let server switch work fine
		//m_game.m_action.Reset(CActionState::_RELEASESPIRIT2);
		//changed to _RELEASESPIRIT2 on new world message

		if (!m_game.m_action.Lock(30000))
		{
			m_game.Log(2, _T("action state:%d, type:%x"), m_game.m_action.m_nState, m_game.m_action.m_type);
			return false;
		}
	}
	//if (!m_corpseMgr.m_corpse.guid.IsEmpty())
	if (m_corpseMgr.m_corpse.ghostMap == m_corpseMgr.m_corpse.corpseMap)
	{
		if (m_corpseMgr.m_corpseDelay)
		{
			uint32 current = GetWoWTickCount();
			m_game.Log(2, _T("Waiting for corpse reclaim delay!"));
			if (m_corpseMgr.m_corpseDelay > current)
				Sleep(m_corpseMgr.m_corpseDelay - current);
			m_corpseMgr.m_corpseDelay = 0;
		}
		m_movement.RunToSafeGround(m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z, 30.f, true);
		return m_corpseMgr.PickCorpse() == 0;
	}
	else//from instances?
	{
		float distance = 30;
		RunTo(0, 0, -1, -1, m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z, 1.f, 0.f, true, true, true, NULL);
		if (m_player->GetDistance(m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z) > 5.f)
		{
			//m_game.Log(2, _T("run to corpse instance failed, using hack mode"));
			//RunTo(0, 0, -1, -1, m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z, 0.f, 0.f, true, true, true, NULL);
		}
		//WorldPosition corpse_pos(m_corpseMgr.m_corpse.x, m_corpseMgr.m_corpse.y, m_corpseMgr.m_corpse.z);
		WorldPosition pos = m_player->GetPosition();
		uint32 id = 0;//m_game.m_object.GetAreaTrigger(pos);
		if (id == 0)
		{
			AreaTriggerEntry const*entry = m_game.m_object.GetClosestAreaTrigger(m_game.GetMapID(), pos, distance, &GetPosition(), true);
			if (entry)
			{
				RunTo(0, 0, -1, -1, entry->Pos.X, entry->Pos.Y, entry->Pos.Z - entry->BoxHeight / 2/*m_game.m_map.GetHeight(entry->Pos.X, entry->Pos.Y, entry->Pos.Z, entry->BoxHeight)*/, 1.f, 0.f, true, true, true, NULL);
				id = entry->ID;
			}
		}
		if (id != 0)
			return m_game.m_world.ChangeArea(id, TRUE) == 0;
		else
		{
			m_game.Log(2, _T("Cant find the area trigger while we wanna pass through the dungeon for resurrecting!"));
			return false;
		}
	}
}

void CPlayer::OnDeathStateUpdate(int health)
{
	//if (health == 1)
	//	m_corpseMgr.CorpseQuery(false);//move to onteleport
	m_movement.OnDeathStateUpdate(health);
	if (health == 0)
		m_currentMirrorTimer = m_maxMirrorTimer;
	else if (health > 1)	
	{
		//CorpseInfo &corpse = m_game.m_player.m_corpseMgr.m_corpse;
		//if (corpse.corpseMap == corpse.ghostMap && corpse.corpseMap != -1)//before this condition, we will receive corpse info reset msg(this condition helps nothing)
			m_game.m_action.Unlock(CActionState::_PICKUPCORPSE);
	}
}

void CPlayer::OnRecurrectRequest(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID player;
	uint32 realmId, pet, spellId;
	packet >> player >> realmId >> pet >> spellId;
	uint32 len = packet.ReadBits(11);
	bool UseTimer = packet.ReadBit();
	bool Sickness = packet.ReadBit();
	packet.ResetBits();
	string name;
	packet.read_string(name, len);

	Group &group = m_game.GetWorkingGroup();
	bool accept = false;
	m_game.Lock();
	if (group.IsInParty(player))
		accept = true;
	m_game.Unlock();
	ByteBuffer result;
	result << player;
	result << (uint32)(accept ? 0 : 1);
	m_game.SendPacket(CMSG_RESURRECT_RESPONSE, result, false);	
}
void CPlayer::OnTriggerCinematic(OpcodeServer cmd, ByteBuffer& packet)
{
	m_bJustCreated = true;
}
enum MirrorTimerType
{
	FATIGUE_TIMER = 0,
	BREATH_TIMER = 1,
	FIRE_TIMER = 2 // feign death
};
void CPlayer::OnStartMirrorTimer(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 TimerType, InitialValue, MaxValue, Scale, SpellID;
	packet >> TimerType >> InitialValue >> MaxValue >> Scale >> SpellID;
	bool Paused = packet.ReadBit();
	if (TimerType == BREATH_TIMER)
	{
		m_maxMirrorTimer = MaxValue;
		m_currentMirrorTimer = InitialValue;
	}
}
void CPlayer::OnStopMirrorTimer(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 TimerType;
	packet >> TimerType;
	m_currentMirrorTimer = m_maxMirrorTimer;
}
BOOL CPlayer::HasAura(LPCTSTR name)
{
	BOOL result = FALSE;
	m_game.Lock();
	for (int i = 0; i < m_player->_auraCount; i++)
	{
		if (!m_player->_auras[i].entry)
			continue;
		if (_tcscmp(m_player->_auras[i].entry->strDisplayName, name) == 0)
		{
			result = TRUE;
			break;
		}
	}
	m_game.Unlock();
	return result;
}
uint32 CPlayer::IsDead()
{
	uint32 health = GetHealth();
	if (health == 0)
		return 1;
	//if (health == 1 && HasAura(_T("鬼魂")))
	//	return 2;
	if (m_player->m_playerData.PlayerFlags & PLAYER_FLAGS_GHOST)
		return 2;
	return 0;
}
BOOL CPlayer::IsInParty(const WoWGUID &friendid)
{
	if (m_assistingNpc == friendid)
		return true;
	m_game.Lock();
	BOOL result = m_groupMgr.GetGroup().IsInParty(friendid);;
	m_game.Unlock();
	return result;
}
WoWGUID CPlayer::GetMember(LPCTSTR user)
{
	m_game.Lock();
	WoWGUID result = m_groupMgr.GetGroup().GetMember(user);
	m_game.Unlock();
	return result;
}

BOOL CPlayer::ReadMail()
{
	WoWGUID mail = m_game.m_object.GetGameObject(GAMEOBJECT_TYPE_MAILBOX);
	if (!mail)
		return FALSE;
	RunTo(mail, false, 3.f, false, false, !m_protectOther, false, false);

	return m_mailMgr.Start(mail) == 0;
}
void CPlayer::SendMail(Mail &email, BOOL wait)
{
	WoWGUID mail = m_game.m_object.GetGameObject(GAMEOBJECT_TYPE_MAILBOX);
	if (!mail)
		return;
	RunTo(mail, false, 3.f, false, false, !m_protectOther, false, false);
	m_mailMgr.Send(mail, email);
}

////////////////////////////////////////////////////////////////////
void CPlayer::SetDesiredSpec(uint32 spec)
{
	m_desiredSpec = spec;
	/*f (m_talentInfo.size() <= currentTalentIndex)
		return;
	int index = 0;
	for (list<TalentInfo>::iterator i = m_talentInfo.begin(); i != m_talentInfo.end(); i++, index++)
	{
		if (currentTalentIndex == index && i->specId == 0 && m_player && GetLevel() >= 10 && m_desiredSpec != 0)//not set spec, let's do this
		{
			uint8 Class = GetClass();
			for (uint32 i = 0; i < DBStore::g_instance.m_ChrSpecializationStore.GetNumRows(); ++i)
			{
				if (ChrSpecializationEntry const* chrSpec = DBStore::g_instance.m_ChrSpecializationStore.LookupEntry(i))
				{
					if (chrSpec->ClassID == Class && chrSpec->ID == m_desiredSpec)
					{
						ByteBuffer select;
						select << chrSpec->OrderIndex;
						//m_game.SendPacket(CMSG_SET_SPECIALIZATION, select, true);
						break;
					}
				}
			}
			break;
		}
	}*/
};
ByteBuffer& operator>>(ByteBuffer& data, PvPTalent& pvpTalent)
{
	data >> pvpTalent.PvPTalentID;
	data >> pvpTalent.Slot;
	return data;
}

ByteBuffer& operator<<(ByteBuffer& data, PvPTalent const& pvpTalent)
{
	data << uint16(pvpTalent.PvPTalentID);
	data << uint8(pvpTalent.Slot);
	return data;
}
void CPlayer::OnTalentData(OpcodeServer cmd, ByteBuffer &packet)
{
	//m_talentInfo.clear();

	memset(talents, 0, sizeof(talents));
	int index = 0;
	uint32 SpecCount;
	uint8 ActiveSpecGroup;
	packet >> UnspentTalentPoints >> ActiveSpecGroup >> SpecCount;

	for (uint32 i = 0; i < SpecCount; ++i)
	{
		TalentInfo info;
		uint8 TalentCount, glyphCount, SpecID;
#ifndef WLK
		uint32 PrimarySpecialization;
#endif
		uint32 talentIDCount, glyphIdCount;
		packet >> TalentCount >> talentIDCount;
		packet >> glyphCount >> glyphIdCount;
		
		packet >> SpecID;
#ifndef WLK
		packet >> PrimarySpecialization;
#endif

		for (uint32 j = 0; j < talentIDCount; ++j)
		{
			uint32 talent;
			uint8 rank;
			packet >> talent >> rank;
			//info.TalentIDs.push_back(talent);
			if (SpecID == 0 || SpecCount == 1 || SpecID == ActiveSpecGroup)
			{
				talents[index].id = talent;
				talents[index++].rank = rank;
				ASSERT(index <= talentSize);
			}
		}
		for (uint32 j = 0; j < glyphIdCount; ++j)
		{
			uint16 Glyph;
			packet >> Glyph;
			//info.PvPTalents.push_back(talent);
		}
		//m_talentInfo.push_back(info);
	}
	bool IsPetTalents = packet.ReadBit();
	packet.ResetBits();
	SetDesiredSpec(m_desiredSpec);//check if set spec possible
	
	LearnTalent();

}
void CPlayer::LearnTalent()
{
	if (UnspentTalentPoints)
	{
		for (list<TalentRank>::iterator i = m_game.m_fight->m_talents.begin(); i != m_game.m_fight->m_talents.end(); i++)
		{
			uint16 rank = 0xFFFF;
			int j = 0;
			for (; j < talentSize; j++)
			{
				if (talents[j].id == 0)
				{
					rank = 0;
					break;
				}
				if (talents[j].id == i->id)
				{
					if ((talents[j].rank + 1) < i->rank)
						rank = talents[j].rank + 1;
					break;
				}
			}
			if (rank != 0xFFFF)
			{
				ByteBuffer pp;
				pp << i->id;
				pp << rank;
				m_game.SendPacket(CMSG_LEARN_TALENT, pp);
				UnspentTalentPoints -= 1;
				
				if (talents[j].id == 0)
					talents[j].id = i->id;
				talents[j].rank = rank;
				return;
			}
		}
	}
}

void CPlayer::OnHealthUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	uint64 update;

	guid = ReadPackedGuid(packet);
	packet >> update;
	m_game.Lock();
	WoWObject *obj = m_game.m_object.Find(guid);
	if (obj)
		obj->ToUnit()->m_unitData.Health._value = update;
	m_game.Unlock();

}
uint32 CPlayer::Regenerate(Powers power, uint32 index)
{
	uint32 time = GetWoWTickCount();
	uint32 last = m_lastPowerUpdateTick[index];//for socket thread may change this value
	uint32 curValue = m_player->m_unitData.Power[index];
	if (time <= last)
		return curValue;
	time -= last;
	uint32 maxValue = m_player->m_unitData.MaxPower[index];
	if (!maxValue)
	{
		if (power == POWER_ENERGY)
			maxValue = 100;
		else
			return curValue;
	}

	/// @todo possible use of miscvalueb instead of amount
	//if (HasAuraTypeWithValue(SPELL_AURA_PREVENT_REGENERATE_POWER, power))
	//	return;

	// Skip regeneration for power type we cannot have

	float addvalue = 0.0f;

	// Powers now benefit from haste.
	switch (power)
	{
	case POWER_MANA:
	{
	}
		break;
	case POWER_RAGE:                                                // Regenerate rage
	{
		/*if (!IsInCombat() && !HasAuraType(SPELL_AURA_INTERRUPT_REGEN))
		{
			float RageDecreaseRate = sWorld->getRate(RATE_POWER_RAGE_LOSS);
			addvalue += -25 * RageDecreaseRate / meleeHaste;                // 2.5 rage by tick (= 2 seconds => 1.25 rage/sec)
		}*/
	}
		break;
	case POWER_FOCUS:
		//addvalue += (6.0f + CalculatePct(6.0f, rangedHaste))/* * sWorld->getRate(RATE_POWER_FOCUS)*/;
		break;
	case POWER_ENERGY:                                              // Regenerate energy (rogue)
		addvalue += ((0.02f * time)/* + CalculatePct(0.01f, meleeHaste)*/);
		break;
	case POWER_RUNIC_POWER:
	{
		/*if (!IsInCombat() && !HasAuraType(SPELL_AURA_INTERRUPT_REGEN))
		{
			float RunicPowerDecreaseRate = sWorld->getRate(RATE_POWER_RUNICPOWER_LOSS);
			addvalue += -30 * RunicPowerDecreaseRate;         // 3 RunicPower by tick
		}*/
	}
		break;
	case POWER_HOLY_POWER:                                          // Regenerate holy power
	{
		//if (!IsInCombat())
		//	addvalue += -1.0f;      // remove 1 every 10 sec, first one removed 20s after leaving combat
	}
		break;
	case POWER_RUNES:
		break;
	case POWER_HEALTH:
		return 0.f;
	default:
		break;
	}
	curValue += addvalue;
	if (curValue > maxValue)
		return maxValue;
	return curValue;
}

void CPlayer::OnPowerUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	uint8 power;
	uint32 count,update;

	guid = ReadPackedGuid(packet);
	if (guid != m_id || !m_player)
		return;
	uint8 klass = GetClass();
	packet >> count;
	for (uint32 i = 0; i < count; i++)
	{
		packet >> update >> power;
		if (power >= MAX_POWERS)
		{
			m_game.Log(2, _T("Power Update error: bigger than max power(%d)!"), power);
			return;
		}
		uint32 index = DBStore::g_instance.m_PowersByClass[klass][power];
		if (index == MAX_POWERS)
			continue;

		assert(index < 6);
		m_player->m_unitData.Power[index] = update;
		m_lastPowerUpdateTick[index] = GetWoWTickCount();
		if (power == m_player->GetPowerType())
			m_game.PrintGameResult(IGameTunnel::RESULT_MANA, update);
	}
}
void CPlayer::OnPowerRemaining(SpellPowerData const&cost)
{
	if (cost.Type >= MAX_POWERS)
	{
		m_game.Log(2, _T("Power Update error: bigger than max power(%d)!"), cost.Type);
		return;
	}
	if (cost.Type == POWER_RUNES)//not update here
		return;
	uint32 index = DBStore::g_instance.m_PowersByClass[GetClass()][cost.Type];
	if (index == MAX_POWERS)
		return;
	assert(index < 6);
	/*int left = Regenerate((Powers)cost.type, index) - cost.cost;
	if (left < 0)
		left = 0;*/
	m_game.Log(4, _T("Player power left:%d"), cost.Cost);
	m_player->m_unitData.Power[index] = cost.Cost;
	m_lastPowerUpdateTick[index] = GetWoWTickCount();
	if (cost.Type == m_player->GetPowerType())
		m_game.PrintGameResult(IGameTunnel::RESULT_MANA, cost.Cost);
}
void CPlayer::OnRuneCost(uint8 state, uint8* runeCooldown)
{
	m_runes.runeState = state;
	for (uint32 i = 0; i < MAX_RUNES; i++)
	{
		if (runeCooldown[i] == 0xFF)
			m_runes.runes[i].Cooldown = -1;
		else
		{
			m_runes.runes[i].Cooldown = GetWoWTickCount() + (RUNE_COOLDOWN - runeCooldown[i]);
		}
	}

}

void CPlayer::OnResyncRunes(OpcodeServer cmd, ByteBuffer &packet)
{
	uint8 start, count;
	uint32 size;
	packet >> start >> count >> size;
	for (uint32 i = 0; i < size; ++i)
	{
		uint8 type, cooldown;
		packet >> type >> cooldown;
		m_runes.runes[i].CurrentRune = (RuneType)type;
		if (cooldown == 0xFF)
			m_runes.runes[i].Cooldown = -1;
		else
			m_runes.runes[i].Cooldown = GetWoWTickCount() + (RUNE_COOLDOWN - cooldown);
	}
}
void CPlayer::OnSpeedChange(OpcodeServer cmd, uint32 index, float newspeed)
{
	m_movement.OnAckMessage(cmd, index, newspeed);
}

void CPlayer::OnDismount(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	if (guid == m_id)
	{
		m_movement.OnDismount();
		m_game.m_action.Unlock(CActionState::_DISMOUNT);
	}
}

void CPlayer::OnClientControlUpdate(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	uint8 allowmove;//0 cant move, 1 allow move
	allowmove = packet.ReadBit();
	packet.ResetBits();
	if (m_id == guid && m_player)//m_player means the client is start
	{
		m_movement.OnClientControlUpdate(allowmove);
	}
}

void CPlayer::OnKnockBack(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	if (guid == m_id)
		m_movement.OnKnockBack(cmd, packet);
}
struct Message
{
	Message() {};
	Message(unsigned char type, LPCSTR channel, LPCSTR source, LPCSTR message)
	{
		this->type = type;
		this->channel = channel;
		this->source = source;
		this->message = message;
	};
	unsigned char type;
	std::string channel;
	std::string source;
	std::string message;
	std::string addon_prefix;
	float time;
	uint32 achivement;
	LPTSTR ToString();
};

void CPlayer::OnMsgChat(OpcodeServer cmd, ByteBuffer &packet)
{
	Message message;
	unsigned short chatTag;
	uint32 lang;
	WoWGUID source_guid, group_guid, listener_guid, guild_guid, WowAccountGUID;
	uint32 msglen,channel_len;
	uint32 target_realmId, sender_realmId;
	uint32 sender_name_len = 0, listener_name_len = 0, prefix_len = 0;
	std::string listener_name, sender_name;

	packet >> message.type >> lang;
	source_guid = ReadPackedGuid(packet);
	guild_guid = ReadPackedGuid(packet);
	WowAccountGUID = ReadPackedGuid(packet);
	listener_guid = ReadPackedGuid(packet);
	packet >> target_realmId >> sender_realmId;//TargetVirtualAddress, SenderVirtualAddress
    //group_guid = ReadPackedGuid(packet);
	packet >> message.achivement;
	packet >> message.time;
	uint32 SpellID;
	packet >> SpellID;

    sender_name_len = packet.ReadBits(11);
    listener_name_len = packet.ReadBits(11);
    prefix_len = packet.ReadBits(5);
    channel_len = packet.ReadBits(7);
    msglen = packet.ReadBits(12);
    chatTag = packet.ReadBits(15);

    bool Bit5304 = packet.ReadBit();//HideChatLog
    bool Bit5305 = packet.ReadBit();//FakeSenderName
	bool Unused_801 = packet.ReadBit();
	bool HasChannelGUID = packet.ReadBit();
	packet.ResetBits();

	packet.read_string(sender_name, sender_name_len);
    packet.read_string(listener_name, listener_name_len);
	packet.read_string(message.addon_prefix, prefix_len);
	packet.read_string(message.channel, channel_len);

	packet.read_string(message.message, msglen);
	if (Unused_801)
	{
		uint32 Unused;
		packet >> Unused;
	}

	if (m_game.m_pClient)
	{
#ifdef UNICODE
		TCHAR display[0x500] = {0};
		assert(MultiByteToWideChar(CP_UTF8, 0, message.message.c_str(), -1, display, sizeof(display)) != 0);
		m_game.m_pClient->OnMessage(&m_game, message.type, source_guid, display);
#else
		m_game.m_pClient->OnMessage(&m_game, message.type, source_guid, message.message.c_str());
#endif
	}
}

void CPlayer::Whisper(const WoWGUID &player, LPCTSTR msg)
{
	LPCTSTR name = m_game.m_object.GetPlayerName(player, true);
	LPCTSTR server = m_game.m_object.GetRealmName(player, true);
	if (name == NULL || name[0] == 0 || server == NULL || server[0] == 0)
		return;
	LPTSTR to = new TCHAR[_tcslen(name) + _tcslen(server) + 2];
	_stprintf(to, _T("%s-%s"), name, server);

	ByteBuffer packet;
	packet << (uint32)7;
	

#ifdef UNICODE
	uint32 tolen = WideCharToMultiByte(CP_UTF8, 0, to, -1, NULL, 0, NULL, NULL );  
	char *todata = new char[tolen];
	WideCharToMultiByte(CP_UTF8, 0, to, -1, todata, tolen, NULL, NULL );  
	uint32 len = WideCharToMultiByte(CP_UTF8, 0, msg, -1, NULL, 0, NULL, NULL);  
	char *data = new char[len];
	WideCharToMultiByte(CP_UTF8, 0, msg, -1, data, len, NULL, NULL );  	

	packet.WriteBits(tolen - 1, 9);
	packet.WriteBits(len - 1, 8);
	packet.FlushBits();

	if (tolen)
	{
		packet.append(todata, tolen - 1);
		delete [] todata;
	}
	packet.append(data, len -1 );
	delete [] data;
	delete [] to;
#else

	packet.WriteBits(_tcslen(to), 9);
	packet.WriteBits(_tcslen(msg), 9);
	packet.FlushBits();

	packet.append(to, _tcslen(to));
	packet.append(msg, _tcslen(msg));
#endif
	m_game.SendPacket(CMSG_CHAT_MESSAGE_WHISPER, packet, false);
}
void CPlayer::ChatMessageParty(LPCTSTR msg)
{
	ByteBuffer packet;
	packet << (uint32)7;

#ifdef UNICODE
	uint32 len = WideCharToMultiByte(CP_UTF8, 0, msg, -1, NULL, 0, NULL, NULL);  
	char *data = new char[len];
	WideCharToMultiByte(CP_UTF8, 0, msg, -1, data, len, NULL, NULL );  

	packet.WriteBits(len - 1, 8);
	packet.FlushBits();
	packet.append(data, len -1 );
	delete data; 
#else
	uint32 len = _tcslen(msg);
	packet.WriteBits(len, 9);
	packet.FlushBits();
	packet.append(msg, len);
#endif
	m_game.SendPacket(CMSG_CHAT_MESSAGE_PARTY, packet, false);
}
