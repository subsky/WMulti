#include "stdafx.h"
#include "Game.h"
#include "DataStores/DBStore.h"
#include "Profession.h"
#include "rapidjson/document.h"
#include <iostream>
#include <fstream>
#include "UpdateFields.h"


CProfessionPatterns CProfessionPatterns::instance;
void CProfessionPatterns::Load()
{
	LPCTSTR files[MAX_PROFESSIONS] = { _T("conf/Alchemy.json"),
						_T("conf/Blacksmithing.json"), 
						_T("conf/Enchanting.json"), 
						_T("conf/Engineering.json"), 
						_T("conf/Tailoring.json"),
						_T("conf/Leatherworking.json"), 
						_T("conf/Mining.json"), 
						_T("conf/HerbGathering.json"), 
						_T("conf/Skinning.json"),

						_T("conf/Cooking.json"), 
						_T("conf/Firstaid.json"),
						_T("conf/Fishing.json")
	};
	std::list<Pattern>* containers[MAX_PROFESSIONS] = {
		&Alchemy, &Blacksmithing, &Enchanting, &Engineering, &Tailoring, &Leatherworking, &Mining, &HerbGathering, &Skinning,
		&Cooking, &Firstaid, &Fishing
	};
	for (int i = 0; i < MAX_PROFESSIONS; i++)
	{
		std::ifstream in(files[i]);
		if (!in.is_open())
			continue;

		std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
		in.close();

		rapidjson::Document dom;
		if (!dom.Parse(json_content.c_str()).HasParseError())
		{
			for (auto& v : dom.GetArray())
			{
				Pattern p;
				p.skill_name = v["skill"].GetString();
				p.start_level = v["start_level"].GetInt();
				p.end_level = v["end_level"].GetInt();
				containers[i]->emplace_back(p);
			}
		}
	}

}
/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
CProfession CProfessionMgr::dummy_main;
CProfession CProfessionMgr::dummy_seondary;

CProfessionMgr::CProfessionMgr(CGame& g) : m_game(g)
{

}
void CProfessionMgr::Load()
{
	for (int i = 0; i < PLAYER_MAX_SKILLS; i++)
	{
		Load(i);
	}
}


void CProfessionMgr::Load(uint16 index)
{
	const uint16 *skillId = &m_game.m_player.m_player->m_activePlayerData.Skill->SkillLineID[index];
	if (!(*skillId))
		return;
	if (*skillId == SKILL_RIDING)
	{
		if (riding && *riding->skill == *skillId)
		{
			delete riding;
			riding = NULL;
		}
		const uint16* rank = &m_game.m_player.m_player->m_activePlayerData.Skill->SkillRank[index];
		const uint16* maxrank = &m_game.m_player.m_player->m_activePlayerData.Skill->SkillMaxRank[index];
		riding = new CProfession(skillId, rank, maxrank);
		return;
	}

	if ((*skillId != SKILL_ALCHEMY 
						&& *skillId != SKILL_BLACKSMITHING 
						&& *skillId != SKILL_ENCHANTING
						&& *skillId != SKILL_ENGINEERING
						&& *skillId != SKILL_LEATHERWORKING
						&& *skillId != SKILL_TAILORING
						&& *skillId != SKILL_MINING
						&& *skillId != SKILL_HERBALISM
						&& *skillId != SKILL_SKINNING
						&& *skillId != SKILL_COOKING
						&& *skillId != SKILL_FISHING
						&& *skillId != SKILL_FIRST_AID))
		return;
	SkillLineEntry const* skillLine = DBStore::g_instance.m_SkillLineStore.LookupEntry(*skillId);
	if (skillLine)
	{
		const uint16* rank = &m_game.m_player.m_player->m_activePlayerData.Skill->SkillRank[index];
		const uint16* maxrank = &m_game.m_player.m_player->m_activePlayerData.Skill->SkillMaxRank[index];
		if (*rank == 0 && *maxrank == 0)//in remove case
		{
			if (skillLine->CategoryID == SKILL_CATEGORY_SECONDARY)
			{
				if (secondary1 && *secondary1->skill == *skillId)
				{
					delete secondary1;
					secondary1 = NULL;
				}
				else if (secondary2 && *secondary2->skill == *skillId)
				{
					delete secondary2;
					secondary2 = NULL;
				}
			}
			else if (skillLine->CategoryID == SKILL_CATEGORY_PROFESSION)
			{
				if (main1 && *main1->skill == *skillId)
				{
					delete main1;
					main1 = NULL;
				}
				else if (main2 && *main2->skill == *skillId)
				{
					delete main2;
					main2 = NULL;
				}
			}
			return;
		}
		CProfession* profession = NULL;
		if (skillLine->CategoryID == SKILL_CATEGORY_SECONDARY)
		{
			if (secondary1 && *secondary1->skill == *skillId)
				return;
			else if (secondary2 && *secondary2->skill == *skillId)
				return;

			if (secondary1 == NULL)
				profession = secondary1 = new CProfession(skillId, rank, maxrank);
			else
			{
				ASSERT(secondary2 == NULL);
				profession = secondary2 = new CProfession(skillId, rank, maxrank);
			}
		}
		else if (skillLine->CategoryID == SKILL_CATEGORY_PROFESSION)
		{
			if (main1 && *main1->skill == *skillId)
				return;
			else if (main2 && *main2->skill == *skillId)
				return;

			if (main1 == NULL)
				profession = main1 = new CProfession(skillId, rank, maxrank);
			else
			{
				ASSERT(main2 == NULL);
				profession = main2 = new CProfession(skillId, rank, maxrank);
			}
		}
		if (!profession)
			return;
		switch (*skillId)
		{
		case SKILL_ALCHEMY:
			profession->patterns = &CProfessionPatterns::instance.Alchemy;
			profession->reagents = &CProfessionPatterns::instance.Alchemy_Reagents;
			break;
		case SKILL_BLACKSMITHING:
			profession->patterns = &CProfessionPatterns::instance.Blacksmithing;
			profession->reagents = &CProfessionPatterns::instance.Blacksmithing_Reagents;
			break;
		case SKILL_ENCHANTING:
			profession->patterns = &CProfessionPatterns::instance.Enchanting;
			profession->reagents = &CProfessionPatterns::instance.Enchanting_Reagents;
			break;
		case SKILL_ENGINEERING:
			profession->patterns = &CProfessionPatterns::instance.Engineering;
			profession->reagents = &CProfessionPatterns::instance.Engineering_Reagents;
			break;
		case SKILL_LEATHERWORKING:
			profession->patterns = &CProfessionPatterns::instance.Leatherworking;
			profession->reagents = &CProfessionPatterns::instance.Leatherworking_Reagents;
			break;
		case SKILL_TAILORING:
			profession->patterns = &CProfessionPatterns::instance.Tailoring;
			profession->reagents = &CProfessionPatterns::instance.Tailoring_Reagents;
			break;
		case SKILL_MINING:
			profession->patterns = &CProfessionPatterns::instance.Mining;
			profession->reagents = &CProfessionPatterns::instance.Mining_Reagents;
			break;
		case SKILL_HERBALISM:
			profession->patterns = &CProfessionPatterns::instance.HerbGathering;
			profession->reagents = &CProfessionPatterns::instance.HerbGathering_Reagents;
			break;
		case SKILL_SKINNING:
			profession->patterns = &CProfessionPatterns::instance.Skinning;
			break;

		case SKILL_COOKING:
			profession->patterns = &CProfessionPatterns::instance.Cooking;
			profession->reagents = &CProfessionPatterns::instance.Alchemy_Reagents;
			break;
		case SKILL_FISHING:
			break;
		case SKILL_FIRST_AID:
			profession->patterns = &CProfessionPatterns::instance.Firstaid;
			break;

		default:
			ASSERT(false);
			break;
		}
	}
}
void CProfessionMgr::SetTrainerMerchant(uint32 skill, uint32 trainer, uint32 merchant)
{
	bool newSkill = false;
	CProfession* dest = Select(skill);
	if (!dest)
		return;
	if (dest == &dummy_main || dest == &dummy_seondary)
		return;

	dest->SetTrainerMerchant(trainer, merchant);
}
bool CProfessionMgr::IsNeedItem(ItemProto* proto)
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
	//the recipe already known, now nolonger keeped
	if (triggerSpell && m_game.IsSpellLearned(triggerSpell)) 
		return false;
	if (main1 && main1->IsNeedItem(m_game, proto, triggerSpell)) return true;
	if (main2 && main2->IsNeedItem(m_game, proto, triggerSpell)) return true;
	if (secondary1 && secondary1->IsNeedItem(m_game, proto, triggerSpell)) return true;
	if (secondary2 && secondary2->IsNeedItem(m_game, proto, triggerSpell)) return true;

	return false;
}
CProfession* CProfessionMgr::Select(uint32 skillType)
{
	CProfession* profession = NULL;
	SkillLineEntry const* skillLine = DBStore::g_instance.m_SkillLineStore.LookupEntry(skillType);
	if (skillLine)
	{
		if (skillLine->CategoryID == SKILL_CATEGORY_SECONDARY)
		{
			if (secondary1 && *secondary1->skill == skillType)
				return secondary1;
			else if (secondary2 && *secondary2->skill == skillType)
				return secondary2;
			else if (riding && *riding->skill == skillType)
				return riding;
			if (!secondary1 || !secondary2)
				return &dummy_seondary;
			return NULL;
		}
		else if (skillLine->CategoryID == SKILL_CATEGORY_PROFESSION)
		{
			if (main1 && *main1->skill == skillType)
				return main1;
			else if (main2 && *main2->skill == skillType)
				return main2;
			if (!main1 || !main2)
				return &dummy_main;
			return NULL;
		}
	}
	return NULL;
}

BOOL CProfessionMgr::BuildBandageOnce()
{
	CProfession* profession = NULL;
	if (secondary1 && *secondary1->skill == SKILL_FIRST_AID) profession = secondary1;
	if (secondary2 && *secondary2->skill == SKILL_FIRST_AID) profession = secondary2;
	if (profession)
		return profession->BuildAny(m_game);
	return FALSE;
}


bool CProfessionMgr::Train(uint32 skilltype, uint32 entry, uint32 reagent)
{
	if (!m_game.TrainProfession(entry))
		return false;

	CProfession* profession = Select(skilltype);
	if (!profession)
		return false;
	if (profession == &dummy_main || profession == &dummy_seondary)
		return false;

	profession->SetTrainerMerchant(entry, reagent);

	return true;
}
void CProfessionMgr::Train(CGame& game, WoWGUID& npc, uint32 trainerId, list<LearningSkill>& skills)
{
	if (skills.size() == 0)
		return;
	uint32 skillType = 0;
	for (list<LearningSkill>::iterator i = skills.begin(); i != skills.end(); i++)
	{
		if (!i->entry)
			i->entry = &DBStore::g_instance.m_spells[i->spell];
		if (!i->entry)
			continue;
		bool stepskill = false;
		for (int j = 0; j < MAX_SPELL_EFFECT; j++)
		{
			if (i->entry->EffectTriggerSpell[j])
			{
				std::map<uint32, const SkillLineAbilityEntry*>::iterator k = DBStore::g_instance.m_SkillLineAbilities.find(i->entry->EffectTriggerSpell[j]);
				if (k != DBStore::g_instance.m_SkillLineAbilities.end())
				{
					skillType = k->second->SkillLine;
					break;
				}
			}
			else if (i->entry->Effect[j] == SPELL_EFFECT_CREATE_ITEM)
			{
				std::map<uint32, const SkillLineAbilityEntry*>::iterator k = DBStore::g_instance.m_SkillLineAbilities.find(i->entry->spell_entry->ID);
				if (k != DBStore::g_instance.m_SkillLineAbilities.end())
				{
					skillType = k->second->SkillLine;
					break;
				}
			}
		}
		if (skillType)
			break;
	}
	if (!skillType)
		return;
	CProfession* profession = Select(skillType);
	if (!profession)
		return;
	if (profession == &dummy_main || profession == &dummy_seondary)
	{
		ASSERT(skills.size() == 1);
		m_game.m_npc.BuySpell(npc, trainerId, skills.begin()->spell);
		return;
	}

	profession->Train(game, npc, trainerId, skills);
	m_game.m_action.Unlock(CActionState::_TRAINER_PROFESSION);
}
void CProfessionMgr::Upgrade()
{
	if (main1) main1->UpgradeSkill(m_game);
	if (main2) main2->UpgradeSkill(m_game);
	if (secondary1) secondary1->UpgradeSkill(m_game);
	if (secondary2) secondary2->UpgradeSkill(m_game);
	m_game.LearnRecipe();
}
bool CProfessionMgr::HasSkillToLearn(uint32 skill)
{
	CProfession* profession = Select(skill);
	if (!profession)
		return false;
	if (profession == &dummy_main || profession == &dummy_seondary)
		return true;
	return profession->HasSkillToLearn(m_game);
}
uint32 CProfessionMgr::IsSkillReagent(uint32 item)
{
	if (CProfessionPatterns::instance.Alchemy_Reagents.find(item) != CProfessionPatterns::instance.Alchemy_Reagents.end())
		return SKILL_ALCHEMY;
	if (CProfessionPatterns::instance.Blacksmithing_Reagents.find(item) != CProfessionPatterns::instance.Blacksmithing_Reagents.end())
		return SKILL_BLACKSMITHING;
	if (CProfessionPatterns::instance.Enchanting_Reagents.find(item) != CProfessionPatterns::instance.Enchanting_Reagents.end())
		return SKILL_ENCHANTING;
	if (CProfessionPatterns::instance.Engineering_Reagents.find(item) != CProfessionPatterns::instance.Engineering_Reagents.end())
		return SKILL_ENGINEERING;
	if (CProfessionPatterns::instance.Leatherworking_Reagents.find(item) != CProfessionPatterns::instance.Leatherworking_Reagents.end())
		return SKILL_LEATHERWORKING;
	if (CProfessionPatterns::instance.Tailoring_Reagents.find(item) != CProfessionPatterns::instance.Tailoring_Reagents.end())
		return SKILL_TAILORING;
	if (CProfessionPatterns::instance.Mining_Reagents.find(item) != CProfessionPatterns::instance.Mining_Reagents.end())
		return SKILL_MINING;
	if (CProfessionPatterns::instance.Cooking_Reagents.find(item) != CProfessionPatterns::instance.Cooking_Reagents.end())
		return SKILL_COOKING;
	if (CProfessionPatterns::instance.HerbGathering_Reagents.find(item) != CProfessionPatterns::instance.HerbGathering_Reagents.end())
		return SKILL_HERBALISM;

	return 0;
}
//////////////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////////////
bool CProfession::IsNeedItem(CGame& game, ItemProto* proto, uint32 triggerSpell)
{
	if (!patterns)
		return false;
	if (proto->RequiredSkill)
	{
		if (!triggerSpell)
			return false;
		if (*skill != proto->RequiredSkill)
			return false;
		for (std::list<Pattern>::iterator i = patterns->begin(); i != patterns->end(); i++)
		{
			if (i->skill == 0)
			{
				SpellInfo* spell = game.GetSpell(i->skill_name);
				if (spell)
					i->skill = spell->id;
				else
				{
					std::map<CString, _SpellEntry*>::iterator j = DBStore::g_instance.m_createItemSpells.find(i->skill_name);
					if (j != DBStore::g_instance.m_createItemSpells.end())
						i->skill = j->second->spell_entry->ID;
				}
			}
			if (i->skill == triggerSpell)
				return true;
		}
		return false;
	}
	for (std::list<Pattern>::iterator i = patterns->begin(); i != patterns->end(); i++)
	{
		if (i->end_level < *rank)
			continue;
		//if (*rank >= i->start_level && *rank < i->end_level)
		{
			if (i->skill == 0)
			{
				SpellInfo* spell = game.GetSpell(i->skill_name);
				if (spell)
					i->skill = spell->id;
				else
				{
					std::map<CString, _SpellEntry*>::iterator j = DBStore::g_instance.m_createItemSpells.find(i->skill_name);
					if (j != DBStore::g_instance.m_createItemSpells.end())
						i->skill = j->second->spell_entry->ID;
				}
			}
			if (!i->skill)
				continue;
			if (i->skill)
			{
				std::map<uint32, const SpellReagentsEntry*>::iterator j = DBStore::g_instance.m_spellReagents.find(i->skill);
				if (j == DBStore::g_instance.m_spellReagents.end())
					continue;
				for (int k = 0; k < 8; k++)
				{
					if (j->second->Reagent[k] == 0)
						break;
					if (j->second->Reagent[k] == proto->Id)
						return true;
				}
			}
		}
	}
	return false;
}
BOOL CProfession::BuildAny(CGame& game)
{
	if (*skill == SKILL_MINING || *skill == SKILL_HERBALISM || *skill == SKILL_SKINNING)
		return FALSE;
	if (!patterns)
		return FALSE;
	for (std::list<Pattern>::reverse_iterator i = patterns->rbegin(); i != patterns->rend(); i++)
	{
		if (i->start_level > *rank)
			continue;

		if (i->skill == 0)
		{
			SpellInfo* spell = game.GetSpell(i->skill_name);
			if (spell)
				i->skill = spell->id;
		}
		if (!i->skill)
			continue;
		if (i->skill)
		{
			std::map<uint32, const SpellReagentsEntry*>::iterator j = DBStore::g_instance.m_spellReagents.find(i->skill);
			if (j == DBStore::g_instance.m_spellReagents.end())
				continue;
			uint32 mincount = -1;
			uint32 count[8] = { 0 };
			for (int k = 0; k < 8; k++)
			{
				if (j->second->Reagent[k] == 0)
					break;
				count[k] = game.GetItemCount(j->second->Reagent[k]);
				uint32 c = count[k] / j->second->ReagentCount[k];
				if (c < 1)
				{
					mincount = 0;
					break;
				}
				if (c < mincount)
					mincount = c;
			}
			if (mincount > 0 && mincount != -1)
				return CastSpell(game, i->skill_name, 1);
		}
	}
	return FALSE;
}

void CProfession::UpgradeSkill(CGame& game)
{
	if (*skill == SKILL_MINING || *skill == SKILL_HERBALISM || *skill == SKILL_SKINNING)
		return;
	if (*rank >= *maxrank)
		return;
	if (!patterns)
		return;
	for (std::list<Pattern>::iterator i = patterns->begin(); i != patterns->end(); i++)
	{
		if (i->start_level > *rank)
			break;
		if (*rank >= i->start_level && *rank < i->end_level)
		{
			if (i->skill == 0)
			{
				SpellInfo* spell = game.GetSpell(i->skill_name);
				if (spell)
					i->skill = spell->id;
			}
			if (!i->skill)
				continue;
			if (i->skill)
			{
				std::map<uint32, const SpellReagentsEntry*>::iterator j = DBStore::g_instance.m_spellReagents.find(i->skill);
				if (j == DBStore::g_instance.m_spellReagents.end())
					continue;
				uint32 mincount = -1;
				uint32 count[8] = { 0 };
				for (int k = 0; k < 8; k++)
				{
					if (j->second->Reagent[k] == 0)
						break;
					if (game.m_questMgr.IsQuestItem(j->second->Reagent[k]))
					{
						mincount = 0;
						break;
					}
					count[k] = game.GetItemCount(j->second->Reagent[k]);
					if (reagents != NULL && reagents->find(j->second->Reagent[k]) != reagents->end())
						continue;
					uint32 c = count[k] / j->second->ReagentCount[k];
					if (c < mincount)
					{
						mincount = c;
					}
				}
				while (mincount > 0 && *rank < *maxrank)
				{
					bool buyfailed = false;
					uint32 c = std::min(mincount, (uint32)(*maxrank - *rank));
					for (int k = 0; k < 8; k++)
					{
						if (j->second->Reagent[k] == 0)
							break;
						if (reagents != NULL && reagents->find(j->second->Reagent[k]) != reagents->end())
						{
							if (count[k] < j->second->ReagentCount[k])
							{
								if (!BuyReagent(game, j->second->Reagent[k], c * j->second->ReagentCount[k] - count[k]))
								{
									buyfailed = true;
									break;
								}
								count[k] = 0;//for next loop
							}
						}
					}
					if (buyfailed)
						break;
					uint32 succeed = CastSpell(game, i->skill_name, c);
					mincount -= succeed;
					if (succeed)
					{
						if (*rank >= *maxrank)//reach the max
							return;
					}
					else
						break;
				}
			}
		}
	}
}
void CProfession::LearnRecipe(CGame& game, uint8 bag, uint8 slot, WoWGUID& item, ItemProto* proto, uint32 triggerSpell)
{
	if (*skill != proto->RequiredSkill)
		return;
	for (std::list<Pattern>::iterator i = patterns->begin(); i != patterns->end(); i++)
	{
		if (i->skill == 0)
		{
			SpellInfo* spell = game.GetSpell(i->skill_name);
			if (spell)
				i->skill = spell->id;
			else
			{
				std::map<CString, _SpellEntry*>::iterator j = DBStore::g_instance.m_createItemSpells.find(i->skill_name);
				if (j != DBStore::g_instance.m_createItemSpells.end())
					i->skill = j->second->spell_entry->ID;
			}
		}
		if (i->skill == triggerSpell)
		{
			if (proto->RequiredSkillRank <= *rank && proto->RequiredLevel <= game.GetLevel())
				game.UseItem(bag, slot, item, 0, 0);
			return;
		}
	}
}

bool CProfession::BuyReagent(CGame& game, uint32 item, uint32 count)
{
	if (!merchant)
		return game.Buy(item, count);
	return game.Buy(merchant, item, count);
}

uint32 CProfession::CastSpell(CGame& game, LPCTSTR s, uint32 count)
{
	SpellInfo* spell = game.GetSpell(s);
	if (spell)
	{
		if (spell->entry->RequiresSpellFocus)
		{
			WoWGUID focus = game.GetSpellFocusObject(spell->entry->RequiresSpellFocus);
			if (focus.IsEmpty())
			{
				game.Log(2, _T("No Spellfocus object found!"));
				return 0;
			}
			WoWPoint to;
			game.GetObjectPosition(focus, to);
			game.RunTo(to.x, to.y, to.z, 1.f, 10.f, false);
		}
		uint32 result = 0;
		for (int i = 0; i < count; i++)
		{
			if (game.CastSpell(spell, NULL))
				result += 1;
		}
		return result;
	}
	return 0;
}

bool CProfession::HasSkillToLearn(CGame& game)
{
	if (*skill == SKILL_RIDING)
	{
		int playerLevel = game.GetLevel();
#ifdef ERA
		int level1 = 40;
		int level2 = 60;
#else
		int level1 = 20;
		int level2 = 40;
#endif
		if (playerLevel >= level1 && *rank == 0)
			return true;
		if (playerLevel >= level2 && *rank < 150)
			return true;
		return false;
	}
	if (*rank >= *maxrank - 20)
	{
		if (*maxrank < 225)//master is special
			return true;
	}
	if (!patterns)
	{
		return false;
	}
	for (std::list<Pattern>::iterator i = patterns->begin(); i != patterns->end(); i++)
	{
		if (i->start_level > *rank)
			break;
		if (*rank >= i->start_level && *rank < i->end_level)
		{
			SpellInfo* spell = game.GetSpell(i->skill_name);
			if (!spell)
				return true;
		}
	}
	return false;
}

void CProfession::Train(CGame& game, WoWGUID& npc, uint32 trainerId, list<LearningSkill>& skills)
{
	uint32 money = game.GetCoinage();
	for (list<LearningSkill>::iterator i = skills.begin(); i != skills.end(); i++)
	{
		if (!i->entry)
			i->entry = &DBStore::g_instance.m_spells[i->spell];
		if (!i->entry)
			continue;
		for (int j = 0; j < MAX_SPELL_EFFECT; j++)
		{
			if (i->entry->Effect[j] == SPELL_EFFECT_SKILL_STEP)
			{
				if (money >= i->cost)
				{
					game.m_npc.BuySpell(npc, trainerId, i->spell);
					money -= i->cost;
				}
				break;
			}
		}
	}
	if (!patterns)
		return;
	for (list<LearningSkill>::iterator i = skills.begin(); i != skills.end(); i++)
	{
		if (!i->entry)
			i->entry = &DBStore::g_instance.m_spells[i->spell];
		if (!i->entry)
			continue;
		for (std::list<Pattern>::iterator j = patterns->begin(); j != patterns->end(); j++)
		{
			if (j->skill_name.CompareNoCase(i->entry->strDisplayName) == 0)
			{
				if (money >= i->cost)
				{
					game.m_npc.BuySpell(npc, trainerId, i->spell);
					money -= i->cost;
				}
				break;
			}
		}
	}
}
