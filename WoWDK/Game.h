#pragma once

#include "Opcodes.h"
#include "BNetFactory.h"
#include "IBotConfig.h"
#include "IBotListener.h"
#include "IGamePlay.h"
#include "IWoWDKClient.h"
#include "Path/MapMgr.h"
#include "MessageHandler.h"
#include "Player.h"
#include "ObjectManager.h"
#include "MonsterGrid.h"
#include "ActionState.h"
#include <afxmt.h>
#include "Action.h"
#include "Config.h"
#include "IGameLog.h"
#include "AssistModule.h"
#include "Packets/NPC.h"
#include "Packets/World.h"
#include "Packets/LfgMgr.h"
#include "Packets/GuildMgr.h"
#include "Packets/PetMgr.h"
#include "Packets/QuestMgr.h"
#include "Packets/Auction.h"
#include "Packets/Taxi.h"
#include "Packets/Chat.h"
#include "Profession.h"

typedef struct MessageHandler
{
	IMessageHandler *m_this;
	MessageFunc m_function;
} MessageHandler;

class CSystemListener : public ISystemInitialListener
{
public:
	void OnMPQInitialized(LPCTSTR path, LPCTSTR local);

	static CSystemListener g_systemListener;
};
class CFight;
class CGame : public IBotListener, IMessageHandler, IGamePlay, IGameLog
{
public:
	CGame(IBotConfig *, ILog *pSystemLog, ILog *pLog, IGameTunnel *tunnel);
	~CGame(void);
	IGamePlay *GetGamePlay()
	{
		return this;
	}

	void Reset(bool changingarea, bool waitclient = true);

	void OnDeathStateUpdate(int health);

	void RegisterMessageHandler(OpcodeServer cmd, void *pThis, MessageFunc func);

	void OnEnter(const WoWGUID &id, LPCTSTR name);
	void OnLeave();
	void OnServerSwitching();
	void OnServerSwitched();
	void OnClose();
	void OnPacket(OpcodeServer cmd, ByteBuffer &packet);

	void OnInternalMessage(int nType, const WoWGUID &player, LPCTSTR strMsg, LPVOID data)
	{
		if (m_pClient)
			m_pClient->OnInternalMessage(this, nType, player, strMsg, data);
	};

	void OnShowBank(OpcodeServer cmd, ByteBuffer& packet);
	void OnRaidGroupOnly(OpcodeServer cmd, ByteBuffer& packet);
	void OnCharRaceChanged(OpcodeServer cmd, ByteBuffer &packet);

	inline void SendPacket(OpcodeClient cmd, ByteBuffer& packet, bool game = true);

	inline void SetLog(ILog *pLog)
	{
		m_pLog = pLog;
	};
	virtual void Log(int nLevel, LPCTSTR lpszFormat, ...)
	{
		if (m_pLog)
		{
			TCHAR szString[512] = { 0 };
			va_list args;
			va_start(args, lpszFormat);
			_vsntprintf(szString, 511, lpszFormat, args);
			va_end(args);
			m_pLog->Format(nLevel, szString);
		}
	};
	virtual void PrintGameResult(int flag, int result)
	{
		m_pTunnel->PrintGameResult(flag, result);
	};
	virtual void SendInternalMessage(const WoWGUID &to, LPCTSTR message, LPVOID data)
	{
		m_pTunnel->SendInternalMessage(to, message, data);
	};
	virtual WoWGUID FindPlayer(LPCTSTR player, LPCTSTR realm)
	{
		return m_pTunnel->FindPlayer(player, realm);
	};
	virtual void StartBot(LPCTSTR player, LPCTSTR realm)
	{
		m_pTunnel->StartBot(player, realm);
	}
	virtual int RequestGroupHelper(LPCTSTR name)
	{
		return m_pTunnel->RequestGroupHelper(name);
	};
	virtual int RequestNewGuild()
	{
		return m_pTunnel->RequestNewGuild();
	};
	virtual WoWGUID RequestCreateGuild()
	{
		return m_pTunnel->RequestCreateGuild();
	};

	virtual int GetGuildRequestList(MemberInfo *info, int len)
	{
		return m_pTunnel->GetGuildRequestList(info, len);
	};
	virtual int GenerateRandomName(LPSTR name, uint8 race, uint8 sex, int nLen)
	{
		return m_pTunnel->GenerateRandomName(name, race, sex, nLen);
	};
	virtual void GuildInviteFinish()
	{
		m_pTunnel->GuildInviteFinish();
	}
	virtual void GuildCreateFinish()
	{
		m_pTunnel->GuildCreateFinish();
	}

	//////////////////////////////////////////////////////////////////////////////////
	virtual IQuest* GetQuestMgr() { return &m_questMgr; };
	virtual IAuction* GetAuctionMgr() { return &m_auctionMgr; };


	virtual void DisableAreaTrigger(uint32 id);
	virtual BOOL ChangeArea();
	virtual BOOL ChangeArea(uint32 area);
	virtual BOOL UseHomeStone();
	virtual BOOL IsOnMount();
	virtual BOOL GetOnMount(BOOL fly);
	virtual BOOL Dismount();
	virtual WoWGUID & GetID() { return m_player.GetID(); };
	virtual LPCTSTR GetPlayerName() { return m_player.m_strName; };
	virtual int GetLevel() { return m_player.GetLevel(); };
	virtual int GetMemberLevel(const WoWGUID &player)
	{
		return m_player.m_groupMgr.GetMemberLevel(player);
	};
	virtual uint8 GetRace() { return m_player.GetRace(); };
	virtual uint8 GetClass() { return m_player.GetClass(); };
	virtual uint32 GetCurrentSpec() { return m_player.GetCurrentSpec(); };

	virtual BOOL DispelSpell(const WoWGUID &target);
	virtual SpellInfo *GetInterruptSpell()
	{
		return m_player.m_spellMgr.m_interruptSpell;
	};
	virtual SpellInfo *GetTauntSpell()
	{
		return m_player.m_spellMgr.m_tauntSpell;
	};
	virtual SpellInfo *GetResurrectSpell()
	{
		return m_player.m_spellMgr.m_resurrectSpell;
	};
	virtual SpellInfo *GetDispelSpell()
	{
		return m_player.m_spellMgr.m_dispelSpell;
	};
	virtual SpellInfo *GetSpell(LPCTSTR spell);
	virtual BOOL IsSpellLearned(LPCTSTR spell);
	BOOL IsSpellLearned(uint32 spell);
	virtual BOOL CastSpell(SpellInfo *pSpell, const WoWGUID &target, BOOL wait = TRUE);
	virtual BOOL CastSpell(SpellInfo *pSpell, const WoWGUID &target, unsigned int type);
	virtual BOOL CastSpell(SpellInfo *pSpell, WoWPoint *pos);
	virtual BOOL CastSpell(LPCTSTR spell, const WoWGUID &target, BOOL wait = TRUE);
	virtual BOOL CastSpell(uint32 spell, const WoWGUID &target, unsigned int type);
	virtual BOOL CheckSpellPower(SpellInfo *spell);
	virtual int GetAuras(Aura* auras, int len);
	virtual int GetAuras(const WoWGUID &target, Aura* auras, int len);
	virtual BOOL HasAura(const WoWGUID& target, LPCTSTR aura);
	virtual int GetTotems(Aura* auras, int len);
	virtual WoWGUID HasPet(const WoWGUID &owner, LPCSTR spellName);
	virtual WoWGUID HasGuardianPet();
	virtual BOOL HasPet(const WoWGUID &owner, uint32 entryid);
	virtual void PetAction(uint32 spell, uint32 flag, const WoWGUID &target, const WoWPoint *pos);
	virtual void CheckAuras();

	virtual void ChatMessageParty(LPCTSTR msg)
	{
		m_player.ChatMessageParty(msg);
	};
	virtual void Whisper(const WoWGUID &player, LPCTSTR msg)
	{
		m_player.Whisper(player, msg);
	};

	inline float GetHoverHeight()
	{
		return m_player.m_player->m_unitData.HoverHeight * m_player.m_player->m_objectData.Scale;
	};
	virtual void GetPosition(float *x, float *y, float *z, float *o, uint32 *m)
	{
		WorldPosition pos = m_player.GetPosition();
		if (x) *x = pos.x;
		if (y) *y = pos.y;
		if (z) *z = pos.z;
		if (o) *o = pos.o;
		if (m) *m = GetMapID();
	};
	virtual float GetHeight(float x, float y, float z, float maxSearchDist = 10.f)
	{
		return m_map.GetHeight(x, y, z, DEFAULT_FROM_HEIGHT, maxSearchDist);
	};

	virtual void SetTrainerNpc(uint32 entry)
	{
		m_trainerNpc = entry;
	};
	virtual void SetRepairNpc(uint32 entry)
	{
		if (entry == 0)
		{
			m_repairNpc = entry;
			m_repairNpc2 = entry;
		}
		else if (m_repairNpc == 0)
			m_repairNpc = entry;
		else
			m_repairNpc2 = entry;
	};
	virtual void SetCookNpc(uint32 entry)
	{
		m_cookNpc = entry;
	}
	virtual void SetArrowNpc(uint32 entry)
	{
		m_arrowNpc = entry;
	}
	virtual void SetWeaponMaster(uint32 entry)
	{
		m_weaponMaster = entry;
	}
	virtual void SetAuctioneer(uint32 entry)
	{
		m_auctioneer = entry;
	}
	WoWGUID RuntoNpc(uint32 entry)
	{
		WoWGUID npc = m_object.GetUnitByEntry(entry);
		if (!npc)
		{
			std::map<uint32, TargetInfo>::iterator i = QuestDataStore::instance.creatures.find(entry);
			if (i == QuestDataStore::instance.creatures.end())
			{
				Log(2, _T("not found the npc:%d!"), entry);
				return 0;
			}
			if (RunTo(i->second.pos.begin()->x, i->second.pos.begin()->y, i->second.pos.begin()->z, 1.f, 3.f) == 0)
			{
				Log(2, _T("run to npc failed!"));
				return 0;
			}
			npc = m_object.GetUnitByEntry(entry);;
			if (!npc)
			{
				Log(2, _T("No NPC found"));
				return 0;
			}
		}
		if (m_player.RunTo(npc, false, 3.f, false, false, !m_player.m_protectOther, false, true) == 1)
			return npc;
		return 0;
	}
	WoWGUID RunTo(const WoWGUID& unit, bool fixZ, float distance, bool fight_mode, bool check_timeout, bool check_danger)
	{
		WoWGUID result;
		while ((result = m_player.RunTo(unit, fixZ, distance, fight_mode, false, !m_player.m_protectOther, check_timeout, check_danger)) != WoWGUID(1))
		{
			if (!result.IsEmpty() && result.IsCreature() && IsAttackable(result))
			{
				if (Attack(result, NULL, false) == ATTACK_RESULT_DANGEROUS)
					return RUN_RESULT_DANGER_AROUND;
			}
			else
				break;
			if (IsGameEnd() || IsDead())
				return WoWGUID(0);
		}
		return result;
	}
	virtual WoWGUID RunTo(float x, float y, float z, float speed, float distance, bool direct = false, bool corpse = false, RunningCallback *callback = NULL)
	{ 
		WoWGUID result;
		while ((result = m_player.RunTo(NULL, NULL, -1, -1, x, y, z, speed, distance, corpse, direct, true, callback)) != WoWGUID(RUN_RESULT_SUCCEED))
		{
			if (!result.IsEmpty() && result.IsCreature() && IsAttackable(result))
			{
				WoWGUID attack_result = Attack(result, NULL, false);
				if (attack_result == ATTACK_RESULT_DANGEROUS)
					return RUN_RESULT_DANGER_AROUND;
				else if (attack_result == ATTACK_RESULT_FARAWAY_FROM_ASSISTING)
					return RUN_RESULT_FARAWAY_FROM_ASSISTING;
			}
			else
				break;
			if (IsGameEnd() || (!corpse && IsDead()))
				return RUN_RESULT_UNKNOWN_ERROR;
		}
		return result;
	};
	virtual void FallTo(float x, float y, float z)
	{
		m_player.m_movement.FallTo(x, y, z);
	}

	void ChangeTransport(const WoWGUID& transport, bool enter, uint8 seat);

	virtual void PrepareFight();
	/**
	 * 0 succeed
	 * 1 not found the target
	 * 2 target lid doest not exist
	 */
	virtual int Fight() { return 0; };
	void Resurrect();
	virtual WoWGUID NeedAssist(BOOL includeThreat);
	virtual WoWGUID NeedAssistAllMonsters(BOOL includeThreat);
	WoWGUID GetAttackingTargetWhileAssist(float tonpcRadis);

	uint32 GetGroupWoWGUIDs(WoWGUID *guids, int maxCount);

	BOOL IsMonsterTargetUs(const WoWGUID& unit);
	bool IsNotTargetMe(const WoWGUID& unit);

	virtual void StopAssist()
	{
		m_bStopAssist = true;
	};
	virtual void AssistPlayer(const WoWGUID &player, StopAssistCallback *cb = NULL);
	virtual bool AssistPlayerOneTarget(const WoWGUID &player, StopAssistCallback *cb = NULL);
	virtual WoWPoint GetPlayerPosition(const WoWGUID &player, bool &fromGroupState);
	virtual void SaveItems();
	virtual BOOL Sell();
	virtual BOOL Repair();
	virtual BOOL Buy(uint32 npc, uint32 item, uint32 count);
	virtual BOOL Buy(uint32 item, uint32 count);
	BOOL IsBuyItemComplete(uint32 item, uint32 count);

	virtual BOOL Auction(uint32 item, uint32 count, uint32 acceptedSiglePrice);
	BOOL HasSpellToLearn();
	virtual BOOL Train(bool visibleOnly);
	virtual BOOL TrainWeapon(uint32 entry);
	virtual BOOL TrainProfession(uint32 entry);
	virtual BOOL TrainProfession(uint32 skilltype, uint32 entry, uint32 reagent);
	void LearnRecipe();
	void OpenLootableItem();
	void BackFromBattleField();
	virtual BOOL ListInventory(const WoWGUID &npc);

	virtual BOOL GossipNpc(uint32 npctype, list<LPCTSTR> &msgs, BOOL quest);

	virtual LootResult Loot();
	virtual LootResult Loot(const WoWGUID &target);
	LootResult Loot(const WoWGUID &target, bool check_state, uint32 waitTicks = 0);
	virtual void SetLootRadius(float radius)
	{
		m_lootRadius = radius;
	};
	void SellAndReturn();


	virtual BOOL PickCorpse();

	virtual Group &GetGroup();
	virtual Group &GetWorkingGroup();
	virtual void LeaveGroup();
	virtual Group &GetLFGroup();
	virtual void Invite(LPCTSTR user, LPCTSTR realm);
	virtual void Uninvite(LPCTSTR user);
	virtual void Accept(LPCTSTR user);
	virtual void SetLeader(LPCTSTR user);
	virtual void ChangeLootMethod(uint8 method, uint8 threshold);
	virtual void ConvertGroupToRaid(bool raid);
	virtual void SetRole(uint32 role);
	virtual uint32 GetRole();
	virtual BOOL LookingForGroup(bool justwaittransfer, list<LPCTSTR> &slots, uint32 type);
	virtual void LeaveLFG();
	virtual void ForceRefreshGroupInfo()
	{
		m_player.m_groupMgr.RefreshGroupInformation();
	}

	virtual void ResetGameState();
	virtual BOOL ResetInstances();

	virtual BOOL IsInParty(const WoWGUID &friendid) { return m_player.IsInParty(friendid); };

	virtual int GetHealth()
	{
		return m_player.GetHealth();
	};
	virtual int GetHealthPercentage();
	virtual int GetMana();
	virtual int GetPower();
	virtual int GetPower(uint32 type);
	virtual int GetMaxPower(uint32 type);
	virtual int GetPower(uint32 index, uint32 type);
	virtual int GetMaxPower(uint32 index, uint32 type);
	virtual int GetManaPercentage();
	virtual int GetBaseMana()
	{
		return m_player.m_player->m_unitData.BaseMana;
	};
	virtual WoWGUID GetUnitOwner(LPCTSTR name, const WoWGUID &owner);
	virtual WoWGUID GetUnitTarget(const WoWGUID &target);
	virtual int GetUnitHealth(const WoWGUID &target);
	virtual int GetUnitHealthPercentage(const WoWGUID &target);
	virtual int GetUnitMana(const WoWGUID &target);
	virtual int GetUnitManaPercentage(const WoWGUID &target);
	virtual uint32 GetMonsterAttackMeCount(const WoWGUID target, uint32* enemyHealth);
	virtual bool GetUnitPosition(const WoWGUID &target, WoWPoint &point, float *size = NULL);
	virtual bool IsUnitAttackable(const WoWGUID& unit) { return IsAttackable(unit); };
	virtual float GetDistanceToUnit(const WoWGUID &unit);
	virtual int GetMinDurability();
	virtual int GetAttackingMeCount();
	virtual BOOL IsInCombat() { return m_player.IsInCombat(); };
	virtual BOOL IsInEngageUnit() { return m_world.IsInEngageUnit(); };
	bool GetObjectPosition(const WoWGUID& target, WoWPoint& point, float* size);

	virtual BOOL KillClosestMonster(list<uint32> *lids, list<LPCTSTR> *names, int nRadius, int nMinLevel = -1, int nMaxLevel = -1);
	virtual bool Pull(const WoWGUID &target);
	virtual void InstantFight(const WoWGUID &target, float distance, bool facing);
	virtual void InstantHeal(const WoWGUID &target, float distance);
	BOOL IsMeleer(const WoWGUID& target);
	WoWGUID TryPull(WoWGUID& target, bool forcekill);

	void SetGridTarget(const WoWGUID& target);
	void UpdateMonstersPositions();

	void SetSelection(const WoWGUID& target)
	{
		m_player.m_combat.SetSelection(target);
	}

	bool GetSafeMonsterObject(
		map<uint32, uint32>* lid,
		map<uint32, uint32>* objects,
		map<WoWGUID, uint64>* excludes,
		const WorldPosition& from,
		float radius,
		WoWGUID* result);

	BOOL IsDangerAround(float x, float y, float z, bool isgameobject, uint32 *score);

	void InitialAttack(WoWGUID monster);
	bool AttackingMeIsDangerous(WoWGUID target, uint32* attackingCount);
	virtual int Attack(const WoWGUID &target, FastLoot fastLoot, bool forceKill, float minDistance = 0.f, StopAttack stop = NULL);
	bool Flee(bool kite);
	virtual WoWGUID PatrolTo(list<uint32> *lids, list<LPCTSTR> *monsters, int nMinLevel, int nMaxLevel, float x, float y, float z);
	virtual void SetDesiredSpec(uint32 spec)
	{
		m_player.SetDesiredSpec(spec);
	}

	virtual void AddInterruptSpell(LPCSTR spell)
	{
		m_player.AddInterruptSpell(spell);
	}
	virtual void AddDispelSpell(LPCSTR spell)
	{
		m_player.AddDispelSpell(spell);
	}
	virtual void ResetInterruptSpells()
	{
		m_player.ResetInterruptSpells();
	}
	virtual void ResetDispelSpells()
	{
		m_player.ResetDispelSpells();
	}
	virtual void AddAvoidGroundEffect(LPCSTR spell)
	{
		m_player.AddAvoidGroundEffect(spell);
	}
	virtual void ResetAvoidGroundEffect()
	{
		m_player.ResetAvoidGroundEffect();
	}
	virtual void AddAvoidCastingSpell(LPCSTR spell)
	{
		m_player.AddAvoidCastingSpell(spell);
	}
	virtual void ResetAvoidCastingSpell()
	{
		m_player.ResetAvoidCastingSpell();
	}
	virtual void AddAvoidUnit(uint32 entry, LPCSTR spell, bool aura, float radius)
	{
		m_player.AddAvoidUnit(entry, spell, aura, radius);
	}
	virtual void ResetAvoidUnit()
	{
		m_player.ResetAvoidUnit();
	}
	virtual void AddAvoidLine(WoWPoint &p1, WoWPoint &p2, float width)
	{
		m_player.AddAvoidLine(p1, p2, width);
	}
	virtual void ResetAvoidLine()
	{
		m_player.ResetAvoidLine();
	};
	void AddNoThreatMonster(LPCSTR name)
	{
		m_player.AddNoThreatMonster(name);
	};
	void ResetNoThreatMonster()
	{
		m_player.ResetNoThreatMonster();
	};

	virtual void SetFightMode(bool strength, bool protectOther, bool autoLoot)
	{
		m_player.SetFightMode(strength, protectOther, autoLoot);
	}
	virtual void SetMonsterExclusive(MonsterExcludeCallback *excludes)
	{
		m_player.SetMonsterExclusive(excludes);
	}
	 
	void WaitOutofCombat(uint32 miliseconds = 3000);

	uint32 GetProjectileType();
	uint32 NeedProjectileCount(uint32 type);
	uint32 GetProjectileItemId(uint32 type);
	uint32 GetAmmoId() { return m_player.GetAmmoId(); };
	void SetAmmoId(uint32 ammoId);

	void BuyProjectile();

	virtual BOOL NeedRest();
	virtual BOOL TakeRest(BOOL wait = true);
	virtual LPCTSTR GetObjectName(const WoWGUID &obj);
	virtual WoWGUID GetObject(LPCTSTR name, bool health, float distance = 1000.f);
	virtual WoWGUID GetObject(LPCTSTR *name, int len, bool health, float distance = 1000.f);
	virtual int GetObjects(LPCTSTR name, WoWGUID *results, int nLen);
	virtual WoWGUID GetObject(uint32 type);
	virtual WoWGUID GetUnit(uint32 entry);
	virtual WoWGUID GetGameObject(uint32 entry);
	WoWGUID GetSpellFocusObject(uint32 focusId)
	{
		const WorldPosition& pos = m_player.GetPosition();
		return m_object.GetSpellFocusObject(pos, focusId);
	}
	virtual bool GetObjectPosition(const WoWGUID& target, WoWPoint& point);
	bool GetTransportPosition(const WoWGUID& target, WoWPoint& point, uint32* tonextnodeleft);
	virtual uint8 GetGameObjectState(const WoWGUID& obj);
	virtual WoWGUID IsOnMonsterPatrolPath(LPCTSTR monster, float distance, float guard_radius);
	virtual WoWGUID GetObjectOwner(LPCTSTR name, const WoWGUID &owner);
	virtual BOOL IsDoorOpen(uint32 entry);
	virtual BOOL OpenDoor(LPCTSTR door, LPCTSTR key);
	virtual BOOL OpenChest(LPCTSTR chest);
	virtual BOOL IsHostileTo(const WoWGUID &monster);
	virtual BOOL IsNeutralTo(const WoWGUID &monster);
	virtual BOOL IsAttackable(const WoWGUID &monster);
	virtual bool GetUnitFlags(const WoWGUID& guid, uint32& flag, uint32& flag2, uint32& flag3, uint32& npcflag, uint32& npcflag2, uint32& dyncFlags);
	virtual WoWGUID GetMonsterAttackMe();
	virtual WoWGUID GetClosestMonster(float x, float y, float z, float radius);
	virtual bool WaitSomeonePull(const WoWGUID &monster, uint32 milliseconds);
	virtual bool WaitUnitToPosition(const WoWGUID &player, WoWPoint &pos, uint32 milliseconds, float radius);
	bool WaitUnitToPosition(const WoWGUID &player, WoWPoint &pos, uint32 milliseconds, float radius, uint32 fromTicks);
	virtual bool WaitHealerToPosition(WoWPoint &pos, uint32 milliseconds, float radius);
	virtual bool WaitAllPlayerToPosition(WoWPoint &pos, uint32 milliseconds, float radius);
	virtual bool WaitHealerOnline(uint32 milliseconds);

	uint32 GetClosestPlayer(WoWGUID *guid, float *d, uint32 count, list<LPCTSTR> &excludes);
	virtual WoWGUID GetPlayer(LPCTSTR name);

	virtual void ProtectOthers();


	virtual BOOL GoFishing();

	virtual BOOL ReadMail();
	virtual void SendMail(Mail &mail, BOOL wait = TRUE);

	virtual uint32 Logout();
	virtual void CancelLogout();

	virtual uint32 GetBagSpace();
	virtual uint32 GetRange();

	virtual uint32 GetCoinage()
	{
		return m_player.GetCoinage();
	};
	virtual uint32 GetMapID()
	{
		return m_world.m_mapid;
	};
	virtual BOOL IsInDungeon()
	{
		return DBStore::g_instance.IsDungeon(m_world.m_mapid);
	};
	virtual uint32 GetLFGMapID()
	{
		return m_lfg.GetMapId();
	};
	virtual uint32 LFGTeleport(bool out)
	{
		return m_lfg.Teleport(out);
	};
	virtual uint32 GetLFGState()
	{
		return m_lfg.m_state;
	}
	virtual bool HasGuild()
	{
		return m_guild.HasGuild();
	};
	virtual bool HasCompleteChallenge()
	{
		return m_guild.HasCompleteChallenge();
	};
	virtual bool GuildInvite(LPCTSTR name)
	{
		return m_guild.Invite(name);
	};
	virtual void QuitGuild()
	{
		m_guild.Quit();
	}
	virtual void SetGuildRankPermission(uint32 rank, LPCSTR rank_name, uint32 flags, uint32 oldflags, uint32 withdraw_gold)
	{
		m_guild.SetRankPermission(rank, rank_name, flags, withdraw_gold);
	};
	virtual bool BuyPetition(LPCSTR guildname);
	virtual bool OfferPetition(const WoWGUID &player);
	virtual bool TurnInPetition();
	virtual int GetPetitionSignatures(WoWGUID *signatures, int len);
	virtual void SetPetitionProvider(const WoWGUID &provider);
	virtual void SetGuildInviter(LPCTSTR inviter);

	virtual void AddKeepItem(LPCTSTR item, int count);
	virtual void AddKeepItem(uint32 item, int count);
	virtual WoWGUID GetEquipItem(LPCTSTR item, uint8 &slot);
	virtual WoWGUID GetInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot);
	virtual WoWGUID GetNextInventoryItem(LPCTSTR item, uint8 &bag, uint8 &slot);
	virtual BOOL GetFreeInventorySlot(uint8 &bag, uint8 &slot);
	virtual uint32 GetItemCount(uint32 entry);
	virtual uint32 GetItemCount(LPCTSTR item);
	virtual uint32 GetItemCount(const WoWGUID &itemid);
	virtual BOOL UseEquipItem(const WoWGUID &item, uint8 slot, const WoWGUID &target, uint32 type = TARGET_FLAG_UNIT);
	virtual uint32 UseItem(uint8 bag, uint8 slot, const WoWGUID &item, const WoWGUID &target, uint32 type, BOOL wait = TRUE);
	virtual void UseItem(uint8 bag, uint8 slot, const WoWGUID &item, uint32 spell, const WoWGUID &target, uint32 type, BOOL wait = TRUE);
	virtual void OpenGameObject(LPCTSTR obj, BOOL wait = TRUE);
	virtual void OpenGameObject(const WoWGUID& guid, CActionState::ActionType action, BOOL wait = TRUE);
	virtual WoWGUID GetEquipment(uint32 slot);
	virtual BOOL IsEquipmentEnchant(uint32 slot, uint32 effect);
	virtual _SpellEntry *GetItemSpell(const WoWGUID &item);
	virtual ItemProto *GetItemProto(const WoWGUID &item)
	{
		return m_player.m_itemmanager.GetItemProto(item);
	};
	virtual void AutoEquip();
	virtual bool EquipItem(uint32 entry);

	virtual void SplitItem(LPCTSTR item, uint8 count);
	virtual void SplitItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot, uint8 count);
	void SwapItem(uint8 frombag, uint8 fromslot, uint8 tobag, uint8 toslot);
	void OpenItem(LPCTSTR item);
	virtual void Trade(const WoWGUID &player, list<uint32> &items, uint64 gold);
	virtual void TradeAccept();
	virtual void TradeAcceptGold(uint64 gold);

	//
	BOOL ActivateBank();

	void MapUpdate(float x, float y)
	{
		m_map.Update(x, y, GetMapID());
	};

	//////////////////////////////////////////////////////////////////////////////////

	virtual void SetStopTime(uint32 end)
	{
		m_action.SetStopTime(end);
	}
	virtual BOOL IsTimerOut()
	{
		return m_action.IsTimerOut();
	}

	virtual BOOL IsGameEnd()
	{
		return m_action.IsEnd();
	};
	virtual BOOL IsGameReady()
	{
		return !m_action.IsPending();
	}
	virtual uint32 IsDead()
	{
		return m_player.IsDead();
	};
	virtual bool IsDead(const WoWGUID &guid)
	{
		return m_object.IsDead(guid);
	};
	virtual BOOL IsRooted()
	{
		return m_player.m_movement.IsRooted() || !m_player.m_movement.AllowMove() || m_player.IsStunned();
	};
	bool IsSwimOrFly()
	{
		return m_player.m_movement.m_mi.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_SWIMMING);
	}
	void GetHomeInfo(WoWPoint &pos, uint32 &map, uint32 &area)
	{
		pos.x = m_world.m_home.x;
		pos.y = m_world.m_home.y;
		pos.z = m_world.m_home.z;
		map = m_world.m_home.map;
		area = m_world.m_home.area;
	}
	virtual bool IsScenarioEventComplete(uint32 id)
	{
		return m_world.ScenarioEventComplete(id);
	};
	virtual bool IsScenarioComplete()
	{
		return m_world.ScenarioComplete();
	};
	inline void Lock() {m_cs.Lock();};
	inline void Unlock() {m_cs.Unlock();};

	virtual void EndGame(int restartseconds, LPCTSTR state = NULL)
	{
		if (!m_action.IsPending())
			m_pTunnel->EndGame(restartseconds, state);
	};
	virtual void RefreshGameServer()
	{
		if (!m_action.IsPending())
			m_pTunnel->RefreshRealm();
	};
	virtual int GetTryCount()
	{
		return m_pTunnel->GetTryCount();
	};

	CActionState m_action;
	CConfig m_config;

	inline BOOL IsClientRunning()
	{
		return m_hClientThread != NULL;
	};
	AssistModule *GetAssistModule()
	{
		return m_pAssistModule;
	};
	void SetAssistModule(AssistModule *module)
	{
		Lock();
		m_pAssistModule = module;
		Unlock();
	};

	uint32 GetLastTimeSyncTick()
	{
		return m_nLastTimeSeqTick;
	};

	uint8 GetItemDamageScale();
	uint8 *GetItemModScale();
	void QuerySpeicalItem();

	void StartClient();
	void MarkPlayerReadyIfOnTransport();

	WoWGUID GetTransportOn()
	{
		return m_player.m_movement.m_mi.transport.guid;
	}

	void ResetData();
private:

	static DWORD WINAPI ClientProc (CGame *lpGame);
	static DWORD WINAPI AssistProc(CGame *lpGame);
	HANDLE m_hClientThread;
	HANDLE m_hAssistThread;
	AssistModule *m_pAssistModule;
	HMODULE m_hClient;
	IWoWDKClient *m_pClient;

	ILog *m_pSystemLog;

	//MessageHandler m_messagers[0x1000];
	map<uint16, MessageHandler> m_messagers;

	map<uint32, float> m_maxSpellRadius;

	CFight *m_fight;
	uint32 m_trainerNpc;
	uint32 m_repairNpc;
	uint32 m_repairNpc2;
	uint32 m_cookNpc;
	uint32 m_arrowNpc;
	uint32 m_weaponMaster;
	uint32 m_auctioneer;

	uint32 m_nLastTimeSeqTick;
	uint32 m_nMinTimeSeq;
	bool m_bStopAssist;
	float m_lootRadius;

	friend class CPlayer;
	friend class CMovement;
	friend class CObjectManager;
	friend class CStatUpdate;
	friend class NPC;
	friend class World;
	friend class SpellMgr;
	friend class LfgMgr;
	friend class GuildMgr;
	friend class CItemManager;
	friend class CWeaponMaster;
	friend class Taxi;
	friend class CProfessionMgr;
	friend class FleeCallback;
	friend class PullCallback;
	friend class MyQuestMgr;
	friend class Unit;

public:
	CMapMgr m_map;
	CPlayer m_player;
	CObjectManager m_object;
	MonsterGridMgr m_monsterGrid;
	NPC m_npc;
	World m_world;
	LfgMgr m_lfg;
	GuildMgr m_guild;
	PetMgr m_pet;
	QuestMgr m_quest;
	MyQuestMgr m_questMgr;
	Taxi m_taxi;
	CProfessionMgr m_profession;
	AuctionMgr m_auctionMgr;
	ChatMgr m_chatMgr;

	CCriticalSection m_cs;

	static class CInitial
	{
	public:
		CInitial();
		~CInitial();
		uint32 timePeriod;
	} g_initial;
};
