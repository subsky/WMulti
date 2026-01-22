#include "StdAfx.h"
#include "Game.h"
#include "Fight.h"
#include "WoWDK.h"
#include "ObjectManager.h"
#include "Config.h"
#include "NPCInfo.h"
#include "DataStores/DBStore.h"
#include <mmsystem.h>
#include <algorithm>
#pragma comment(lib, "Winmm.lib")
#pragma comment(lib, "BNet.lib")

#include "LogReader.h"

CSystemListener CSystemListener::g_systemListener;
map<uint32, ItemProto *> CItemManager::g_itemprotos;
map<CString, int> CItemManager::g_keepitems;
map<CString, int> CItemManager::g_dontpickitems;

CCriticalSection CItemManager::g_cs;

CConfig CConfig::instance;

CGame::CInitial CGame::g_initial;

CGame::CInitial::CInitial()
{
	CConfig::instance.Load();
	TIMECAPS tc;

	if (timeGetDevCaps(&tc, sizeof(TIMECAPS)) != TIMERR_NOERROR)
	{
		// Error; application can't continue.
	}
	timePeriod = std::min<UINT>(std::max<UINT>(tc.wPeriodMin, 1), tc.wPeriodMax);
	timeBeginPeriod(timePeriod);
}
CGame::CInitial::~CInitial()
{
	CItemManager::Unload();
	timeEndPeriod(timePeriod);
}
void CSystemListener::OnMPQInitialized(LPCTSTR path, LPCTSTR locale)
{
	DBStore::g_instance.Initialize(path, locale);
	CItemManager::LoadConfig();
	NPCInfoMgr::instance.Initialize(path, locale);
}

CGame::CGame(IBotConfig *pConfig, ILog *pSystemLog, ILog *pLog, IGameTunnel *tunnel)
	: IBotListener(pLog, tunnel), m_pSystemLog(pSystemLog), 
	m_map(pSystemLog, this), 
	m_player(*this),
	m_object(*this), 
	m_monsterGrid(m_cs, *this),
	m_action(*this), 
	m_hClientThread(NULL), 
	m_hAssistThread(NULL), 
	m_pAssistModule(NULL),
	m_npc(*this), 
	m_world(*this), 
	m_lfg(*this), 
	m_guild(*this), 
	m_pet(*this), 
	m_quest(*this), 
	m_questMgr(*this), 
	m_taxi(*this), 
	m_profession(*this),
	m_auctionMgr(*this),
	m_chatMgr(*this)
{
	m_fight = new CFight();
	m_config.Load(pConfig);

	m_hClient = LoadLibrary(pConfig->m_strClientDll);
	m_pClient = CWoWDK::instance.CreateClient(m_hClient, pConfig, this);

	//memset(m_messagers, 0, sizeof(m_messagers));


	//RegisterMessageHandler(CMSG_BANKER_ACTIVATE, this, static_cast<MessageFunc>(&CGame::OnShowBank));


	//RegisterMessageHandler(SMSG_RAID_GROUP_ONLY, this, static_cast<MessageFunc>(&CGame::OnRaidGroupOnly));

	//RegisterMessageHandler(SMSG_CHAR_RACE_CHANGE, this, static_cast<MessageFunc>(&CGame::OnCharRaceChanged));

	m_player.RegisterMessageHandler(*this);
	m_npc.RegisterMessageHandler(*this);
	m_world.RegisterMessageHandler(*this);
	m_lfg.RegisterMessageHandler(*this);
	m_guild.RegisterMessageHandler(*this);
	m_pet.RegisterMessageHandler(*this);
	m_quest.RegisterMessageHandler(*this);
	m_taxi.RegisterMessageHandler(*this);
	m_object.RegisterMessageHandler(*this);
	m_auctionMgr.RegisterMessageHandler(*this);
	m_chatMgr.RegisterMessageHandler(*this);

	m_lootRadius = 40.f;
	m_nMinTimeSeq = -1;
	m_nLastTimeSeqTick = 0;
	m_action.ResetDatas();
	m_world.Reset(false);
	m_fight->Reset();
	m_player.Reset(false);
	m_object.Reset();
	m_monsterGrid.Reset();
	m_map.Reset();
	m_quest.Reset();
	m_questMgr.Reset();
	m_taxi.Reset();
	m_profession.Reset();
	m_auctionMgr.Reset();
	m_chatMgr.Reset();

	//LogReader reader(_T("log/Initial-1.log"), *this);
}
/*DWORD wowTick = 0;
DWORD startTick = 0;
DWORD GetWoWTickCount()
{
	if (!startTick)
		return wowTick;
	LARGE_INTEGER now = { 0 };
	QueryPerformanceCounter(&now);
	LARGE_INTEGER freq = { 0 };
	QueryPerformanceFrequency(&freq);

	DWORD dnow = (DWORD)((now.QuadPart * 1000) / freq.QuadPart);
	return dnow - startTick + wowTick;

}*/
/**/DWORD GetWoWTickCount()
{
	LARGE_INTEGER now = { 0 };
	QueryPerformanceCounter(&now);
	LARGE_INTEGER freq = { 0 };
	QueryPerformanceFrequency(&freq);

	return (DWORD)((now.QuadPart * 1000) / freq.QuadPart);
};

CGame::~CGame(void)
{
	Reset(false);
	delete m_fight;
	CWoWDK::instance.ReleaseClient(m_hClient, m_pClient);
	if (m_hClient)
		FreeLibrary(m_hClient);
}
void CGame::Reset(bool changingarea, bool waitclient)
{
	Log(2, _T("Reset Game Instance now..."));
	if (waitclient && m_hAssistThread)
	{
		m_action.m_nState |= CActionState::STATE_END;
		WaitForSingleObject(m_hAssistThread, INFINITE);
		CloseHandle(m_hAssistThread);
		m_hAssistThread = NULL;
		m_pAssistModule = NULL;
		Log(2, _T("Terminate assistant thread successfully!"));
	}
	if (waitclient && m_hClientThread)
	{
		m_action.Unlock(m_action.m_type);
		m_action.m_nState |= CActionState::STATE_END;
		WaitForSingleObject(m_hClientThread, INFINITE);
		CloseHandle(m_hClientThread);
		m_hClientThread = NULL;
		Log(2, _T("Terminate client thread successfully!"));
		m_action.Reset(CActionState::_NONE);
		//m_action.m_nState &= ~CActionState::STATE_END;
		//m_action.m_nState |= CActionState::STATE_DONTSTARTCLIENT;
		//m_action.m_nState = CActionState::STATE_NORMAL;
	}
	m_lootRadius = 40.f;
	m_nMinTimeSeq = -1;
	m_nLastTimeSeqTick = 0;
	m_trainerNpc = 0;
	m_repairNpc = 0;
	m_repairNpc2 = 0;
	m_cookNpc = 0;
	m_arrowNpc = 0;
	m_weaponMaster = 0;
	if (waitclient)
		m_action.ResetDatas();
	Log(4, _T("Reset fight now"));
	m_fight->Reset();
	Log(4, _T("Reset player now"));
	m_player.Reset(changingarea);
	Log(4, _T("Reset object now"));
	m_object.Reset();
	m_monsterGrid.Reset();
	Log(4, _T("Reset map now"));
	m_map.Reset();
	m_world.Reset(changingarea);
	m_lfg.Reset();
	if (m_pClient)
		m_pClient->Reset(changingarea);
	Log(4, _T("Reset complete!"));
	Log(3, _T("After reset, ActionType=%x"), m_action.m_type);
	//
}
void CGame::ResetData()
{
	m_profession.Reset();
}
void CGame::MarkPlayerReadyIfOnTransport()
{
	if (m_player.m_movement.m_mi.transport.guid.IsEmpty())
		return;
	if (!m_world.m_creatingWorld)
		return;
	m_object.WaitTransportTillStop(m_player.m_movement.m_mi.transport.guid);
	m_world.m_creatingWorld = false;
	StartClient();
}

void CGame::StartClient()
{
	Log(3, _T("StartClient, ActionType is %x"), m_action.m_type);
 
	ByteBuffer result;
	m_fight->LoadConfig(*this, m_player.GetClass(), m_player.GetCurrentSpec());
	m_taxi.Load();
	m_player.LearnTalent();
	m_player.MarkPlayerReady(true);
	if (m_player.m_bJustCreated)
	{
		ByteBuffer result;
		SendPacket(CMSG_COMPLETE_CINEMATIC, result);
		//m_game.SendPacket(CMSG_CONVERSATION_LINE_STARTED, result);
	}
	m_action.Unlock(CActionState::_CHANGEAREA);
	//we pickup corpse in dungeon
	m_action.Unlock(CActionState::_RELEASESPIRIT2);
	m_action.Unlock(CActionState::_RELEASESPIRIT);
	m_action.Unlock(CActionState::_CORPSE_CHANGEAREA);
	m_action.Unlock(CActionState::_USE_HOMESTONE);
	if (m_action.m_type != CActionState::_CHANGEAREA
		&& m_action.m_type != CActionState::_CORPSE_CHANGEAREA
		&& m_action.m_type != CActionState::_RELEASESPIRIT
		&& m_action.m_type != CActionState::_RELEASESPIRIT2
		&& m_action.m_type != CActionState::_USE_HOMESTONE)
	{
		if (m_pClient)
		{
			if (m_hAssistThread == NULL)
			{
				m_hAssistThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)AssistProc, this, 0, NULL);
			}
			if (m_hClientThread == NULL)
			{
				m_action.m_nState &= (~CActionState::STATE_END);
				m_pClient->OnGameCreate(this);
				m_hClientThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)ClientProc, this, 0, NULL);
			}
		}
	}
}
DWORD WINAPI CGame::AssistProc(CGame *lpGame)
{
	while (!lpGame->IsGameEnd())
	{
		lpGame->Lock();
		AssistModule *module = lpGame->GetAssistModule();
		if (module)
			module->Do(lpGame);
		lpGame->Unlock();
		Sleep(100);
	}
	return 0;
}
DWORD WINAPI CGame::ClientProc (CGame *lpGame)
{
	lpGame->MarkPlayerReadyIfOnTransport();
	lpGame->m_player.m_movement.LostControlWhenStart();
	lpGame->m_questMgr.QueryAllExistQuests();

	DWORD result = lpGame->m_pClient->Run();
	//lpGame->EndGame();
	lpGame->Log(1, _T("Game:All job has finished, Client Thread exit now!"));
	return result;
}
void CGame::OnEnter(const WoWGUID &id, LPCTSTR name)
{
	//m_action.Reset(CActionState::_READY);
	m_player.Update(id, name);
}
void CGame::OnLeave()
{
}
void CGame::OnServerSwitching()
{
	/*
	m_player.m_movement.OnServerSwitching();
	uint32 last = GetWoWTickCount();
	while (GetWoWTickCount() - last < 10000)
	{
		if (m_action.m_type == CActionState::_PICKUPCORPSE ||  m_action.m_type == CActionState::_CHANGEAREA || m_action.m_type == CActionState::_RELEASESPIRIT2)
			break;
	}*/
	
	m_action.m_nState |= CActionState::STATE_PENDING;
	m_action.Unlock(CActionState::_RUN, SMSG_CONNECT_TO);
	m_action.Unlock(CActionState::_CORPSERUN, SMSG_CONNECT_TO);

	while (m_player.m_movement.m_mi.flags & (MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD))
	{
		Sleep(1);
	}

	if (m_pClient)
		m_pClient->OnInternalMessage(this, INTERNAL_MESSAGE_WHISPER, WoWGUID(), _T("ServerSwitching"), NULL);
}
void CGame::OnServerSwitched()
{
	if (m_pClient)
		m_pClient->OnInternalMessage(this, INTERNAL_MESSAGE_WHISPER, WoWGUID(), _T("ServerSwitched"), NULL);
}
void CGame::OnClose()
{
	Reset(false);
}

void CGame::OnDeathStateUpdate(int health)
{
	if (health == 0)
	{
		m_pLog->Log(2, _T("Player is dead!"));
		PrintGameResult(IGameTunnel::RESULT_DEATH, 0);
		m_action.m_nState |= CActionState::STATE_DEAD;
	}
	else if (health > 1)//OnResurrect
	{
		m_pLog->Log(2, _T("Player is alive!"));
		m_action.m_nState &= (~CActionState::STATE_DEAD);
	}
	m_player.OnDeathStateUpdate(health);
}

void CGame::RegisterMessageHandler(OpcodeServer cmd, void *pThis, MessageFunc func)
{
	m_messagers[cmd].m_this = (IMessageHandler *)pThis;
	m_messagers[cmd].m_function = func;
}


////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
void CGame::DisableAreaTrigger(uint32 id)
{
	m_player.m_movement.DisableAreaTrigger(id);
}

BOOL CGame::ChangeArea(uint32 area)
{
	return m_world.ChangeArea(area, GetHealth() == 1) == 0;
}
BOOL CGame::ChangeArea()
{
	WorldPosition pos = m_player.GetPosition();
	float distance = 30;
	AreaTriggerEntry const *entry = m_object.GetClosestAreaTrigger(GetMapID(), m_player.GetPosition(), distance, NULL, true);
	if (!entry)
	{
		Log(2, _T("Cant find the area trigger!"));
		return false;
	}
	m_player.RunTo(0, 0, -1, -1, entry->Pos.X, entry->Pos.Y, entry->Pos.Z/*m_map.GetHeight(entry->Pos.X, entry->Pos.Y, entry->Pos.Z, entry->BoxHeight)*/, 1.0, 0.f, false, false, true, NULL);
	return m_world.ChangeArea(entry->ID, GetHealth() == 1) == 0;
}

BOOL CGame::UseHomeStone()
{
	/*
	SpellInfo *spell = GetSpell(_T("Â¯Ê¯"));
	if (spell == NULL)
		return FALSE;*/
	uint8 bag, slot;
	WoWGUID item = m_player.m_itemmanager.GetItemInfoFromInventory(_T("Hearthstone"), bag, slot);
	if (item.IsEmpty())
		return FALSE;
	WaitOutofCombat();
	if (m_player.UseItem(bag, slot, item, WoWGUID(), TARGET_FLAG_SELF, 0))
	{
		m_action.Reset64(CActionState::_USE_HOMESTONE, m_action.m_nMagic64);
		return m_action.Lock(30000) && m_action.m_nMagic != SMSG_CAST_FAILED;
	}
	return FALSE;
}
#include "Transport.h"
void CGame::ChangeTransport(const WoWGUID& transport, bool enter, uint8 seat)
{
	if (enter)
	{
		WorldPosition player = m_player.GetPosition();
		WorldPosition transportPos;
		uint32 time = GetWoWTickCount();
		uint32 mtime = time;
		if (transport.IsUnit())
		{
			if (!m_object.GetUnitPosition(transport, transportPos, NULL, 0, false))
				return;
		}
		else
		{
			if (!m_object.GetTransportPosition(transport, transportPos, time, NULL))
				return;
		}
		TransportBase::CalculatePassengerOffset(player, transportPos);
		m_player.ChangeTransport(transport, seat, player, mtime, time);
	}
	else
	{
		WorldPosition player = m_player.m_movement.m_mi.transport.pos;
		WorldPosition transportPos;
		uint32 time = GetWoWTickCount();
		uint32 mtime = time;
		if (m_player.m_movement.m_mi.transport.guid.IsUnit())
		{
			if (!m_object.GetUnitPosition(m_player.m_movement.m_mi.transport.guid, transportPos, NULL, 0, false))
				return;
		}
		else
		{
			if (!m_object.GetTransportPosition(m_player.m_movement.m_mi.transport.guid, transportPos, time, NULL))
				return;
		}
		TransportBase::CalculatePassengerPosition(player, transportPos);
		m_player.SetPosition(player.x, player.y, player.z, player.o);
		//change transport position with player position, orientation is not changed
		m_player.m_movement.m_mi.transport.pos = WorldPosition(player.x, player.y, player.z, m_player.m_movement.m_mi.transport.pos.o);
		m_player.ChangeTransport(0, seat, m_player.m_movement.m_mi.transport.pos, mtime, time);
		Log(2, _T("Starting Loading map..."));
		MapUpdate(player.x, player.y);
		Log(2, _T("Loading map end..."));
	}
}
BOOL CGame::IsOnMount()
{
	return m_player.IsOnMount();
}

BOOL CGame::GetOnMount(BOOL fly)
{
	return m_player.GetOnMount(fly);
}
BOOL CGame::Dismount()
{
	return m_player.Dismount();
}
WoWGUID CGame::GetEquipment(uint32 slot)
{
	return m_player.m_itemmanager.GetEquipment(slot);
}
BOOL CGame::IsEquipmentEnchant(uint32 slot, uint32 effect)
{
	return m_player.m_itemmanager.IsEquipmentEnchant(slot, effect);
}

SpellInfo *CGame::GetSpell(LPCTSTR spell)
{
	return m_player.GetSpell(spell);
}
BOOL CGame::IsSpellLearned(LPCTSTR spell)
{
	return m_player.m_spellMgr.IsSpellLearned(spell);
}
BOOL CGame::IsSpellLearned(uint32 spell)
{
	return m_player.m_spellMgr.GetSpell(spell) != NULL;
}

BOOL CGame::DispelSpell(const WoWGUID &target)
{
	if (m_player.m_spellMgr.m_dispelSpell)
		return m_player.m_spellMgr.Cast(m_player.m_spellMgr.m_dispelSpell, target, WoWGUID(), NULL, TARGET_FLAG_UNIT, TRUE) == SPELL_FAILED_SUCCESS;
	return FALSE;
}
BOOL CGame::CastSpell(SpellInfo *pSpell, const WoWGUID &target, BOOL wait)
{
	return m_player.CastSpell(pSpell, target, WoWGUID(), NULL, target.IsEmpty() ? TARGET_FLAG_SELF : TARGET_FLAG_UNIT, wait) == 0;
}
BOOL CGame::CastSpell(SpellInfo *pSpell, const WoWGUID &target, unsigned int type)
{
	return m_player.CastSpell(pSpell, target, WoWGUID(), NULL, type, TRUE) == 0;
}
BOOL CGame::CastSpell(SpellInfo *pSpell, WoWPoint *pos)
{
	return m_player.CastSpell(pSpell, WoWGUID(), WoWGUID(), pos, pos ? TARGET_FLAG_DEST_LOCATION : 0, TRUE) == 0;
}

BOOL CGame::CastSpell(LPCTSTR spell, const WoWGUID &target, BOOL wait)
{
	SpellInfo *spellinfo = m_player.GetSpell(spell);
	return spellinfo == NULL ? FALSE : CastSpell(spellinfo, target, wait);
}
BOOL CGame::CastSpell(uint32 spell, const WoWGUID &target, unsigned int type)
{
	if (spell >= DBStore::g_instance.m_SpellStore.GetNumRows())
		return false;
	_SpellEntry &spellentry = DBStore::g_instance.m_spells[spell];
	return m_player.m_spellMgr.Cast(spell, spellentry.GetSpellXSpellVisualId(), target, WoWGUID(0), NULL, TARGET_FLAG_SELF, TRUE) == 0;
}
struct PowerResult {
	Powers power;
	bool result;
	PowerResult() : power(Powers::MAX_POWERS), result(0) {};

} ;
BOOL CGame::CheckSpellPower(SpellInfo *spell)
{
#define MAX_POWER_INDEX 3
	_SpellPowerEntry* entry = DBStore::g_instance.m_spellPowerMap[spell->id];
	PowerResult result[MAX_POWER_INDEX];
	while (entry)
	{
		if (entry->PowerType == POWER_RUNES)//dk, special
		{
			/*if (!spell->entry->rune_cost)
				return false;
			uint32 runeCost[NUM_RUNE_TYPES];                         // blood, frost, unholy, death
			for (uint32 i = 0; i < NUM_RUNE_TYPES; ++i)
				runeCost[i] = spell->entry->rune_cost->RuneCost[i];

			runeCost[RUNE_DEATH] = 0;
			uint32 tick = GetWoWTickCount();
			for (uint32 i = 0; i < MAX_RUNES; ++i)
			{
				RuneType rune = m_player.m_runes.runes[i].CurrentRune;
				if (runeCost[rune] > 0 && ((m_player.m_runes.runeState & (1 << i)) || (tick > m_player.m_runes.runes[i].Cooldown)))
					runeCost[rune]--;
			}
			for (uint32 i = 0; i < RUNE_DEATH; ++i)
				if (runeCost[i] > 0)
					runeCost[RUNE_DEATH] += runeCost[i];

			return runeCost[RUNE_DEATH] == 0;  */                     // not sure if result code is correct
		}
		int pi = 0;
		for (; pi < MAX_POWER_INDEX; pi++)
		{
			if (result[pi].power != Powers::MAX_POWERS)
				continue;
			result[pi].power = (Powers)entry->PowerType;
			break;
		}
		ASSERT(pi < MAX_POWER_INDEX);
		if (!result[pi].result)
		{
			if (entry->RequiredAuraSpellID == 0 || m_player.m_spellMgr.m_auraPowerMap[entry->RequiredAuraSpellID])
			{
				//info.powerid = entry->ID;
				//info.powertype = entry->PowerType;
				//info.manacost = entry->ManaCost;
				//info.manacostpercentage = entry->PowerCostPct;
				uint32 index = DBStore::g_instance.m_PowersByClass[m_player.GetClass()][entry->PowerType];
				assert(index < 6);
				if ((entry->ManaCost + entry->PowerCostMaxPct * GetMaxPower(entry->PowerType) / 100) <= m_player.Regenerate((Powers)entry->PowerType, index)/*GetPower(spell->powertype)*/)
					//return 0;
					result[pi].result = true;

			}
		}
		entry = entry->next;
	}
	for (int i = 0; i < MAX_POWER_INDEX; i++)
	{
		if (result[i].power != Powers::MAX_POWERS && !result[i].result)
			return false;
	}
	return true;
}

int CGame::GetAuras(Aura* auras, int len)
{
	Lock();
	//for (list<Aura>::iterator i = m_player.m_player->_auras.begin(); i != m_player.m_player->_auras.end(); i ++)
	//	auras.push_back(*i);
	int result = min(len, (int)m_player.m_player->_auraCount);
	memcpy(auras, m_player.m_player->_auras, result * sizeof(Aura));
	Unlock();
	return result;
}
BOOL CGame::HasAura(const WoWGUID& target, LPCTSTR aura)
{
	return m_object.HasAura(target, aura);
}

int CGame::GetAuras(const WoWGUID &target, Aura* auras, int len)
{
	return m_object.GetAuras(target, auras, len);
}
int CGame::GetTotems(Aura* auras, int len)
{
	return m_object.GetTotem(GetID(), auras, len);
}
WoWGUID CGame::HasPet(const WoWGUID &owner, LPCSTR spellName)
{
	return m_object.HasPet(owner, spellName);
}
WoWGUID CGame::HasGuardianPet()
{
	return m_player.m_player->m_unitData.Summon;
}

BOOL CGame::HasPet(const WoWGUID &owner, uint32 entryid)
{
	return m_object.HasPet(owner, entryid);
}
void CGame::PetAction(uint32 spell, uint32 flag, const WoWGUID &target, const WoWPoint *pos)
{
	m_pet.PetAction(spell, flag, target, pos);
}

void CGame::CheckAuras() 
{
	m_fight->CheckAuras(*this); 
}
void CGame::PrepareFight() 
{ 
	m_fight->Prepare(*this); 
}
uint32 CGame::GetGroupWoWGUIDs(WoWGUID* guids, int maxCount)
{
	WoWGUID pet;
	int size = 0;
	Group& group = GetWorkingGroup();
	if (group.id.IsEmpty() || group.members.size() == 0)
	{
		if (size + 1 < maxCount)
			guids[size++] = GetID();
		if (size + 1 < maxCount && !(pet = HasGuardianPet()).IsEmpty())
			guids[size++] = pet;
	}
	else
	{
		Lock();
		for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
		{
			if (size + 1 < maxCount)
				guids[size++] = i->guid;
			WoWObject* object = m_object.Find(i->guid);
			if (size + 1 < maxCount && object && !(pet = ((Player *)object)->m_unitData.Summon).IsEmpty())
				guids[size++] = pet;
		}
		Unlock();
	}
	return size;
}

WoWGUID CGame::NeedAssist(BOOL includeThreat)
{
	//10: group was 5 member and their 5 pets
	const WorldPosition &pos = m_player.GetPosition();
	WoWGUID players[10];
	int size = GetGroupWoWGUIDs(players, 10);
	if (!m_player.m_assistingNpc.IsEmpty())
		players[size++] = m_player.m_assistingNpc;
	int minlevel = GetLevel() - 6;
	if (minlevel < 0)
		minlevel = -1;
	int maxlevel = GetLevel() + 3;
	WoWGUID result;
	m_object.GetClosestMonster(NULL, NULL, pos, 10000, minlevel, maxlevel, players, size, includeThreat, &result, m_player.m_excludesCallback);
	return result;
}
WoWGUID CGame::NeedAssistAllMonsters(BOOL includeThreat)
{
	//10: group was 5 member and their 5 pets
	const WorldPosition& pos = m_player.GetPosition();
	WoWGUID players[10];
	int size = GetGroupWoWGUIDs(players, 10);
	if (!m_player.m_assistingNpc.IsEmpty())
		players[size++] = m_player.m_assistingNpc;
	int minlevel = -1;
	WoWGUID result;
	m_object.GetClosestMonster(NULL, NULL, pos, 10000, minlevel, -1, players, size, includeThreat, &result, m_player.m_excludesCallback);
	return result;
}
WoWGUID CGame::GetAttackingTargetWhileAssist(float tonpcRadis)
{
	if (m_player.m_assistingNpc.IsEmpty())
		return 0;
	WoWGUID players[10];
	int size = GetGroupWoWGUIDs(players, 10);
	return m_object.GetAttackingTargetWhileAssist(tonpcRadis, m_player.m_assistingNpc, players, size);
}

BOOL CGame::IsMonsterTargetUs(const WoWGUID& unit)
{
	WoWGUID players[10];
	int size = GetGroupWoWGUIDs(players, 10);
	WoWGUID target = m_object.GetUnitTarget(unit);
	if (target.IsEmpty())
		return FALSE;
	for (int i = 0; i < size; i++)
		if (target == players[i])
			return TRUE;
	return FALSE;
}
bool CGame::IsNotTargetMe(const WoWGUID& unit)
{
	WoWGUID targettarget = m_object.GetUnitTarget(unit);
	return !targettarget.IsEmpty() && targettarget != unit && targettarget != GetID();
}

class AssistCallback : public RunningCallback
{
private:
	CGame *m_pGame;
	IGamePlay *m_pGamePlay;
	WoWGUID m_assisted;
	uint32 m_lastState;
	StopAssistCallback *m_cb;
public:
	AssistCallback(CGame *pGame, IGamePlay *play, WoWGUID assisted, StopAssistCallback *cb) : m_pGame(pGame), m_pGamePlay(play), m_assisted(assisted), m_cb(cb), m_lastState(0) {};
	bool Callback(float &x, float &y, float &z)
	{
		m_pGame->Lock();
		WoWObject *wow = m_pGame->m_object.Find(m_assisted);
		WoWGUID target;
		if (wow)
			target = wow->ToUnit()->GetTarget();;
		m_pGame->Unlock();
		uint32 health;
		bool stop = false;
		if (!target.IsEmpty() && m_pGame->m_object.GetUnitHealth(target, health) && health > 0 && m_pGame->IsAttackable(target))
			stop = true;
		Group &group = m_pGame->GetWorkingGroup();
		if (!group.IsPlayerConnected(m_assisted))
			stop = true;
		if (stop == true || (m_cb && m_cb->Callback(m_pGamePlay)))
		{
			m_pGame->GetPosition(&x, &y, &z, NULL, NULL);
			return true;
		}

		uint32 current = GetWoWTickCount();
		bool fromGroupState = (current - m_lastState) > 10000;
		WoWPoint pos = m_pGame->GetPlayerPosition(m_assisted, fromGroupState);
		if (pos.x != 0.f || pos.y != 0.f || pos.z != 0.f)
		{
			x = pos.x;
			y = pos.y;
			z = pos.z;
			m_pGame->Log(5, _T("assisted player position:%f %f %f"), x, y, z);
			if (fromGroupState)
				m_lastState = current;
			return true;
		}
		m_pGame->Log(5, _T("Not found player position"));
		return false;
	};
};
WoWPoint CGame::GetPlayerPosition(const WoWGUID &player, bool &fromGroupState)
{
	WorldPosition pos;
	WoWPoint result;
	if (m_object.GetUnitPosition(player, pos, NULL, 0, false))
	{
		result.x = pos.x;
		result.y = pos.y;
		result.z = pos.z;
		fromGroupState = false;
	}
	else if (fromGroupState)
		result = m_player.m_groupMgr.GetMemberPosition(player);
	return result;
}

void CGame::AssistPlayer(const WoWGUID &player, StopAssistCallback *cb)
{
	m_bStopAssist = false;
	WoWPoint pos;
	uint32 last = 0;
	map<WoWGUID, uint32> failed;
	AssistCallback callback(this, this, player, cb);
	while (!m_bStopAssist)
	{
		if (IsTimerOut() || IsGameEnd())
			return;
		if (IsDead() != 0)
			return;
		if (cb && cb->Callback(this))
		{
			Log(2, _T("Assist player: callback stop it!"));
			return;
		}
		WoWGUID target;
		Lock();
		WoWObject *wow = m_object.Find(player);
		if (wow)
			target = ((Player *)wow)->m_unitData.Target;
		Unlock();
		uint32 health;
		if (!target.IsEmpty() && failed.find(target) == failed.end() && IsAttackable(target) && m_object.GetUnitHealth(target, health) && health > 0 && (!cb || cb->AssistAttack(this, target)))
		{
			int attack_result = 0;
			if ((attack_result = Attack(target, NULL, true)) == 3)
			{
				failed[target] = 0;
				if (m_player.m_excludesCallback)
					m_player.m_excludesCallback->UpdateFailed(target);
			}
			if (attack_result != 0)
				Log(2, _T("Assist attack failed:%d"), attack_result);
		}
		else
			Sleep(100);
		Group &group = GetWorkingGroup();
		if (!group.IsPlayerConnected(player))
		{
			Sleep(100);
			continue;
		}
		bool fromGroupState = true;
		pos = GetPlayerPosition(player, fromGroupState);
		if (pos.x != 0.f || pos.y != 0.f || pos.z != 0.f)
		{
			if (m_player.GetDistance2d(pos.x, pos.y) < 0.5f)
			{
				Sleep(100);
				continue;
			}
			m_player.m_movement.RunTo(NULL, NULL, -1, -1, m_player.m_excludesCallback, pos.x, pos.y, pos.z, 1.f, 0.f, false, false, true, &callback);
		}
	}

}
bool CGame::AssistPlayerOneTarget(const WoWGUID &player, StopAssistCallback *cb)
{
	WoWGUID target;
	while (1)
	{
		if (IsTimerOut() || IsGameEnd())
			return true;
		if (IsDead() != 0)
			return true;
		if (cb && cb->Callback(this))
		{
			Log(2, _T("Assist player: callback stop it!"));
			return true;
		}
		Lock();
		WoWObject *wow = m_object.Find(player);
		if (wow)
			target = ((Player*)wow)->m_unitData.Target;
		Unlock();
		if (!wow)
		{
			Log(2, _T("not found the player to assist"));
			return false;
		}
		uint32 health;
		if (!target.IsEmpty() && IsAttackable(target) && m_object.GetUnitHealth(target, health) && health > 0 && (!cb || cb->AssistAttack(this, target)))
		{
			if (Attack(target, NULL, false) == 3 && m_player.m_excludesCallback)
				m_player.m_excludesCallback->UpdateFailed(target);
			return true;
		}
		else
			Sleep(100);
	}
}

uint32 CGame::GetRange()
{
	return m_fight->m_range;
}

int CGame::GetHealthPercentage()
{
	return m_player.GetHealthPercentage();
}
int CGame::GetManaPercentage()
{
	return m_player.GetManaPercentage();
}
int CGame::GetMana()
{
	return GetPower(m_player.m_player->GetPowerType());
}
int CGame::GetPower()
{		
	uint8 klass = m_player.GetClass();
	Powers type;
	switch (klass)
	{
	case CLASS_PALADIN:
		type = POWER_HOLY_POWER;
		break;
	case CLASS_WARRIOR:
	case CLASS_ROGUE:
		type = POWER_COMBO_POINTS;
		break;
	case CLASS_PRIEST:
		type = POWER_INSANITY;
		break;
	case CLASS_DEATH_KNIGHT:
		type = POWER_RUNES;
		break;

	default:
		return 0;
	}
	return GetPower(type);
}
int CGame::GetPower(uint32 type)
{
	uint8 klass = m_player.GetClass();
	uint32 index = MAX_POWERS;
	if (type >= MAX_POWERS)
		return 0;
	if (klass == CLASS_DEATH_KNIGHT && type == POWER_RUNES)
		return m_player.m_runes.runeState;
	index = DBStore::g_instance.m_PowersByClass[klass][type];
	if (index == MAX_POWERS)
		return 0;
	assert(index < 6);
	return m_player.m_player->m_unitData.Power[index];
	;
}
int CGame::GetMaxPower(uint32 type)
{
	uint8 klass = m_player.GetClass();
	uint32 index = MAX_POWERS;
	if (type >= MAX_POWERS)
		return 0;
	if (klass == CLASS_DEATH_KNIGHT && type == POWER_RUNES)
		return 2;
	index = DBStore::g_instance.m_PowersByClass[klass][type];
	if (index == MAX_POWERS)
		return 0;
	assert(index < 6);
	return m_player.m_player->m_unitData.MaxPower[index];
}
int CGame::GetPower(uint32 index, uint32 type)
{
	//return type ? GetPower(type) : m_player.GetPower(index);
	return GetPower(type);
}
int CGame::GetMaxPower(uint32 index, uint32 type)
{
	//return type ? GetMaxPower(type) : m_player.GetMaxPower(index);
	return GetMaxPower(type);
}
WoWGUID CGame::GetUnitTarget(const WoWGUID &target)
{
	return m_object.GetUnitTarget(target);
}
int CGame::GetUnitHealth(const WoWGUID &target)
{
	uint32 health = 0;
	m_object.GetUnitHealth(target, health);
	return health;
}
int CGame::GetUnitHealthPercentage(const WoWGUID &target)
{
	return m_object.GetUnitHealthPercentage(target);
}
int CGame::GetUnitMana(const WoWGUID &target)
{
	uint32 mana = 0;
	m_object.GetUnitMana(target, mana);
	return mana;
}
int CGame::GetUnitManaPercentage(const WoWGUID &target)
{
	return m_object.GetUnitManaPercentage(target);
}
uint32 CGame::GetMonsterAttackMeCount(const WoWGUID target, uint32* enemyHealth)
{
	return m_object.GetMonsterAttackMeCount(target, enemyHealth);
}
bool CGame::GetUnitPosition(const WoWGUID& target, WoWPoint& point, float* size)
{
	WorldPosition pos;
	bool result = m_object.GetUnitPosition(target, pos, size, 0, false);
	point.x = pos.x;
	point.y = pos.y;
	point.z = pos.z;
	return result;
}
bool CGame::GetObjectPosition(const WoWGUID & target, WoWPoint & point, float* size)
{
	WorldPosition pos;
	bool result = m_object.GetObjectPosition(target, pos, size);
	point.x = pos.x;
	point.y = pos.y;
	point.z = pos.z;
	return result;
}
float CGame::GetDistanceToUnit(const WoWGUID &unit)
{
	return m_player.GetDistance2d(unit, true, true);
}

int CGame::GetMinDurability()
{
	return m_player.m_itemmanager.GetMinDurability();
}
int CGame::GetAttackingMeCount()
{
	return m_object.GetMonsterAttackMeCount(GetID(), NULL);
}

class Kill5MonstersExcludeCallback : public MonsterExcludeCallback
{
public:
	Kill5MonstersExcludeCallback(MonsterExcludeCallback *pOld) : m_pOld(pOld) {};
	virtual bool Callback(IGamePlay *pGame, const WoWGUID &monster, bool loot)
	{
		if (m_pOld && m_pOld->Callback(pGame, monster, loot))
			return true;
		if (failedMonster.find(monster) != failedMonster.end())
			return true;
		if (foundMonster.find(monster) != foundMonster.end())
			return true;
		return false;
	};
	virtual void UpdateFailed(const WoWGUID &monster)
	{
		if (m_pOld)
			m_pOld->UpdateFailed(monster);
		failedMonster[monster] = 0;
	};
	void Remove(const WoWGUID& monster)
	{
		failedMonster.erase(monster);
		foundMonster.erase(monster);
	}

	MonsterExcludeCallback *m_pOld;
	map<WoWGUID, uint32> failedMonster;
	map<WoWGUID, uint32> foundMonster;
};


#include "Path/PathGenerator.h"
BOOL CGame::KillClosestMonster(list<uint32> *lids, list<LPCTSTR> *names, int nRadius, int nMinLevel, int nMaxLevel)
{
	const WorldPosition &pos = m_player.GetPosition();
	WoWGUID unit;
	//map<WoWGUID, uint32> excludes;
	WorldPosition upos;
	WoWGUID lastMonster;
	uint32 compareCount = 5;
	list<PathGenerator *> pgs;
	Kill5MonstersExcludeCallback monstersExclude(m_player.m_excludesCallback);
	list<WoWGUID> targets;
	//if (pfailedMonsters)
	//	failedMonster = *pfailedMonsters;
	int result = 1;
	while (true)
	{
		result = 1;
		if (IsTimerOut())
		{
			Log(3, _T("KillClosestMonster time out"));
			return TRUE;
		}
		if (IsGameEnd())
			return FALSE;
		if (m_action.IsActionEnd())
			break;
		monstersExclude.foundMonster.clear();
		for (int i = 0; i < compareCount;  i++)
		{
			if (!m_object.GetClosestMonster(lids, names, pos, nRadius, nMinLevel, nMaxLevel, NULL, 0, false, &unit, &monstersExclude, &upos))
				break;
			PathGenerator *pg = new PathGenerator(m_cs, m_map, pos.x, pos.y, pos.z, upos.x, upos.y, upos.z);
			pg->BuildPolyPath();
			pgs.push_back(pg);
			monstersExclude.foundMonster[unit] = 0;
			targets.push_back(unit);
		}
		uint32 minPath = 100;
		unit = 0;
		list<PathGenerator *>::iterator bestPG = pgs.end();
		list<PathGenerator *>::iterator j = pgs.begin();
		list<WoWGUID>::iterator i = targets.begin();
		for (; j != pgs.end(); i ++, j ++)
		{
			if (*j == NULL)
				continue;
			if ((*j)->GetPathType() == PATHFIND_NORMAL)
			{
				if ((*j)->GetPolyLength() < minPath)
				{
					minPath = (*j)->GetPolyLength();
					bestPG = j;
					unit = *i;
				}
			}
			else
				monstersExclude.UpdateFailed(*i);
		}
		if (bestPG != pgs.end() && !unit.IsEmpty())
		{
			CreatureTemplate *ct = m_object.GetCreatureTemplate(m_object.GetObjectEntryId(unit), false);
			if (ct)
			{
				Log(2, _T("got monster %s, start attack it!"), ct->strName);
			}
			result = Attack(unit, NULL, false);
			Log(3, _T("attack result %d"), result);
		}
		else
			Log(3, _T("no monster attackable!"));

		for (list<PathGenerator *>::iterator i = pgs.begin(); i != pgs.end(); i ++)
		{
			if (*i)
				delete *i;
		}
		/*if (targets.size() > failedMonster.size())
		{
			if (unit.IsEmpty())//no path found
				break;
		}*/
		pgs.clear();
		//excludes.clear();
		targets.clear();
		if (result != 3)
			break;
		monstersExclude.UpdateFailed(unit);
	}
	//if (fnUpdate)
	//	fnUpdate(pfailedMonsters, &failedMonster);
	return result == 0;
}
bool CGame::Pull(const WoWGUID &target)
{
	WorldPosition upos;
	if (!m_object.GetUnitPosition(target, upos, NULL, 0, false))
		return false;
	m_player.SetFace(upos.x, upos.y);
	return m_fight->Fight(*this, target, m_player.m_player->GetDistance2d(upos.x, upos.y));
}
void CGame::SetGridTarget(const WoWGUID& target)
{
	WoWGUID oldTarget = m_monsterGrid.GetTarget();
	if (oldTarget == target)
		return;
	m_cs.Lock();
	WoWObject* o = oldTarget.IsEmpty() || oldTarget.GetTypeId() == TYPEID_PLAYER || oldTarget.GetTypeId() == TYPEID_ACTIVE_PLAYER ? NULL : m_object.Find(oldTarget);
	Unit* old = o == NULL ? NULL : dynamic_cast<Unit*>(o);
	o = target.IsEmpty() || target.GetTypeId() == TYPEID_PLAYER || target.GetTypeId() == TYPEID_ACTIVE_PLAYER ? NULL : m_object.Find(target);
	Unit* unit = o == NULL ? NULL : dynamic_cast<Unit*>(o);

	m_monsterGrid.SetTarget(unit, old);
	m_cs.Unlock();
}
void CGame::UpdateMonstersPositions()
{
	m_monsterGrid.UpdateMonstersPositions();
}
BOOL CGame::IsMeleer(const WoWGUID& target)
{
	/*BOOL melee = true;
	CreatureTemplate* ct = m_object.GetCreatureTemplate(target.GetEntry(), true);
	if (ct)
	{
		if (ct->name.find("Headhunter", 0) != string::npos)
			melee = false;
	}
	Lock();
	Unit* unit = (Unit*)m_object.Find(target);
	if (unit)
	{
		if (melee)//if not headhunter
			melee = unit->IsMeleeAttacker();
	}
	Unlock();
	return melee;*/
	return m_object.MaxSpellRadius(target) <= 5.f;
}

void CGame::InstantFight(const WoWGUID &target, float distance, bool facing)
{
	m_fight->InstantFight(*this, target, distance, facing, m_player.m_lastcastick);
}
void CGame::InstantHeal(const WoWGUID &target, float distance)
{
	m_fight->InstantHeal(*this, target, distance, m_player.m_lastcastick);
}

#include "Path/FleePathGenerator.h"
bool CGame::GetSafeMonsterObject(map<uint32, uint32>* lid,
	map<uint32, uint32>* objects,
	map<WoWGUID, uint64>* excludes,
	const WorldPosition& from,
	float radius,
	WoWGUID* result)
{
	UpdateMonstersPositions();

	dtNavMeshQuery* _navMeshQuery = dtAllocNavMeshQuery();
	FleeQueryFilter filter(m_monsterGrid, _navMeshQuery->getNodePool(), excludes);
	filter.otypes = objects;
	filter.utypes = lid;
	filter.radius = SAFE_DANGER_RADIUS;
	//m_monsterGrid.SetDestPos(NULL);

	if (dtStatusFailed(_navMeshQuery->init(MapStorageMgr::g_instance.LoadMap(m_map.GetMapId())->GetNavMesh(), 4096)))
	{
		dtFreeNavMeshQuery(_navMeshQuery);
		Log(1, _T("PathInfo navMeshQuery failed to init"));
		return false;
	}
	float point[VERTEX_SIZE] = { from.y, from.z, from.x };
	float extents[VERTEX_SIZE] = { 3.0f, 5.0f, 3.0f };    // bounds of poly search area
	float closestPoint[VERTEX_SIZE] = { 0.0f, 0.0f, 0.0f };
	dtPolyRef polyRef = NULL;
	if (dtStatusSucceed(_navMeshQuery->findNearestPoly(point, extents, &filter, &polyRef, closestPoint, NULL)) && polyRef != INVALID_POLYREF)
	{	
		Lock();
		if (dtStatusSucceed(_navMeshQuery->findSafeObject(polyRef, point, radius, &filter)))
		{
			*result = filter.obj;
			dtFreeNavMeshQuery(_navMeshQuery);
			Unlock();
			Log(5, _T("GetSafeMonsterObject got result"));
			return true;
		}
		Unlock();
	}
	if (_navMeshQuery)
		dtFreeNavMeshQuery(_navMeshQuery);
	return false;

}

bool CGame::Flee(bool kite)
{
	if (!m_player.m_movement.Flee(75.f, kite))
		return false;
	/*WoWGUID attackingme = this->NeedAssistAllMonsters(true);
	if (!attackingme.IsEmpty())
	{
		WoWPoint objpos;
		if (!(GetObjectPosition(attackingme, objpos)))
		{
			Log(2, _T("got trace unit pos error!"));
			return true;
		}
		uint32 danger = 0;
		if (!IsDangerAround(objpos.x, objpos.y, objpos.z, false, &danger))
			m_player.m_movement.TraceUnit(attackingme, m_fight->m_range);
	}*/
	TakeRest(true);
	return true;
}
BOOL CGame::IsDangerAround(float x, float y, float z, bool isgameobject, uint32* score)
{
	uint32 danger = m_monsterGrid.IsDangerAround(x, y, z, isgameobject ? MONSTER_GRID_SIZE + 10.f : MONSTER_GRID_SIZE);
	if (score)
		*score = danger;
	return Unit::IsDangerous(danger, GetHealth());
}

void CGame::InitialAttack(WoWGUID monster)
{

}
#include "path/VMap/VMapFactory.h"
WoWGUID CGame::TryPull(WoWGUID& target, bool forcekill)
{
	WorldPosition upos;
	float bossize;
	if (!m_object.GetUnitPosition(target, upos, &bossize, 0, false) && !m_object.GetObjectPosition(target, upos, &bossize))
	{
		Log(2, _T("Get unit:%I64x %I64x position error!"), target._high, target._low);
		return RUN_RESULT_SUCCEED;
	}
	float distanceToMonster = 0.f;
	if (fabsf(m_player.GetPosition().z - upos.z) < 5.f && (distanceToMonster = m_player.m_player->GetDistance2d(upos.x, upos.y)) < 5.f)
	{
		Log(2, _T("Target is close to me, no need to pull!"), target);
		return RUN_RESULT_SUCCEED;
	}
	WaitOutofCombat(3000);
	/*if (IsInCombat())
	{
		Log(3, _T("Pull still in combat!"));
		m_monsterGrid.UpdateCloseMonstersPositions();
		if (IsDangerAround(upos.x, upos.y, upos.z, false, NULL))
			return RUN_RESULT_DANGER_AROUND;
		return RUN_RESULT_SUCCEED;
	}*/
	//bool melee = IsMeleer(target);
	bool neutral = false;
	uint32 targetlevel = 0;
	CreatureTemplate* ct = m_object.GetCreatureTemplate(target.GetEntry(), true);
	if (ct)
	{
		/*if (ct->name.find("hunter", 0) != string::npos
			|| ct->name.find("Rifle", 0) != string::npos)
			melee = false;*/
		Log(2, _T("Pulling %s"), ct->strName);
	}
	uint32 level = GetLevel();
	float pull_distance = 5.f;
	float scortRadius = 0.f;
	Lock();
	Unit* unit = (Unit*)m_object.Find(target);
	if (unit)
	{
		//if (melee)//if not headhunter
		//	melee = unit->IsMeleeAttacker();
		targetlevel = unit->GetLevel();
		neutral = unit->IsNeutral();
		pull_distance = scortRadius = unit->GetScortRadius(level);
	}
	Unlock();
	//if (neutral)
	//	return RUN_RESULT_SUCCEED;
	if (GetClass() == CLASS_WARRIOR || GetClass() == CLASS_ROGUE)
	{
		if (/*!melee || */(level > targetlevel && level - targetlevel > 5))//if not melee, bot will run to the melee range
		{
			Log(2, _T("Pull: target is not melee or is far lower than me"));
			pull_distance = m_fight->m_range;
			//return RUN_RESULT_SUCCEED;
		}
		else
		{
			WoWGUID range = m_player.m_itemmanager.GetEquipment(EQUIPMENT_SLOT_RANGED);
			if (!range.IsEmpty())
			{
				ItemProto* proto = m_player.m_itemmanager.GetItemProto(range);
				uint32 ready = 0;
				uint32 ammoId = GetAmmoId();
				if (proto->SubClass == ITEM_SUBCLASS_WEAPON_BOW 
					|| proto->SubClass == ITEM_SUBCLASS_WEAPON_CROSSBOW)
					ready = GetProjectileItemId(ITEM_SUBCLASS_ARROW);
				else if (proto->SubClass == ITEM_SUBCLASS_WEAPON_GUN)
					ready = GetProjectileItemId(ITEM_SUBCLASS_BULLET);
				else if (proto->SubClass == ITEM_SUBCLASS_WEAPON_THROWN)
					ready = 1;
				if (ready)
					pull_distance = 28.f;
			}

		}
	}
	else
		pull_distance = m_fight->m_range;

	Log(3, _T("Run to pull distance %f!"), pull_distance);
	WoWGUID runResult = RUN_RESULT_SUCCEED;
	bool stepMode = m_player.m_movement.m_stepMode;
	bool targetchanged = false;

	if (distanceToMonster < 25.f && fabsf(m_player.GetPosition().z - upos.z) < 5.f)
	{
		Dismount();
		m_player.m_movement.SetStepMode(true);
	}

	uint32 flags = 0, flags2 = 0;
	m_object.GetUnitFlag(target, flags, flags2);
	uint32 incombat = (flags & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)) ? GetWoWTickCount() : 0;

	while (!(flags & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)) &&
		((runResult = m_player.RunTo(target, false, pull_distance, true, true, !m_player.m_protectOther, true, !forcekill)) == WoWGUID(1) || runResult.IsCreature()))
	{
		m_object.GetUnitFlag(target, flags, flags2);

		if (runResult.IsCreature() && runResult != target && !targetchanged)
		{
			targetchanged = true;
			//if original target is in combat, we dont make change
			if (!(flags & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)))
			{
				/*if (m_object.GetUnitFlag(runResult, flags, flags2) && (flags & (UNIT_FLAG_IN_COMBAT| UNIT_FLAG_PET_IN_COMBAT)))
				{
					Log(2, _T("found other monster while we are pulling, must clear it!"));
					m_player.m_movement.SetStepMode(stepMode);
					return runResult;
				}*/
				uint32 flags22, flags222;
				m_object.GetUnitFlag(runResult, flags22, flags222);
				if ((flags22 & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT))
					|| m_player.GetDistance(target) > m_player.GetDistance(runResult))
				{
					Log(2, _T("As pull run return different monster, change the target.!"));
					//as target changed, here we change it
					target = runResult;
					flags = flags22;
				}
			}
		}
		WoWGUID me = GetID();
		if (!(flags & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)))
		{
			if (IsGameEnd() || IsDead())
			{
				m_player.m_movement.SetStepMode(stepMode);
				return runResult;
			}

			std::list<WoWGUID> attackingme;
			m_object.GetMonsterAttackme(me, target, attackingme);
			if (attackingme.size() > 0)
			{
				Log(2, _T("while we are pulling, found other monster attack me!"));
				target = *attackingme.begin();
				break;
			}

			if (!m_object.GetUnitPosition(target, upos, NULL, 0, false))
			{
				m_player.m_movement.SetStepMode(stepMode);
				return runResult;
			}
			float d = m_player.m_player->GetDistance2d(upos.x, upos.y);
			if (d <= m_fight->m_range)
			{
				Log(3, _T("Pull target: Get enough closer %f"), d);
				m_player.m_movement.SetStepMode(stepMode);
				return RUN_RESULT_SUCCEED;
			}
			if (d < 30.f && d > 15.f && !targetchanged)
			{
				WorldPosition mypos = m_player.GetPosition();
				WoWGUID othermonster = m_monsterGrid.GetMonsterOnThePath(mypos.x, mypos.y, mypos.z, upos.x, upos.y, upos.z, m_object.GetUnitLevel(target));
				if (!othermonster.IsEmpty())
				{
					targetchanged = true;
					Log(3, _T("Pull target: found other monster between us, clear them first"));
					target = othermonster;
					continue;
				}
			}
			list<WoWGUID> arounds;
			m_object.GetHostileMonsters(upos, scortRadius + 5.f, 6.f, arounds);
			if (arounds.size() == 0)
			{
				if (pull_distance <= m_fight->m_range)
				{
					m_player.m_movement.SetStepMode(stepMode);
					return RUN_RESULT_SUCCEED;
				}
				Log(2, _T("before combat:Only the target monster around, attack it directly"));
				//m_player.m_movement.SetStepMode(stepMode);
				//return RUN_RESULT_SUCCEED;
				pull_distance = m_fight->m_range;
				continue;
			}

			if (!m_fight->Pull(*this, target, d))
			{
				if (neutral)
				{
					//m_player.m_movement.SetStepMode(stepMode);
					//return runResult;
				}
				if (!neutral && pull_distance <= 20.f)
				{
					uint32 now = GetWoWTickCount();
					while (!(flags & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)))
					{
						WoWGUID attackingme;
						if (/*!targetchanged && */!(attackingme = NeedAssistAllMonsters(true)).IsEmpty())
						{
							target = attackingme;
							flags |= UNIT_FLAG_IN_COMBAT;
							//targetchanged = true;
							break;
						}
						Sleep(50);
						m_object.GetUnitFlag(target, flags, flags2);
						if (GetWoWTickCount() - now > 500)
							break;
					}
				}

				m_player.m_movement.SetStepMode(true);
				pull_distance -= 4.f;
				if (pull_distance < 5.f)
					pull_distance = 5.f;
				Log(3, _T("Pull target: Get more closer %f"), pull_distance);
			}
			else
			{
				m_player.m_movement.MoveToSafeFightGround(target, 5.f, 40.f, false, false, true);
				//wait target info update
				uint64 now = GetWoWTickCount();
				bool targetme = false;
				while (GetWoWTickCount() - now < 2000)
				{
					if (targetme = (m_object.GetUnitTarget(target) == GetID()))
						break;
					Sleep(20);
				}
				if (targetme)
					break;
			}
			Sleep(50);
		}
	}
	if (m_object.GetUnitFlag(target, flags, flags2) && (flags & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)))
	{
		if (incombat == 0)
			incombat = GetWoWTickCount();
		uint32 startTick = incombat;
		//bool pulled = false;
		const WorldPosition& pos = m_player.GetPosition();
		VMAP::IVMapManager* vmgr = VMAP::VMapFactory::instance.createOrGetVMapManager(*MapStorageMgr::g_instance.m_log);
		while (1)
		{
			if (!forcekill)
			{
				if (AttackingMeIsDangerous(target, NULL))
				{
					m_player.m_movement.SetStepMode(stepMode);
					return RUN_RESULT_DANGER_AROUND;
				}
			}
			if (IsNotTargetMe(target))
			{
				Log(2, _T("target has changed while pulling"));
				m_player.m_movement.SetStepMode(stepMode);
				return RUN_RESULT_SUCCEED;
			}

			float spellRadius = m_object.MaxSpellRadius(target);

			if ((GetWoWTickCount() - startTick) > 8000)
			{
				Log(2, _T("As we pull the monster in combat for too long, quit pull!"));
				m_player.m_movement.SetStepMode(stepMode);
				//am not sure why the monster is follow us if its range monster
				return spellRadius > 5.f ? RUN_RESULT_PATH_ERROR : runResult;
			}

			if (spellRadius <= 5.f)
			{
				WoWGUID rangemonster = m_object.GetRangeMonsterAttackingme(GetID());
				if (!rangemonster.IsEmpty() && rangemonster != target)
				{
					Log(2, _T("Found range monster attacking me, range first!"));
					target = rangemonster;
					startTick = GetWoWTickCount();
					continue;
				}
			}

			m_monsterGrid.UpdateCloseMonstersPositions();
			if (!m_object.GetUnitPosition(target, upos, NULL, 0, false))
			{
				m_player.m_movement.SetStepMode(stepMode);
				return runResult;
			}
			list<WoWGUID> arounds;
			m_object.GetHostileMonsters(upos, scortRadius + 5.f, 6.f, arounds);
			if (arounds.size() == 0)
			{
				float d = m_player.m_player->GetDistance2d(upos.x, upos.y);
				WoWGUID othermonster;
				if (d > 10.f)
					othermonster = m_monsterGrid.GetMonsterOnThePath(pos.x, pos.y, pos.z, upos.x, upos.y, upos.z, m_object.GetUnitLevel(target));
				if (othermonster.IsEmpty())
				{
					Log(2, _T("Only the target monster around, attack it directly"));
					m_player.m_movement.SetStepMode(stepMode);
					return RUN_RESULT_SUCCEED;
				}
			}

			bool lightOfSight = vmgr->isInLineOfSight(GetMapID(), pos.x, pos.y, pos.z + 2.f, upos.x, upos.y, upos.z + 2.f);
			float distanceFight = m_player.GetDistance(target);
			if (spellRadius  > 5.f && lightOfSight && distanceFight < spellRadius)//
			{
				Log(2, _T("Found monster casting range spell:%f!"), spellRadius);
				//if (!pulled)
				{
					if (m_player.m_movement.PullToSafeGround(target, spellRadius + 15.f, spellRadius + 10.f, scortRadius))
					{
						//pulled = true;
						startTick = GetWoWTickCount();
						m_monsterGrid.UpdateCloseMonstersPositions();
						m_object.GetUnitPosition(target, upos, NULL, 0, false);
					}
					else if (GetWoWTickCount() - startTick > 2000)
					{
						Log(2, _T("PullToSafeGround failed,, quit pull!"));
						m_player.m_movement.SetStepMode(stepMode);
						return runResult;
					}
				}
				uint32 castingStart = 0, castingEnd = 0;
				m_object.GetCastingSpell(target, castingStart, castingEnd);
				if (castingEnd && (GetWoWTickCount() > (castingEnd + 5000)))
				{
					Log(2, _T("waiting range monster timeout, end pulling"));
					m_player.m_movement.SetStepMode(stepMode);
					return RUN_RESULT_SUCCEED;
				}
				//for distance calculating failed?
				if (castingStart > startTick)
				{
					Log(2, _T("monster start casting new spells, pull failed, end pulling"));
					m_player.m_movement.SetStepMode(stepMode);
					return RUN_RESULT_SUCCEED;
				}
			}
			else
			{
				m_player.m_movement.MoveToSafeFightGround(0, 2.5f, 40.f, false, false, true);
				m_monsterGrid.UpdateCloseMonstersPositions();
				m_object.GetUnitPosition(target, upos, NULL, 0, false);
			}
			if (lightOfSight && distanceFight <= m_fight->m_range)
			{
				Log(2, _T("in my fight range, end pulling"));
				m_player.m_movement.SetStepMode(stepMode);
				return RUN_RESULT_SUCCEED;
			}
			Sleep(100);
		}
	}
	m_player.m_movement.SetStepMode(stepMode);
	return runResult;
}
bool CGame::AttackingMeIsDangerous(WoWGUID target, uint32 *attackingCount)
{
	uint32 myhealth = GetHealth();
	uint32 healthPer = m_player.GetHealthPercentage();
	uint32 monsterhealth;
	m_object.GetUnitHealth(target, monsterhealth);
	uint32 enemyMaxHealth = m_object.GetUnitMaxHealth(target);
	uint32 attackingHealth;
	uint32 count = m_object.GetMonsterAttackMeCount(target, &attackingHealth);
	if (attackingCount)
		*attackingCount = count;
	if (healthPer < 50 && Unit::IsDangerous(attackingHealth, myhealth))
		return TRUE;

	if (enemyMaxHealth == 0)
		return false;
	if (attackingHealth > ((myhealth << 1) + myhealth) && (monsterhealth * 100 / enemyMaxHealth) > 25)
		return true;


	return false;
}
int CGame::Attack(const WoWGUID &t, FastLoot fastLoot, bool forceKill, float minDistance, StopAttack stop)
{
	WoWGUID target = t;
	bool hasAttackTarget = false;
	int result = ATTACK_RESULT_SUCCEED;
	if (target == 2 || target == 1 || target == 0)
		return ATTACK_RESULT_SUCCEED;
	WoWGUID attackingme;
	WoWGUID toLoot;

	float range = (float)m_fight->m_range > minDistance ? (float)m_fight->m_range : minDistance;
	while (!target.IsEmpty())
	{
		Log(3, _T("Attack target %I64x %I64x"), target._high, target._low);
		WorldPosition upos;
		if (!m_object.GetUnitPosition(target, upos, NULL, 0, false))
		{
			Log(3, _T("Got pos failed"));
			return ATTACK_RESULT_FAILED_OTHER;
		}

		BOOL bdanger = IsDangerAround(upos.x, upos.y, upos.z, false, NULL);
		if (!forceKill && bdanger)
		{
			if (m_object.GetUnitTarget(target).IsEmpty())//if target me, must kill it or flee
			{
				Log(3, _T("Danger around the target area"));
				return ATTACK_RESULT_DANGEROUS;
			}
		}
		if (m_player.GetHealthPercentage() < 35 || bdanger)
		{
			uint32 startTick = 0;
			WaitOutofCombat(2000);
			//if (IsInCombat())
			//	m_player.CastBandage();
			//else
			if (!IsInCombat())
				TakeRest();
		}
		uint32 attackingCount = 0;
		if (!forceKill && m_player.m_assistingNpc.IsEmpty() && AttackingMeIsDangerous(target, &attackingCount))
		{
			if (Flee(attackingCount > 1))
				return ATTACK_RESULT_DANGEROUS;
			Log(3, _T("Flee failed now try to attack --------------------"));
		}
		WoWGUID lastTarget = target;
		bool sameaslast = m_player.GetTarget() == target;
		if (!sameaslast)
			m_player.m_combat.SetSelection(target);

		WoWGUID pullresult;
		uint64 startTick = 0;
		uint32 wait_ticks = 8000;
		//when escort, no pull
		while (m_player.m_assistingNpc.IsEmpty() && (pullresult = TryPull(target, sameaslast || forceKill)) == RUN_RESULT_DANGER_AROUND && !forceKill)
		{
			if (IsGameEnd() || IsDead())
				return ATTACK_RESULT_FAILED_OTHER;
			if (startTick == 0)
				startTick = GetTickCount64();
			uint64 now = GetTickCount64();
			if (now - startTick > wait_ticks)
				return ATTACK_RESULT_DANGEROUS;

			attackingCount = 0;
			if (!forceKill && AttackingMeIsDangerous(target, &attackingCount))
			{
				if (Flee(attackingCount > 1))
					return ATTACK_RESULT_DANGEROUS;
				Log(3, _T("Flee failed now try to attack +++++++++++++++++"));
				break;
			}

			if (!m_object.GetUnitPosition(target, upos, NULL, 0, false))
			{
				Log(3, _T("Got pos failed!!!"));
				return ATTACK_RESULT_FAILED_OTHER;
			}
			uint64 future = startTick + wait_ticks - now;
			if (!m_monsterGrid.IsFutureMonsterSafe(target, upos, 6, future))
			{
				if (!sameaslast)//should't happer here
					return ATTACK_RESULT_DANGEROUS;
				Sleep(200);
				continue;
			}
			bool beingAttacked = false;
			WoWGUID attackingme;
			while (1)
			{
				m_player.m_movement.MoveToSafeFightGround(0, 5.f, 40.f, false, false, true);
				if (IsGameEnd() || IsDead())
					return ATTACK_RESULT_FAILED_OTHER;
				if (GetTickCount64() - now > future)
					return ATTACK_RESULT_DANGEROUS;
				if (!(attackingme = NeedAssistAllMonsters(true)).IsEmpty())
				{
					beingAttacked = true;
					target = attackingme;
					break;
				}
				Sleep(200);

				if (!forceKill && AttackingMeIsDangerous(target, &attackingCount))
				{
					if (Flee(attackingCount > 1))
						return ATTACK_RESULT_DANGEROUS;
					Log(3, _T("Flee failed now try to attack ==================="));
					break;
				}

				if (!m_object.GetUnitPosition(target, upos, NULL, 0, false))
				{
					Log(3, _T("Got pos failed!!!"));
					return ATTACK_RESULT_FAILED_OTHER;
				}
				if (IsDangerAround(upos.x, upos.y, upos.z, false, NULL))
					continue;
			}
			//if (beingAttacked)
			//{
			//	target = attackingme;
			//	break;
			//}
		}
		if (pullresult == RUN_RESULT_PATH_ERROR)
			return ATTACK_RESULT_PATH_ERROR;
		//Dismount();
		//trypull sometimes will change it
		if (lastTarget != target)
			m_player.m_combat.SetSelection(target);
		if ((minDistance > 0.f && m_object.GetUnitPosition(target, upos, NULL, 0, false) && m_player.GetDistance2d(target, true, true) < range) ||
			//if we have callbak, run to the monster directly
			(attackingme = m_player.RunTo(target, false, range, !stop, false, true, true, !forceKill)) == WoWGUID(RUN_RESULT_SUCCEED))
		{
			do {
				hasAttackTarget = true;
				if (GetRole() & PLAYER_ROLE_HEALER)
					result = m_player.Heal(target, stop);
				else
					result = m_player.Attack(target, forceKill, range, stop);
			} while (result == ATTACK_RESULT_DANGEROUS && !Flee(forceKill && m_object.GetMonsterAttackMeCount(0, NULL) > 1));
			toLoot = target;
			if (result != ATTACK_RESULT_SUCCEED)
			{
				Log(3, _T("player attack/heal return %x"), result);
				uint32 health = 0;
				if (fastLoot && m_object.GetUnitHealth(target, health) && health == 0 && fastLoot(this, target))
					Loot(target, true, 2000);

				m_player.m_combat.SetSelection(WoWGUID());
				return result;
			}
			else
			{
				if (fastLoot && fastLoot(this, target))
				{
					Loot(target, true, 2000);
					toLoot = 0;
				}
			}
		}
		else if (attackingme == WoWGUID(RUN_RESULT_UNKNOWN_ERROR))
			result = ATTACK_RESULT_FAILED_OTHER;
		else if (attackingme == WoWGUID(RUN_RESULT_PATH_ERROR))
			result = ATTACK_RESULT_PATH_ERROR;
		else if (attackingme == WoWGUID(RUN_RESULT_DANGER_AROUND))
			result = ATTACK_RESULT_DANGEROUS;
		//m_player.m_combat.SetSelection(WoWGUID());
		bool other = false;
		const WorldPosition& pos = m_player.GetPosition();
		WoWGUID pet;
		if (!stop && (attackingme._high != 0 || (m_player.m_protectOther && !(attackingme = this->NeedAssistAllMonsters(true)).IsEmpty())))//if has stop callback, let client handle this mininons
		{
			if (m_player.AttackingMeIsDangerous(NULL, NULL))
			{
				Log(3, _T("left is dangerous to me!!!"));
				if (m_player.m_assistingNpc.IsEmpty())
				{
					Flee(false);
					result = ATTACK_RESULT_DANGEROUS;
					break;
				}
			}

			if (attackingme != target)
			{
				other = true;
				Log(3, _T("Found other monsters attacking me/on my way, clear them..."));
				target = attackingme;
				continue;
			}//otherwise it was while we are running, we are under attack by the target
			else if (hasAttackTarget)
			{
				Log(3, _T("no attacking target"));
				m_player.m_combat.SetSelection(WoWGUID());
				return ATTACK_RESULT_CANT_ATTACK;
			}

			if (IsGameEnd() || IsDead())
				return ATTACK_RESULT_FAILED_OTHER;
		}
		break;
	}

	m_player.m_combat.ClearAttacked();
	Resurrect();
	//loot last first then take rest, then loot others
	if (toLoot != WoWGUID(0) && toLoot != WoWGUID(1))
	{
		m_action.Reset128(CActionState::_WAIT_LOOTABLE, toLoot);
		uint32 flag = 0;
		if (m_object.GetObjectDynamicFlag(toLoot, flag))
			if (!(flag & UNIT_DYNFLAG_LOOTABLE))
			{
				uint64 start = GetTickCount64();
				do
				{
					if (m_action.Lock(20))
					{
						flag |= UNIT_DYNFLAG_LOOTABLE;
						break;
					}
					if (m_object.GetMonsterAttackMeCount(0, NULL) > 0)
						break;
				} while (GetTickCount64() - start < 2000);
			}
		if (flag & UNIT_DYNFLAG_LOOTABLE)
			Loot(toLoot, false);
	}
	TakeRest(true);
	if (m_player.m_autoLoot)
	{
		Loot();
	}
	return result;
}
void CGame::Resurrect()
{
	if (!m_player.m_spellMgr.m_resurrectSpell)
		return;
	Group& group = GetWorkingGroup();
	if (group.id.IsEmpty() || group.members.size() == 0)
		return;
	list<WoWGUID> members;
	Lock();
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		//WoWGUID corpse = m_object.GetCorpse(i->guid);
		//if (corpse.IsEmpty())
		//	continue;
		uint32 health = 0;
		if (m_object.GetUnitHealth(i->guid, health) && health == 0)
			members.push_back(i->guid);
	}
	Unlock();
	if (members.size() == 0)
		return;
	uint32 start_tick = GetWoWTickCount();
	while (IsInCombat())
	{
		Sleep(100);
		if (GetWoWTickCount() > start_tick + 2000)
		{
			Log(2, _T("Resurrect others, but still in combat"));
			return;
		}
		continue;
	}

	for (list<WoWGUID>::iterator i = members.begin(); i != members.end(); i++)
	{
		WorldPosition wpos;
		bool valid = false;
		WoWGUID guid = m_object.GetCorpse(*i);
		if (guid.IsEmpty())
		{
			guid = *i;
			valid = m_object.GetUnitPosition(guid, wpos, NULL, 0, false);
		}
		else
			valid = m_object.GetObjectPosition(guid, wpos, NULL);
		if (valid)
		{
			WoWGUID attackme;
			RunTo(wpos.x, wpos.y, wpos.z, 1.f, 30.f, false, NULL);
			m_player.CastSpell(m_player.m_spellMgr.m_resurrectSpell, guid, WoWGUID(), NULL, TARGET_FLAG_UNIT, TRUE);
		}
	}
}

BOOL CGame::PickCorpse()
{
	Group &group = GetWorkingGroup();
	if (group.id.IsEmpty() || group.members.size() == 0)
		return m_player.PickCorpse();
	list<WoWGUID> members;
	Lock();
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		int level;
		uint8 klass;
		if (!m_object.GetPlayerInfo(i->guid, level, klass) || level < 20)
			continue;
		if (klass != CLASS_PALADIN && klass != CLASS_PRIEST && klass != CLASS_SHAMAN && klass != CLASS_DRUID)
			continue;
		members.push_back(i->guid);
	}
	Unlock();
	if (members.size() == 0)
		return m_player.PickCorpse();
	m_action.Reset(CActionState::_PICKUPCORPSE);
	if (IsDead() == 0)
		return TRUE;
	uint32 start = GetWoWTickCount();
	while (1)
	{
		//if (IsDead() == 0)
		//	return TRUE;
		bool alldead = true;
		bool allcombat = true;
		bool alloutofrange = true;
		for (list<WoWGUID>::iterator i = members.begin(); i != members.end(); i++)
		{
			bool dead = true, combat = true;
			m_object.GetPlayerInfo2(*i, dead, combat);
			if (!dead)
				alldead = false;
			if (!combat)
				allcombat = false;
			if (m_player.GetDistance(*i) < 40.f)
				alloutofrange = false;
		}
		if (alldead)
			break;
		if (alloutofrange)
			break;
		if (allcombat)
			start = GetWoWTickCount();
		if (GetWoWTickCount() > start + 60000)
		{
			Log(2, _T("wait someone resurrect me, but timeout"));
			break;
		}
		Log(2, _T("wait someone resurrect me..."));
		if (m_action.Lock(200))
			return TRUE;
	}
	return m_player.PickCorpse();
}

WoWGUID CGame::PatrolTo(list<uint32> *lids, list<LPCTSTR> *monsters, int nMinLevel, int nMaxLevel, float x, float y, float z)
{
	return m_player.RunTo(lids, monsters, nMinLevel, nMaxLevel, x, y, z, 1.f, 0.f, false, false, true, NULL);
}

void CGame::WaitOutofCombat(uint32 miliseconds)
{
	Log(5, _T("try to wait out of combat"));
	uint64 startTick = GetTickCount64();
	uint64 endTick = startTick + miliseconds;
	do
	{
		if (!IsInCombat())
			return;

		//if (GetTickCount64() - startTick > 15000)
 		//	int jjjj = 0;

		WoWGUID attackme;
		if (!(attackme = NeedAssistAllMonsters(true)).IsEmpty())
			return;
		Sleep(20);
	} while (GetTickCount64() < endTick);
}

uint32 CGame::GetProjectileType()
{
	uint8 klass = m_player.GetClass();
	if (klass == CLASS_WARRIOR || klass == CLASS_ROGUE || klass == CLASS_HUNTER)
	{
		WoWGUID range_guid = m_player.m_itemmanager.GetEquipment(EQUIPMENT_SLOT_RANGED);
		if (range_guid.IsEmpty())
			return 0;
		ItemProto* proto = GetItemProto(range_guid);
		if (proto->SubClass == ITEM_SUBCLASS_WEAPON_BOW || proto->SubClass == ITEM_SUBCLASS_WEAPON_CROSSBOW)
			return ITEM_SUBCLASS_ARROW;
		if (proto->SubClass == ITEM_SUBCLASS_WEAPON_GUN)
			return ITEM_SUBCLASS_BULLET;
	}
	return 0;
}
uint32 CGame::NeedProjectileCount(uint32 type)
{
	uint32 count = m_player.m_itemmanager.GetProjectileCount(type);
	uint8 klass = m_player.GetClass();
	uint32 mincount = 100;
	if (klass == CLASS_HUNTER)
		mincount = 800;
	return mincount > count ? mincount - count : 0;
}
uint32 CGame::GetProjectileItemId(uint32 type)
{
	return m_player.m_itemmanager.GetProjectileItemId(type);
}
void CGame::SetAmmoId(uint32 ammoId)
{
	ByteBuffer packet;
	packet << ammoId;
	//SendPacket(CMSG_SET_AMMO, packet);
}

void CGame::BuyProjectile()
{
	uint32 type = GetProjectileType();
	if (type == 0)
		return;
	uint32 count = NeedProjectileCount(type);
	if (count == 0)
		return;
	if (m_arrowNpc == 0)
		return;
	WoWGUID npc = RuntoNpc(m_arrowNpc);
	if (!npc)
	{
		Log(2, _T("No buy NPC found"));
		return;
	}
	m_npc.Start(npc, false, true, 0, 0);
}

BOOL CGame::NeedRest()
{
	if (GetHealthPercentage() < m_fight->m_startEat)
		return TRUE;
	uint8 klass = m_player.GetClass();
	if (klass == CLASS_WARRIOR || klass == CLASS_ROGUE)
		return FALSE;
	return m_player.GetManaPercentage() < m_fight->m_startDrink;
}

BOOL CGame::TakeRest(BOOL wait)
{
	m_fight->Prepare(*this);
	while (GetHealthPercentage() < 100)
	{
		if (!m_fight->Heal(*this, GetID()))
		{
			Log(2, _T("Take Rest: Heal failed with mana:%d!"), m_player.GetPower());
			break;
		}
		Sleep(30);//wait the health update
	}
	if (!m_player.TakeRest(wait))
		return FALSE;
	if (!wait)
		return TRUE;
	//if we are less of health, and after we have mana, we should try again
	while (GetHealthPercentage() < 90)
	{
		if (IsGameEnd() || m_player.IsDead() || IsInCombat())//
			return FALSE;

		if (!m_fight->Heal(*this, GetID()))
		{
			Log(2, _T("Take Rest: Heal failed with mana:%d!"), m_player.GetPower());
			break;
		}
	}
	return TRUE;
}

void CGame::ProtectOthers()
{
}

BOOL CGame::ReadMail()
{
	Log(2, _T("Reading mail......"));
	return m_player.ReadMail();
}
void CGame::SendMail(Mail &mail, BOOL wait)
{
	m_player.SendMail(mail, wait);
}

bool CGame::BuyPetition(LPCSTR guildname)
{
	WoWGUID npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_PETITIONER);
	if (!npc)
		return false;
	return m_guild.BuyPetition(npc, guildname);
}
bool CGame::OfferPetition(const WoWGUID &player)
{
	WoWGUID petition = m_guild.GetPetition();
	if (petition.IsEmpty())
		return false;
	return m_guild.OfferPetition(petition, player);
}
bool CGame::TurnInPetition()
{
	WoWGUID petition = m_guild.GetPetition();
	if (petition.IsEmpty())
		return false;
	return m_guild.TurnInPetition(petition);
}
int CGame::GetPetitionSignatures(WoWGUID *signatures, int len)
{
	return m_guild.GetPetitionSignatures(signatures, len);
}
void CGame::SetPetitionProvider(const WoWGUID &provider)
{
	m_guild.SetPetitionProvider(provider);
}
void CGame::SetGuildInviter(LPCTSTR inviter)
{
	m_guild.SetGuildInviter(inviter);
}

void CGame::AddKeepItem(LPCTSTR item, int count)
{
	m_player.m_itemmanager.AddKeepItem(item, count);
}
void CGame::AddKeepItem(uint32 item, int count)
{
	m_player.m_itemmanager.AddKeepItem(item, count);
}
WoWGUID CGame::GetEquipItem(LPCTSTR item, uint8 &slot)
{
	return m_player.m_itemmanager.GetEquipItem(item, slot);
}
WoWGUID CGame::GetInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot)
{
	return m_player.m_itemmanager.GetItemInfoFromInventory(item, bag, slot);
}
WoWGUID CGame::GetNextInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot)
{
	return m_player.m_itemmanager.GetNextInventoryItem(item, bag, slot);
}
BOOL CGame::GetFreeInventorySlot(uint8 &bag, uint8 &slot)
{
	return m_player.m_itemmanager.GetFreeBagSlotFromInventory(bag, slot);
}
uint32 CGame::GetItemCount(uint32 entry)
{
	return m_player.m_itemmanager.GetItemCount(entry);
}
uint32 CGame::GetItemCount(LPCTSTR item)
{
	return m_player.m_itemmanager.GetItemCount(item);
}
uint32 CGame::GetItemCount(const WoWGUID &itemid)
{
	return m_player.m_itemmanager.GetItemCount(itemid);
}
BOOL CGame::UseEquipItem(const WoWGUID &item, uint8 slot, const WoWGUID &target, uint32 type)
{
	return m_player.UseItem(0xFF, slot, item, target, type);
}
uint32 CGame::UseItem(uint8 bag, uint8 slot, const WoWGUID &item, const WoWGUID &target, uint32 type, BOOL wait)
{
	return m_player.UseItem(bag, slot, item, target, type, wait ? 5000 : 0);
}
void CGame::UseItem(uint8 bag, uint8 slot, const WoWGUID &item, uint32 spell, const WoWGUID &target, uint32 type, BOOL wait)
{
	m_player.m_spellMgr.UseItem(bag, slot, item, spell, target, type, wait ? 5000 : 0);
}
void CGame::OpenGameObject(LPCTSTR obj, BOOL wait)
{
	m_player.OpenGameObject(obj, wait);
}
void CGame::OpenGameObject(const WoWGUID& guid, CActionState::ActionType action, BOOL wait)
{
	WorldPosition pos;
	if (!m_object.GetObjectPosition(guid, pos, NULL))
	{
		Log(2, _T("Get object pos error!"));
		return;
	}
	WoWGUID runResult;
	if (!(runResult = RunTo(pos.x, pos.y, pos.z, 1.f, 3.f)).IsCreature())//not monster attack,try open no matter path error
	{
		if (action)
			m_action.Reset(action);
		Dismount();
		m_player.OpenGameObject(guid, wait);
	}
}

_SpellEntry *CGame::GetItemSpell(const WoWGUID &item)
{
	_ItemSpell *spell = m_player.GetItemSpell(item);
	return spell == NULL ? NULL : CPlayer::GetSpellEntry(spell->SpellId);
}
void CGame::SplitItem(LPCTSTR item, uint8 count)
{
	m_player.m_itemmanager.SplitItem(item, count);
}
void CGame::SplitItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, uint8 count)
{
	m_player.m_itemmanager.SplitItem(frombag, fromslot, tobag, toslot, count);
}
void CGame::SwapItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot)
{
	m_player.m_itemmanager.SwapItem(frombag, fromslot, tobag, toslot);
}
void CGame::AutoEquip()
{
	if (IsDead() != 0)
		return;
	m_player.m_itemmanager.AutoEquip(m_player.GetLevel(), m_player.GetClass(), m_player.GetCurrentSpec(), IsInCombat());
};
bool CGame::EquipItem(uint32 entry)
{
	uint8 bag, slot;
	WoWGUID item = m_player.m_itemmanager.GetItemFromInventory(entry, bag, slot);
	if (item.IsEmpty())
	{
		Log(2, _T("Equip Item: Not found item :%d"), entry);
		return false;
	}
	ByteBuffer packet;
	packet.WriteBits(1, 2);
	packet.FlushBits();
	packet << bag << slot << bag << slot;
	SendPacket(CMSG_AUTO_EQUIP_ITEM, packet);
	return true;
}

void CGame::OpenItem(LPCTSTR item)
{
	uint8 bag = 0;
	uint8 slot = 0;
	WoWGUID itemid = m_player.m_itemmanager.GetItemInfoFromInventory(item, bag, slot);
	if (!itemid.IsEmpty())
	{
		//m_player.Loot((((uint64)bag) << 32) | ((uint64)slot), 3);
	}
}
void CGame::Trade(const WoWGUID &player, list<uint32> &items, uint64 gold)
{
	m_player.m_tradeMgr.Start(player, items, gold);
}
void CGame::TradeAccept()
{
	m_player.m_tradeMgr.Finish();
}
void CGame::TradeAcceptGold(uint64 gold)
{
	m_player.m_tradeMgr.SetAcceptGold(gold);
}

BOOL CGame::GoFishing()
{
	SpellInfo *spell = GetSpell(_T("µöÓã"));
	if (!spell) return FALSE;
	if (m_player.CastSpell(spell, WoWGUID(), WoWGUID(), NULL) != 0)
		return FALSE;
	//if (m_player.CastSpell(0x08147, 0) != 0)
	ByteBuffer packet(4);
	packet << (uint32)SHEATH_STATE_MELEE;//we need define the player class
	packet.WriteBit(0);//Animate
	packet.FlushBits();
	SendPacket(CMSG_SET_SHEATHED, packet);
	m_action.Reset(CActionState::_FISHING, -1);
	//we didnt get any fish
	if (!m_action.Lock(17000))
		return TRUE;
	//return m_player.Loot(m_action.m_nMagic64, 1) == 0;
	return FALSE;
}

void CGame::CancelLogout()
{
	m_world.CancelLogout();
}

uint32 CGame::Logout()
{
	return m_world.Logout();
}

BOOL CGame::Sell()
{
	Log(2, _T("going to find the vendor..."));
	WoWGUID npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_VENDOR);
	if (!npc)
	{
		uint32 entry = m_repairNpc;
		if (m_repairNpc2 && m_repairNpc)
		{
			TargetInfo& npc1 = QuestDataStore::instance.creatures[m_repairNpc];
			TargetInfo& npc2 = QuestDataStore::instance.creatures[m_repairNpc2];
			float d1 = m_player.GetDistance2d(npc1.pos[0].x, npc1.pos[0].y);
			float d2 = m_player.GetDistance2d(npc2.pos[0].x, npc2.pos[0].y);
			if (d1 > d2)
				entry = m_repairNpc2;
		}
		if (entry)
			npc = RuntoNpc(entry);
		/* {
			FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(m_player.m_player->m_unitData.FactionTemplate);
			ASSERT(ft);
			NPCInfo* npcInfo = NPCInfoMgr::instance.Find(GetMapID(), (ft->FactionGroup & FACTION_MASK_ALLIANCE) ? 1 : (ft->FactionGroup & FACTION_MASK_HORDE ? 2 : 0), UNIT_NPC_FLAG_VENDOR, m_player.m_player->GetClass(), 0, m_player.GetPosition().x, m_player.GetPosition().y, m_player.GetPosition().z);
			if (!npcInfo)
			{
				Log(2, _T("not found the vendor!"));
				return false;
			}
			pos.x = npcInfo->x;
			pos.y = npcInfo->y;
			pos.z = npcInfo->z;
		}

		if (RunTo(pos.x, pos.y, pos.z, 1.f, 3.f) == 0)
		{
			Log(2, _T("run to  vendor failed!"));
			return false;
		}
		npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_VENDOR);*/
		if (!npc)
		{
			Log(2, _T("No vendor NPC found"));
			return FALSE;
		}
	}
	RunTo(npc, false, 3.f, true, false, false);
	return m_npc.Start(npc, false, true) == 0;
}

BOOL CGame::Repair()
{
	Log(2, _T("going to find the repair npc..."));
	WoWGUID npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_REPAIR);
	if (!npc)
	{
		uint32 entry = m_repairNpc;
		if (m_repairNpc2 && m_repairNpc)
		{
			TargetInfo& npc1 = QuestDataStore::instance.creatures[m_repairNpc];
			TargetInfo& npc2 = QuestDataStore::instance.creatures[m_repairNpc2];
			float d1 = m_player.GetDistance2d(npc1.pos[0].x, npc1.pos[0].y);
			float d2 = m_player.GetDistance2d(npc2.pos[0].x, npc2.pos[0].y);
			if (d1 > d2)
				entry = m_repairNpc2;
		}
		if (entry)
			npc = RuntoNpc(entry);

		/*WorldPosition pos = m_repairPos;
		if (pos.x == 0.f || pos.y == 0.f)
		{
			FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(m_player.m_player->m_unitData.FactionTemplate);
			ASSERT(ft);
			NPCInfo* npcInfo = NPCInfoMgr::instance.Find(GetMapID(), (ft->FactionGroup & FACTION_MASK_ALLIANCE) ? 1 : (ft->FactionGroup & FACTION_MASK_HORDE ? 2 : 0), UNIT_NPC_FLAG_REPAIR, m_player.m_player->GetClass(), 0, m_player.GetPosition().x, m_player.GetPosition().y, m_player.GetPosition().z);
			if (!npcInfo)
			{
				Log(2, _T("not found the repair!"));
				return false;
			}
			pos.x = npcInfo->x;
			pos.y = npcInfo->y;
			pos.z = npcInfo->z;
		}
		if (RunTo(pos.x, pos.y, pos.z, 1.f, 3.f) == 0)
		{
			Log(2, _T("run to  repair failed!"));
			return false;
		}
		npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_REPAIR);*/
		if (!npc)
		{
			Log(2, _T("No repair NPC found"));
			return FALSE;
		}
	}
	RunTo(npc, false, 3.f, true, false, false);
	return m_npc.Start(npc, true, true) == 0;
}
BOOL CGame::Buy(uint32 entry, uint32 item, uint32 count)
{
	bool container = false;
	uint32 newcount = 0;
	ItemProto* proto = m_player.m_itemmanager.GetItemProto(item);
	if (!proto)
	{
		Log(2, _T("no such item( %d ) in database"), item);
		return true;
	}
	if (item == 4496 || (proto && proto->ContainerSlots))
	{
		int empty = m_player.m_itemmanager.GetEmptyBagSlotCount();
		int canbuy = GetCoinage() / 500;
		if (empty == 0 || canbuy == 0)//5 silver
			return false;
		count = canbuy > empty ? empty : canbuy;
	}
	else
	{
		newcount = m_player.m_itemmanager.GetItemCount(item);
	}
	if (newcount == 0)
	{
		WoWGUID npc = RuntoNpc(entry);
		if (!npc)
			return false;
		if (m_npc.Start(npc, false, true, item, count) == 0)
		{
			uint32 now = GetTickCount();
			do {
				if ((newcount = m_player.m_itemmanager.GetItemCount(item)) > 0)
					break;
				Sleep(50);
			} while (GetTickCount() - now < 5000);
		}
	}
	AutoEquip();
	if (proto->Spells[0].SpellId && proto->Spells[1].SpellId
		&& proto->Spells[0].SpellId < DBStore::g_instance.m_SpellNameStore.GetNumRows())
	{
		const _SpellEntry& spellentry = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
		if (spellentry.Effect[0] == SPELL_EFFECT_LEARN_SPELL)
		{
			//now learn spell
			uint8 bag, slot;
			WoWGUID itemid = m_player.m_itemmanager.GetItemFromInventory(item, bag, slot);
			if (!itemid.IsEmpty())
			{
				m_player.UseItem(bag, slot, itemid, 0, TARGET_FLAG_SELF, 0);
			}
		}
	}
	return newcount > 0;
}
BOOL CGame::IsBuyItemComplete(uint32 item, uint32 count)
{
	bool container = false;
	ItemProto* proto = m_player.m_itemmanager.GetItemProto(item);
	if (!proto)
	{
		Log(2, _T("no such item( %d ) in database, IsBuyItemComplete return true"), item);
		return true;
	}
	if (item == 4496 || (proto && proto->ContainerSlots))
	{
		int empty = m_player.m_itemmanager.GetEmptyBagSlotCount();
		int canbuy = GetCoinage() / 500;
		if (empty == 0 || canbuy == 0)//5 silver
			return true;
		count = canbuy > empty ? empty : canbuy;
		return count == 0;
	}

	for (int i = 0; i < MAX_ITEM_PROTO_SPELLS; i++)
	{
		if (!proto->Spells[i].SpellId)
			break;
		if (proto->Spells[i].SpellTrigger == ITEM_SPELLTRIGGER_LEARN_SPELL_ID)
		{
			if (IsSpellLearned(proto->Spells[i].SpellId))
				return true;
		}
	}
/*
	if (proto->Spells[0].SpellId && proto->Spells[1].SpellId
		//&& proto->Spells[0].SpellTrigger == ITEM_SPELLTRIGGER_LEARN_SPELL_ID
		&& proto->Spells[0].SpellId < DBStore::g_instance.m_SpellNameStore.GetNumRows())
	{
		const _SpellEntry& entry = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
		if (entry.Effect[0] == SPELL_EFFECT_LEARN_SPELL)
		{
			//already leaned
			if (IsSpellLearned(entry.EffectTriggerSpell[0]))
				return true;
		}
	}*/
	if (GetCoinage() < proto->BuyPrice)
	{
		Log(2, _T("no enough money to buy this %s"), proto->strName);
		return true;
	}
	if (proto->RequiredSkill == SKILL_RIDING)
	{
		if (!m_profession.GetRiding() || *m_profession.GetRiding()->rank < proto->RequiredSkillRank)
			return true;
#ifndef ERA
		/*for (int i = 0; i < MAX_ITEM_PROTO_SPELLS; i++)
		{
			if (!proto->Spells[i].SpellId)
				break;
			if (m_player.m_spellMgr.GetSpell(proto->Spells[i].SpellId))
				return true;
		}*/
#endif
		//let buy it and try add the mount to my mount list
	}
	if (m_player.m_itemmanager.IsEquiped(proto))
		return true;

	bool result = m_player.m_itemmanager.GetItemCount(item) >= count;
	if (result)
	{
		if (proto->Spells[0].SpellId && proto->Spells[1].SpellId
			&& proto->Spells[0].SpellId < DBStore::g_instance.m_SpellNameStore.GetNumRows())
		{
			const _SpellEntry& spellentry = DBStore::g_instance.m_spells[proto->Spells[0].SpellId];
			if (spellentry.Effect[0] == SPELL_EFFECT_LEARN_SPELL)
			{
				//now learn spell
				uint8 bag, slot;
				WoWGUID itemid = m_player.m_itemmanager.GetItemFromInventory(item, bag, slot);
				if (!itemid.IsEmpty())
				{
					m_player.UseItem(bag, slot, itemid, 0, TARGET_FLAG_SELF, 0);
				}
			}
		}
	}
	return result;
}

BOOL CGame::Buy(uint32 item, uint32 count)
{
	FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(m_player.m_player->m_unitData.FactionTemplate);
	ASSERT(ft);
	uint32 skilltype = m_profession.IsSkillReagent(item);
	NPCInfo* info = NPCInfoMgr::instance.Find(GetMapID()
											, (ft->FactionGroup & FACTION_MASK_ALLIANCE) ? 1 : (ft->FactionGroup & FACTION_MASK_HORDE ? 2 : 0)
											, skilltype ? UNIT_NPC_FLAG_VENDOR_REAGENT : UNIT_NPC_FLAG_VENDOR | UNIT_NPC_FLAG_REPAIR
											, skilltype
											, item
											, m_player.GetPosition().x, m_player.GetPosition().y, m_player.GetPosition().z);
	return info ? Buy(info->type, item, count) : false;
}
BOOL CGame::Auction(uint32 item, uint32 count, uint32 acceptedSiglePrice)
{
	ItemProto* proto = m_player.m_itemmanager.GetItemProto(item);
	if (!proto)
	{
		Log(2, _T("aution item:%d  proto not found"), item);
		return false;
	}
	WoWGUID npc;
	if (m_auctioneer)
		npc = RuntoNpc(m_auctioneer);
	else
		npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_AUCTIONEER);
	if (!npc)
	{
		Log(2, _T("No Auctioneer found"));
		return false;
	}
	RunTo(npc, false, 3.f, true, false, false);

	if (!m_auctionMgr.Hello(npc))
		return FALSE;
	AuctionQuery query;
	query.name = proto->Name;
	AuctionSort sort;
	//sort.type = AuctionHouseSortType::Buyout;
	//sort.ReverseSort = true;
	sort.type = (AuctionHouseSortType)0x0e;
	sort.ReverseSort = false;
	query.sorts.push_back(sort);
	sort.type = (AuctionHouseSortType)0x01;
	sort.ReverseSort = false;
	query.sorts.push_back(sort);
	sort.type = (AuctionHouseSortType)0x00;
	sort.ReverseSort = true;
	query.sorts.push_back(sort);
	sort.type = (AuctionHouseSortType)0x05;
	sort.ReverseSort = false;
	query.sorts.push_back(sort);
	sort.type = (AuctionHouseSortType)0x09;
	sort.ReverseSort = true;
	query.sorts.push_back(sort);
	sort.type = (AuctionHouseSortType)0x03;
	sort.ReverseSort = false;
	query.sorts.push_back(sort);


	std::vector<AuctionItem> items;
	items.resize(50);
	int n = m_auctionMgr.Query(query, items);
	uint32 topAmount = count * acceptedSiglePrice;
	bool buyed = false;
	for (int i = 0; i < n; i++)
	{
		if (items[i].BuyoutPrice && items[i].BuyoutPrice <= topAmount && items[i].Count >= count)
		{
			buyed = m_auctionMgr.Bid(items[i].AuctionID, items[i].BuyoutPrice) == 0;
			if (buyed)
				break;
		}
	}
	if (buyed)
	{
		//take mail
		ReadMail();
	}

	return TRUE;
}

BOOL CGame::HasSpellToLearn()
{
	if (m_config.m_nextTrainerLevel == 0)
	{
		if (m_fight->m_learnSkillLevel.size() == 0)
		{
			Log(5, _T("train level not in config file"));
			return false;
		}
		m_config.m_nextTrainerLevel = *m_fight->m_learnSkillLevel.begin();
	}
	if (m_config.m_nextTrainerLevel > GetLevel())
	{
		Log(5, _T("train: not reach the next level"));
		return false;
	}
	return true;
}

BOOL CGame::Train(bool visibleOnly)
{
	if (!HasSpellToLearn())
		return TRUE;
	Log(2, _T("going to find the trainer npc..."));
	WoWGUID npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_TRAINER_CLASS);
	if (!npc && m_trainerNpc)
		npc = m_object.GetUnitByEntry(m_trainerNpc);
	if (!npc)
	{
		if (visibleOnly)
			return false;
		if (m_trainerNpc)
			npc = RuntoNpc(m_trainerNpc);
		/*WorldPosition pos = m_trainerPos;
		if (pos.x == 0.f || pos.y == 0.f)
		{
			FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(m_player.m_player->m_unitData.FactionTemplate);
			ASSERT(ft);
			NPCInfo* npcInfo = NPCInfoMgr::instance.Find(GetMapID(), (ft->FactionGroup & FACTION_MASK_ALLIANCE) ? 1 : (ft->FactionGroup & FACTION_MASK_HORDE ? 2 : 0), UNIT_NPC_FLAG_TRAINER_CLASS, m_player.m_player->GetClass(), 0, m_player.GetPosition().x, m_player.GetPosition().y, m_player.GetPosition().z);
			if (!npcInfo)
			{
				Log(2, _T("not found the trainer for class %x!"), m_player.m_player->GetClass());
				return false;
			}
			pos.x = npcInfo->x;
			pos.y = npcInfo->y;
			pos.z = npcInfo->z;
		}
		if (m_player.RunTo(0, 0, 0, 0, pos.x, pos.y, pos.z, 1.f, 3.f, false, false, false, NULL) == 0)
		{
			Log(2, _T("run to  trainer failed!"));
			return false;
		}
		npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_TRAINER_CLASS);
		if (!npc && m_trainerEntry)
			npc = m_object.GetUnitByEntry(m_trainerEntry);*/
		if (!npc)
		{
			Log(2, _T("No trainer NPC found"));
			return FALSE;
		}
	}
	WorldPosition wpos;
	if (m_object.GetUnitPosition(npc, wpos, NULL, 0, false))
		m_player.RunTo(NULL, NULL, 0, 0, wpos.x, wpos.y, wpos.z, 1.f, 3.f, FALSE, FALSE, FALSE, NULL);
	else
		return FALSE;
	m_player.RunTo(npc, false, 3.f, false, false, !m_player.m_protectOther, false, false);
	if (m_npc.TrainSpell(npc) == 0)
	{
		list<uint32>::iterator i = m_fight->m_learnSkillLevel.begin();
		for (; i != m_fight->m_learnSkillLevel.end(); i++)
		{
			if (m_config.m_nextTrainerLevel < *i)
			{
				m_config.m_nextTrainerLevel = *i;
				m_config.Save();
				break;
			}
		}
		BackFromBattleField();
		return true;
	}
	return false;
}
BOOL CGame::TrainWeapon(uint32 entry)
{
	if (GetCoinage() < 1000)
		return false;
	/*WoWGUID npc = m_object.GetUnitByEntry(m_trainerEntry);
	if (!npc)
	{
		Log(2, _T("not found the trainer for class %x!"), m_player.m_player->GetClass());
		return false;
	}
	m_player.RunTo(npc, false, 3.f, false, false, false);*/
	WoWGUID npc = RuntoNpc(entry);
	if (!npc.IsEmpty() && m_npc.TrainWeapon(npc) == 0)
		return true;
	return false;
}
BOOL CGame::TrainProfession(uint32 entry)
{
	WoWGUID npc = RuntoNpc(entry);
	if (!npc)
	{
		Log(2, _T("not found the profession trainer!"));
		return false;
	}
	if (m_npc.TrainProfession(npc) == 0)
		return true;
	return false;
}
BOOL CGame::TrainProfession(uint32 skilltype, uint32 entry, uint32 reagent)
{
	return m_profession.Train(skilltype, entry, reagent);
}
void CGame::LearnRecipe()
{
	m_player.m_itemmanager.LearnRecipe();
}
void CGame::OpenLootableItem()
{
	m_player.m_itemmanager.OpenLootableItem();
}

void CGame::BackFromBattleField()
{
	Log(2, _T("As we now back from battle field, try repair/sell and some others..."));
	if (m_player.m_itemmanager.HasItemSell())
	{
		Log(2, _T("going to find the repair npc..."));
		bool repair = true;
		WoWGUID npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_REPAIR);
		if (npc.IsEmpty())
		{
			repair = false;
			npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_VENDOR);
		}
		if (!npc.IsEmpty())
		{
			m_player.RunTo(npc, false, 3.f, false, false, !m_player.m_protectOther, false, false);
			m_npc.Start(npc, repair, true);
		}
	}
	m_profession.Upgrade();
}

BOOL CGame::ListInventory(const WoWGUID &npc)
{
	return m_npc.ListInventory(npc) == 0;
}

BOOL CGame::GossipNpc(uint32 npctype, list<LPCTSTR> &msgs, BOOL quest)
{
	if (msgs.size() == 0)
		return TRUE;
	WoWGUID npc = m_object.GetSpecialMerchant((NPCFlags)npctype);
	if (!npc)
		return FALSE;
	m_player.RunTo(npc, false, 3.f, false, false, !m_player.m_protectOther, false, false);
	if (!m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_GOSSIP))
		return FALSE;
	return m_npc.GossipNpc(npc, npctype, msgs, quest) == 0;
}


//2010/05/13 13:01:52:144 [Game Sent - CMSG_BANKER_ACTIVATE]:2C 40 00 C6 11 00 30 F1 
//2010/05/13 13:01:52:399 [Game Received - SMSG_SHOW_BANK]:2C 40 00 C6 11 00 30 F1 
BOOL CGame::ActivateBank()
{
	WoWGUID npc = m_object.GetSpecialMerchant(UNIT_NPC_FLAG_BANKER);
	if (!npc)
		return FALSE;
	m_player.RunTo(npc, false, 3.f, false, false, !m_player.m_protectOther, false, false);
	ByteBuffer packet;
	packet << npc;
	m_action.Reset(CActionState::_BANK);
	SendPacket(CMSG_BANKER_ACTIVATE, packet);
	return m_action.Lock();
}

void CGame::SaveItems()
{
	Log(2, _T("Saving item to bank..."));
	if (ActivateBank())
		m_player.m_itemmanager.SaveToBank();
}

LootResult CGame::Loot()
{
	WoWGUID monster;
	LootResult result = LOOT_RESULT_FAILED;
	Log(2, _T("Looting"));
	while (!(monster = m_object.GetLootableMonster(m_player.GetPosition(), m_lootRadius, m_player.m_excludesCallback)).IsEmpty())
	{
		if (m_action.IsActionEnd())
			return LOOT_RESULT_FAILED;
		if (IsDead())
			return LOOT_RESULT_FAILED;
		result = Loot(monster, false);
		if (result != LOOT_RESULT_SUCCEED)
			break;
	}
	return result;
}
LootResult CGame::Loot(const WoWGUID &target)
{
	return Loot(target, true);
}
LootResult CGame::Loot(const WoWGUID &target, bool check_state, uint32 waitTicks)
{
	if (IsDead())
		return LOOT_RESULT_FAILED;

	if (m_world.m_standState != UNIT_STAND_STATE_STAND)
	{
		ByteBuffer packet;
		packet << (uint32)UNIT_STAND_STATE_STAND;
		SendPacket(CMSG_STAND_STATE_CHANGE, packet);
	}
	WoWPoint upos;
	if (target.IsGameObject())
	{
		if (!GetObjectPosition(target, upos, 0))
			return LOOT_RESULT_FAILED;
	}
	else
	{
		if (check_state)
		{
			if (m_object.IsLootable(target))
				waitTicks = 1;
			else
			{
				while (waitTicks > 0)
				{
					m_action.Reset128(CActionState::_WAIT_LOOTABLE, target);
					if (m_action.Lock(10) || m_object.IsLootable(target))
						break;
					if (waitTicks > 10)
						waitTicks -= 10;
					else
						waitTicks = 0;
				}
			}
			if (waitTicks == 0)
			{
				Log(2, _T("target cant loot"));
				return LOOT_RESULT_FAILED;
			}
		}
		if (!GetUnitPosition(target, upos, 0))
			return LOOT_RESULT_FAILED;
	}
	//m_player.RunTo(0, 0, -1, -1, upos.x, upos.y, upos.z, 1.f, 4.5f, false, true, true, NULL);
	WoWGUID run_result = RunTo(upos.x, upos.y, upos.z, 1.f, 4.f);
	if (run_result == RUN_RESULT_DANGER_AROUND)
		return LOOT_RESULT_DANGEROUS;
	if (run_result == RUN_RESULT_SUCCEED)
	{
		int result = m_player.Loot(target, target.IsGameObject() ? 2 : 0);
		if (result == EQUIP_ERR_INV_FULL)
		{
			SellAndReturn();
			m_player.Loot(target, target.IsGameObject() ? 2 : 0);
		}
		else if ((result & 0x0FFFF) == SMSG_LOOT_RESPONSE)
		{
			if ((result >> 16) == LOOT_ERROR_NOTSTANDING)
			{
				//m_action.Lock(CActionState::_WAITING_STAND);
			}
		}
		return result == 0 ? LOOT_RESULT_SUCCEED : LOOT_RESULT_FAILED;
	}
	return LOOT_RESULT_FAILED;
}
void CGame::SellAndReturn()
{
	{
		WorldPosition current = m_player.GetPosition();
		uint32 entry = m_repairNpc;
		if (m_repairNpc2 && m_repairNpc)
		{
			TargetInfo& npc1 = QuestDataStore::instance.creatures[m_repairNpc];
			TargetInfo& npc2 = QuestDataStore::instance.creatures[m_repairNpc2];
			float d1 = m_player.GetDistance2d(npc1.pos[0].x, npc1.pos[0].y);
			float d2 = m_player.GetDistance2d(npc2.pos[0].x, npc2.pos[0].y);
			if (d1 > d2)
				entry = m_repairNpc2;
		}
		if (entry)
			RuntoNpc(entry);

		BackFromBattleField();
		m_player.RunTo(0, 0, -1, -1, current.x, current.y, current.z, 1.f, 0.f, false, true, true, NULL);
	}
}

WoWGUID CGame::GetUnitOwner(LPCTSTR name, const WoWGUID &owner)
{
	return m_object.GetUnitOwner(name, owner);
}
WoWGUID CGame::GetObjectOwner(LPCTSTR name, const WoWGUID &owner)
{
	return m_object.GetObjectOwner(name, owner);
}
LPCTSTR CGame::GetObjectName(const WoWGUID &obj)
{
	return m_object.GetObjectName(obj);
}
WoWGUID CGame::GetObject(LPCTSTR name, bool health, float distance)
{
	return m_object.GetClosestObject(name, m_player.GetPosition(), health, distance, m_player.m_excludesCallback);
}
WoWGUID CGame::GetObject(LPCTSTR *name, int len, bool health, float distance)
{
	return m_object.GetClosestObject(name, len, m_player.GetPosition(), health, distance, m_player.m_excludesCallback);
}

int CGame::GetObjects(LPCTSTR name, WoWGUID *results, int nLen)
{
	return m_object.GetObjects(name, results, nLen);
}
WoWGUID CGame::GetObject(uint32 type)
{
	return m_object.GetGameObject(type);
}
WoWGUID CGame::GetGameObject(uint32 entry)
{
	return m_object.GetGameObjectByEntry(entry);
}
WoWGUID CGame::GetUnit(uint32 entry)
{
	return m_object.GetUnitByEntry(entry);
}

bool CGame::GetObjectPosition(const WoWGUID& target, WoWPoint& point)
{
	WorldPosition pos;
	if (m_object.GetObjectPosition(target, pos, NULL))
	{
		point.x = pos.x;
		point.y = pos.y;
		point.z = pos.z;
		return true;
	}
	return false;
}
bool CGame::GetTransportPosition(const WoWGUID& target, WoWPoint& point, uint32* tonextnodeleft)
{
	WorldPosition pos;
	uint32 time = 0;
	if (m_object.GetTransportPosition(target, pos, time, tonextnodeleft))
	{
		point.x = pos.x;
		point.y = pos.y;
		point.z = pos.z;
		return true;
	}
	return false;
}

uint8 CGame::GetGameObjectState(const WoWGUID& obj)
{
	return m_object.GetGameObjectState(obj);
}
WoWGUID CGame::IsOnMonsterPatrolPath(LPCTSTR monster, float distance, float guard_radius)
{
	return m_object.IsOnMonsterPatrolPath(monster, distance, guard_radius, m_player.GetPosition(), m_player.m_excludesCallback);
}
BOOL CGame::IsDoorOpen(uint32 entry)
{
	uint32 lock;
	WoWGUID doorid = m_object.GetDoor(entry, lock);
	if (!doorid)
	{
		Log(2, _T("Not found the door:%d"), entry);
		return FALSE;
	}
	uint32 flag = m_object.GetGameObjectFlags(doorid);
	return !(flag & GO_FLAG_LOCKED);
}
BOOL CGame::OpenDoor(LPCTSTR door, LPCTSTR key)
{
	uint32 lock;
	WoWGUID doorid = m_object.GetDoor(door, lock);
	if (!doorid)
	{
		Log(2, _T("Not found the door:%s"), door);
		return FALSE;
	}
	if (m_object.GetGameObjectFlags(doorid) & GO_FLAG_LOCKED)
	{
		uint8 slot;
		WoWGUID keyid = m_player.m_itemmanager.GetKey(key, slot);
		if (!keyid)
		{
			Log(2, _T("Not found the key:%s"), key);
			return FALSE;
		}
		return m_player.UseItem(0xFF, slot, keyid, doorid, TARGET_FLAG_OBJECT);
	}
	return TRUE;
}

BOOL CGame::OpenChest(LPCTSTR chest)
{
	uint32 lock;
	WoWGUID chestid = m_object.GetChest(chest, lock);
	if (!chestid)
	{
		Log(2, _T("Not found the chest:%s"), chest);
		return FALSE;
	}
	m_player.RunTo(chestid, false, 3.f, false, false, !m_player.m_protectOther, false, true);
	uint32 last = GetWoWTickCount();
	while (((m_object.GetGameObjectFlags(chestid) & GO_FLAG_NOT_SELECTABLE) || IsInCombat()) && (GetWoWTickCount() - last) < 3000)
	{
		if (IsInCombat() && NeedAssist(true) == GetID())
			return FALSE;
		Sleep(200);
	}
	if ((m_object.GetGameObjectFlags(chestid) & GO_FLAG_NOT_SELECTABLE) == 0)
	{
		return m_player.Loot(chestid, 2) == 0;
	}
	return FALSE;
}
BOOL CGame::IsHostileTo(const WoWGUID &monster)
{
	BOOL result = FALSE;
	Lock();
	if (Unit * unit = (Unit *)m_object.Find(monster))
	{
		FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(unit->m_unitData.FactionTemplate);
		result = Unit::IsHostile(ft);
	}
	Unlock();
	return result;
}
BOOL CGame::IsNeutralTo(const WoWGUID &monster)
{
	BOOL result = FALSE;
	Lock();
	if (Unit * unit = (Unit *)m_object.Find(monster))
	{
		FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(unit->m_unitData.FactionTemplate);
		result = Unit::IsNeutral(ft);
	}
	Unlock();
	return result;
}
BOOL CGame::IsAttackable(const WoWGUID &monster)
{
	BOOL result = FALSE;
	Lock();
	if (Unit * unit = (Unit *)m_object.Find(monster))
	{
		result = unit->IsMonster();
		if (result)
			result = unit->IsFlagAttackable();
	}
	Unlock();
	return result;
}
bool CGame::GetUnitFlags(const WoWGUID& guid, uint32& flag, uint32& flag2, uint32& flag3, uint32& npcflag, uint32& npcflag2, uint32& dyncFlags)
{
	return m_object.GetUnitFlags(guid, flag, flag2, flag3, npcflag, npcflag2, dyncFlags);
}

WoWGUID CGame::GetMonsterAttackMe()
{
	WoWGUID attackingme;
	m_object.GetClosestMonster(NULL, NULL, m_player.GetPosition(), 10000, -1, -1, &GetID(), 1, true, &attackingme, m_player.m_excludesCallback);
	return attackingme;
}
WoWGUID CGame::GetClosestMonster(float x, float y, float z, float radius)
{
	WorldPosition p(x, y, z);
	WoWGUID attackingme;
	m_object.GetClosestMonster(NULL, NULL, p, radius, -1, -1, NULL, 0, false, &attackingme, m_player.m_excludesCallback);
	return attackingme;
}

bool CGame::WaitSomeonePull(const WoWGUID &monster, uint32 milliseconds)
{
	uint32 end = GetWoWTickCount() + milliseconds;
	while (m_object.GetUnitTarget(monster) == 0)//target
	{
		if (GetWoWTickCount() > end)
			return false;
		if (IsGameEnd())
			return false;
		Sleep(500);
	}
	return true;
}
bool CGame::WaitUnitToPosition(const WoWGUID &player, WoWPoint &pos, uint32 milliseconds, float radius, uint32 fromTicks)
{
	WorldPosition ppos;
	uint32 end = fromTicks + milliseconds;
	while (1)//target
	{
		if (IsGameEnd())
			return false;
		if (GetWoWTickCount() > end)
			return false;
		if (m_object.GetUnitPosition(player, ppos, NULL, 0, false))
		{
			if (fabs(ppos.x - pos.x) < radius && fabs(ppos.y - pos.y) < radius && fabs(ppos.z - pos.z) < radius)
				return true;
		}
		Sleep(500);
	}
	return false;
}

bool CGame::WaitUnitToPosition(const WoWGUID &player, WoWPoint &pos, uint32 milliseconds, float radius)
{
	return WaitUnitToPosition(player, pos, milliseconds, radius, GetWoWTickCount());
}
bool CGame::WaitHealerToPosition(WoWPoint &pos, uint32 milliseconds, float radius)
{
	Group &group = GetWorkingGroup();
	Lock();
	WoWGUID healer = group.GetHealer();
	Unlock();
	return healer.IsEmpty() ? true : WaitUnitToPosition(healer, pos, milliseconds, radius);
}
bool CGame::WaitAllPlayerToPosition(WoWPoint &pos, uint32 milliseconds, float radius)
{
	Lock();
	Group group = GetWorkingGroup();
	Unlock();
	uint32 current = GetWoWTickCount();
	for (list<Member>::iterator i = group.members.begin(); i != group.members.end(); i++)
	{
		if (i->guid != GetID())
		{
			if (!WaitUnitToPosition(i->guid, pos, milliseconds, radius, current))
				return false;
		}
	}
	return true;
}

bool CGame::WaitHealerOnline(uint32 milliseconds)
{
	Group &group = GetWorkingGroup();
	Lock();
	WoWGUID healer = group.GetHealer();
	Unlock();
	uint32 end = GetWoWTickCount() + milliseconds;
	while (1)//target
	{
		if (IsGameEnd())
			return false;
		if (GetWoWTickCount() > end)
			return false;
		Lock();
		bool online = group.IsPlayerConnected(healer);
		Unlock();
		if (online)
			return true;
		Sleep(500);
	}
	return false;
}

Group &CGame::GetGroup()
{
	return m_player.m_groupMgr.GetGroup();
}
Group &CGame::GetWorkingGroup()
{
	return GetLFGroup().id.IsEmpty() ? GetGroup() : GetLFGroup();
}

Group &CGame::GetLFGroup()
{
	return m_player.m_groupMgr.GetLFGroup();
}

void CGame::LeaveGroup()
{
	m_player.m_groupMgr.LeaveGroup();
}
void CGame::Invite(LPCTSTR user, LPCTSTR realm)
{
	m_player.m_groupMgr.Invite(user, realm);
}
void CGame::Uninvite(LPCTSTR user)
{
	m_player.m_groupMgr.Uninvite(user, _T(""));
}
void CGame::Accept(LPCTSTR user)
{
	m_player.m_groupMgr.Accept(user);
}
void CGame::SetLeader(LPCTSTR user)
{
	m_player.m_groupMgr.SetLeader(user);
}
void CGame::ChangeLootMethod(uint8 method, uint8 threshold)
{
	m_player.m_groupMgr.ChangeLootMethod(method, threshold);
}
void CGame::ConvertGroupToRaid(bool raid)
{
	m_player.m_groupMgr.ConvertGroupToRaid(raid);
}
void CGame::SetRole(uint32 role)
{
	m_lfg.m_role = role;
}
uint32 CGame::GetRole()
{
	return m_lfg.m_role;
}
BOOL CGame::LookingForGroup(bool justwaittransfer, list<LPCTSTR> &slots, uint32 type)
{
	return m_lfg.Start(justwaittransfer, slots, type) == 0;
}
void CGame::LeaveLFG()
{
	m_lfg.Leave();
}
void CGame::ResetGameState()
{
	ResetInterruptSpells();
	ResetDispelSpells();
	ResetAvoidGroundEffect();
	ResetAvoidLine();
	ResetAvoidCastingSpell();
	ResetAvoidUnit();
	ResetNoThreatMonster();
}
BOOL CGame::ResetInstances()
{
	return m_world.ResetInstances() == 0;
}

uint32 CGame::GetBagSpace()
{
	return m_player.m_itemmanager.GetBagSpace();
}

uint32 CGame::GetClosestPlayer(WoWGUID *guid, float *d, uint32 count, list<LPCTSTR> &excludes)
{
	return m_object.GetClosestPlayer(guid, d, count, excludes);
}
WoWGUID CGame::GetPlayer(LPCTSTR name)
{
	return m_object.GetPlayer(name);
}
uint8 CGame::GetItemDamageScale()
{
	return m_fight->GetItemDamageScale();
}

uint8 *CGame::GetItemModScale()
{
	return m_fight->GetItemModScale();
}
////////////////////////////////////////////////////////////////////////////////
//

////////////////////////////////////////////////////////////////////////////////

void CGame::OnRaidGroupOnly(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 time, type;
	packet >> time >> type;
	//type == 2 will transfer to closest graveyard, 1 will tranfer to homebinder
}
void CGame::QuerySpeicalItem()
{
	//if (m_action.m_nState & CActionState::STATE_DONTSTARTCLIENT)
	//	return;
	uint32 item = (uint32)(IsClientRunning() ? 0x89CE : 0x0935F);
	ByteBuffer packet;
	packet << item;
	//m_pTunnel->SendPacket(CMSG_ITEM_QUERY_SINGLE, packet);//
}
//2010/10/13 19:57:31:770 [Game Received - CMSG_CHAR_RACE_CHANGE]:B2 9E B5 4C 
//male,
//2010/10/17 20:01:27:045 [Game Received - CMSG_CHAR_RACE_CHANGE]:97 E5 BA 4C 
//human,male
//2010/10/17 20:12:54:515 [Game Received - CMSG_CHAR_RACE_CHANGE]:48 E8 BA 4C 
void CGame::OnCharRaceChanged(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 info;
	packet >> info;
	if (m_hClientThread == NULL)
	{
		//update player first
		//m_player.m_player = (Player *)m_object.Find(m_player.m_id);
		m_fight->LoadConfig(*this, m_player.GetClass(), m_player.GetCurrentSpec());
		m_pClient->OnGameCreate(this);
		//only send this packet when we are a in brand new game
		//if (m_nMinTimeSeq == 0)
		//if (m_nMinTimeSeq == 0 || m_player.IsDead() == 2 || m_player.IsFalling())
		m_player.MarkPlayerReady(false);
		m_hClientThread = CreateThread(NULL , 0, (LPTHREAD_START_ROUTINE)ClientProc, this, 0, NULL);
	}
}

void CGame::SendPacket(OpcodeClient cmd, ByteBuffer& packet, bool game)
{
	if (m_action.IsActionEnd())
	{
		//m_pLog->Log(3, "Action end, cant send the packet");
		//return;
	}
	if (m_pTunnel)
		m_pTunnel->SendPacket(cmd, packet, game);
}

void CGame::OnPacket(OpcodeServer cmd, ByteBuffer &packet)
{
	if (m_messagers.find(cmd) == m_messagers.end()) return;
	(m_messagers[cmd].m_this->*m_messagers[cmd].m_function)(cmd, packet);
}

void CGame::OnShowBank(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID guid;
	packet >> guid;
	m_action.Unlock(CActionState::_BANK);
}

