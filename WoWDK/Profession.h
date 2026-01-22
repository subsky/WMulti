#pragma once

#include "Define.h"
#include <string>
#include <list>
#include <set>
#include "Fight.h"

#define PLAYER_MAX_SKILLS                       256
template<typename SkillArrayType>
constexpr std::size_t CalculateSkillFieldArraySize()
{
	return PLAYER_MAX_SKILLS / sizeof(uint32) * sizeof(SkillArrayType);
}

enum SkillFieldOffset : uint16
{
	SKILL_ID_OFFSET = 0,
	SKILL_STEP_OFFSET = SKILL_ID_OFFSET + CalculateSkillFieldArraySize<uint16>(),
	SKILL_RANK_OFFSET = SKILL_STEP_OFFSET + CalculateSkillFieldArraySize<uint16>(),
	SUBSKILL_START_RANK_OFFSET = SKILL_RANK_OFFSET + CalculateSkillFieldArraySize<uint16>(),
	SKILL_MAX_RANK_OFFSET = SUBSKILL_START_RANK_OFFSET + CalculateSkillFieldArraySize<uint16>(),
	SKILL_TEMP_BONUS_OFFSET = SKILL_MAX_RANK_OFFSET + CalculateSkillFieldArraySize<uint16>(),
	SKILL_PERM_BONUS_OFFSET = SKILL_TEMP_BONUS_OFFSET + CalculateSkillFieldArraySize<uint16>()
};

struct Pattern
{

	CString skill_name;
	uint32 skill;
	uint32 start_level;
	uint32 end_level;
	Pattern() : skill(0), start_level(0), end_level(0) {};

};

class CProfession
{
public:
	CProfession() {};
	CProfession(const uint16 *s, const uint16 *r, const uint16 *m) : skill(s), rank(r), maxrank(m) {};
	BOOL BuildAny(CGame& game);
	bool IsNeedItem(CGame &game, ItemProto* proto, uint32 triggerSpell);
	void UpgradeSkill(CGame& game);
	void LearnRecipe(CGame& game, uint8 bag, uint8 slot, WoWGUID& item, ItemProto* proto, uint32 triggerSpell);
	bool BuyReagent(CGame& game, uint32 item, uint32 count);
	uint32 CastSpell(CGame& game, LPCTSTR spell, uint32 count);
	bool HasSkillToLearn(CGame& game);
	void SetTrainerMerchant(uint32 t, uint32 m)
	{
		trainer = t;
		merchant = m;
	}
	void Train(CGame& game, WoWGUID& npc, uint32 trainerId, list<LearningSkill>& skills);

	void Reset()
	{
		skill = NULL;
		rank = NULL;
		maxrank = NULL;
		merchant = 0;
		trainer = 0;
		patterns = NULL;
		reagents = NULL;
	}

	const uint16 *skill = NULL;
	const uint16* rank = NULL;
	const uint16* maxrank = NULL;
	uint32 merchant = 0;
	uint32 trainer = 0;
	std::list<Pattern> *patterns = NULL;
	std::set<uint32>* reagents = NULL;
};

class CGame;
class CProfessionMgr
{
public:
	CProfessionMgr(CGame& game);
	void Reset()
	{
		if (main1)
		{
			main1->Reset();
			delete main1;
			main1 = NULL;
		}
		if (main2)
		{
			main2->Reset();
			delete main2;
			main2 = NULL;
		}
		if (secondary1)
		{
			secondary1->Reset();
			delete secondary1;
			secondary1 = NULL;
		}
		if (secondary2)
		{
			secondary2->Reset();
			delete secondary2;
			secondary2 = NULL;
		}
		if (riding)
		{
			riding->Reset();
			delete riding;
			riding = NULL;
		}
	}

	void Load();
	void Load(uint16 index);

	uint32 GetFirstAidRank()
	{
		if (secondary1 && *secondary1->skill == SKILL_FIRST_AID) return *secondary1->rank;
		if (secondary2 && *secondary2->skill == SKILL_FIRST_AID) return *secondary2->rank;
		return 0;
	}
	BOOL BuildBandageOnce();
	
	bool Train(uint32 skilltype, uint32 entry, uint32 reagent);
	void Train(CGame& game, WoWGUID& npc, uint32 trainerId, list<LearningSkill>& skills);
	void Upgrade();
	void LearnRecipe(uint8 bag, uint8 slot, WoWGUID &item, ItemProto* proto)
	{
		uint32 triggerSpell = 0;
		if (proto->Spells[0].SpellId)
		{
			for (int i = 0; i < MAX_ITEM_PROTO_SPELLS; i++)
			{
				if (!proto->Spells[i].SpellId)
					break;
				if (proto->Spells[i].SpellTrigger == ITEM_SPELLTRIGGER_LEARN_SPELL_ID)
				{
					triggerSpell = proto->Spells[i].SpellId;
					break;
				}
			}
			if (!triggerSpell)
			{
				_SpellEntry* entry = &DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
				for (int j = 0; j < MAX_SPELL_EFFECT; j++)
				{
					if (entry->Effect[j] == SPELL_EFFECT_LEARN_SPELL)
					{
						triggerSpell = entry->EffectTriggerSpell[j];
						break;
					}
				}
			}
		}
		if (!triggerSpell)
			return;
		if (main1 && *main1->skill == proto->RequiredSkill)
		{
			main1->LearnRecipe(m_game, bag, slot, item, proto, triggerSpell);
			return;
		}
		if (main2 && *main2->skill == proto->RequiredSkill)
		{
			main2->LearnRecipe(m_game, bag, slot, item, proto, triggerSpell);
			return;
		}
		if (secondary1 && *secondary1->skill == proto->RequiredSkill)
		{
			secondary1->LearnRecipe(m_game, bag, slot, item, proto, triggerSpell);
			return;
		}
		if (secondary2 && *secondary2->skill == proto->RequiredSkill)
		{
			secondary2->LearnRecipe(m_game, bag, slot, item, proto, triggerSpell);
			return;
		}
	}

	bool HasSkillToLearn(uint32 skill);

	void SetTrainerMerchant(uint32 skill, uint32 trainer, uint32 merchant);

	uint32 IsSkillReagent(uint32 item);
	bool IsNeedItem(ItemProto* proto);

	CProfession* Select(uint32 skillType);


	CProfession* GetRiding() { return riding; };
private:
	CProfession* main1 = NULL;
	CProfession* main2 = NULL;
	CProfession* secondary1 = NULL;
	CProfession* secondary2 = NULL;

	CProfession* riding = NULL;

	static CProfession dummy_main;
	static CProfession dummy_seondary;

	CGame& m_game;
};

class CProfessionPatterns
{
public:
	enum {
		MAX_PROFESSIONS = 12
	};
	static CProfessionPatterns instance;
	std::list<Pattern> Alchemy;
	std::list<Pattern> Blacksmithing;
	std::list<Pattern> Enchanting;
	std::list<Pattern> Engineering;
	std::list<Pattern> Tailoring;
	std::list<Pattern> Leatherworking;
	std::list<Pattern> Mining;
	std::list<Pattern> HerbGathering;
	std::list<Pattern> Skinning;

	std::list<Pattern> Cooking;
	std::list<Pattern> Firstaid;
	std::list<Pattern> Fishing;

	std::set<uint32> Alchemy_Reagents = { 3371, 3372, 8925, 18256 };//vials
	std::set<uint32> Blacksmithing_Reagents = { 2880, 3466, 3857, 18567, 2091, 5956 };//weak flux, strong flux, coal, elemental flux, mining pick, blacksmith hammer
	std::set<uint32> Enchanting_Reagents = { 6217, 4470, 11291, };//copper rod, simple wood, star wood
	std::set<uint32> Engineering_Reagents = { 4399, 4400, 2880, 3466, 10648, 10647, 2091, 5956 };//wooden stock, heavy stock, weak flux, strong flux, blank patchment, engineer's ink, mining pick, blacksmith hammer
	std::set<uint32> Leatherworking_Reagents = { 7005, 4289, //Skinning Knife, Salt
							2320, 2321, 4291, 8343, 14341,//coarse thread, fine thread, silken thread, heavy silken trhead, rune thread, 
									2324, 2604, 6260, 2605, 4341, 4340, 6261, 2325, 4342, 10290 //bleach, red dye, blue dye, green dye, yellow dye, gray dye, orange dye, black dye, purple dye, pink dye 
	};
	std::set<uint32> Tailoring_Reagents = { 2320, 2321, 4291, 8343, 14341,//coarse thread, fine thread, silken thread, heavy silken trhead, rune thread, 
									2324, 2604, 6260, 2605, 4341, 4340, 6261, 2325, 4342, 10290
	};//bleach, red dye, blue dye, green dye, yellow dye, gray dye, orange dye, black dye, purple dye, pink dye
	std::set<uint32> Mining_Reagents = { 2880, 3466, 3857, 2091 };//weak flux, strong flux, coal, mining pick
	std::set<uint32> Cooking_Reagents = {159, 2678, 2692, 3713};//Refreshing Spring Water, Mild Spices, Hot Spices, Soothing Spices
	std::set<uint32> HerbGathering_Reagents = { 3371, 3372, 8925 };//vials


private:
	void Load();
	CProfessionPatterns()
	{
		Load();
	}
};

