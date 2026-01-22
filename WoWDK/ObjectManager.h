#pragma once

#include "MessageHandler.h"
#include "Item.h"
#include <map>
#include <afxmt.h>
#include "Player.h"
#include <list>
#include <set>
#include "DataStores/DBStore.h"

using namespace std;


enum OBJECT_UPDATE_TYPE
{
    UPDATETYPE_VALUES               = 0,
    UPDATETYPE_CREATE_OBJECT        = 1,
    UPDATETYPE_CREATE_OBJECT2       = 2,
    UPDATETYPE_OUT_OF_RANGE_OBJECTS = 3,
	UPDATETYPE_MOVEMENT             = -1,
	UPDATETYPE_NEAR_OBJECTS         = -3
};


enum OBJECT_UPDATE_FLAGS
{
    UPDATEFLAG_NONE                  = 0x0000,
    UPDATEFLAG_SELF                  = 0x0001,
    UPDATEFLAG_TRANSPORT             = 0x0002,
    UPDATEFLAG_HAS_TARGET            = 0x0004,
    UPDATEFLAG_LIVING                = 0x0008,
    UPDATEFLAG_STATIONARY_POSITION   = 0x0010,
    UPDATEFLAG_VEHICLE               = 0x0020,
    UPDATEFLAG_TRANSPORT_POSITION    = 0x0040,
    UPDATEFLAG_ROTATION              = 0x0080,
    UPDATEFLAG_ANIMKITS              = 0x0100,
    //UPDATEFLAG_AREATRIGGER           = 0x0200,
    //UPDATEFLAG_GAMEOBJECT            = 0x0400,
    //UPDATEFLAG_REPLACE_ACTIVE        = 0x0800,
    //UPDATEFLAG_NO_BIRTH_ANIM         = 0x1000,
    //UPDATEFLAG_ENABLE_PORTALS        = 0x2000,
    //UPDATEFLAG_PLAY_HOVER_ANIM       = 0x4000,
    //UPDATEFLAG_IS_SUPPRESSING_GREETINGS = 0x8000
    //UPDATEFLAG_SCENEOBJECT           = 0x10000,
    //UPDATEFLAG_SCENE_PENDING_INSTANCE = 0x20000
};


enum NPCFlags
{
    UNIT_NPC_FLAG_NONE                  = 0x00000000,
    UNIT_NPC_FLAG_GOSSIP                = 0x00000001,       // 100%
    UNIT_NPC_FLAG_QUESTGIVER            = 0x00000002,       // 100%
    UNIT_NPC_FLAG_UNK1                  = 0x00000004,
    UNIT_NPC_FLAG_UNK2                  = 0x00000008,
    UNIT_NPC_FLAG_TRAINER               = 0x00000010,       // 100%
    UNIT_NPC_FLAG_TRAINER_CLASS         = 0x00000020,       // 100%
    UNIT_NPC_FLAG_TRAINER_PROFESSION    = 0x00000040,       // 100%
    UNIT_NPC_FLAG_VENDOR                = 0x00000080,       // 100%
    UNIT_NPC_FLAG_VENDOR_AMMO           = 0x00000100,       // 100%, general goods vendor
    UNIT_NPC_FLAG_VENDOR_FOOD           = 0x00000200,       // 100%
    UNIT_NPC_FLAG_VENDOR_POISON         = 0x00000400,       // guessed
    UNIT_NPC_FLAG_VENDOR_REAGENT        = 0x00000800,       // 100%
    UNIT_NPC_FLAG_REPAIR                = 0x00001000,       // 100%
    UNIT_NPC_FLAG_FLIGHTMASTER          = 0x00002000,       // 100%
    UNIT_NPC_FLAG_SPIRITHEALER          = 0x00004000,       // guessed
    UNIT_NPC_FLAG_SPIRITGUIDE           = 0x00008000,       // guessed
    UNIT_NPC_FLAG_INNKEEPER             = 0x00010000,       // 100%
    UNIT_NPC_FLAG_BANKER                = 0x00020000,       // 100%
    UNIT_NPC_FLAG_PETITIONER            = 0x00040000,       // 100% 0xC0000 = guild petitions, 0x40000 = arena team petitions
    UNIT_NPC_FLAG_TABARDDESIGNER        = 0x00080000,       // 100%
    UNIT_NPC_FLAG_BATTLEMASTER          = 0x00100000,       // 100%
    UNIT_NPC_FLAG_AUCTIONEER            = 0x00200000,       // 100%
    UNIT_NPC_FLAG_STABLEMASTER          = 0x00400000,       // 100%
    UNIT_NPC_FLAG_GUILD_BANKER          = 0x00800000,       // cause client to send 997 opcode
    UNIT_NPC_FLAG_SPELLCLICK            = 0x01000000,       // cause client to send 1015 opcode (spell click)
    UNIT_NPC_FLAG_PLAYER_VEHICLE        = 0x02000000,       // players with mounts that have vehicle data should have it set
    UNIT_NPC_FLAG_MAILBOX               = 0x04000000,       // mailbox
    UNIT_NPC_FLAG_REFORGER              = 0x08000000,       // reforging
    UNIT_NPC_FLAG_TRANSMOGRIFIER        = 0x10000000,       // transmogrification
    UNIT_NPC_FLAG_VAULTKEEPER           = 0x20000000        // void storage
};

// byte value (UNIT_FIELD_BYTES_1, 0)
enum UnitStandStateType
{
	UNIT_STAND_STATE_STAND = 0,
	UNIT_STAND_STATE_SIT = 1,
	UNIT_STAND_STATE_SIT_CHAIR = 2,
	UNIT_STAND_STATE_SLEEP = 3,
	UNIT_STAND_STATE_SIT_LOW_CHAIR = 4,
	UNIT_STAND_STATE_SIT_MEDIUM_CHAIR = 5,
	UNIT_STAND_STATE_SIT_HIGH_CHAIR = 6,
	UNIT_STAND_STATE_DEAD = 7,
	UNIT_STAND_STATE_KNEEL = 8,
	UNIT_STAND_STATE_SUBMERGED = 9
};


class CGame;
class CObjectManager : public IMessageHandler
{
public:
	CObjectManager(CGame &game);
	virtual ~CObjectManager(void);

	void Reset();

	void RegisterMessageHandler(CGame &game);

	WoWObject *Find(const WoWGUID &id);
	//uint32 GetObjectValue(const WoWGUID &id, uint32 index);
	//uint64 GetObjectValue64(const WoWGUID &id, uint32 index);
	//WoWGUID GetObjectGUID(const WoWGUID &id, uint32 index);


	LPCTSTR GetPlayerName(const WoWGUID &guid, bool wait = false);
	LPCTSTR GetRealmName(uint32 id, bool wait = false);
	LPCTSTR GetRealmName(const WoWGUID &player, bool wait = false);
	void QueryAllObjectTemplates();
	void QueryAllCreatureTemplates();
	CreatureTemplate *GetCreatureTemplate(uint32 entry, bool wait = false);
	GameObjectTemplate *GetGameObjectTemplate(uint32 entry, const WoWGUID &guid, bool wait = false);
	static inline FactionTemplateEntry const*GetFactionTemplate(uint32 entry)
	{
		unordered_map<uint32, FactionTemplateEntry *>::iterator i = DBStore::g_instance.m_factiontemplates.find(entry);
		return i != DBStore::g_instance.m_factiontemplates.end() ? i->second : NULL;
	};

	float GetObjectDistance2D(const WoWGUID &guid1, const WoWGUID &guid2);

	uint32 GetObjectEntryId(const WoWGUID& id);
	uint32 GetGameObjectFlags(const WoWGUID& id);
	uint8 GetGameObjectState(const WoWGUID& id);
	WoWGUID GetUnitTarget(const WoWGUID &target);
	int GetUnitLevel(const WoWGUID &unit);
	uint64 GetUnitMaxHealth(const WoWGUID& unit);
	bool GetPlayerInfo(const WoWGUID &player, int &level, uint8 &klass);
	bool GetPlayerInfo2(const WoWGUID &player, bool &dead, bool &combat);
	bool IsDead(const WoWGUID &guid);
	bool GetUnitHealth(const WoWGUID &guid, uint32 &health);
	bool GetUnitMana(const WoWGUID &guid, uint32 &mana);
	bool GetUnitPosition(const WoWGUID &guid, WorldPosition &pos, float *size, uint32 when, bool o);
	bool GetObjectPosition(const WoWGUID &guid, WorldPosition &pos, float *size);
	bool GetTransportPosition(const WoWGUID& guid, WorldPosition& pos, uint32& time, uint32* tonext);
	uint32 GetTransportTime(const WoWGUID& guid);
	uint32 GetTransportCycleTime(const WoWGUID& guid, uint32 current);
	uint32 GetTransportCreateCycleTime(const WoWGUID& guid);
	uint32 GetTransportServerTime(const WoWGUID& guid);
	void WaitTransportTillStop(const WoWGUID& guid);

	bool GetUnitFlag(const WoWGUID &guid, uint32 &flag, uint32 &flag2);
	bool IsFleeing(const WoWGUID& unit);

	bool GetObjectDynamicFlag(const WoWGUID &guid, uint32 &flag);
	bool GetUnitFlags(const WoWGUID& guid, uint32& flag, uint32& flag2, uint32& flag3, uint32 &npcflag, uint32& npcflag2, uint32& dyncFlags);

	bool IsUnitStateAttackable(const WoWGUID& guid);
	bool IsUnitAtMelee(const WoWGUID& guid);

	int GetAuras(const WoWGUID &target, Aura* auras, int len);
	bool HasAura(const WoWGUID& target, LPCTSTR aura);
	int GetTotem(const WoWGUID &owner, Aura* auras, int len);
	WoWGUID HasPet(const WoWGUID &owner, LPCSTR spellName);
	bool HasPet(const WoWGUID &owner, uint32 entryid);

	int GetUnitHealthPercentage(const WoWGUID &target);
	int GetUnitManaPercentage(const WoWGUID &target);
	WoWGUID GetClosestObject(LPCTSTR name, const WorldPosition &from, bool health, float maxdistance = 10000.f, MonsterExcludeCallback *excludes = NULL);
	WoWGUID GetClosestObject(LPCTSTR *name, int len, const WorldPosition &from, bool health, float maxdistance = 10000.f, MonsterExcludeCallback *excludes = NULL);
	int GetObjects(LPCTSTR name, WoWGUID *results, int nLen);
	WoWGUID IsOnMonsterPatrolPath(LPCTSTR monster, float distance, float guard_radius, const WorldPosition &from, MonsterExcludeCallback *exclude);

	LPCTSTR GetObjectName(const WoWGUID &obj);
	LPCSTR GetObjectName_singlechar(const WoWGUID &obj);
	void GetMonsters(uint32 lid, WorldPosition &from, float radius, list<WoWGUID> &result);
	void GetHostileMonsters(WorldPosition& from, float radius, float minradius, list<WoWGUID>& result);
	void GetMonsterAttackme(const WoWGUID& me, const WoWGUID& target, list<WoWGUID>& result);
	WoWGUID GetRangeMonsterAttackingme(const WoWGUID& me);
	uint32 GetMonsterAttackMeThreat(const WoWGUID target);
	uint32 GetMonsterAttackMeCount(const WoWGUID target, uint32 *enemyHealth);
	bool GetClosestMonster(list<uint32> *lid,
							list<LPCTSTR> *names, 
							const WorldPosition &from, 
							float radius, 
							int nMinLevel, 
							int nMaxLevel, 
							WoWGUID *targets,
							int targets_count,
							bool imInTheThreat,
							WoWGUID *result,
							MonsterExcludeCallback *exclude,
							WorldPosition *monsterPos = NULL);
	//0 nothing
	//1 my interesting
	//2 will attack me
	int GetClosestMonsterObject(map<uint32, uint32>* lid,
		map<uint32, uint32>* objects,
		const WorldPosition& from,
		const WorldPosition* dest,//if this is not null, will make sure the monster we got is at the same direction.
		const WorldPosition* nextStep,
		float radius,
		WoWGUID* result,
		MonsterExcludeCallback* exclude,
		WorldPosition* monsterPos = NULL);
	WoWGUID GetAttackingTargetWhileAssist(
		float radius,
		const WoWGUID assistnpc,
		WoWGUID* targets,
		int targets_count);

	bool IsLootable(const WoWGUID &unit);
	WoWGUID GetLootableMonster(const WorldPosition &from, float max_distance, MonsterExcludeCallback *exclude);
	WoWGUID GetSpecialMerchant(NPCFlags flag);
	bool IsNpcHasFlag(const WoWGUID &npc, NPCFlags flag);

	WoWGUID GetUnitByEntry(uint32 entry);
	WoWGUID GetGameObjectByEntry(uint32 entry);
	WoWGUID GetGameObject(uint32 type);
	WoWGUID GetGameObject(LPCTSTR name);
	uint32 GetGameObjectLevel(const WoWGUID& guid);

	WoWGUID GetDoor(uint32 entry, uint32 &lock);
	WoWGUID GetDoor(LPCTSTR name, uint32 &lock);
	WoWGUID GetChest(LPCTSTR name, uint32 &lock);
	WoWGUID GetSpellFocusObject(const WorldPosition& from, uint32 focusId);

	WoWGUID GetUnitOwner(LPCTSTR name, const WoWGUID &owner);
	WoWGUID GetObjectOwner(LPCTSTR name, const WoWGUID &owner);

	WoWGUID GetCorpse(const WoWGUID &playerid);

	uint32 GetClosestPlayer(WoWGUID *guid, float *d, uint32 len, list<LPCTSTR> &excludes);
	float GetPlayerDistance(WoWGUID& guid);
	WoWGUID GetPlayer(LPCTSTR name);


	//return count
	uint32 GetAttackInfomation(const WoWGUID &target, const WorldPosition &from, float radius, float angle);

	uint32 GetAttackInfomation(const WoWGUID &target1, WoWGUID &other, const WorldPosition &from, list<float> &distances);

	float MaxSpellRadius(const WoWGUID& target);

	uint32 GetAreaTrigger(WorldPosition &pos);
	AreaTriggerEntry const*GetClosestAreaTrigger(uint32 map, const WorldPosition &pos, float &range, const WorldPosition *relative, bool entrance);

	bool IsOnGroundEffect(float x, float y, float z, map<string, uint32> &spells);
	bool IsOnGroundEffect(float x, float y, float z, map<string, uint32> &spells, const WoWGUID &at);
	bool IsInUnitRadius(float x, float y, float z, map<uint32, list<UnitSpellAvoid>> &avoids);
	bool IsInUnitRadius(float x, float y, float z, map<uint32, list<UnitSpellAvoid>> &avoids, const WoWGUID &unit, uint32 spell);
	bool IsUnitMoving(const WoWGUID &unit);
	uint32 GetCastingSpell(const WoWGUID &unit, uint32 &start, uint32 &end);

	void ResetMonsterDiedCount() { m_monsterDiedCount = 0; }
	int GetMonsterDiedCount() { return m_monsterDiedCount; }

private:
	void MovementUpdate(WoWObject *obj, uint8 objtypeid, const WoWGUID &guid, MovementInfo &mi, ByteBuffer& packet); // Helper for _HandleUpdateObjectOpcode
    void ValuesUpdate(WoWObject *obj, const WoWGUID &uguid, ByteBuffer& packet); // ...
	void ValuesCreate(WoWObject* obj, uint8 type, ByteBuffer& packet); // ...
	void QueryObjectInfo(WoWObject *obj, const WoWGUID &guid, uint32 extra = 0);


	void OnSetSpeed(OpcodeServer cmd, ByteBuffer &packet);
	void OnSetSplineSpeed(OpcodeServer cmd, ByteBuffer &packet);
	void OnSplineRoot(OpcodeServer cmd, ByteBuffer &packet);
	void OnSetCollisionHeight(OpcodeServer cmd, ByteBuffer &packet);
	void OnSetVehicleRecId(OpcodeServer cmd, ByteBuffer &packet);
	void OnForceSetSpeed(OpcodeServer cmd, ByteBuffer &packet);
	void OnUpdateTeleport(OpcodeServer cmd, ByteBuffer &packet);
	void OnTeleport(OpcodeServer cmd, ByteBuffer &packet);

	void OnObjectUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnObjectDestroy(OpcodeServer cmd, ByteBuffer &packet);
	void OnCreatureQuery(OpcodeServer cmd, ByteBuffer &packet);
	void OnGameobjectQuery(OpcodeServer cmd, ByteBuffer &packet);
	void OnNameQuery(OpcodeServer cmd, ByteBuffer &packet);
	void OnRealmQuery(OpcodeServer cmd, ByteBuffer &packet);
	void OnMonsterMove(OpcodeServer cmd, ByteBuffer &packet);
	void OnPlayerMove(OpcodeServer cmd, ByteBuffer &packet);
	void OnAuraUpdate(OpcodeServer cmd, ByteBuffer &packet);
	void OnTotemCreated(OpcodeServer cmd, ByteBuffer &packet);

	void OnGameObjectAnim(OpcodeServer cmd, ByteBuffer &packet);

	void Remove(const WoWGUID &id);
	void Add(WoWObject *object);

	CCriticalSection &m_cs;
	CGame &m_game;

	int m_monsterDiedCount = 0;
	map<WoWGUID, WoWObject *> m_objects;	
	map<WoWGUID, Unit *> m_units;
	map<WoWGUID, Aura> m_totems;
	map<WoWGUID, AreaTrigger *> m_areaTriggers;


	static CCriticalSection g_cs;
	static map<uint32, CreatureTemplate> g_creaturetemplates;	
	static map<uint32, GameObjectTemplate> g_gameobjecttemplates;	
	static map<WoWGUID, CString> g_playernames;
	static map<uint32, CString> g_realmnames;

	friend class CStatUpdate;

};
