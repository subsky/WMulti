#include "stdafx.h"
#include "WeaponMaster.h"
#include "Game.h"
#include "rapidjson/document.h"
#include <iostream>
#include <fstream>

CWeaponMaster CWeaponMaster::instance;

void CWeaponMaster::Load()
{
	CString strFile = _T("conf/WeaponMaster.json");
	std::ifstream in(strFile);
	if (!in.is_open())
		return;

	std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	in.close();

	rapidjson::Document dom;
	if (!dom.Parse(json_content.c_str()).HasParseError())
	{
		for (auto& v : dom.GetArray())
		{
			WeaponMaster wm;
			wm.entry = v["entry"].GetInt();
			wm.name = v["name"].GetString();
			for (auto& skill : v["WeaponSkills"].GetArray())
			{
				wm.WeaponSkills.push_back(skill.GetString());
			}
			all_masters.emplace(wm.entry, wm);
		}
	}
}

bool CWeaponMaster::HasSkillToLearn(CGame &game, uint32 entry)
{
	std::map<uint32, WeaponMaster>::iterator i = all_masters.find(entry);
	if (i == all_masters.end())
		return false;
	for (list<CString>::iterator j = i->second.WeaponSkills.begin(); j != i->second.WeaponSkills.end(); j++)
	{
		for (list<CString>::iterator k = game.m_fight->m_weaponSkills.begin(); k != game.m_fight->m_weaponSkills.end(); k++)
		{
			if (j->Compare(*k) == 0)
			{
				if (!game.IsSpellLearned(*j))
					return true;
				break;
			}
		}
	}
	return false;
}

void CWeaponMaster::Train(CGame& game, WoWGUID& npc, uint32 trainerId, list<LearningSkill>& skills)
{
	uint64 total = game.GetCoinage();
	list<CString>::iterator i = game.m_fight->m_weaponSkills.begin();
	for (; i != game.m_fight->m_weaponSkills.end(); i++)
	{
		for (list<LearningSkill>::iterator j = skills.begin(); j != skills.end(); j++)
		{
			if (i->Compare(j->entry->strDisplayName) == 0)
			{
				if (total > j->cost)
				{
					total -= j->cost;
					game.m_npc.BuySpell(npc, trainerId, j->spell);
				}
				break;
			}
		}
	}

}
