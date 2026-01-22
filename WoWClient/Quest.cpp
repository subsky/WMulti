#include "stdafx.h"
#include "Quest.h"
#include <vector>
#include "rapidjson/document.h"
#include "rapidjson/reader.h"
#include <iostream>
#include <fstream>


void CQuest::Load(IBotConfig *config)
{
	CGame::Load(config);
	m_botConfig = config;
	TCHAR buf[512];
	if (GetPrivateProfileString(config->m_strSection, _T("Last Quest Zone"), NULL, buf, sizeof(buf), config->m_strIniFile))
		m_strLastZone = buf;
	if (GetPrivateProfileString(config->m_strSection, _T("Last Quest Group"), NULL, buf, sizeof(buf), config->m_strIniFile))
		m_strLastGroup = buf;
	if (GetPrivateProfileString(config->m_strSection, _T("Friend"), NULL, buf, sizeof(buf), config->m_strIniFile))
		m_friend = buf;


	if (int len = GetPrivateProfileString(config->m_strSection, _T("Param"), NULL, buf, sizeof(buf), config->m_strIniFile))
	{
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
			m_allZones.push_back(p1);
			p1 = p2;
		}
	}
}
void CQuest::OnMessage(IGamePlay *pGame, int type, const WoWGUID &player, LPCTSTR strMsg)
{
} 

class CMacGrannCB : public IQuestCallback
{
public:
	static CMacGrannCB instance;
	CMacGrannCB() {};
	virtual ~CMacGrannCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (type != 1)//not run obtain item
			return false;
		//from -5654.325195, -93.367729, 418.454224
		//monster dest -5573.889648, -37.108582, 416.389313
		//hide place 
		pGame->RunTo(-5655.614258, -23.533966, 411.670898, 1.f, 0.f, false);
		uint32 health = 0;
		WoWPoint pos;
		bool frombase = false;
		WoWGUID oldicebeard;
		while (1)
		{
			if (pGame->IsDead() || pGame->IsGameEnd())
				return false;
			oldicebeard = pGame->GetObject(_T("Old Icebeard"), false);
			if (oldicebeard.IsEmpty())
			{
				Sleep(2000);
				oldicebeard = pGame->GetObject(_T("Old Icebeard"), false);
			}
			if (oldicebeard.IsEmpty())
			{
				pGame->Log(2, _T("Old Icebeard has killed?"));
			}
			else
			{
				health = pGame->GetUnitHealthPercentage(oldicebeard);
				if (health == 100)
				{
					pGame->GetUnitPosition(oldicebeard, pos);
					float dx = pos.x + 5654.325195;
					float dy = pos.y + 93.367729;
					if ((dx * dx + dy * dy) < 100.f)
					{
						frombase = true;
						Sleep(100);
						continue;
					}
					dx = pos.x + 5573.889648;
					dy = pos.y + 37.108582;
					if (dx * dx + dy * dy < 25.f)
						break;
					dx = pos.x + 5604.616211;
					dy = pos.y + 34.495155;
					if (dx * dx + dy * dy < 25.f && frombase)
						break;
					Sleep(300);
					if (frombase)
						continue;
					WoWPoint pos1;
					pGame->GetUnitPosition(oldicebeard, pos1);
					dx = pos.x + 5654.325195;
					dy = pos.y + 93.367729;
					float dx1 = pos1.x + 5654.325195;
					float dy1 = pos1.y + 93.367729;
					if (dx1 * dx1 + dy1 * dy1 > dx1 * dx1 + dy1 * dy1)
						frombase = true;
				}
			}
			break;
		}

		return pGame->OpenChest(_T("MacGrann's Meat Locker"));
	}
};
CMacGrannCB CMacGrannCB::instance;
class CBitterRivalsCB : public IQuestCallback
{
public:
	static CBitterRivalsCB instance;
	CBitterRivalsCB() {};
	virtual ~CBitterRivalsCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::TURNIN)//not run obtain item
			return false;
		IQuest* questMgr = pGame->GetQuestMgr();

		if (pGame->GetItemCount(_T("Thunder Ale")) == 0)
		{
			if (!pGame->Buy(1247, 2686, 1))
				return false;
		}
		questMgr->CompleteQuest(308);
		while (questMgr->GetQuestStatus(310) != QuestStatus::DONE)
		{
			if (pGame->IsGameEnd())
				break;
			Sleep(300);
			questMgr->CompleteQuest(310);
		}
		return true;
	}
};
CBitterRivalsCB CBitterRivalsCB::instance;
class CFrostmaneHoldCB : public IQuestCallback
{
public:
	static CFrostmaneHoldCB instance;
	CFrostmaneHoldCB() {};
	virtual ~CFrostmaneHoldCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::START)//not run obtain item
			return false;
		if (type != 10)//QUEST_OBJECTIVE_AREATRIGGER
			return false;
		if (objectId != 97)
			return false;
		bool visited = false;
		pGame->RunTo(-5641.240723, 644.638428, 385.328125, 1.f, 5.f, false);
		pGame->RunTo(-5672.516602, 650.033508, 388.085907, 1.f, 5.f, false);
		pGame->RunTo(-5697.146484, 708.047668, 391.330414, 1.f, 5.f, false);
		if (!pGame->IsGameEnd() && !pGame->IsDead())
		{
			float x, y, z;
			pGame->GetPosition(&x, &y, &z, NULL, NULL);
			if (fabs(-5697.146484 - x) < 10.f && fabs(708.047668 - y) < 10.f && fabs(391.330414 - z) < 10.f)
				visited = true;
		}
		return !visited;
	}
};
CFrostmaneHoldCB CFrostmaneHoldCB::instance;

class CMacKreelsMoonshineCB : public IQuestCallback
{
public:
	static CMacKreelsMoonshineCB instance;
	CMacKreelsMoonshineCB() {};
	virtual ~CMacKreelsMoonshineCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::ACCEPT)//
			return false;
		float x, y, z;
		pGame->GetPosition(&x, &y, &z, NULL, NULL);
		if (fabs(x + 2351.980469) > 10.f || fabs(y + 2429.725586) > 10.f || fabs(z - 74.782097) > 2.f)
		{
			if (fabs(x + 2331.465332031) > 10.f || fabs(y + 2412.533691406) > 10.f || fabs(z - 83.468750000) > 1.f)
			{
				if (fabs(x + 2322.3857f) > 10.f || fabs(y + 2414.41919f) > 10.f || fabs(z - 82.5) > 1.f)
					return false;
				WoWGUID players[10];
				float distance[10];
				list<LPCTSTR> excludes;
				if (m_friend.GetLength() > 0)
					excludes.push_back((LPCTSTR)m_friend);
				uint32 len = 10;
				if ((len = pGame->GetClosestPlayer(players, distance, len, excludes)) > 0)
					return false;
				//to the cornor

				pGame->RunTo(-2331.465332031, -2412.533691406, 83.468750000, 1.f, 0.f, false, NULL);
			}

			pGame->RunTo(-2351.980469, -2429.725586, 74.782097, 0.f, 3.f, false, NULL);
		}

		QuestStatus status;
		do {
			WoWGUID MacKreel = pGame->GetUnit(2696);
			if (!MacKreel.IsEmpty())
			{
				WoWPoint pos;
				pGame->GetUnitPosition(MacKreel, pos);
				pGame->RunTo(pos.x, pos.y, pos.z, 0.f, 3.f, false, NULL);
			}
			pGame->GetQuestMgr()->AcceptQuest(MacKreel);
			if (pGame->IsGameEnd() || pGame->IsDead())
				break;
			status = pGame->GetQuestMgr()->GetQuestStatus(647);
		} while (status != QuestStatus::COMPLETE && status != QuestStatus::IN_PROGRESS && (Sleep(300), 1));
		//jump into water
		pGame->RunTo(-2351.726562, -2431.000244, 74.985161, 0.f, 0);
		pGame->FallTo(-2361.909912, -2471.432861, -1.447661);
		pGame->RunTo(-2361.909912, -2471.432861, -1.447661, 1.f, 0);
		return true;
	}
	CString m_friend;
};
CMacKreelsMoonshineCB CMacKreelsMoonshineCB::instance;

class CDarkThreatLoomsCB : public IQuestCallback
{
public:
	static CDarkThreatLoomsCB instance;
	CDarkThreatLoomsCB() {};
	virtual ~CDarkThreatLoomsCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::TURNIN)//
			return false;
		pGame->RunTo(-4750.769531, -3394.927002, 311.032898, 1.f, 0.f, false, NULL);
		pGame->FallTo(-4757.178711, -3401.519043, 296.057617);
		//pGame->RunTo(-4751.527832, -3390.631592, 284.861298, 1.f, 0.f);
		pGame->RunTo(-4752.658203125, -3393.555664062, 284.904571533, 1.f, 0.f);
		WoWGUID obj = pGame->GetGameObject(1585);

		//m_pGame->GetQuestMgr()->CompleteQuest(280);
		//m_pGame->GetQuestMgr()->AcceptQuest(283);
		pGame->GetQuestMgr()->StartSession(obj);//complete quest 280
		if (pGame->GetQuestMgr()->GetQuestStatus(283) != QuestStatus::IN_PROGRESS)
			pGame->GetQuestMgr()->StartSession(obj);//accept quest 283

		return true;
	}
	CString m_friend;
};
CDarkThreatLoomsCB CDarkThreatLoomsCB::instance;

class CBrideofTheEmbalmerCB : public IQuestCallback
{
public:
	static CBrideofTheEmbalmerCB instance;
	CBrideofTheEmbalmerCB() {};
	virtual ~CBrideofTheEmbalmerCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::START)//
			return false;
		pGame->GetQuestMgr()->CompleteQuest(254);//Digging Through the Dirt
		WoWGUID unit;
		uint32 now = GetWoWTickCount();
		do {
			unit = pGame->GetUnit(314);
		} while (unit.IsEmpty() && (Sleep(10), 1) && (GetWoWTickCount() - now) < 5000);
		return unit.IsEmpty();
	}
};
CBrideofTheEmbalmerCB CBrideofTheEmbalmerCB::instance;

class CMorbentFelCB : public IQuestCallback
{
public:
	static CMorbentFelCB instance;
	CMorbentFelCB() {};
	virtual ~CMorbentFelCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::START)//
			return false;
		uint8 slot;
		WoWGUID offhand = pGame->GetEquipItem(_T("Morbent's Bane"), slot);
		if (!offhand.IsEmpty())
			pGame->AutoEquip();

		while (1)
		{
			if (pGame->IsGameEnd() || pGame->IsDead())
				return false;
			pGame->RunTo(-10323.992188, 360.996399, 65.269753, 1.f, 0.f);
			if (pGame->IsInCombat())
			{
				WoWGUID attacking = pGame->GetMonsterAttackMe();
				if (!attacking.IsEmpty())
					pGame->Attack(attacking, NULL);
				else
					return false;
			}
			float x, y, z;
			pGame->GetPosition(&x, &y, &z, NULL, NULL);
			if (fabs(x + 10323.992188) > 1.f || fabs(y - 360.996399) > 1.f || fabs(z - 65.269753) > 1.f)
				continue;
			WoWGUID monster = pGame->GetClosestMonster(-10316.896484, 364.275085, 65.248764, 2.f);
			if (!monster.IsEmpty())
				pGame->Attack(monster, NULL, true);
			else
				break;
		}
		WoWGUID MorbenFel = pGame->GetUnit(1200);
		if (MorbenFel.IsEmpty())
			return false;
		//
		if ((offhand = pGame->GetEquipItem(_T("Morbent's Bane"), slot)).IsEmpty())
		{
			if (!pGame->EquipItem(7297))
				return false;
			uint64 start = GetTickCount64();
			while (GetTickCount64() - start < 30000)
			{
				if (pGame->IsInCombat())
				{
					pGame->AutoEquip();
					return false;
				}
				if (pGame->IsGameEnd() || pGame->IsDead())
					return false;
				Sleep(100);
				WoWGUID monster = pGame->GetClosestMonster(-10316.896484, 364.275085, 65.248764, 2.f);
				if (!monster.IsEmpty())
					return false;
			}
		}
		offhand = pGame->GetEquipItem(_T("Morbent's Bane"), slot);
		if (offhand.IsEmpty())
			return false;
		while (1)
		{
			WoWPoint pos;
			if (!pGame->GetUnitPosition(MorbenFel, pos))
				return false;
			pGame->RunTo(pos.x, pos.y, pos.z, 1.f, 0.f, true, false, NULL);
			float x, y, z;
			pGame->GetPosition(&x, &y, &z, NULL, NULL);
			if (fabs(x - pos.x) > 1.f || fabs(y - pos.y) > 1.f || fabs(z - pos.z) > 1.f)
				continue;
			break;
		}
		pGame->UseEquipItem(offhand, slot, 0, TARGET_FLAG_SELF);
		pGame->AutoEquip();
		pGame->Attack(MorbenFel, NULL, true);
		return true;
	}
};
CMorbentFelCB CMorbentFelCB::instance;

class CTheMissingDiplomatCB : public IQuestCallback
{
public:
	static CTheMissingDiplomatCB instance;
	CTheMissingDiplomatCB() {};
	virtual ~CTheMissingDiplomatCB() {};
	bool RunObjetive(IGamePlay* pGame, uint32 action, uint32 type, uint32 objectId)
	{
		if (action != QuestAction::START && action != QuestAction::TURNIN)//
			return false;
		float bossize;
		while (1)
		{
			QuestStatus status = pGame->GetQuestMgr()->GetQuestOriginalStatus(1249);
			if (status != QuestStatus::IN_PROGRESS)
				return false;
			WoWGUID npc = pGame->GetUnit(4962);
			WoWPoint pos;
			if (!pGame->GetUnitPosition(npc, pos))
			{
				Sleep(200);
				continue;
			}
			if (pGame->IsGameEnd() || pGame->IsDead())
				return false;
			pGame->RunTo(pos.x, pos.y, pos.z, 1.f, 1.f);
			//uint32 flag, flag2, flag3, npcFlag, npcFlag2, dyncFlag;
			//if (m_pGame->GetUnitFlags(npc, flag, flag2, flag3, npcFlag, npcFlag2, dyncFlag))
			//	m_pGame->Log(5, _T("Tapoke \"Slim\" Jahn  flags:%x flags2:%x flag3:%x npcFlag:%x npcFlag2:%x dyncFlags:%x"), flag, flag2, flag3, npcFlag, npcFlag2, dyncFlag);
			if (pGame->IsUnitAttackable(npc))
			{
				pGame->Attack(npc, NULL, true);
				return false;
			}
		}

	}
};
CTheMissingDiplomatCB CTheMissingDiplomatCB::instance;


IQuestCallback* GetQuestCallback(uint32 questId)
{
	IQuestCallback* cb = NULL;
	switch (questId)
	{
	case 253:
		cb = &CBrideofTheEmbalmerCB::instance;
		break;
	case 280:
		cb = &CDarkThreatLoomsCB::instance;// (pGame, m_friend);
		break;
	case 287:
		cb = &CFrostmaneHoldCB::instance;
		break;
	case 312:
		cb = &CMacGrannCB::instance;
		break;
	case 310:
		cb = &CBitterRivalsCB::instance;
		break;
	case 647:
		cb = &CMacKreelsMoonshineCB::instance;// (pGame, m_friend);
		break;
	case 55:
		cb = &CMorbentFelCB::instance;// (pGame, m_friend);
		break;
	case 1249:
		cb = &CTheMissingDiplomatCB::instance;
		break;
	default:
		break;
	}
	return cb;
}

#include "UpdateFields.h"
BOOL CQuest::Run(IGamePlay *pGame)
{
	//pGame->RunTo(-8839.999023, 533.094666, 102.301010, 1.f, 0.f);//water
	//Sleep(10000000);
	//pGame->RunTo(-8910.310547, -134.873123, 80.436584, 1.f, 0.f);//rocks	
	/*while (true)
	{

		pGame->RunTo(-8903.789062500, -159.988815308, 81.945312500, 1.f, 0.f);
		//Sleep(3687);
		pGame->RunTo(-8817.240234, -228.768005, 82.996002, 1.f, 0.f);//rocks
		//Sleep(4622);

		pGame->RunTo(-8918.413085938, -208.382827759, 82.132812500, 1.f, 0.f);//rocks
		//Sleep(3391);
		pGame->RunTo(-8671.830078, -123.338997, 92.112999, 1.f, 0.f);//rocks

	}*/
	//	
	IQuest* questMgr = pGame->GetQuestMgr();
	//questMgr->AddQuest(0, QuestType::TAKETRANSPORT, QuestAction::ACCEPT, 176081, 1, NULL);
	//questMgr->Run();
	//questMgr->AddQuest(0, QuestType::FLIGHTMASTER, QuestAction::ACCEPT, 352, 1, NULL);
	//questMgr->Run();
	//questMgr->AddQuest(0, QuestType::FLYTO, QuestAction::ACCEPT, 2, 6, NULL);

	//questMgr->AddQuest(0, QuestType::TRAIN_PROFESSION, QuestAction::ACCEPT, 0, 1292, 393, 5565, NULL);//skinning (npc, skill type, merchant)
	//questMgr->AddQuest(0, QuestType::TRAIN_PROFESSION, QuestAction::ACCEPT, 11096, 165, 5565, NULL);//leatherworking
	//questMgr->Run();


	std::list<CString>::iterator i = m_allZones.begin();
	while (i != m_allZones.end())
	{
		if (m_strLastZone.GetLength() == 0)
		{
			SaveLastZone(*i);
			break;
		}
		if (m_strLastZone == *i)
		{
			if (m_strLastGroup != _T("-1"))
				break;

			i++;
			if (i != m_allZones.end())
			{
				SaveLastZone(*i);
				SaveLastGroup(pGame, _T(""));
				break;
			}
			else
			{
				pGame->Log(2, _T("All Quest have done!"));
				return TRUE;
			}
		}
		i++;
	}
	for (; i != m_allZones.end(); i ++)
	{
		if (pGame->IsGameEnd())
			return false;
		//load group file
		pGame->SetTrainerNpc(0);
		pGame->SetRepairNpc(0);
		pGame->SetCookNpc(0);
		pGame->SetArrowNpc(0);
		pGame->SetWeaponMaster(0);
		pGame->SetAuctioneer(0);

		LoadGroupFile(pGame, *i);
		if (i->Compare(m_strLastZone) != 0)
		{
			m_strLastZone = *i;
			SaveLastZone(m_strLastZone);
			SaveLastGroup(pGame, _T(""));
		}

		std::list<QuestGroup>::iterator j = m_questsToGo.begin();
		while (j != m_questsToGo.end())
		{
			if (m_strLastGroup.GetLength() == 0)
			{
				SaveLastGroup(pGame, j->tag);
				m_strLastGroup = j->tag;
			}

			if (m_strLastGroup == j->tag)
				break;

			//update all the quests even if we hv done it
			for (list<QuestSingle>::iterator k = j->quests.begin(); k != j->quests.end(); k++)
			{
				if (k->keepitem)
				{
					pGame->AddKeepItem(k->keepitem, k->keepcount);
					continue;
				}
				else if (k->uniqueCreature)
				{
					pGame->GetQuestMgr()->AddUniqueCreature(k->uniqueCreature);
					continue;
				}
				if (k->questId > 0 || m_strLastGroup == j->tag)
					questMgr->AddQuest(k->questId, k->prev, (QuestType)k->type, (QuestAction)k->action, k->level, k->objective, k->extraValue, k->extraValue2, GetQuestCallback(k->questId));
			}

			j++;
		}
		if (j == m_questsToGo.end())
			continue;
		do {
			pGame->Log(2, _T("start quest group %s"), (LPCTSTR)j->tag);
			uint32 doQuest = 0;
			for (list<QuestSingle>::iterator k = j->quests.begin(); k != j->quests.end(); k++)
			{
				if (k->keepitem)
				{
					pGame->AddKeepItem(k->keepitem, k->keepcount);
					continue;
				}
				else if (k->uniqueCreature)
				{
					pGame->GetQuestMgr()->AddUniqueCreature(k->uniqueCreature);
					continue;
				}
				//if (questMgr->GetQuestStatus(k->questId) != QuestStatus::DONE)
				{

					doQuest += questMgr->AddQuest(k->questId, k->prev, (QuestType)k->type, (QuestAction)k->action, k->level, k->objective, k->extraValue, k->extraValue2, GetQuestCallback(k->questId)) ? 1 : 0;
				}

			}
			if (doQuest)
				questMgr->Run();
			if (pGame->IsGameEnd())
				return false;

			j++;
			if (j != m_questsToGo.end())
			{
				SaveLastGroup(pGame, j->tag);
			}
			else
				break;
		} while (1);
	}
	pGame->Log(2, _T("Not found such Quest Zone or All Quest have done!"));
	pGame->EndGame(-1);
	return TRUE;
}
void CQuest::LoadGroupFile(IGamePlay* pGame, LPCTSTR fname)
{
	m_questsToGo.clear();
	CString strFile;
	strFile.Format(_T("conf/%s.json"), fname);
	std::ifstream in(strFile);
	if (!in.is_open()) 
	{
		pGame->Log(2, _T("Load quest file %s error!"), fname);
		return;
	}

	std::string json_content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	in.close();

	rapidjson::Document dom;
	if (!dom.Parse<rapidjson::kParseCommentsFlag>(json_content.c_str()).HasParseError())
	{
		uint8 iclass = pGame->GetClass();
		uint8 irace = pGame->GetRace();
		CString klass;
		CString race;
		switch (iclass)
		{
		case CLASS_WARRIOR:
			klass = _T("Warrior");
			break;
		case CLASS_PALADIN:
			klass = _T("Paladin");
			break;
		case CLASS_HUNTER:
			klass = _T("Hunter");
			break;
		case CLASS_ROGUE:
			klass = _T("Rogue");
			break;
		case CLASS_PRIEST:
			klass = _T("Priest");
			break;
		case CLASS_DEATH_KNIGHT:
			klass = _T("DeathKnight");
			break;
		case CLASS_SHAMAN:
			klass = _T("Shaman");
			break;
		case CLASS_MAGE:
			klass = _T("Mage");
			break;
		case CLASS_WARLOCK:
			klass = _T("Warlock");
			break;
		case CLASS_MONK:
			klass = _T("Monk");
			break;
		case CLASS_DRUID:
			klass = _T("Druid");
			break;
		}
		switch (irace)
		{
		case RACE_HUMAN:
			race = _T("Human");
			break;
		case RACE_ORC:
			race = _T("Orc");
			break;
		case RACE_DWARF:
			race = _T("Dwarf");
			break;
		case RACE_NIGHTELF:
			race = _T("Nightelf");
			break;
		case RACE_UNDEAD_PLAYER:
			race = _T("Undead");
			break;
		case RACE_TAUREN:
			race = _T("Tauren");
			break;
		case RACE_GNOME:
			race = _T("Gnome");
			break;
		case RACE_TROLL:
			race = _T("Troll");
			break;
		case RACE_GOBLIN:
			race = _T("Goblin");
			break;
		case RACE_BLOODELF:
			race = _T("Bloodelf");
			break;
		case RACE_DRAENEI:
			race = _T("Draenei");
			break;
		case RACE_WORGEN:
			race = _T("Worgen");
			break;
		}

		for (rapidjson::Value::ConstMemberIterator i = dom.MemberBegin(); i != dom.MemberEnd(); i++)
		{
			QuestGroup group;
			group.tag = i->name.GetString();
			if (group.tag.CompareNoCase(_T("RequiredLevel")) == 0)
			{
				if (pGame->GetLevel() < i->value.GetInt())
				{
					pGame->Log(2, _T("Player level is toooo low than required!"));
					return;
				}
				continue;
			}

			if (group.tag.CompareNoCase(_T("Village")) == 0)
			{
				for (auto& v : i->value.GetArray())
				{
					CString type = v["type"].GetString();
					uint32 entry = v["entry"].GetUint();;
					if (type.CompareNoCase(_T("repair")) == 0)
						pGame->SetRepairNpc(entry);
					else if (type.CompareNoCase(_T("Cook Merchant")) == 0)
						pGame->SetCookNpc(entry);
					else if (type.CompareNoCase(_T("Arrow Merchant")) == 0)
						pGame->SetArrowNpc(entry);
					else if (type.CompareNoCase(_T("WeaponMaster")) == 0)
						pGame->SetWeaponMaster(entry);
					else if (type.CompareNoCase(_T("Auctioneer")) == 0)
						pGame->SetAuctioneer(entry);
					else if (type.CompareNoCase(klass) == 0)
						pGame->SetTrainerNpc(entry);
				}
			}
			else
			{
				for (auto& v : i->value.GetArray())
				{
					QuestSingle quest;
					if (v.HasMember("KeepItem"))
					{
						quest.keepitem = v["KeepItem"].GetInt();
						quest.keepcount = v["Count"].GetInt();
						group.quests.push_back(quest);
						continue;
					}
					else if (v.HasMember("UniqueCreature"))
					{
						quest.uniqueCreature = v["UniqueCreature"].GetInt();
						group.quests.push_back(quest);
						continue;
					}

					quest.questId = v["QuestId"].GetInt();
					quest.prev = -1;
					if (v.HasMember("Prev"))
						quest.prev = v["Prev"].GetInt();
					quest.description = v["Description"].GetString();
					quest.type = v["Type"].GetInt();
					if (v.HasMember("Action"))
						quest.action = v["Action"].GetInt();
					if (v.HasMember("Level"))
						quest.level = v["Level"].GetInt();
					if (v.HasMember("Objective"))
						quest.objective = v["Objective"].GetInt();
					if (v.HasMember("ExtraValue"))//for profession train, this parameter stands for skill type, like SKILL_ALCHEMY, SKILL_BLACKSMITHING
						quest.extraValue = v["ExtraValue"].GetInt();
					if (v.HasMember("ExtraValue2"))//for profession train, this parameter stands for reagent merchant
						quest.extraValue2 = v["ExtraValue2"].GetInt();
					if (v.HasMember("class"))
						quest.klass = v["class"].GetString();
					if (quest.klass.GetLength() > 0 && klass.CompareNoCase(quest.klass) != 0)
						continue;
					if (v.HasMember("race"))
					{
						CString qrace = v["race"].GetString();
						if (qrace.GetLength() > 0)
						{
							if (qrace.MakeUpper().Find(race.MakeUpper()) == -1)
								continue;
						}
					}
					group.quests.push_back(quest);
				}
			}
			m_questsToGo.push_back(group);
		}
	}
	else
		pGame->Log(2, _T("Load quest file %s error!"), fname);
}

void CQuest::SaveLastZone(LPCTSTR lastZone)
{
	m_strLastZone = lastZone;
	WritePrivateProfileString(m_botConfig->m_strSection, _T("Last Quest Zone"), m_strLastZone, m_botConfig->m_strIniFile);
	//WritePrivateProfileString(NULL, NULL, NULL, NULL); // Flush
}
void CQuest::SaveLastGroup(IGamePlay* pGame, LPCTSTR lastGroup)
{
	pGame->Log(2, _T("Save Last Quest Group %s !"), lastGroup);
	m_strLastGroup = lastGroup;
	WritePrivateProfileString(m_botConfig->m_strSection, _T("Last Quest Group"), m_strLastGroup, m_botConfig->m_strIniFile);
	//WritePrivateProfileString(NULL, NULL, NULL, NULL); // Flush
}

///////////////////////////////////////////////////////////////////////////////
////
///////////////////////////////////////////////////////////////////////////////