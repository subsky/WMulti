#pragma once
#include <map>
#include <list>
#include "Define.h"
#include "Fight.h"

struct WeaponMaster
{
	uint32 entry;
	CString name;
	std::list<CString> WeaponSkills;
};

class CWeaponMaster
{
public:
	static CWeaponMaster instance;
	bool HasSkillToLearn(CGame& game, uint32 master);

	void Train(CGame& game, WoWGUID& npc, uint32 trainerId, list<LearningSkill>& skills);

	std::map<uint32, WeaponMaster> all_masters;
private:
	CWeaponMaster() { Load(); };
	void Load();
};

