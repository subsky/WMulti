#pragma once

#include "Object.h"
#include "ItemManager.h"
#include "Spell.h"
#include "Group.h"
#include "Mail.h"
#include "Movement.h"
#include "Packets/LootMgr.h"
#include "Packets/SpellMgr.h"
#include "Packets/Combat.h"
#include "Packets/MailMgr.h"
#include "Packets/GroupMgr.h"
#include "Packets/Corpse.h"
#include "Packets/Trade.h"
#include "DataStores/DBStore.h"
#include "IGamePlay.h"
#include <string>

using namespace std;
struct UnitSpellAvoid
{
	bool aura;
	std::string spell;
	float radius;
	UnitSpellAvoid(bool a, LPCSTR s, float r) : aura(a), spell(s), radius(r)
	{

	};
};
struct LineAvoid
{
	WoWPoint start;
	WoWPoint end;
	float width;
	LineAvoid(WoWPoint &p1, WoWPoint &p2, float w) : start(p1), end(p2), width(w)
	{
	};
};
struct PvPTalent
{
	uint16 PvPTalentID = 0;
	uint8 Slot = 0;
};

struct TalentInfo
{
	uint32 specId;
	std::vector<uint16> TalentIDs;
	std::vector<PvPTalent> PvPTalents;
};

struct TalentRank_
{
	uint32 id;
	uint32 rank;
};
enum PLAYER_ATTACK_RESULT
{
	ATTACK_RESULT_SUCCEED = 0,
	ATTACK_RESULT_EVADE = 1,
	ATTACK_RESULT_CANT_ATTACK = 2,
	ATTACK_RESULT_DANGEROUS = 3,
	ATTACK_RESULT_PATH_ERROR = 4,
	ATTACK_RESULT_FAILED_OTHER = 5,
	ATTACK_RESULT_FARAWAY_FROM_ASSISTING = 6,
};

#define CAN_DIVE_MIRROR_TIMER       40000
#define START_PITCH_MIRROR_TIMER    15000
//should bigger than/equal CAN_DIVE_MIRROR_TIMER
#define DEFAULT_MIRROR_TIMER        60000

class CGame;
class CPlayer : public IMessageHandler
{
public:
	CPlayer(CGame &game);
	virtual ~CPlayer(void);
	void RegisterMessageHandler(CGame &game);

	BOOL IsMelee();
	
	BOOL AttackingMeIsDangerous(uint32 *enemyHealth = NULL, uint32 *mine = NULL);

	WoWGUID RunTo(const WoWGUID &unit, bool fixZ, float distance, bool fight_mode, bool pull_mode, bool direct, bool check_timeout, bool check_danger);
	WoWGUID RunTo(list<uint32> *lids, list<LPCTSTR> *monsters, int nMinLevel, int nMaxLevel, float x, float y, float z, float speed, float distance, bool corpse, bool direct_to_pos, bool check_timeout, RunningCallback *callback);
	int Attack(const WoWGUID &unit, bool forceKill, float distance = 3, IGamePlay::StopAttack stop = NULL);
	int Heal(const WoWGUID &unit, IGamePlay::StopAttack stop);
	int CastSpell(const SpellInfo *spell, const WoWGUID &target, const WoWGUID &item, const WoWPoint *pos, uint32 type = TARGET_FLAG_UNIT, BOOL wait = TRUE);
	void SetFace(float x, float y, float o = 0);
	void SetFaceToTarget(const WoWGUID &target);
	WoWGUID GetTarget()
	{
		return m_player->GetTarget();
	}

	void UpdateTransportPos(WorldPosition &pos)
	{
		m_movement.UpdateTransportPos(pos);
	};
	void UpdateTransportPosition(WorldPosition &pos);
	void ChangeTransport(const WoWGUID &transport, uint8 seat, WorldPosition &pos, uint32 mtime, uint32 transTime);
	void MarkPlayerReady(bool initial);
	void FallLand(uint32 current = 0);

	WoWGUID & GetID() {return m_id;};	

	//0 success
	//1 full
	//2 unknown
	int Loot(const WoWGUID &target, int gameobject);

	bool CastBandage();
	bool CastBandage(WoWGUID& bandage, uint8 bag, uint8 slot);
	bool TakeRest(BOOL wait);
	uint32 Drink();

	bool CanRide(bool fly);
	uint32 IsOnMount();
	bool GetOnMount(BOOL fly);
	bool Dismount();
	_ItemSpell *GetItemSpell(const WoWGUID &item);
	uint32 UseItem(uint8 bag, uint8 slot, const WoWGUID &item, const WoWGUID &target, uint32 type = TARGET_FLAG_UNIT, uint32 wait_ticks = 0);
	void OpenGameObject(LPCTSTR obj, BOOL wait);
	void OpenGameObject(const WoWGUID &obj, BOOL wait);

	bool PickCorpse();

	void Whisper(const WoWGUID &player, LPCTSTR msg);
	void ChatMessageParty(LPCTSTR msg);

	uint32 GetCoinage()
	{
		return m_player->m_activePlayerData.Coinage;
	};


	void OnTalentData(OpcodeServer cmd, ByteBuffer &packet);
	void OnHealthUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnPowerUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnPowerRemaining(SpellPowerData const&cost);
	uint32 Regenerate(Powers power, uint32 index);
	void OnRuneCost(uint8 state, uint8* runeCooldown);
	void OnResyncRunes(OpcodeServer cmd, ByteBuffer &packet);
	void OnSpeedChange(OpcodeServer cmd, uint32 index, float newspeed);
	void OnDismount(OpcodeServer cmd, ByteBuffer &packet);

	void OnClientControlUpdate(OpcodeServer cmd, ByteBuffer& packet);
	void OnRecurrectRequest(OpcodeServer cmd, ByteBuffer& packet);

	void OnKnockBack(OpcodeServer cmd, ByteBuffer &packet);
	void OnMsgChat(OpcodeServer cmd, ByteBuffer &packet);

	void OnDeathStateUpdate(int health);

	void OnTriggerCinematic(OpcodeServer cmd, ByteBuffer& packet);
	void OnStartMirrorTimer(OpcodeServer cmd, ByteBuffer& packet);
	void OnStopMirrorTimer(OpcodeServer cmd, ByteBuffer& packet);

	uint32 GetAmmoId()
	{
		return m_player->m_activePlayerData.AmmoID;
	}

	uint32 GetCurrentSpec() 
	{
		return m_player->m_playerData.CurrentSpecID;
	};
	bool IsInCombat()  const 
	{
		return m_player->IsInCombat();
	}
	bool IsStunned() const 
	{
		uint32 flag = m_player->GetUnitFlag();
		return  flag & UNIT_FLAG_STUNNED || flag & UNIT_FLAG_CONFUSED;
	};
	uint32 GetHealth() { return m_player->GetHealth(); };
	uint32 GetMaxHealth() { return m_player->GetMaxHealth(); };
	uint32 GetPower() const
	{
		return m_player->GetPower();
	}
	uint32 GetMaxPower() const
	{
		return m_player->GetMaxPower();
	}

	uint32 GetPowerIndex(uint32 type) const
	{
		uint8 klass = GetClass();
		if (type >= MAX_POWERS)
			return 0;
		return DBStore::g_instance.m_PowersByClass[klass][type];
	}
	RuneType GetCurrentRune(uint8 index) const 
	{ 
		return m_runes.runes[index].CurrentRune; 
	}
	
	bool IsPlayerSecure() { return m_player != NULL;};
	uint32 GetLevel() const {return m_player->GetLevel();};
	uint8 GetClass() const {return m_player->GetClass();};
	uint8 GetRace() const {return m_player->GetRace();};
	SpellInfo *GetSpell(LPCTSTR spell);

	inline uint32 GetHealthPercentage()
	{
		uint32 max = GetMaxHealth();
		if (max == 0)
			return 0;
		return GetHealth() * 100 / max;
	};
	inline uint32 GetManaPercentage()
	{
		uint32 max = GetMaxPower();
		if (max == 0)
			return 0;
		return GetPower() * 100 / max;
	};

	void Reset(bool changingarea);
	void Update(const WoWGUID &id, LPCTSTR name)
	{
		m_id = id;
		m_strName = name;
	};
    inline const WorldPosition &GetPosition(void) {return m_player->GetPosition();};
    inline void SetPosition(float x, float y, float z, float o) {m_player-> SetPosition(x, y, z, o);};
	float GetDistance2d(float x, float y)
	{
		return m_player->GetDistance2d(x, y);
	};
	float GetTrueDistance2d(float x, float y)
	{
		return m_player->GetTrueDistance2d(x, y);
	};
	float GetDistance2d(const WoWGUID &object, bool playersize, bool objectsize);
	float GetDistance(const WoWGUID &object);

	static _SpellEntry *GetSpellEntry(uint32 id)
	{
		return SpellMgr::GetSpellEntry(id);
	};
	BOOL HasAura(LPCTSTR name);
	uint32 IsDead();

	BOOL IsFalling()
	{
		return m_movement.m_mi.flags & MOVEMENTFLAG_FALLING;
	};
	
	BOOL IsInParty(const WoWGUID &friendid);
	WoWGUID GetMember(LPCTSTR user);
	BOOL ReadMail();
	void SendMail(Mail &mail, BOOL wait = FALSE);//used for dupe only
	
	void SetDesiredSpec(uint32 spec);

	void AddInterruptSpell(LPCSTR spell)
	{
		m_interruptSpells[string(spell)] = strlen(spell);
	};
	void ResetInterruptSpells()
	{
		m_interruptSpells.clear();
	};
	void AddDispelSpell(LPCSTR spell)
	{
		m_dispelSpells[string(spell)] = strlen(spell);
	};
	void ResetDispelSpells()
	{
		m_dispelSpells.clear();
	};	
	void AddAvoidGroundEffect(LPCSTR spell)
	{
		m_avoidGroundEffect[string(spell)] = strlen(spell);
	};
	void ResetAvoidGroundEffect()
	{
		m_avoidGroundEffect.clear();
	};
	void AddAvoidLine(WoWPoint &p1, WoWPoint &p2, float width)
	{
		m_avoidLines.push_back(LineAvoid(p1, p2, width));
	}
	void ResetAvoidLine()
	{
		m_avoidLines.clear();
	}
	void AddAvoidCastingSpell(LPCSTR spell)
	{
		m_avoidCastingSpell[string(spell)] = strlen(spell);
	};
	void ResetAvoidCastingSpell()
	{
		m_avoidCastingSpell.clear();
	};
	void AddAvoidUnit(uint32 entry, LPCSTR spell, bool aura, float radius);
	void ResetAvoidUnit();
	void AddNoThreatMonster(LPCSTR name)
	{
		m_noThreatMonsters.push_back(string(name));
	};
	void ResetNoThreatMonster()
	{
		m_noThreatMonsters.clear();
	};
	bool IsNoThreatMonster(const WoWGUID &monster);

	void SetFightMode(bool strength, bool protectOther, bool autoLoot)
	{
		m_strength = strength;
		m_protectOther = protectOther;
		m_autoLoot = autoLoot;
	}
	void SetMonsterExclusive(MonsterExcludeCallback *exclues)
	{
		m_excludesCallback = exclues;
	}

	bool IsInterruptSpell(uint32 spell)
	{
		const _SpellEntry *entry = &DBStore::g_instance.m_spells[spell];
		if (entry->spell_entry == NULL)
			return false;
		for (map<string, uint32>::iterator i = m_interruptSpells.begin(); i != m_interruptSpells.end(); i ++)
		{
			if (strncmp(entry->strSpellName, i->first.c_str(), i->second) == 0)
				return true;
		}

		return false;
	};
	bool IsAvoidCastingSpell(uint32 spell)
	{
		const _SpellEntry *entry = &DBStore::g_instance.m_spells[spell];
		if (entry->spell_entry == NULL)
			return false;
		for (map<string, uint32>::iterator i = m_avoidCastingSpell.begin(); i != m_avoidCastingSpell.end(); i ++)
		{
			if (strncmp(entry->strSpellName, i->first.c_str(), i->second) == 0)
				return true;
		}
		return false;
	};
	bool IsInAvoidLines(float x, float y, float z);
	bool IsInAvoidSpellArea(const WoWGUID &unit, uint32 spell);
	bool IsInUnitRadius(const WoWGUID &unit, uint32 spell);
	bool IsOnAvoidGroundEffect(const WoWGUID &at);
	bool IsUnitAtAvoidState(const WoWGUID &unit, uint32 entry, list<string> &auras);
	bool FindNewGround(float &x, float &y, float &z, float max_radius, float targetx, float targety, float targetz, float targeto, float spellRadius, float spellAngle, float minToBoss, float &search_radius);
	bool GetNewDestination(float &x, float &y, float &z, const WoWGUID &unit);

	void UpdatePlayer(Player *p);

	float GetCollisionHeight() const { return m_collisionHeight; }
	void SetCollisionHeight(float v) { m_collisionHeight = v; }

	bool IsFarawayFromAssist()
	{
		return !m_assistingNpc.IsEmpty() && GetDistance2d(m_assistingNpc, true, true) > 40.f;
	}

	float GetNoseLevel()
	{
		// Set the height of the player
		switch (m_player->GetRace())
		{
		case RACE_HUMAN:
			return m_player->GetGender() == GENDER_FEMALE ? 1.72f : 1.78f;
		case RACE_ORC:
			return m_player->GetGender() == GENDER_FEMALE ? 1.82f : 1.98f;
		case RACE_DWARF:
			return m_player->GetGender() == GENDER_FEMALE ? 1.27f : 1.4f;
		case RACE_NIGHTELF:
			return m_player->GetGender() == GENDER_FEMALE ? 1.84f : 2.13f;
		case RACE_UNDEAD_PLAYER:
			return m_player->GetGender() == GENDER_FEMALE ? 1.61f : 1.8f;
		case RACE_TAUREN:
			return m_player->GetGender() == GENDER_FEMALE ? 2.01f : 2.48f;
		case RACE_GNOME:
			return m_player->GetGender() == GENDER_FEMALE ? 1.04f : 1.06f;
		case RACE_TROLL:
			return m_player->GetGender() == GENDER_FEMALE ? 1.93f : 2.02f;
		case RACE_BLOODELF:
			return m_player->GetGender() == GENDER_FEMALE ? 1.83f : 1.93f;
		case RACE_DRAENEI:
			return m_player->GetGender() == GENDER_FEMALE ? 2.09f : 2.36f;
		}
	}

	void LearnTalent();

protected:

	CGame &m_game;
	CString m_strName;
	Player *m_player;
	WoWGUID m_id;
	bool m_strength;
	bool m_protectOther;
	bool m_autoLoot;
	MonsterExcludeCallback *m_excludesCallback;
	Runes m_runes;

	WoWGUID m_assistingNpc;


private:

	float m_collisionHeight;

	uint32 m_lastcastick;
	uint32 m_lastcastime;
	uint32 m_lastPowerUpdateTick[6];

	map<uint32, uint32> m_spellcatalogCD;
	map<uint32, uint32> m_itemCD;
	map<string, uint32> m_interruptSpells;
	map<string, uint32> m_dispelSpells;
	map<string, uint32> m_avoidGroundEffect;
	map<string, uint32> m_avoidCastingSpell;
	map<uint32, list<UnitSpellAvoid>> m_avoidUnit;
	list<string> m_noThreatMonsters;
	list<LineAvoid> m_avoidLines;
	list<const SpellEquippedItemsEntry *> m_canEquipItems;
	bool m_bDualWield;

	uint32 m_desiredSpec;
	//uint8 currentTalentIndex;
	//list<TalentInfo> m_talentInfo;
	uint32 UnspentTalentPoints;
	const static uint32 talentSize = 30;
	TalentRank_ talents[talentSize];


	uint32 m_currentMirrorTimer;
	uint32 m_maxMirrorTimer;

	bool m_bJustCreated;

	friend class CGame;
	friend class CObjectManager;
	friend class CStatUpdate;
	friend class CItemManager;
	friend class CMovement;
	friend class MailMgr;
	friend class SpellMgr;
	friend class GuildMgr;
	friend class QuestMgr;
	friend class MyQuestMgr;
	friend class World;
	friend class CProfessionMgr;

public:
	CItemManager m_itemmanager;
	CMovement m_movement;
	LootMgr m_lootMgr;
	SpellMgr m_spellMgr;
	Combat m_combat;
	MailMgr m_mailMgr;
	GroupMgr m_groupMgr;
	CorpseMgr m_corpseMgr;
	TradeMgr m_tradeMgr;
};
