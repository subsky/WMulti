#pragma once

#include <map>
#include <list>
#include <string>
#include "IGamePlay.h"
#include "Player.h"
#include "DataStores/DBStore.h"

using namespace std;

struct SpellCondition
{
	SpellCondition(LPCTSTR value, uint32 f1, uint32 f2) : strValue(value), flag(f1), flag2(f2)
	{
	};
	SpellCondition(LPCTSTR value, LPCTSTR extendedValue, uint32 f1, uint32 f2) : strValue(value), strExtendedValue(extendedValue), flag(f1), flag2(f2)
	{
	};
	CString strValue;//aura id or health percentage
	CString strExtendedValue;
	enum SC_FLAGS
	{
		SC_NOTEXIST         =  0x01,
		SC_ABSOLUTE         =  0x02,
		SC_BIGGER           =  0x04,
		SC_ATTACKING_SCORE  =  0x08
	};
	enum SC_FLAGS2
	{
		SC_PLAYER           =  0x01,
		SC_AURA             =  0x02,
		SC_HEALTH           =  0x04,
		SC_MANA             =  0x08,
		SC_POWER			=  0x10,
		SC_INVENTORY        =  0x20,
		SC_OBJECT           =  0x40,
		SC_UNIT             =  0x080,
		SC_COOLDOWN         =  0x100,
		SC_PET				=  0x200,
		SC_TIME			    =  0x400,
		SC_COUNT            =  0x800
	};
	uint32 flag;
	uint32 flag2;

	inline static TCHAR *Read(LPTSTR &strCondition)
	{
		TCHAR *p1 = strCondition;//TargetAura, PlayerAura, TargetHealth
		TCHAR comma = _T(':');
		if (p1[0] == _T('\''))
		{
			p1 ++;
			strCondition ++;
			comma = _T('\'');
		}
		while (*strCondition != comma && *strCondition != 0) strCondition ++;
		if (*strCondition == comma)
		{
			*strCondition = 0;
			strCondition ++;
			if (comma == _T('\'') && *strCondition == _T(':'))
				strCondition ++;
		}
		return p1;
	};

	static SpellCondition Parse(LPTSTR &strCondition)
	{
		TCHAR *p1 = Read(strCondition);//TargetAura, PlayerAura, TargetHealth
		TCHAR *p2 = Read(strCondition);//aura name or health value
		TCHAR *p3 = Read(strCondition);//extended values
		TCHAR *p4 = Read(strCondition);//flags
		uint32 flag2 = 0;
		if (_tcscmp(_T("Cooldown"), p1) == 0)
		{
			flag2 |= SpellCondition::SC_COOLDOWN;
			//return SpellCondition(p2, p3, p4 == NULL || p4[0] == 0 ? 0 : _tcstol(p4, NULL, 10), SC_COOLDOWN);
		}
		else if (_tcscmp(_T("InventoryItem"), p1) == 0)
		{
			flag2 |= SpellCondition::SC_INVENTORY;
		}
		else if (_tcscmp(_T("Object"), p1) == 0)
		{
			flag2 |= SpellCondition::SC_OBJECT;
		}
		else if (_tcscmp(_T("Unit"), p1) == 0)
		{
			flag2 |= SpellCondition::SC_UNIT;
		}
		else
		{
			if (_tcsncmp(_T("Player"), p1, 6) == 0)
			{
				p1 += 6;
				flag2 |= SpellCondition::SC_PLAYER;
			}
			else if (_tcsncmp(_T("Pet"), p1, 3) == 0)
			{
				p1 += 3;
				flag2 |= SpellCondition::SC_PET;
			}
			else if (_tcsncmp(_T("Target"), p1, 6) == 0)
				p1 += 6;
			if (_tcscmp(_T("Aura"), p1) == 0)
				flag2 |= SpellCondition::SC_AURA;
			else if (_tcscmp(_T("AuraTime"), p1) == 0)
				flag2 |= SpellCondition::SC_AURA | SpellCondition::SC_TIME;
			else if (_tcscmp(_T("Health"), p1) == 0)
				flag2 |= SpellCondition::SC_HEALTH;
			else if (_tcscmp(_T("Mana"), p1) == 0)
				flag2 |= SpellCondition::SC_MANA;
			else if (_tcscmp(_T("Power"), p1) == 0)
				flag2 |= SpellCondition::SC_POWER;
			else if (_tcscmp(_T("Count"), p1) == 0)
				flag2 |= SpellCondition::SC_COUNT;
		}
		return SpellCondition(p2, p3, p4 == NULL || p4[0] == 0 ? 0 : _tcstol(p4, NULL, 10), flag2);
	};
};

struct SpellDetail
{
	SpellDetail(SpellInfo *pSpell, uint32 sdflag, LPTSTR strCondition) : spell(pSpell), flag(sdflag)
	{
		while (strCondition && *strCondition)
			conditions.push_back(SpellCondition::Parse(strCondition));
	};
	SpellDetail(LPCTSTR lpszItem, uint32 sdflag, LPTSTR strCondition) : spell(NULL), item(lpszItem), flag(sdflag | SD_ITEM)
	{
		while (strCondition && *strCondition)
			conditions.push_back(SpellCondition::Parse(strCondition));
	};
	SpellDetail(SpellInfo *pSpell, uint32 sdflag, LPCTSTR value, uint32 f2, uint32 f) : spell(pSpell), flag(sdflag)
	{
		conditions.push_back(SpellCondition(value, f2, f));
	};
	SpellDetail(LPCTSTR lpszItem, uint32 sdflag, LPCTSTR value, uint32 f2, uint32 f) : spell(NULL), item(lpszItem), flag(sdflag | SD_ITEM)
	{
		conditions.push_back(SpellCondition(value, f2, f));
	};

	enum
	{
		SD_ITEM                  =  0x01,
		SD_INVENTORYITEM         =  0x02,
		SD_SPELLCHANTITEM        =  0x04,
		SD_ITEMCHANTITEM         =  0x08,
		SD_NOPOWER               =  0x10,
	};
	SpellInfo *spell;
	CString item;
	uint32 flag;

	list<SpellCondition> conditions;
};
struct SpellCatalog
{
	SpellCatalog(LPCTSTR strCatalog) : catalog(strCatalog) {};
	CString catalog;
	list<SpellDetail> spells;
};

struct LearningSkill
{
	LearningSkill() : spell(0), cost(0), entry(0) {}
	LearningSkill(uint32 s, uint32 c, _SpellEntry* e) : spell(s), cost(c), entry(e) {}
	uint32 spell;
	uint32 cost;
	_SpellEntry* entry;
};

struct TalentRank
{
	uint32 id;
	uint32 rank;
};

class CFight  
{
public:
	CFight() : m_range(1), m_NoConditionLevel(0), m_massivecount(4), m_fightRestTime(600), m_preCastTicks(50), m_globalCD(1500), m_startDrink(30), m_startEat(80), m_startHeal(80), m_massHealCount(3), m_massHealHealth(70), m_dangerHealth(25), m_lastNextMeleeSpell(0)
	{
		m_spells = m_spells1;
	};

	enum SpellType 
	{
		PREPARE = 0,
		AURA,
		STRENGTHEN,
		SINGLEOFFENSE,
		INSTANTHEAL,
		HEAL,
		MASSOFFENSE,
		DEFENSE,
		MASSHEAL,
		TAUNT,
		PREVENTFLEE,
		BOSS,
		END
	};
	struct OriginalSpellInfo
	{
		OriginalSpellInfo(SpellType type, LPCTSTR catalog, LPCTSTR spell, uint32 cooldown, uint32 sd_flags, LPTSTR conditions) :
			_type(type), _catalog(catalog), _spell(spell), _cooldown(cooldown), _sd_flags(sd_flags), _conditions(conditions)
		{};
		SpellType _type;
		CString _catalog, _spell, _conditions;
		uint32 _cooldown, _sd_flags;
	};
	virtual ~CFight() {};

	static LPCTSTR GetClassSpecName(uint8 klass, uint32 spec)
	{
		if (spec == TALENT_SPEC_MAGE_ARCANE)
			return _T("Mage-Arcane");
		if (spec == TALENT_SPEC_MAGE_FIRE)
			return _T("Mage-Fire");
		if (spec == TALENT_SPEC_MAGE_FROST)
			return _T("Mage-Frost");
		if (spec == TALENT_SPEC_PALADIN_HOLY)
			return _T("Paladin-Holy");
		if (spec == TALENT_SPEC_PALADIN_PROTECTION)
			return _T("Paladin-Protection");
		if (spec == TALENT_SPEC_PALADIN_RETRIBUTION)
			return _T("Paladin-Retribution");
		if (spec == TALENT_SPEC_WARRIOR_ARMS)
			return _T("Warrior-Arms");
		if (spec == TALENT_SPEC_WARRIOR_FURY)
			return _T("Warrior-Fury");
		if (spec == TALENT_SPEC_WARRIOR_PROTECTION)
			return _T("Warrior-Protection");
		if (spec == TALENT_SPEC_DRUID_BALANCE)
			return _T("Druid-Balance");
		if (spec == TALENT_SPEC_DRUID_CAT)
			return _T("Druid-Cat");
		if (spec == TALENT_SPEC_DRUID_BEAR)
			return _T("Druid-Bear");
		if (spec == TALENT_SPEC_DRUID_RESTORATION)
			return _T("Druid-Restoration");
		if (spec == TALENT_SPEC_DEATHKNIGHT_BLOOD)
			return _T("DeathKnight-Blood");
		if (spec == TALENT_SPEC_DEATHKNIGHT_FROST)
			return _T("DeathKnight-Frost");
		if (spec == TALENT_SPEC_DEATHKNIGHT_UNHOLY)
			return _T("DeathKnight-Unholy");
		if (spec == TALENT_SPEC_HUNTER_BEASTMASTER)
			return _T("Hunter-Beastmaster");
		if (spec == TALENT_SPEC_HUNTER_MARKSMAN)
			return _T("Hunter-Marksman");
		if (spec == TALENT_SPEC_HUNTER_SURVIVAL)
			return _T("Hunter-Survival");
		if (spec == TALENT_SPEC_PRIEST_DISCIPLINE)
			return _T("Priest-Discipline");
		if (spec == TALENT_SPEC_PRIEST_HOLY)
			return _T("Priest-Holy");
		if (spec == TALENT_SPEC_PRIEST_SHADOW)
			return _T("Priest-Shadow");
		if (spec == TALENT_SPEC_ROGUE_ASSASSINATION)
			return _T("Rogue-Assassination");
		if (spec == TALENT_SPEC_ROGUE_COMBAT)
			return _T("Rogue-Combat");
		if (spec == TALENT_SPEC_ROGUE_SUBTLETY)
			return _T("Rogue-Subtlety");
		if (spec == TALENT_SPEC_SHAMAN_ELEMENTAL)
			return _T("Shaman-Elemental");
		if (spec == TALENT_SPEC_SHAMAN_ENHANCEMENT)
			return _T("Shaman-Enhancement");
		if (spec == TALENT_SPEC_SHAMAN_RESTORATION)
			return _T("Shaman-Restoration");
		if (spec == TALENT_SPEC_WARLOCK_AFFLICTION)
			return _T("Warlock-Affliction");
		if (spec == TALENT_SPEC_WARLOCK_DEMONOLOGY)
			return _T("Warlock-Demonology");
		if (spec == TALENT_SPEC_WARLOCK_DESTRUCTION)
			return _T("Warlock-Destruction");
		if (spec == TALENT_SPEC_MONK_BREWMASTER)
			return _T("Monk-Brewmaster");
		if (spec == TALENT_SPEC_MONK_BATTLEDANCER)
			return _T("Monk-Battledancer");
		if (spec == TALENT_SPEC_MONK_MISTWEAVER)
			return _T("Monk-Mistweaver");
		//for those below level 10
		if (klass == CLASS_WARRIOR)
			return _T("Warrior");
		else if (klass == CLASS_PALADIN)
			return _T("Paladin");
		else if (klass == CLASS_HUNTER)
			return _T("Hunter");
		else if (klass == CLASS_ROGUE)
			return _T("Rogue");
		else if (klass == CLASS_PRIEST)
			return _T("Priest");
		else if (klass == CLASS_DEATH_KNIGHT)
			return _T("DeathKnight");
		else if (klass == CLASS_SHAMAN)
			return _T("Shaman");
		else if (klass == CLASS_MAGE)
			return _T("Mage");
		else if (klass == CLASS_WARLOCK)
			return _T("Warlock");
		else if (klass == CLASS_MONK)
			return _T("Monk");
		else if (klass == CLASS_DRUID)
			return _T("Druid");
		return _T("");
	};
	void LoadConfig(IGamePlay &game, uint8 klass, uint32 spec)
	{
		TCHAR buf[32000];
		LPCTSTR strClass = GetClassSpecName(klass, spec);

		CString skillLearnLevel;
		skillLearnLevel.Format(_T("%s-SkillLearnLevel"), strClass);
		int len = GetPrivateProfileSection(skillLearnLevel, buf, sizeof(buf), _T("conf\\fight.ini"));
		TCHAR* p1 = buf;
		while (p1 - buf < len && *p1)
		{
			TCHAR* p2 = p1;
			while (*p2 != _T(',') && *p2 != 0)
				p2++;
			if (*p2 == _T(','))
			{
				*p2 = 0;
				p2++;
			}
			uint32 level = _tcstol(p1, NULL, 10);
			if (level > 0)
				m_learnSkillLevel.push_back(level);
			p1 = p2;
		}
		skillLearnLevel.Format(_T("%s-WeaponSkill"), strClass);
		len = GetPrivateProfileSection(skillLearnLevel, buf, sizeof(buf), _T("conf\\fight.ini"));
		p1 = buf;
		while (p1 - buf < len && *p1)
		{
			TCHAR* p2 = p1;
			while (*p2 != _T(',') && *p2 != 0)
				p2++;
			if (*p2 == _T(','))
			{
				*p2 = 0;
				p2++;
			}
			m_weaponSkills.push_back(p1);
			p1 = p2;
		}
		CString sections[SpellType::END];
		sections[SpellType::PREPARE].Format(_T("%s-Prepare"), strClass);
		sections[SpellType::AURA].Format(_T("%s-Aura"), strClass);
		sections[SpellType::STRENGTHEN].Format(_T("%s-Strengthen"), strClass);
		sections[SpellType::SINGLEOFFENSE].Format(_T("%s-SingleOffense"), strClass);
		sections[SpellType::INSTANTHEAL].Format(_T("%s-InstantHeal"), strClass);
		sections[SpellType::HEAL].Format(_T("%s-Heal"), strClass);
		sections[SpellType::MASSOFFENSE].Format(_T("%s-MassOffense"), strClass);
		sections[SpellType::DEFENSE].Format(_T("%s-Defense"), strClass);
		sections[SpellType::MASSHEAL].Format(_T("%s-MassHeal"), strClass);
		sections[SpellType::TAUNT].Format(_T("%s-Taunt"), strClass);
		sections[SpellType::PREVENTFLEE].Format(_T("%s-PreventFlee"), strClass);
		sections[SpellType::BOSS].Format(_T("%s-Boss"), strClass);

		for (int i = SpellType::PREPARE; i < SpellType::END; i ++)
		{
			int len = GetPrivateProfileSection(sections[i], buf, sizeof(buf), _T("conf\\fight.ini"));
			TCHAR *p1 = buf;
			while(p1 - buf < len && *p1)
			{
				TCHAR *p2 = p1;
				while(*p2 != _T('=') && *p2 != 0) p2 ++;
				if (*p2 == _T('='))
				{
					*p2 = 0;
					p2++;
				}
				TCHAR *p3 = p1;//cooldown
				p1 = SpellCondition::Read(p3);
				//while (*p3 != _T(':') && *p3 != 0) p3 ++;
				/*if (*p3 == _T(':'))
				{
					*p3 = 0;
					p3 ++;
				}*/
				TCHAR *p4 = p3;//sd flags
				p3 = SpellCondition::Read(p4);
				/*while (*p4 != _T(':') && *p4 != 0) p4 ++;
				if (*p4 == _T(':'))
				{
					*p4 = 0;
					p4 ++;
				}*/

				TCHAR *p5 = p4;//TargetAura, PlayerAura, TargetHealth
				p4= SpellCondition::Read(p5);
				/*while (*p5 != _T(':') && *p5 != 0) p5 ++;
				if (*p5 == _T(':'))
				{
					*p5 = 0;
					p5 ++;
				}*/
				//keep the order, high priority at back
				m_toLoad.push_front(OriginalSpellInfo((SpellType)i, p2, p1, p3 == NULL || p3[0] == 0 ? -1 : _tcstol(p3, NULL, 10), (p4 == NULL || _tcslen(p4) == 0) ? 0 : _tcstol(p4, NULL, 10), p5));
				//AddSpell(game, (SpellType)i, p2, p1, p3 == NULL || p3[0] == 0 ? -1 : _tcstol(p3, NULL, 10), (p4 == NULL || _tcslen(p4) == 0) ? 0 : _tcstol(p4, NULL, 10), p5);

				p1 = p2;
				while (*p1 != 0) p1 ++;
				p1 ++;
			}
		}
		m_totalSpellsLoaded = m_toLoad;
		UpdateSpell(game, NULL);

		if (GetPrivateProfileString(strClass, _T("Range"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_range = _tcstol(buf, NULL, 10);	
		if (GetPrivateProfileString(strClass, _T("NoConditionLevel"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_NoConditionLevel = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("MassiveCount"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_massivecount = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("FightRestTime"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_fightRestTime = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("PreCastTicks"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_preCastTicks = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("GlobalCooldown"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_globalCD = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("StartDrinkMana"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_startDrink = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("StartEatFood"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_startEat = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("StartHeal"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_startHeal = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("DangerHealth"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_dangerHealth = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("MassHealCount"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_massHealCount = _tcstol(buf, NULL, 10);
		if (GetPrivateProfileString(strClass, _T("MassHealHealth"), NULL, buf, sizeof(buf), _T("conf\\fight.ini")))
			m_massHealHealth = _tcstol(buf, NULL, 10);

		//load item mod scale
		m_damageScale = 0;
		memset(m_itemModScale, 0, sizeof(m_itemModScale));
		CString itemScaleSection;
		itemScaleSection.Format(_T("%s-ItemMod"), strClass);
		len = GetPrivateProfileSection(itemScaleSection, buf, sizeof(buf), _T("conf\\fight.ini"));
		p1 = buf;
		while (p1 - buf < len && *p1)
		{
			TCHAR *p2 = p1;
			while (*p2 != _T('=') && *p2 != 0)
				p2++;
			if (*p2 == _T('='))
			{
				*p2 = 0;
				p2++;
			}
			if (_tcscmp(p1, _T("Damage")) == 0)
			{
				m_damageScale = _tcstol(p2, NULL, 10);
			}
			else
			{
				int mod = -1;
					if (_tcscmp(p1, _T("Agility")) == 0)
						mod = ITEM_MOD_AGILITY;
					else if (_tcscmp(p1, _T("Strength")) == 0)
						mod = ITEM_MOD_STRENGTH;
					else if (_tcscmp(p1, _T("Intellect")) == 0)
						mod = ITEM_MOD_INTELLECT;
					else if (_tcscmp(p1, _T("Spirit")) == 0)
						mod = ITEM_MOD_SPIRIT;
					else if (_tcscmp(p1, _T("Stamina")) == 0)
						mod = ITEM_MOD_STAMINA;
					else if (_tcscmp(p1, _T("Dodge")) == 0)
						mod = ITEM_MOD_DODGE_RATING;
					else if (_tcscmp(p1, _T("Parry")) == 0)
						mod = ITEM_MOD_PARRY_RATING;
					else if (_tcscmp(p1, _T("Critical")) == 0)
						mod = ITEM_MOD_CRIT_RATING;
					else if (_tcscmp(p1, _T("Haste")) == 0)
						mod = ITEM_MOD_HASTE_RATING;
					else if (_tcscmp(p1, _T("AttackPower")) == 0)
						mod = ITEM_MOD_ATTACK_POWER;
					else if (_tcscmp(p1, _T("SpellPower")) == 0)
						mod = ITEM_MOD_SPELL_POWER;
					else if (_tcscmp(p1, _T("Master")) == 0)
						mod = ITEM_MOD_MASTERY_RATING;
					else if (_tcscmp(p1, _T("Armor")) == 0)
						mod = ITEM_MOD_EXTRA_ARMOR;
				if (mod != -1)
					m_itemModScale[mod] = _tcstol(p2, NULL, 10);
			}

			p1 = p2;
			while (*p1 != 0) p1++;
			p1++;
		}
		CString talent;
		talent.Format(_T("%s-Talent"), strClass);

		len = GetPrivateProfileSection(talent, buf, sizeof(buf), _T("conf\\fight.ini"));
		p1 = buf;
		while (p1 - buf < len && *p1)
		{
			TCHAR* p2 = p1;
			while (*p2 != _T('=') && *p2 != 0)
				p2++;
			if (*p2 == _T('='))
			{
				*p2 = 0;
				p2++;
			}
			TalentRank talent;
			talent.id = _tstoi(p1);
			talent.rank = _tstoi(p2);
			m_talents.push_back(talent);

			p1 = p2;
			while (*p1 != 0) p1++;
			p1++;
		}
	};

	void OrderLearningSkill(list< LearningSkill> &learning)
	{
		for (std::list<OriginalSpellInfo>::reverse_iterator i = m_totalSpellsLoaded.rbegin(); i != m_totalSpellsLoaded.rend(); i++)
		{
			for (std::list< LearningSkill>::iterator j = learning.begin(); j != learning.end(); j++)
			{
				if (j->cost & 0x080000000)//already found
					continue;
				if (j->entry == NULL)
					j->entry = &DBStore::g_instance.m_spells[j->spell];
				if (i->_spell.Compare(j->entry->strDisplayName) == 0)
				{
					j->cost |= 0x080000000;
					learning.splice(learning.begin(), learning, j);
					break;
				}
			}
		}
	}
	LPCTSTR NextWeaponSkill(IGamePlay& game)
	{
		list<CString> m_weaponSkills;
		for (std::list<CString>::iterator i = m_weaponSkills.begin(); i != m_weaponSkills.end(); i++)
		{
			SpellInfo* spell = game.GetSpell(*i);
			if (!spell)
				return *i;
		}
		return NULL;
	}

	void UpdateSpell(IGamePlay& game, list<uint32> *toremove)
	{
		list<SpellCatalog>* _spells = m_spells1;
		if (m_spells == m_spells1)
			_spells = m_spells2;
		for (int i = 0; i < END; i++)
		{
			_spells[i] = m_spells[i];
			if (!toremove) continue;
			for (list<SpellCatalog>::iterator j = _spells[i].begin(); j != _spells[i].end(); j++)
			{
				if (j->spells.size() == 0) continue;
				for (list<SpellDetail>::iterator k = j->spells.begin(); k != j->spells.end(); )
				{
					list<uint32>::iterator l = toremove->begin();
					for (; l != toremove->end(); l++)
					{
						if (k->spell->id == *l)
						{
							k = j->spells.erase(k);
							break;
						}
					}
					if (l == toremove->end())
						k++;
				}
			}
		}

		for (list<OriginalSpellInfo>::iterator j = m_toLoad.begin(); j != m_toLoad.end();)
		{
			TCHAR* conditions = new TCHAR[j->_conditions.GetLength() + 1];
			_tcscpy(conditions, j->_conditions);
			if (AddSpell(_spells, game, j->_type, j->_catalog, j->_spell, j->_cooldown, j->_sd_flags, conditions))
				j = m_toLoad.erase(j);
			else
				j++;
			delete[] conditions;

		}
		m_spells = _spells;
	}

	BOOL IsConditionOk(IGamePlay &game, const WoWGUID &monsterId, SpellDetail *sd)
	{
		for (list<SpellCondition>::iterator i = sd->conditions.begin(); i != sd->conditions.end(); i ++)
		{
			if (i->strValue.GetLength() > 0)
			{
				if (i->flag2 & SpellCondition::SC_COOLDOWN)
				{
					SpellInfo *spell = game.GetSpell(i->strExtendedValue);
					if (!spell)
					{
						spell = sd->spell;
						uint32 cooldown = GetWoWTickCount();
						cooldown = spell->lastcast < cooldown ? cooldown - spell->lastcast : 0;
						if (i->flag & SpellCondition::SC_BIGGER ? cooldown < _tcstol(i->strValue, NULL, 10) : cooldown > _tcstol(i->strValue, NULL, 10))
							return FALSE;
					}
					else
					{
						/*uint32 cooldown = GetWoWTickCount() - spell->lastcast;
						cooldown = spell->cooldown > cooldown ? spell->cooldown - cooldown : 0;*/
						uint32 cooldown = GetWoWTickCount();
						cooldown = spell->lastcast > cooldown ? spell->lastcast - cooldown : 0;
						if (i->flag & SpellCondition::SC_BIGGER ? cooldown < _tcstol(i->strValue, NULL, 10) : cooldown > _tcstol(i->strValue, NULL, 10))
							return FALSE;
					}
				}
				else if (i->flag2 & SpellCondition::SC_INVENTORY)//eg:mage produce magic foods, water...
				{
					//uint8 bag, slot;
					if (game.GetItemCount(i->strValue) > (i->strExtendedValue.GetLength() == 0 ? 0 : _tcstol(i->strExtendedValue, NULL, 10)))//not found, so we produce it...
						return FALSE;
				}
				else if (i->flag2 & SpellCondition::SC_OBJECT)
				{
					WoWGUID object = game.GetObjectOwner(i->strValue, game.GetID());
					if (((i->flag & SpellCondition::SC_NOTEXIST) != 0) != (object.IsEmpty()))
						return FALSE;
				}
				else if (i->flag2 & SpellCondition::SC_UNIT)
				{
					WoWGUID unit = game.GetUnitOwner(i->strValue, game.GetID());
					if (((i->flag & SpellCondition::SC_NOTEXIST) != 0) != (unit.IsEmpty()))
						return FALSE;
				}
				else if (i->flag2 & SpellCondition::SC_AURA)
				{
					//list<Aura> auras;
					Aura auras[128];
					int count = game.GetAuras(i->flag2 & SpellCondition::SC_PLAYER ? game.GetID() : (i->flag2 & SpellCondition::SC_PET ? game.HasGuardianPet() : monsterId), auras, 128);
					int j = 0;
					for (; j < count; j ++)
					{
						if (!auras[j].has || !auras[j].id || !auras[j].entry)
							continue;
						if (auras[j].entry->EffectAura[0] == SPELL_AURA_PROC_TRIGGER_SPELL)
							continue;
						if (_tcscmp(auras[j].entry->strDisplayName, i->strValue) == 0)
							break;
					}
					if (i->strExtendedValue.GetLength() == 0)
					{
						if (((i->flag & SpellCondition::SC_NOTEXIST) != 0) != (j == count))
							return FALSE;
					}
					else
					{
						if (j == count)
							return FALSE;
						uint32 value = (i->flag2 & SpellCondition::SC_TIME) ? (auras[j].duration > GetWoWTickCount() ? auras[j].duration - GetWoWTickCount() : 0) : auras[j].charges;
						if (i->flag & SpellCondition::SC_BIGGER)
						{
							if (value <= _tcstol(i->strExtendedValue, NULL, 10))
								return FALSE;
						}
						else if (value >= _tcstol(i->strExtendedValue, NULL, 10))
							return FALSE;
					}
				}
				else
				{
					if (game.GetLevel() <= m_NoConditionLevel)
						return TRUE;
					WoWGUID target = monsterId;
					if (!(i->flag2 & (SpellCondition::SC_PLAYER | SpellCondition::SC_PET)) && monsterId == game.GetID())//monster is myselft, we need find the true target
						target = game.GetUnitTarget(monsterId);
					int value = 0;
					if (i->flag2 & SpellCondition::SC_HEALTH)
						value = (i->flag2 & SpellCondition::SC_PLAYER) ? (i->flag & (SpellCondition::SC_ABSOLUTE) ? game.GetHealth() : game.GetHealthPercentage()) :
										((i->flag2 & SpellCondition::SC_PET) ? (i->flag & (SpellCondition::SC_ABSOLUTE) ? game.GetUnitHealth(game.HasGuardianPet()) : game.GetUnitHealthPercentage(game.HasGuardianPet())) :
											(!target.IsEmpty()  ? (i->flag & (SpellCondition::SC_ABSOLUTE) ? game.GetUnitHealth(monsterId) : game.GetUnitHealthPercentage(monsterId)) : 0));
					else if (i->flag2 & SpellCondition::SC_MANA)
						value = (i->flag2 & SpellCondition::SC_PLAYER) ? (i->flag & (SpellCondition::SC_ABSOLUTE) ? game.GetMana() : game.GetManaPercentage()) :
							(i->flag & (SpellCondition::SC_ABSOLUTE) ? game.GetUnitMana(monsterId) : game.GetUnitManaPercentage(monsterId));
					else if (i->flag2 & SpellCondition::SC_POWER)
					{
						if (i->flag2 & SpellCondition::SC_PLAYER)
							value = game.GetPower();
					}
					else if (i->flag2 & SpellCondition::SC_COUNT)
					{
						if (!(i->flag2 & (SpellCondition::SC_PLAYER | SpellCondition::SC_PET)))
							value = game.GetAttackingMeCount();
					}
					if ((i->flag & SpellCondition::SC_ATTACKING_SCORE) && !(i->flag2 & (SpellCondition::SC_PLAYER | SpellCondition::SC_PET)))
					{
						if (i->flag2 & SpellCondition::SC_HEALTH)
						{
							uint32 uValue = 0;
							game.GetMonsterAttackMeCount(monsterId, &uValue);
							uint32 health = game.GetHealth();
							if (health == 0)
								value = 0;
							else
								value = uValue * 100 / health;
						}
						//else if (i->flag2 & SpellCondition::SC_MANA)
						//	value = value * 100 / game.GetMana();
					}
					if (i->flag & SpellCondition::SC_BIGGER ? value < _tcstol(i->strValue, NULL, 10) : value > _tcstol(i->strValue, NULL, 10))
						return FALSE;
				}
			}
		}
		return TRUE;
	}

	//0 succeed
	//1 condition error
	//2 we try to cast spell but failed
	virtual int Cast(IGamePlay &game, const WoWGUID &monsterId, uint32 tick, SpellDetail *sd, WoWPoint *pos)
	{
		//its from item?
		if (sd->flag & SpellDetail::SD_ITEM)//it's item
		{
			if (!IsConditionOk(game, monsterId, sd))
				return 1;
			uint8 bag = 0xFF;
			uint8 slot;
			WoWGUID itemid = sd->flag & SpellDetail::SD_INVENTORYITEM ? game.GetInventoryItem(sd->item, bag, slot) : game.GetEquipItem(sd->item, slot);
			if (!itemid)
			{
				game.Log(2, _T("Not found the item:%s"), sd->item);
				return 1;
			}
			_SpellEntry *sp = game.GetItemSpell(itemid);
			if (!sp)
			{
				game.Log(2, _T("Not found the item spell, check the item:%s pls!"), sd->item);
				return 1;
			}
			return game.UseItem(bag, slot, itemid, sp->FacingCasterFlags || sp->RangeIndex > 1 ? monsterId : WoWGUID(0, 0), 
					sp->FacingCasterFlags || sp->RangeIndex > 1 ? TARGET_FLAG_UNIT : TARGET_FLAG_SELF);
			//return game.UseEquipItem(itemid, slot, se == NULL || ) ? 0 : 2;
		}
		_SpellEntry *se = sd->spell->entry;
		bool cd = (sd->spell->lastcast < tick) && (!sd->spell->category || sd->spell->category->lastcast < tick);
		bool power = (sd->flag & SpellDetail::SD_NOPOWER) ||
			//(sd->spell->powerid == -1)/*not found the spell power entry, this means no power?*/ ||
			game.CheckSpellPower(sd->spell);
		if (cd && power)
		{
			if ((se->ImplicitTarget[0] == TARGET_DEST_DEST || se->ImplicitTarget[0] == TARGET_UNIT_DEST_AREA_ENEMY) && pos == NULL)
			{
				game.Log(2, _T("Spell need destination infomaition, but not input, using the player position"));
				WoWPoint wpos;
				if (monsterId.IsEmpty() || monsterId == game.GetID())
					game.GetPosition(&wpos.x, &wpos.y, &wpos.z);
				else
					game.GetUnitPosition(monsterId, wpos, NULL);
				pos = &wpos;
			}
			if ((se->Attributes1 & SPELL_ATTR1_CANT_TARGET_SELF) && se->ImplicitTarget[0] != TARGET_UNIT_CASTER && (monsterId == game.GetID() || monsterId.IsEmpty()))
				return 1;
			BOOL melee = (se->Attributes & (SPELL_ATTR0_ON_NEXT_SWING | SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE));
			if (melee && (tick - m_lastNextMeleeSpell) < 1000)
				return 1;
			//check auras
			if (!IsConditionOk(game, monsterId, sd))
				return 1;
			int result = 0;
			if (sd->spell->range == 0.f && (se->ImplicitTarget[0] == TARGET_UNIT_CASTER || se->ImplicitTarget[0] == TARGET_SRC_CASTER))
				result = game.CastSpell(sd->spell, WoWGUID(0, 0), !melee) ? 0 : 2;
			else
			{
				if (!monsterId.IsEmpty() && monsterId != game.GetID() && (sd->spell->range == 0.f || se->ImplicitTarget[0] == TARGET_UNIT_CASTER))//this spell can only cast to the player self
					return 1;
				if (se->ImplicitTarget[0] == TARGET_DEST_DEST || se->ImplicitTarget[0] == TARGET_UNIT_DEST_AREA_ENEMY)
					result = game.CastSpell(sd->spell, pos) ? 0 : 2;
				else
					result = game.CastSpell(sd->spell, (se->FacingCasterFlags || sd->spell->range > 0) && se->ImplicitTarget[0] != TARGET_UNIT_PET ? monsterId : WoWGUID(0, 0), !melee) ? 0 : 2;
			}
			if (result == 0)
			{
				if (melee)
					m_lastNextMeleeSpell = tick;
			}
			return result;
		}
		//else
		//	game.Log(2, _T("spell:%s check failed, %s!"), se->strSpellName, !cd ? _T("cooldown") : _T("not enough power"));
		return 1;
	};

	virtual BOOL Fight(IGamePlay &game, const WoWGUID &monsterId, float distance)
	{
		list<SpellCatalog> *_spells = m_spells;
		unsigned int tick = GetWoWTickCount();
		for (list<SpellCatalog>::iterator i = _spells[SINGLEOFFENSE].begin(); i != _spells[SINGLEOFFENSE].end(); i ++)
		{
			if (i->spells.size() == 0)
				continue;
			int result = 1;
			for (list<SpellDetail>::iterator j = i->spells.begin(); j != i->spells.end(); j ++)
			{
				if (distance != 0.f)//range check
				{
					if (j->spell->range == 0)//range is not ok
					{
						if (j->spell->entry->RadiusMax && j->spell->entry->RadiusMax < distance)
							continue;
					}
					else if(j->spell->range < distance)
						continue;
				}
				result = Cast(game, monsterId, tick, &(*j), NULL);
				if (result == 1)
					continue;
				else
					break;
			}
			if (result == 1)
				continue;
			return result == 0;
		}
		return FALSE;
	};
	virtual BOOL MassFight(IGamePlay &game, const WoWGUID &monsterId, list<float> &distances)
	{
		//game.Log(3, _T("Do mass fighting now!"));
		list<SpellCatalog>* _spells = m_spells;
		unsigned int tick = GetWoWTickCount();
		for (list<SpellCatalog>::iterator i = _spells[MASSOFFENSE].begin(); i != _spells[MASSOFFENSE].end(); i ++)
		{
			if (i->spells.size() == 0)
				continue;
			SpellDetail *sd = &(*i->spells.begin());
			float radius = 0;
			if (!sd->spell->entry->FacingCasterFlags && sd->spell->radius > 0)//we only check no target needed spells
			{
				uint32 count = 0;
				radius = sd->spell->radius;
				for (list<float>::iterator i = distances.begin(); i != distances.end(); i ++)
				{
					if (radius > *i)
						count ++;
				}
				if (distances.size() == 0 || count / distances.size() < 0.7f)
					continue;
				//sd->spell->entry->
			}
			if (Cast(game, monsterId, tick, sd, NULL) == 0)
				return TRUE;
		}
		return FALSE;
	};
	virtual BOOL Heal(IGamePlay &game, const WoWGUID &playerId)
	{
		list<SpellCatalog>* _spells = m_spells;
		unsigned int tick = GetWoWTickCount();
		for (list<SpellCatalog>::iterator i = _spells[HEAL].begin(); i != _spells[HEAL].end(); i ++)
		{
			if (i->spells.size() == 0)
				continue;
			int result = Cast(game, playerId, tick, &(*i->spells.begin()), NULL);
			if (result == 1)
				continue;
			return result == 0;
		}
		return FALSE;
	};

	//cast some NO-GLOBAL COOLDOWN spells and use items
	virtual BOOL Prepare(IGamePlay &game)
	{
		BOOL result = FALSE;
		list<SpellCatalog>* _spells = m_spells;
		unsigned int tick = GetWoWTickCount();
		for (list<SpellCatalog>::iterator i = _spells[PREPARE].begin(); i != _spells[PREPARE].end(); i ++)
		{
			if (i->spells.size() == 0)
				continue;
			int temp = Cast(game, WoWGUID(0, 0), tick, &(*i->spells.begin()), NULL);
			if (temp == 0)
				result = true;
		}
		return result;
	};
	virtual BOOL Defense(IGamePlay &game, const WoWGUID &playerId)
	{
		BOOL result = FALSE;
		unsigned int tick = GetWoWTickCount();
		list<SpellCatalog>* _spells = m_spells;
		for (list<SpellCatalog>::iterator i = _spells[DEFENSE].begin(); i != _spells[DEFENSE].end(); i++)
		{
			if (i->spells.size() == 0)
				continue;
			int temp = Cast(game, playerId, tick, &(*i->spells.begin()), NULL);
			if (temp == 0)
				result = true;
		}
		return result;
	};

	virtual BOOL Strengthen(IGamePlay &game, const WoWGUID & playerId)
	{
		BOOL result = FALSE;
		unsigned int tick = GetWoWTickCount();
		list<SpellCatalog>* _spells = m_spells;
		for (list<SpellCatalog>::iterator i = _spells[STRENGTHEN].begin(); i != _spells[STRENGTHEN].end(); i++)
		{
			if (i->spells.size() == 0)
				continue;
			int temp = Cast(game, playerId, tick, &(*i->spells.begin()), NULL);
			if (temp == 0)
				result = true;
		}
		return result;
	};

	virtual BOOL PreventFlee(IGamePlay& game, const WoWGUID& monsterId, float distance)
	{
		list<SpellCatalog>* _spells = m_spells;
		unsigned int tick = GetWoWTickCount();
		for (list<SpellCatalog>::iterator i = _spells[PREVENTFLEE].begin(); i != _spells[PREVENTFLEE].end(); i++)
		{
			if (i->spells.size() == 0)
				continue;
			int result = 1;
			for (list<SpellDetail>::iterator j = i->spells.begin(); j != i->spells.end(); j++)
			{
				if (distance != 0.f)//range check
				{
					if (j->spell->range == 0)//range is not ok
					{
						if (j->spell->entry->RadiusMax && j->spell->entry->RadiusMax < distance)
							continue;
					}
					else if (j->spell->range < distance)
						continue;
				}
				result = Cast(game, monsterId, tick, &(*j), NULL);
				if (result == 1)
					continue;
				else
					break;
			}
			if (result == 1)
				continue;
			return result == 0;
		}
		return FALSE;
	};
	virtual BOOL Boss(IGamePlay& game, const WoWGUID& monsterId, float distance)
	{
		list<SpellCatalog>* _spells = m_spells;
		unsigned int tick = GetWoWTickCount();
		for (list<SpellCatalog>::iterator i = _spells[BOSS].begin(); i != _spells[BOSS].end(); i++)
		{
			if (i->spells.size() == 0)
				continue;
			int result = 1;
			for (list<SpellDetail>::iterator j = i->spells.begin(); j != i->spells.end(); j++)
			{
				if (distance != 0.f)//range check
				{
					if (j->spell->range == 0)//range is not ok
					{
						if (j->spell->entry->RadiusMax && j->spell->entry->RadiusMax < distance)
							continue;
					}
					else if (j->spell->range < distance)
						continue;
				}
				result = Cast(game, monsterId, tick, &(*j), NULL);
				if (result == 1)
					continue;
				else
					break;
			}
			if (result == 1)
				continue;
			return result == 0;
		}
		return FALSE;
	};
	virtual void CheckAuras(IGamePlay &game)
	{
		uint32 tick = GetWoWTickCount();
		//list<Aura> auras;
		Aura auras[128];
		//list<Aura> totems;
		Aura totems[128];
		int count = game.GetAuras(auras, 128);
		int totemCount = game.GetTotems(totems, 128);
		list<SpellCatalog>* _spells = m_spells;
		for (list<SpellCatalog>::iterator i = _spells[AURA].begin(); i != _spells[AURA].end(); i++)
		{
			if (i->spells.size() == 0)
				continue;
			SpellDetail &sd = (*i->spells.begin());
			SpellInfo *spell = sd.spell;
			if (sd.flag & SpellDetail::SD_ITEMCHANTITEM)//use item enchant weapon
			{
				if (game.IsInCombat())
					continue;
				uint8 bag, slot;
				WoWGUID item = game.GetInventoryItem(sd.item, bag, slot);
				if (!item)
				{
					game.Log(2, _T("Not found the item in inventory:%s"), sd.item);
					continue;
				}
				_SpellEntry *sp = game.GetItemSpell(item);
				if (!sp)
				{
					game.Log(2, _T("Not found the item spell, check the item:%s pls!"), sd.item);
					continue;
				}

				uint32 weaponslot[2] = { EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND };
				for (uint32 i = 0; i < 2; i++)
				{
					if (game.IsEquipmentEnchant(weaponslot[i], sp->EffectMiscValue[0]))
						continue;
					WoWGUID weapon = game.GetEquipment(weaponslot[i]);
					if (!weapon)
						continue;
					ItemProto *proto = game.GetItemProto(weapon);
					if (!proto || proto->Class != ITEM_CLASS_WEAPON)
						continue;
					game.UseItem(bag, slot, item, weapon, TARGET_FLAG_ITEM);
				}
			}
			else if ((*i->spells.begin()).flag & SpellDetail::SD_SPELLCHANTITEM)//weapon enchant
			{
				uint32 slot[2] = { EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND };
				for (uint32 i = 0; i < 2; i++)
				{
					if (game.IsEquipmentEnchant(slot[i], spell->entry->EffectMiscValue[0]))
						continue;
					WoWGUID mainweapon = game.GetEquipment(slot[i]);
					if (!mainweapon)
						continue;
					ItemProto *proto = game.GetItemProto(mainweapon);
					if (!proto || proto->Class != ITEM_CLASS_WEAPON)
						continue;
					game.CastSpell(spell, mainweapon, TARGET_FLAG_ITEM);
				}
			}
			else//normal spell buf
			{
				//list<Aura>::iterator j = auras.begin();
				int j = 0;
				for (; j < count; j++)
				{
					if (auras[j].id == spell->id)
						break;
				}
				if (j != count)
					continue;
				if (spell->entry->Effect[0] == SPELL_EFFECT_DUMMY && spell->entry->EffectBasePoints)
				{
					//take this as pet
					if (spell->entry->EffectBasePoints[0] < DBStore::g_instance.m_SpellStore.GetNumRows())
					{
						_SpellEntry *entry = &DBStore::g_instance.m_spells[spell->entry->EffectBasePoints[0]];
						if (entry->spell_entry && entry->Effect[0] == SPELL_EFFECT_SUMMON && entry->EffectMiscValue)
						{
							if (game.HasPet(game.GetID(), entry->EffectMiscValue[0]))
								continue;
						}
					}
				}
				else if (spell->entry->EffectMiscValue && spell->entry->Effect[0] == SPELL_EFFECT_SUMMON)
				{
					if (game.HasPet(game.GetID(), spell->entry->EffectMiscValue[0]))
						continue;
				}
				else if (spell->entry->Effect[0] == SPELL_EFFECT_RESURRECT_PET)
				{
					WoWGUID pet = game.HasGuardianPet();
					if (!pet.IsEmpty() && game.GetUnitHealth(pet) > 0)
						continue;
				}
				else if (spell->entry->Effect[0] == SPELL_EFFECT_SUMMON_PET)
				{
					WoWGUID pet = game.HasGuardianPet();
					if (!pet.IsEmpty())
						continue;
				}
				else if (!game.HasPet(game.GetID(), spell->entry->strSpellName).IsEmpty())
					continue;
				j = 0;
				for (; j < totemCount; j++)
				{
					if (totems[j].id == spell->id)
						break;
				}
				if (j == totemCount)
				{
					//game.CastSpell(spell, 0/*self*/);
					Cast(game, spell->range == 0 || spell->entry->ImplicitTarget[0] == TARGET_UNIT_CASTER ? WoWGUID(0, 0) : game.GetID(), tick, &(*i->spells.begin()), NULL);
				}
			}
		}
	};

	bool AddSpell(list<SpellCatalog>* _spells, IGamePlay &game, SpellType type, LPCTSTR catalog, LPCTSTR spell, uint32 cooldown, uint32 sd_flags, LPTSTR conditions)
	{
		SpellInfo *pSpell = NULL;
		if (sd_flags & SpellDetail::SD_ITEM)
		{
			//catalog = spell;
			/*itemid = game.GetEquipItem(spell, slot);
			if (!itemid)
			{
				game.Log(3, _T("Not found the desired item:%s"), spell);
				return;
			}*/
			if (sd_flags & SpellDetail::SD_INVENTORYITEM || sd_flags & SpellDetail::SD_ITEMCHANTITEM)
				game.AddKeepItem(spell, 1);
		}
		else if (!(pSpell = game.GetSpell(spell)))
		{
			game.Log(3, _T("Not found the desired spell:%s"), spell);
			return false;
		}
		if (cooldown != -1 && pSpell)
			pSpell->cooldown = cooldown;
		//SpellInfo *aura = straura == NULL ? NULL : game.GetSpell(straura);
		for (list<SpellCatalog>::iterator i = _spells[type].begin(); i != _spells[type].end(); i ++)
		{
			if (i->catalog.Compare(catalog) == 0)
			{
				if (pSpell)
					i->spells.push_front(SpellDetail(pSpell, sd_flags, conditions));
				else
					i->spells.push_front(SpellDetail(spell, sd_flags, conditions));
				return true;
			}
		}
		_spells[type].push_front(SpellCatalog(catalog));
		list<SpellCatalog>::iterator i = _spells[type].begin();
		if (pSpell)
			i->spells.push_front(SpellDetail(pSpell, sd_flags, conditions));
		else
			i->spells.push_front(SpellDetail(spell, sd_flags, conditions));
		return true;
	};

	virtual BOOL InstantHeal(IGamePlay &game, const WoWGUID &playerId, float distance = 30.f, uint32 gcdTicks = 0)
	{
		unsigned int tick = GetWoWTickCount();
		list<SpellCatalog>* _spells = m_spells;
		for (list<SpellCatalog>::iterator i = _spells[INSTANTHEAL].begin(); i != _spells[INSTANTHEAL].end(); i ++)
		{
			if (Cast(game, playerId, tick, &(*i->spells.begin()), NULL) == 0)
				return TRUE;
			if (i->spells.size() == 0)
				continue;
			int result = 0;
			for (list<SpellDetail>::iterator j = i->spells.begin(); j != i->spells.end(); j ++)
			{
				_SpellEntry *se = j->spell->entry;
				if (j->spell->castTime > 0)//not instant
					continue;
				if (j->spell->range == 0)//range is not ok
				{
					if (j->spell->entry->RadiusMax < distance)
						continue;
				}
				else if(j->spell->range < distance)
					continue;
				if (tick < gcdTicks && se->StartRecoveryTime > 0)//gcd is not CD and the spell make gcd
					continue;
				if ((j->spell->lastcast < tick) && (!j->spell->category || j->spell->category->lastcast < tick) && 
						((j->flag & SpellDetail::SD_NOPOWER) || 
							//(j->spell->powerid  == -1)/*not found the spell power entry, this means no power?*/ || 
							game.CheckSpellPower(j->spell)))
				{
					//check auras
					if (!IsConditionOk(game, playerId, &*j))
						continue;
					return game.CastSpell(j->spell, se->FacingCasterFlags || j->spell->range > 0 ? playerId : WoWGUID(0, 0), FALSE);
				}
			}

		}
		return FALSE;
	};
	void InstantFight(IGamePlay &game, const WoWGUID &monsterId, float distance, bool facing, uint32 gcdTicks)
	{
		unsigned int tick = GetWoWTickCount();
		list<SpellCatalog>* _spells = m_spells;
		for (list<SpellCatalog>::iterator i = _spells[SINGLEOFFENSE].begin(); i != _spells[SINGLEOFFENSE].end(); i ++)
		{
			if (i->spells.size() == 0)
				continue;
			int result = 0;
			for (list<SpellDetail>::iterator j = i->spells.begin(); j != i->spells.end(); j ++)
			{
				_SpellEntry *se = j->spell->entry;
				if (j->spell->castTime > 0)//not instant
					continue;
				if (j->spell->range == 0)//range is not ok
				{
					if (j->spell->entry->RadiusMax < distance)
						continue;
				}
				else if(j->spell->range < distance)
					continue;
				if (se->FacingCasterFlags && !facing)
					continue;
				if (tick < gcdTicks && se->StartRecoveryTime > 0)//gcd is not CD and the spell make gcd
					continue;
				if ((j->spell->lastcast < tick) && (!j->spell->category || j->spell->category->lastcast < tick) && 
						((j->flag & SpellDetail::SD_NOPOWER) || 
							//(j->spell->powerid  == -1)/*not found the spell power entry, this means no power?*/ || 
							game.CheckSpellPower(j->spell)))
				{
					//check auras
					if (!IsConditionOk(game, monsterId, &*j))
						continue;
					game.CastSpell(j->spell, se->FacingCasterFlags || j->spell->range > 0 ? monsterId : WoWGUID(0, 0), FALSE);
					return;
				}
			}
		}
	};
	//before call this, is must about 3 player's health below the predefined
	virtual BOOL MassHeal(IGamePlay &game, const WoWGUID &playerId, WoWPoint &pos, float max_distance)
	{
		unsigned int tick = GetWoWTickCount();
		list<SpellCatalog>* _spells = m_spells;
		for (list<SpellCatalog>::iterator i = _spells[MASSHEAL].begin(); i != _spells[MASSHEAL].end(); i ++)
		{
			for (list<SpellDetail>::iterator j = i->spells.begin(); j != i->spells.end(); j ++)
			{
				_SpellEntry *se = j->spell->entry;
				if (j->spell->entry->RadiusMax != 0 && j->spell->entry->RadiusMax < max_distance)
					continue;
				if (Cast(game, playerId, tick, &(*j), &pos) == 0)
					return TRUE;
			}
		}
		return FALSE;
	};
	virtual BOOL Taunt(IGamePlay &game, const WoWGUID &monsterId, float distance)
	{
		unsigned int tick = GetWoWTickCount();
		SpellInfo *spell = game.GetTauntSpell();
		if (!spell)
			return FALSE;
		if (distance != 0.f)//range check
		{
			if (spell->range == 0)//range is not ok
			{
				if (spell->entry->RadiusMax < distance)
					return FALSE;
			}
			else if (spell->range < distance)
				return FALSE;
		}
		SpellDetail sd = SpellDetail(spell, 0, NULL);
		return Cast(game, monsterId, tick, &sd, NULL) == 0;
	};
	virtual BOOL Pull(IGamePlay& game, const WoWGUID& monsterId, float distance)
	{
		if (distance > 28.f)
			return FALSE;
		uint8 klass = game.GetClass();
		if (klass == CLASS_WARRIOR || klass == CLASS_ROGUE)
		{
			WoWGUID range_guid = game.GetEquipment(EQUIPMENT_SLOT_RANGED);
			if (range_guid.IsEmpty())
				return false;
			ItemProto* proto = game.GetItemProto(range_guid);
			if (!proto)
				return FALSE;
			uint32 ammoId = game.GetAmmoId();
			if (proto->SubClass == ITEM_SUBCLASS_WEAPON_BOW)
			{
				uint32 arrow = game.GetProjectileItemId(ITEM_SUBCLASS_ARROW);
				if (ammoId != arrow)
					game.SetAmmoId(arrow);
				return game.CastSpell(_T("Shoot Bow"), monsterId);
			}
			else if (proto->SubClass == ITEM_SUBCLASS_WEAPON_CROSSBOW)
			{
				uint32 arrow = game.GetProjectileItemId(ITEM_SUBCLASS_ARROW);
				if (ammoId != arrow)
					game.SetAmmoId(arrow);
				return game.CastSpell(_T("Shoot Crossbow"), monsterId);
			}
			else if (proto->SubClass == ITEM_SUBCLASS_WEAPON_GUN)
			{
				uint32 bullet = game.GetProjectileItemId(ITEM_SUBCLASS_BULLET);
				if (ammoId != bullet)
					game.SetAmmoId(bullet);
				return game.CastSpell(_T("Shoot Gun"), monsterId);
			}
			else if (proto->SubClass == ITEM_SUBCLASS_WEAPON_THROWN)
				return game.CastSpell(_T("Throw"), monsterId);

		}
		else
			return Fight(game, monsterId, distance);
		return FALSE;
	};
	uint8 GetItemDamageScale()
	{
		return m_damageScale;
	}
	uint8 *GetItemModScale()
	{
		return m_itemModScale;
	}

	void Reset()
	{
		for (int i = 0; i < END; i ++)
		{
			m_spells1[i].clear();
			m_spells2[i].clear();
		}
		m_toLoad.clear();
	};

	uint32 m_range;
	uint32 m_NoConditionLevel;
	uint32 m_massivecount;
	uint32 m_fightRestTime;
	uint32 m_preCastTicks;
	uint32 m_globalCD;
	uint32 m_startDrink;
	uint32 m_startEat;
	uint32 m_startHeal;
	uint32 m_dangerHealth;
	uint32 m_massHealCount;
	uint32 m_massHealHealth;
	uint32 m_lastNextMeleeSpell;
	list<uint32> m_learnSkillLevel;
	list<CString> m_weaponSkills;
	list<TalentRank> m_talents;

protected:
	list<SpellCatalog> *m_spells;
	list<SpellCatalog> m_spells1[END];
	list<SpellCatalog> m_spells2[END];
	list<OriginalSpellInfo> m_toLoad;
	list<OriginalSpellInfo> m_totalSpellsLoaded;
	uint8 m_damageScale;
	uint8 m_itemModScale[ITEM_MAX_MOD];
};

typedef CFight *LPFight;
