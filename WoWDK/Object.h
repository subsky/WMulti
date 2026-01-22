#pragma once

#include "stdafx.h"
#include "ByteBuffer.h"
#include "UpdateFields.h"
#include <math.h>
#include <list>
#include "IGamePlay.h"
#include "DataStores/DBStore.h"

using namespace std;

#define GUID_HIPART(x)   (*(((uint16*)&(x))+3))
#define GUID_LOPART(x)   ((uint32)(uint64(x) & 0x00FFFFFF))

#ifndef M_PI
#define M_PI       3.14159265358979323846
#endif

struct WorldPosition
{
    WorldPosition() : x(0.0f), y(0.0f), z(0.0f), o(0.0f) {};
    WorldPosition(float px, float py) : x(px), y(py), z(0.0f), o(0.0f) {};
    WorldPosition(float px, float py, float pz) : x(px), y(py), z(pz), o(0.0f) {};
    WorldPosition(float px, float py, float pz, float po) : x(px), y(py), z(pz), o(po) {};
    void Reset() { x = y = z = o = 0.0f; };
    float x, y, z, o;
    bool IsWithinBox(WorldPosition& center, float xradius, float yradius, float zradius) const
    {
        // rotate the WorldObject position instead of rotating the whole cube, that way we can make a simplified
        // is-in-cube check and we have to calculate only one point instead of 4

        // 2PI = 360*, keep in mind that ingame orientation is counter-clockwise
        double rotation = 2 * M_PI - center.o;
        double sinVal = std::sin(rotation);
        double cosVal = std::cos(rotation);

        float BoxDistX = x - center.x;
        float BoxDistY = y - center.y;

        float rotX = float(center.x + BoxDistX * cosVal - BoxDistY * sinVal);
        float rotY = float(center.y + BoxDistY * cosVal + BoxDistX * sinVal);

        // box edges are parallel to coordiante axis, so we can treat every dimension independently :D
        float dz = z - center.z;
        float dx = rotX - center.x;
        float dy = rotY - center.y;
        if ((std::fabs(dx) > xradius) ||
            (std::fabs(dy) > yradius) ||
            (std::fabs(dz) > zradius))
            return false;

        return true;
    }
};

inline ByteBuffer& operator<<(ByteBuffer& bb, WorldPosition p)
{
    bb << p.x << p.y << p.z << p.o;
    return bb;
}
inline ByteBuffer& operator>>(ByteBuffer& bb, WorldPosition& p)
{
    bb >> p.x >> p.y >> p.z >> p.o;
    return bb;
}


enum TYPE
{
    TYPE_OBJECT         = 1 << TYPEID_OBJECT,
    TYPE_ITEM           = 1 << TYPEID_ITEM,
    TYPE_CONTAINER      = 1 << TYPEID_CONTAINER | TYPE_ITEM, // a container is ALWAYS an item!
    TYPE_UNIT           = 1 << TYPEID_UNIT,
    TYPE_PLAYER         = 1 << TYPEID_PLAYER,
    TYPE_ACTIVE_PLAYER  = 1 << TYPEID_ACTIVE_PLAYER,
    TYPE_GAMEOBJECT     = 1 << TYPEID_GAMEOBJECT,
    TYPE_DYNAMICOBJECT  = 1 << TYPEID_DYNAMICOBJECT,
    TYPE_CORPSE         = 1 << TYPEID_CORPSE,
    TYPE_AREATRIGGER    = 1 << TYPEID_AREATRIGGER,
    TYPE_SCENEOBJECT    = 1 << TYPEID_SCENEOBJECT
};

#include "Updates/UpdateFields.h"
class WoWObject
{
public:
    virtual ~WoWObject() {};

    inline virtual void Create(WoWGUID& guid, TypeID type, uint16 mask)
    {
        m_guid = guid;
        m_objectType = type;
        m_objectTypeMask = mask;
    }

    ObjectGuid const& GetGUID() const { return m_guid; }
    uint32 GetEntry() const { return m_objectData.EntryID; }

    float GetObjectScale() const { return m_objectData.Scale; }

    uint32 GetDynamicFlags() const { return m_objectData.DynamicFlags; }
    bool HasDynamicFlag(uint32 flag) const { return (*m_objectData.DynamicFlags & flag) != 0; }

    TypeID GetTypeId() const { return m_objectType; }
    bool isType(uint16 mask) const { return (mask & m_objectTypeMask) != 0; }

    inline bool IsPlayer() const { return GetTypeId() == TYPEID_PLAYER || GetTypeId() == TYPEID_ACTIVE_PLAYER; }
    Player* ToPlayer() { if (IsPlayer()) return reinterpret_cast<Player*>(this); else return nullptr; }
    Player const* ToPlayer() const { if (IsPlayer()) return reinterpret_cast<Player const*>(this); else return nullptr; }

    inline bool IsCreature() const { return GetTypeId() == TYPEID_UNIT; }

    inline bool IsUnit() const { return isType(TYPEMASK_UNIT); }
    Unit* ToUnit() { if (IsUnit()) return reinterpret_cast<Unit*>(this); else return nullptr; }
    Unit const* ToUnit() const { if (IsUnit()) return reinterpret_cast<Unit const*>(this); else return nullptr; }

    inline bool IsGameObject() const { return GetTypeId() == TYPEID_GAMEOBJECT; }
    GameObject* ToGameObject() { if (IsGameObject()) return reinterpret_cast<GameObject*>(this); else return nullptr; }
    GameObject const* ToGameObject() const { if (IsGameObject()) return reinterpret_cast<GameObject const*>(this); else return nullptr; }

    inline bool IsCorpse() const { return GetTypeId() == TYPEID_CORPSE; }
    Corpse* ToCorpse() { if (IsCorpse()) return reinterpret_cast<Corpse*>(this); else return nullptr; }
    Corpse const* ToCorpse() const { if (IsCorpse()) return reinterpret_cast<Corpse const*>(this); else return nullptr; }

    inline bool IsDynObject() const { return GetTypeId() == TYPEID_DYNAMICOBJECT; }
    DynamicObject* ToDynObject() { if (IsDynObject()) return reinterpret_cast<DynamicObject*>(this); else return nullptr; }
    DynamicObject const* ToDynObject() const { if (IsDynObject()) return reinterpret_cast<DynamicObject const*>(this); else return nullptr; }

    inline bool IsAreaTrigger() const { return GetTypeId() == TYPEID_AREATRIGGER; }
    AreaTrigger* ToAreaTrigger() { if (IsAreaTrigger()) return reinterpret_cast<AreaTrigger*>(this); else return nullptr; }
    AreaTrigger const* ToAreaTrigger() const { if (IsAreaTrigger()) return reinterpret_cast<AreaTrigger const*>(this); else return nullptr; }

    inline bool IsConversation() const { return GetTypeId() == TYPEID_CONVERSATION; }
    Conversation* ToConversation() { if (GetTypeId() == TYPEID_CONVERSATION) return reinterpret_cast<Conversation*>(this); else return nullptr; }
    Conversation const* ToConversation() const { if (GetTypeId() == TYPEID_CONVERSATION) return reinterpret_cast<Conversation const*>(this); else return nullptr; }

    inline bool IsItem(void) const { return m_objectType == TYPEID_ITEM; }                    // generic (item or container)
    inline bool IsContainer(void) { return m_objectType == TYPEID_CONTAINER; }     // specific
    Item const* ToItem() const { if (IsItem()) return reinterpret_cast<Item const*>(this); else return nullptr; }


    float GetObjectSize() const;

    /*template<typename T>
    T& GetIndexValue(uint16 index)
    {
        return *(T*)GetValue(index);
    }
    irtual void* GetValue(uint16 index)
    {
        //OBJECT_FIELD_DATA = 0x004, // Size: 4, Flags: PUBLIC
        if (index == OBJECT_FIELD_GUID)
            return &m_guid;
        else if (index == OBJECT_FIELD_TYPE)
            return &m_objectTypeId;
        else if (index == OBJECT_FIELD_ENTRY_ID)
            return &m_objectData.EntryID._value;
        else if (index == OBJECT_DYNAMIC_FLAGS)
            return &m_objectData.DynamicFlags._value;
        else if (index == OBJECT_FIELD_SCALE_X)
            return &m_objectData.Scale._value;
        else
            return NULL;
    }*/
    UF::ObjectData m_objectData;

protected:
    WoWObject() {};

    template<typename T>
    void SetUpdateFieldValue(UF::UpdateFieldSetter<T> setter, typename UF::UpdateFieldSetter<T>::ValueType value)
    {
        if (UF::SetUpdateFieldValue(setter, std::move(value)))
            AddToObjectUpdateIfNeeded();
    }

    template<typename T>
    void SetUpdateFieldFlagValue(UF::UpdateFieldSetter<T> setter, typename UF::UpdateFieldSetter<T>::ValueType flag)
    {
        static_assert(std::is_integral<T>::value, "SetUpdateFieldFlagValue must be used with integral types");
        SetUpdateFieldValue(setter, setter.GetValue() | flag);
    }

    template<typename T>
    void RemoveUpdateFieldFlagValue(UF::UpdateFieldSetter<T> setter, typename UF::UpdateFieldSetter<T>::ValueType flag)
    {
        static_assert(std::is_integral<T>::value, "RemoveUpdateFieldFlagValue must be used with integral types");
        SetUpdateFieldValue(setter, setter.GetValue() & ~flag);
    }

    template<typename T>
    typename UF::DynamicUpdateFieldSetter<T>::NewValueType AddDynamicUpdateFieldValue(UF::DynamicUpdateFieldSetter<T> setter)
    {
        AddToObjectUpdateIfNeeded();
        return UF::AddDynamicUpdateFieldValue(setter);
    }

    template<typename T>
    typename UF::DynamicUpdateFieldSetter<T>::NewValueType InsertDynamicUpdateFieldValue(UF::DynamicUpdateFieldSetter<T> setter, uint32 index)
    {
        AddToObjectUpdateIfNeeded();
        return UF::InsertDynamicUpdateFieldValue(setter, index);
    }

    template<typename T>
    void RemoveDynamicUpdateFieldValue(UF::DynamicUpdateFieldSetter<T> setter, uint32 index)
    {
        AddToObjectUpdateIfNeeded();
        UF::RemoveDynamicUpdateFieldValue(setter, index);
    }

    template<typename T>
    void ClearDynamicUpdateFieldValues(UF::DynamicUpdateFieldSetter<T> setter)
    {
        AddToObjectUpdateIfNeeded();
        UF::ClearDynamicUpdateFieldValues(setter);
    }

    template<typename T>
    void RemoveOptionalUpdateFieldValue(UF::OptionalUpdateFieldSetter<T> setter)
    {
        AddToObjectUpdateIfNeeded();
        UF::RemoveOptionalUpdateFieldValue(setter);
    }

    // stat system helpers
    template<typename T>
    void SetUpdateFieldStatValue(UF::UpdateFieldSetter<T> setter, typename UF::UpdateFieldSetter<T>::ValueType value)
    {
        static_assert(std::is_arithmetic<T>::value, "SetUpdateFieldStatValue must be used with arithmetic types");
        SetUpdateFieldValue(setter, std::max(value, T(0)));
    }

    template<typename T>
    void ApplyModUpdateFieldValue(UF::UpdateFieldSetter<T> setter, typename UF::UpdateFieldSetter<T>::ValueType mod, bool apply)
    {
        static_assert(std::is_arithmetic<T>::value, "SetUpdateFieldStatValue must be used with arithmetic types");

        T value = setter.GetValue();
        if (apply)
            value += mod;
        else
            value -= mod;

        SetUpdateFieldValue(setter, value);
    }

    template<typename T>
    void ApplyPercentModUpdateFieldValue(UF::UpdateFieldSetter<T> setter, float percent, bool apply)
    {
        static_assert(std::is_arithmetic<T>::value, "SetUpdateFieldStatValue must be used with arithmetic types");

        T value = setter.GetValue();

        // don't want to include Util.h here
        //ApplyPercentModFloatVar(value, percent, apply);
        if (percent == -100.0f)
            percent = -99.99f;
        value *= (apply ? (100.0f + percent) / 100.0f : 100.0f / (100.0f + percent));

        SetUpdateFieldValue(setter, value);
    }

public:

protected:
    uint16 m_objectTypeMask;

    TypeID m_objectType;

private:
    ObjectGuid m_guid;
};


class WorldObject : public WoWObject
{
public:
    virtual ~WorldObject() {}
    void SetPosition(float x, float y, float z, float o)
    {
        _wpos.x = x;
        _wpos.y = y;
        _wpos.z = z;
        _wpos.o = o;
    };
    void SetPosition(float x, float y, float z, float o, uint16 _map)
    {
        SetPosition(x, y, z, o);
        _m = _map;
    };
    inline void SetPosition(WorldPosition& wp) { _wpos = wp; }
    inline void SetPosition(WorldPosition& wp, uint16 mapid) { SetPosition(wp); _m = mapid; }
    inline WorldPosition& GetPosition(void) { return _wpos; }
    inline WorldPosition* GetPositionPtr(void) { return &_wpos; }
    inline void SetOrient(float o) { _wpos.o = o; }
    inline void SetZ(float z) { _wpos.z = z; }
    inline float GetX(void) { return _wpos.x; }
    inline float GetY(void) { return _wpos.y; }
    inline float GetZ(void) { return _wpos.z; }
    inline float GetO(void) { return _wpos.o; }
    float GetDistance(WorldObject* obj)
    {
        float dx = GetX() - obj->GetX();
        float dy = GetY() - obj->GetY();
        float dz = GetZ() - obj->GetZ();
        float sizefactor = GetObjectSize() + obj->GetObjectSize();
        float dist = sqrt((dx * dx) + (dy * dy) + (dz * dz)) - sizefactor;
        return (dist > 0 ? dist : 0);
    };
    float GetDistance2d(float x, float y)
    {
        float dx = GetX() - x;
        float dy = GetY() - y;
        float sizefactor = GetObjectSize();
        float dist = sqrt((dx * dx) + (dy * dy)) - sizefactor;
        return (dist > 0 ? dist : 0);
    };
    float GetTrueDistance2d(float x, float y)
    {
        float dx = GetX() - x;
        float dy = GetY() - y;
        return sqrt((dx * dx) + (dy * dy));
    };
    float GetDistance(float x, float y, float z)
    {
        float dx = GetX() - x;
        float dy = GetY() - y;
        float dz = GetZ() - z;
        float sizefactor = GetObjectSize();
        float dist = sqrt((dx * dx) + (dy * dy) + (dz * dz)) - sizefactor;
        return (dist > 0 ? dist : 0);
    };
    float GetDistance2d(WorldObject* obj)
    {
        float dx = GetX() - obj->GetX();
        float dy = GetY() - obj->GetY();
        float sizefactor = GetObjectSize() + obj->GetObjectSize();
        float dist = sqrt((dx * dx) + (dy * dy)) - sizefactor;
        return (dist > 0 ? dist : 0);
    };
    float GetTrueDistance2d(WorldObject* obj)
    {
        float dx = GetX() - obj->GetX();
        float dy = GetY() - obj->GetY();
        float dist = sqrt((dx * dx) + (dy * dy));
        return (dist > 0 ? dist : 0);
    };
    float GetDistanceZ(WorldObject* obj)
    {
        float dz = fabs(GetZ() - obj->GetZ());
        float sizefactor = GetObjectSize() + obj->GetObjectSize();
        float dist = dz - sizefactor;
        return (dist > 0 ? dist : 0);
    };

protected:
    WorldObject() { _m = 0; };
    WorldPosition _wpos; // coords, orientation

    uint16 _m; // map

};

inline uint32 GetValuesCountByTypeId(uint8 tid)
{
    switch (tid)
    {
    case TYPEID_OBJECT: return OBJECT_END;
    case TYPEID_UNIT: return UNIT_END;
    case TYPEID_PLAYER: return PLAYER_END;
    case TYPEID_ITEM: return ITEM_END;
    case TYPEID_CONTAINER: return CONTAINER_END;
    case TYPEID_GAMEOBJECT: return GAMEOBJECT_END;
    case TYPEID_DYNAMICOBJECT: return DYNAMICOBJECT_END;
    case TYPEID_CORPSE: return CORPSE_END;
    }
    return 0;
}

inline uint8 GetTypeIdByGuid(const WoWGUID& guid)
{
    return guid.GetTypeId();
}


#define GAMEOBJECT_DATA_FIELDS 35

struct GameObjectTemplate
{
    uint32  entry;
    uint32  type;
    uint32  displayId;
    std::string name;
    std::string castBarCaption;
    std::string unk1;
    uint32  faction;
    uint32  flags;
    float   size;
    uint32  questItems[6];
    uint32 RequiredLevel;
    union
    {
        // 0 GAMEOBJECT_TYPE_DOOR
        struct
        {
            uint32 startOpen;                               // 0 startOpen, enum { false, true, }; Default: false
            uint32 open;                                    // 1 open, References: Lock_, NoValue = 0
            uint32 autoClose;                               // 2 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 3000
            uint32 noDamageImmune;                          // 3 noDamageImmune, enum { false, true, }; Default: false
            uint32 openTextID;                              // 4 openTextID, References: BroadcastText, NoValue = 0
            uint32 closeTextID;                             // 5 closeTextID, References: BroadcastText, NoValue = 0
            uint32 IgnoredByPathing;                        // 6 Ignored By Pathing, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 7 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 DoorisOpaque;                            // 8 Door is Opaque (Disable portal on close), enum { false, true, }; Default: true
            uint32 GiganticAOI;                             // 9 Gigantic AOI, enum { false, true, }; Default: false
            uint32 InfiniteAOI;                             // 10 Infinite AOI, enum { false, true, }; Default: false
            uint32 NotLOSBlocking;                          // 11 Not LOS Blocking, enum { false, true, }; Default: false
        } door;
        // 1 GAMEOBJECT_TYPE_BUTTON
        struct
        {
            uint32 startOpen;                               // 0 startOpen, enum { false, true, }; Default: false
            uint32 open;                                    // 1 open, References: Lock_, NoValue = 0
            uint32 autoClose;                               // 2 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 3000
            uint32 linkedTrap;                              // 3 linkedTrap, References: GameObjects, NoValue = 0
            uint32 noDamageImmune;                          // 4 noDamageImmune, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 5 Gigantic AOI, enum { false, true, }; Default: false
            uint32 openTextID;                              // 6 openTextID, References: BroadcastText, NoValue = 0
            uint32 closeTextID;                             // 7 closeTextID, References: BroadcastText, NoValue = 0
            uint32 requireLOS;                              // 8 require LOS, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 9 conditionID1, References: PlayerCondition, NoValue = 0
        } button;
        // 2 GAMEOBJECT_TYPE_QUESTGIVER
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 questGiver;                              // 1 questGiver, References: QuestGiver, NoValue = 0
            uint32 pageMaterial;                            // 2 pageMaterial, References: PageTextMaterial, NoValue = 0
            uint32 gossipID;                                // 3 gossipID, References: Gossip, NoValue = 0
            uint32 customAnim;                              // 4 customAnim, int, Min value: 0, Max value: 4, Default value: 0
            uint32 noDamageImmune;                          // 5 noDamageImmune, enum { false, true, }; Default: false
            uint32 openTextID;                              // 6 openTextID, References: BroadcastText, NoValue = 0
            uint32 requireLOS;                              // 7 require LOS, enum { false, true, }; Default: false
            uint32 allowMounted;                            // 8 allowMounted, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 9 Gigantic AOI, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 10 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 NeverUsableWhileMounted;                 // 11 Never Usable While Mounted, enum { false, true, }; Default: false
        } questgiver;
        // 3 GAMEOBJECT_TYPE_CHEST
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 chestLoot;                               // 1 chestLoot, References: Treasure, NoValue = 0
            uint32 chestRestockTime;                        // 2 chestRestockTime, int, Min value: 0, Max value: 1800000, Default value: 0
            uint32 consumable;                              // 3 consumable, enum { false, true, }; Default: false
            uint32 minRestock;                              // 4 minRestock, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 maxRestock;                              // 5 maxRestock, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 triggeredEvent;                          // 6 triggeredEvent, References: GameEvents, NoValue = 0
            uint32 linkedTrap;                              // 7 linkedTrap, References: GameObjects, NoValue = 0
            uint32 questID;                                 // 8 questID, References: QuestV2, NoValue = 0
            uint32 level;                                   // 9 level, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 requireLOS;                              // 10 require LOS, enum { false, true, }; Default: false
            uint32 leaveLoot;                               // 11 leaveLoot, enum { false, true, }; Default: false
            uint32 notInCombat;                             // 12 notInCombat, enum { false, true, }; Default: false
            uint32 logloot;                                 // 13 log loot, enum { false, true, }; Default: false
            uint32 openTextID;                              // 14 openTextID, References: BroadcastText, NoValue = 0
            uint32 usegrouplootrules;                       // 15 use group loot rules, enum { false, true, }; Default: false
            uint32 floatingTooltip;                         // 16 floatingTooltip, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 17 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 XPLevelRange;                            // 18 XP Level Range, References: ContentTuning, NoValue = 0
            uint32 xpDifficulty;                            // 19 xpDifficulty, enum { No Exp, Trivial, Very Small, Small, Substandard, Standard, High, Epic, Dungeon, 5, }; Default: No Exp
            uint32 lootLevel;                               // 20 lootLevel, int, Min value: 0, Max value: 123, Default value: 0
            uint32 GroupXP;                                 // 21 Group XP, enum { false, true, }; Default: false
            uint32 DamageImmuneOK;                          // 22 Damage Immune OK, enum { false, true, }; Default: false
            uint32 trivialSkillLow;                         // 23 trivialSkillLow, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 trivialSkillHigh;                        // 24 trivialSkillHigh, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 DungeonEncounter;                        // 25 Dungeon Encounter, References: DungeonEncounter, NoValue = 0
            uint32 spell;                                   // 26 spell, References: Spell, NoValue = 0
            uint32 GiganticAOI;                             // 27 Gigantic AOI, enum { false, true, }; Default: false
            uint32 LargeAOI;                                // 28 Large AOI, enum { false, true, }; Default: false
            uint32 SpawnVignette;                           // 29 Spawn Vignette, References: vignette, NoValue = 0
            uint32 chestPersonalLoot;                       // 30 chest Personal Loot, References: Treasure, NoValue = 0
            uint32 turnpersonallootsecurityoff;             // 31 turn personal loot security off, enum { false, true, }; Default: false
            uint32 ChestProperties;                         // 32 Chest Properties, References: ChestProperties, NoValue = 0
            uint32 chestPushLoot;                           // 33 chest Push Loot, References: Treasure, NoValue = 0
        } chest;
        // 4 GAMEOBJECT_TYPE_BINDER
        struct
        {
        } binder;
        // 5 GAMEOBJECT_TYPE_GENERIC
        struct
        {
            uint32 floatingTooltip;                         // 0 floatingTooltip, enum { false, true, }; Default: false
            uint32 highlight;                               // 1 highlight, enum { false, true, }; Default: true
            uint32 serverOnly;                              // 2 serverOnly, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 3 Gigantic AOI, enum { false, true, }; Default: false
            uint32 floatOnWater;                            // 4 floatOnWater, enum { false, true, }; Default: false
            uint32 questID;                                 // 5 questID, References: QuestV2, NoValue = 0
            uint32 conditionID1;                            // 6 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 LargeAOI;                                // 7 Large AOI, enum { false, true, }; Default: false
            uint32 UseGarrisonOwnerGuildColors;             // 8 Use Garrison Owner Guild Colors, enum { false, true, }; Default: false
        } generic;
        // 6 GAMEOBJECT_TYPE_TRAP
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 level;                                   // 1 level, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 radius;                                  // 2 radius, int, Min value: 0, Max value: 100, Default value: 0
            uint32 spell;                                   // 3 spell, References: Spell, NoValue = 0
            uint32 charges;                                 // 4 charges, int, Min value: 0, Max value: 65535, Default value: 1
            uint32 cooldown;                                // 5 cooldown, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 autoClose;                               // 6 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 startDelay;                              // 7 startDelay, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 serverOnly;                              // 8 serverOnly, enum { false, true, }; Default: false
            uint32 stealthed;                               // 9 stealthed, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 10 Gigantic AOI, enum { false, true, }; Default: false
            uint32 stealthAffected;                         // 11 stealthAffected, enum { false, true, }; Default: false
            uint32 openTextID;                              // 12 openTextID, References: BroadcastText, NoValue = 0
            uint32 closeTextID;                             // 13 closeTextID, References: BroadcastText, NoValue = 0
            uint32 IgnoreTotems;                            // 14 Ignore Totems, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 15 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 playerCast;                              // 16 playerCast, enum { false, true, }; Default: false
            uint32 SummonerTriggered;                       // 17 Summoner Triggered, enum { false, true, }; Default: false
            uint32 requireLOS;                              // 18 require LOS, enum { false, true, }; Default: false
            uint32 TriggerCondition;                        // 19 Trigger Condition, References: PlayerCondition, NoValue = 0
            uint32 Checkallunits;                           // 20 Check all units (spawned traps only check players), enum { false, true, }; Default: false
        } trap;
        // 7 GAMEOBJECT_TYPE_CHAIR
        struct
        {
            uint32 chairslots;                              // 0 chairslots, int, Min value: 1, Max value: 5, Default value: 1
            uint32 chairheight;                             // 1 chairheight, int, Min value: 0, Max value: 2, Default value: 1
            uint32 onlyCreatorUse;                          // 2 onlyCreatorUse, enum { false, true, }; Default: false
            uint32 triggeredEvent;                          // 3 triggeredEvent, References: GameEvents, NoValue = 0
            uint32 conditionID1;                            // 4 conditionID1, References: PlayerCondition, NoValue = 0
        } chair;
        // 8 GAMEOBJECT_TYPE_SPELL_FOCUS
        struct
        {
            uint32 spellFocusType;                          // 0 spellFocusType, References: SpellFocusObject, NoValue = 0
            uint32 radius;                                  // 1 radius, int, Min value: 0, Max value: 50, Default value: 10
            uint32 linkedTrap;                              // 2 linkedTrap, References: GameObjects, NoValue = 0
            uint32 serverOnly;                              // 3 serverOnly, enum { false, true, }; Default: false
            uint32 questID;                                 // 4 questID, References: QuestV2, NoValue = 0
            uint32 GiganticAOI;                             // 5 Gigantic AOI, enum { false, true, }; Default: false
            uint32 floatingTooltip;                         // 6 floatingTooltip, enum { false, true, }; Default: false
            uint32 floatOnWater;                            // 7 floatOnWater, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 8 conditionID1, References: PlayerCondition, NoValue = 0
        } spellFocus;
        // 9 GAMEOBJECT_TYPE_TEXT
        struct
        {
            uint32 pageID;                                  // 0 pageID, References: PageText, NoValue = 0
            uint32 language;                                // 1 language, References: Languages, NoValue = 0
            uint32 pageMaterial;                            // 2 pageMaterial, References: PageTextMaterial, NoValue = 0
            uint32 allowMounted;                            // 3 allowMounted, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 4 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 NeverUsableWhileMounted;                 // 5 Never Usable While Mounted, enum { false, true, }; Default: false
        } text;
        // 10 GAMEOBJECT_TYPE_GOOBER
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 questID;                                 // 1 questID, References: QuestV2, NoValue = 0
            uint32 eventID;                                 // 2 eventID, References: GameEvents, NoValue = 0
            uint32 autoClose;                               // 3 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 3000
            uint32 customAnim;                              // 4 customAnim, int, Min value: 0, Max value: 4, Default value: 0
            uint32 consumable;                              // 5 consumable, enum { false, true, }; Default: false
            uint32 cooldown;                                // 6 cooldown, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 pageID;                                  // 7 pageID, References: PageText, NoValue = 0
            uint32 language;                                // 8 language, References: Languages, NoValue = 0
            uint32 pageMaterial;                            // 9 pageMaterial, References: PageTextMaterial, NoValue = 0
            uint32 spell;                                   // 10 spell, References: Spell, NoValue = 0
            uint32 noDamageImmune;                          // 11 noDamageImmune, enum { false, true, }; Default: false
            uint32 linkedTrap;                              // 12 linkedTrap, References: GameObjects, NoValue = 0
            uint32 GiganticAOI;                             // 13 Gigantic AOI, enum { false, true, }; Default: false
            uint32 openTextID;                              // 14 openTextID, References: BroadcastText, NoValue = 0
            uint32 closeTextID;                             // 15 closeTextID, References: BroadcastText, NoValue = 0
            uint32 requireLOS;                              // 16 require LOS, enum { false, true, }; Default: false
            uint32 allowMounted;                            // 17 allowMounted, enum { false, true, }; Default: false
            uint32 floatingTooltip;                         // 18 floatingTooltip, enum { false, true, }; Default: false
            uint32 gossipID;                                // 19 gossipID, References: Gossip, NoValue = 0
            uint32 AllowMultiInteract;                      // 20 Allow Multi-Interact, enum { false, true, }; Default: false
            uint32 floatOnWater;                            // 21 floatOnWater, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 22 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 playerCast;                              // 23 playerCast, enum { false, true, }; Default: false
            uint32 SpawnVignette;                           // 24 Spawn Vignette, References: vignette, NoValue = 0
            uint32 startOpen;                               // 25 startOpen, enum { false, true, }; Default: false
            uint32 DontPlayOpenAnim;                        // 26 Dont Play Open Anim, enum { false, true, }; Default: false
            uint32 IgnoreBoundingBox;                       // 27 Ignore Bounding Box, enum { false, true, }; Default: false
            uint32 NeverUsableWhileMounted;                 // 28 Never Usable While Mounted, enum { false, true, }; Default: false
            uint32 SortFarZ;                                // 29 Sort Far Z, enum { false, true, }; Default: false
            uint32 SyncAnimationtoObjectLifetime;           // 30 Sync Animation to Object Lifetime (global track only), enum { false, true, }; Default: false
            uint32 NoFuzzyHit;                              // 31 No Fuzzy Hit, enum { false, true, }; Default: false
        } goober;
        // 11 GAMEOBJECT_TYPE_TRANSPORT
        struct
        {
            uint32 Timeto2ndfloor;                          // 0 Time to 2nd floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 startOpen;                               // 1 startOpen, enum { false, true, }; Default: false
            uint32 autoClose;                               // 2 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached1stfloor;                         // 3 Reached 1st floor, References: GameEvents, NoValue = 0
            uint32 Reached2ndfloor;                         // 4 Reached 2nd floor, References: GameEvents, NoValue = 0
            int32 SpawnMap;                                 // 5 Spawn Map, References: Map, NoValue = -1
            uint32 Timeto3rdfloor;                          // 6 Time to 3rd floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached3rdfloor;                         // 7 Reached 3rd floor, References: GameEvents, NoValue = 0
            uint32 Timeto4thfloor;                          // 8 Time to 4th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached4thfloor;                         // 9 Reached 4th floor, References: GameEvents, NoValue = 0
            uint32 Timeto5thfloor;                          // 10 Time to 5th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached5thfloor;                         // 11 Reached 5th floor, References: GameEvents, NoValue = 0
            uint32 Timeto6thfloor;                          // 12 Time to 6th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached6thfloor;                         // 13 Reached 6th floor, References: GameEvents, NoValue = 0
            uint32 Timeto7thfloor;                          // 14 Time to 7th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached7thfloor;                         // 15 Reached 7th floor, References: GameEvents, NoValue = 0
            uint32 Timeto8thfloor;                          // 16 Time to 8th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached8thfloor;                         // 17 Reached 8th floor, References: GameEvents, NoValue = 0
            uint32 Timeto9thfloor;                          // 18 Time to 9th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached9thfloor;                         // 19 Reached 9th floor, References: GameEvents, NoValue = 0
            uint32 Timeto10thfloor;                         // 20 Time to 10th floor (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 Reached10thfloor;                        // 21 Reached 10th floor, References: GameEvents, NoValue = 0
            uint32 onlychargeheightcheck;                   // 22 only charge height check. (yards), int, Min value: 0, Max value: 65535, Default value: 0
            uint32 onlychargetimecheck;                     // 23 only charge time check, int, Min value: 0, Max value: 65535, Default value: 0
        } transport;
        // 12 GAMEOBJECT_TYPE_AREADAMAGE
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 radius;                                  // 1 radius, int, Min value: 0, Max value: 50, Default value: 3
            uint32 damageMin;                               // 2 damageMin, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 damageMax;                               // 3 damageMax, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 damageSchool;                            // 4 damageSchool, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 autoClose;                               // 5 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 openTextID;                              // 6 openTextID, References: BroadcastText, NoValue = 0
            uint32 closeTextID;                             // 7 closeTextID, References: BroadcastText, NoValue = 0
        } areaDamage;
        // 13 GAMEOBJECT_TYPE_CAMERA
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 camera;                                  // 1 camera, References: CinematicSequences, NoValue = 0
            uint32 eventID;                                 // 2 eventID, References: GameEvents, NoValue = 0
            uint32 openTextID;                              // 3 openTextID, References: BroadcastText, NoValue = 0
            uint32 conditionID1;                            // 4 conditionID1, References: PlayerCondition, NoValue = 0
        } camera;
        // 14 GAMEOBJECT_TYPE_MAP_OBJECT
        struct
        {
        } mapobject;
        // 15 GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT
        struct
        {
            uint32 taxiPathID;                              // 0 taxiPathID, References: TaxiPath, NoValue = 0
            uint32 moveSpeed;                               // 1 moveSpeed, int, Min value: 1, Max value: 60, Default value: 1
            uint32 accelRate;                               // 2 accelRate, int, Min value: 1, Max value: 20, Default value: 1
            uint32 startEventID;                            // 3 startEventID, References: GameEvents, NoValue = 0
            uint32 stopEventID;                             // 4 stopEventID, References: GameEvents, NoValue = 0
            uint32 transportPhysics;                        // 5 transportPhysics, References: TransportPhysics, NoValue = 0
            int32 SpawnMap;                                 // 6 Spawn Map, References: Map, NoValue = -1
            uint32 worldState1;                             // 7 worldState1, References: WorldState, NoValue = 0
            uint32 allowstopping;                           // 8 allow stopping, enum { false, true, }; Default: false
            uint32 InitStopped;                             // 9 Init Stopped, enum { false, true, }; Default: false
            uint32 TrueInfiniteAOI;                         // 10 True Infinite AOI (programmer only!), enum { false, true, }; Default: false
        } moTransport;
        // 16 GAMEOBJECT_TYPE_DUEL_ARBITER
        struct
        {
        } duelFlag;
        // 17 GAMEOBJECT_TYPE_FISHINGNODE
        struct
        {
        } fishingNode;
        // 18 GAMEOBJECT_TYPE_RITUAL
        struct
        {
            uint32 casters;                                 // 0 casters, int, Min value: 1, Max value: 10, Default value: 1
            uint32 spell;                                   // 1 spell, References: Spell, NoValue = 0
            uint32 animSpell;                               // 2 animSpell, References: Spell, NoValue = 0
            uint32 ritualPersistent;                        // 3 ritualPersistent, enum { false, true, }; Default: false
            uint32 casterTargetSpell;                       // 4 casterTargetSpell, References: Spell, NoValue = 0
            uint32 casterTargetSpellTargets;                // 5 casterTargetSpellTargets, int, Min value: 1, Max value: 10, Default value: 1
            uint32 castersGrouped;                          // 6 castersGrouped, enum { false, true, }; Default: true
            uint32 ritualNoTargetCheck;                     // 7 ritualNoTargetCheck, enum { false, true, }; Default: true
            uint32 conditionID1;                            // 8 conditionID1, References: PlayerCondition, NoValue = 0
        } ritual;
        // 19 GAMEOBJECT_TYPE_MAILBOX
        struct
        {
            uint32 conditionID1;                            // 0 conditionID1, References: PlayerCondition, NoValue = 0
        } mailbox;
        // 20 GAMEOBJECT_TYPE_DO_NOT_USE
        struct
        {
        } DONOTUSE;
        // 21 GAMEOBJECT_TYPE_GUARDPOST
        struct
        {
            uint32 creatureID;                              // 0 creatureID, References: Creature, NoValue = 0
            uint32 charges;                                 // 1 charges, int, Min value: 0, Max value: 65535, Default value: 1
            uint32 Preferonlyifinlineofsight;               // 2 Prefer only if in line of sight (expensive), enum { false, true, }; Default: false
        } guardPost;
        // 22 GAMEOBJECT_TYPE_SPELLCASTER
        struct
        {
            uint32 spell;                                   // 0 spell, References: Spell, NoValue = 0
            int32 charges;                                  // 1 charges, int, Min value: -1, Max value: 65535, Default value: 1
            uint32 partyOnly;                               // 2 partyOnly, enum { false, true, }; Default: false
            uint32 allowMounted;                            // 3 allowMounted, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 4 Gigantic AOI, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 5 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 playerCast;                              // 6 playerCast, enum { false, true, }; Default: false
            uint32 NeverUsableWhileMounted;                 // 7 Never Usable While Mounted, enum { false, true, }; Default: false
        } spellCaster;
        // 23 GAMEOBJECT_TYPE_MEETINGSTONE
        struct
        {
            uint32 minLevel;                                // 0 minLevel, int, Min value: 0, Max value: 65535, Default value: 1
            uint32 maxLevel;                                // 1 maxLevel, int, Min value: 1, Max value: 65535, Default value: 60
            uint32 areaID;                                  // 2 areaID, References: AreaTable, NoValue = 0
        } meetingStone;
        // 24 GAMEOBJECT_TYPE_FLAGSTAND
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 pickupSpell;                             // 1 pickupSpell, References: Spell, NoValue = 0
            uint32 radius;                                  // 2 radius, int, Min value: 0, Max value: 50, Default value: 0
            uint32 returnAura;                              // 3 returnAura, References: Spell, NoValue = 0
            uint32 returnSpell;                             // 4 returnSpell, References: Spell, NoValue = 0
            uint32 noDamageImmune;                          // 5 noDamageImmune, enum { false, true, }; Default: false
            uint32 openTextID;                              // 6 openTextID, References: BroadcastText, NoValue = 0
            uint32 requireLOS;                              // 7 require LOS, enum { false, true, }; Default: true
            uint32 conditionID1;                            // 8 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 playerCast;                              // 9 playerCast, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 10 Gigantic AOI, enum { false, true, }; Default: false
            uint32 InfiniteAOI;                             // 11 Infinite AOI, enum { false, true, }; Default: false
            uint32 cooldown;                                // 12 cooldown, int, Min value: 0, Max value: 2147483647, Default value: 3000
        } flagStand;
        // 25 GAMEOBJECT_TYPE_FISHINGHOLE
        struct
        {
            uint32 radius;                                  // 0 radius, int, Min value: 0, Max value: 50, Default value: 0
            uint32 chestLoot;                               // 1 chestLoot, References: Treasure, NoValue = 0
            uint32 minRestock;                              // 2 minRestock, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 maxRestock;                              // 3 maxRestock, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 open;                                    // 4 open, References: Lock_, NoValue = 0
        } fishingHole;
        // 26 GAMEOBJECT_TYPE_FLAGDROP
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 eventID;                                 // 1 eventID, References: GameEvents, NoValue = 0
            uint32 pickupSpell;                             // 2 pickupSpell, References: Spell, NoValue = 0
            uint32 noDamageImmune;                          // 3 noDamageImmune, enum { false, true, }; Default: false
            uint32 openTextID;                              // 4 openTextID, References: BroadcastText, NoValue = 0
            uint32 playerCast;                              // 5 playerCast, enum { false, true, }; Default: false
            uint32 ExpireDuration;                          // 6 Expire Duration, int, Min value: 0, Max value: 60000, Default value: 10000
            uint32 GiganticAOI;                             // 7 Gigantic AOI, enum { false, true, }; Default: false
            uint32 InfiniteAOI;                             // 8 Infinite AOI, enum { false, true, }; Default: false
            uint32 cooldown;                                // 9 cooldown, int, Min value: 0, Max value: 2147483647, Default value: 3000
        } flagDrop;
        // 27 GAMEOBJECT_TYPE_MINI_GAME
        struct
        {
        } miniGame;
        // 28 GAMEOBJECT_TYPE_DO_NOT_USE_2
        struct
        {
        } DONOTUSE2;
        // 29 GAMEOBJECT_TYPE_CONTROL_ZONE
        struct
        {
            uint32 radius;                                  // 0 radius, int, Min value: 0, Max value: 100, Default value: 10
            uint32 spell;                                   // 1 spell, References: Spell, NoValue = 0
            uint32 worldState1;                             // 2 worldState1, References: WorldState, NoValue = 0
            uint32 worldstate2;                             // 3 worldstate2, References: WorldState, NoValue = 0
            uint32 CaptureEventHorde;                       // 4 Capture Event (Horde), References: GameEvents, NoValue = 0
            uint32 CaptureEventAlliance;                    // 5 Capture Event (Alliance), References: GameEvents, NoValue = 0
            uint32 ContestedEventHorde;                     // 6 Contested Event (Horde), References: GameEvents, NoValue = 0
            uint32 ContestedEventAlliance;                  // 7 Contested Event (Alliance), References: GameEvents, NoValue = 0
            uint32 ProgressEventHorde;                      // 8 Progress Event (Horde), References: GameEvents, NoValue = 0
            uint32 ProgressEventAlliance;                   // 9 Progress Event (Alliance), References: GameEvents, NoValue = 0
            uint32 NeutralEventHorde;                       // 10 Neutral Event (Horde), References: GameEvents, NoValue = 0
            uint32 NeutralEventAlliance;                    // 11 Neutral Event (Alliance), References: GameEvents, NoValue = 0
            uint32 neutralPercent;                          // 12 neutralPercent, int, Min value: 0, Max value: 100, Default value: 0
            uint32 worldstate3;                             // 13 worldstate3, References: WorldState, NoValue = 0
            uint32 minSuperiority;                          // 14 minSuperiority, int, Min value: 1, Max value: 65535, Default value: 1
            uint32 maxSuperiority;                          // 15 maxSuperiority, int, Min value: 1, Max value: 65535, Default value: 1
            uint32 minTime;                                 // 16 minTime, int, Min value: 1, Max value: 65535, Default value: 1
            uint32 maxTime;                                 // 17 maxTime, int, Min value: 1, Max value: 65535, Default value: 1
            uint32 GiganticAOI;                             // 18 Gigantic AOI, enum { false, true, }; Default: false
            uint32 highlight;                               // 19 highlight, enum { false, true, }; Default: true
            uint32 startingValue;                           // 20 startingValue, int, Min value: 0, Max value: 100, Default value: 50
            uint32 unidirectional;                          // 21 unidirectional, enum { false, true, }; Default: false
            uint32 killbonustime;                           // 22 kill bonus time %, int, Min value: 0, Max value: 100, Default value: 0
            uint32 speedWorldState1;                        // 23 speedWorldState1, References: WorldState, NoValue = 0
            uint32 speedWorldState2;                        // 24 speedWorldState2, References: WorldState, NoValue = 0
            uint32 UncontestedTime;                         // 25 Uncontested Time, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 FrequentHeartbeat;                       // 26 Frequent Heartbeat, enum { false, true, }; Default: false
            uint32 EnablingWorldStateExpression;            // 27 Enabling World State Expression, References: WorldStateExpression, NoValue = 0
        } controlZone;
        // 30 GAMEOBJECT_TYPE_AURA_GENERATOR
        struct
        {
            uint32 startOpen;                               // 0 startOpen, enum { false, true, }; Default: true
            uint32 radius;                                  // 1 radius, int, Min value: 0, Max value: 100, Default value: 10
            uint32 auraID1;                                 // 2 auraID1, References: Spell, NoValue = 0
            uint32 conditionID1;                            // 3 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 auraID2;                                 // 4 auraID2, References: Spell, NoValue = 0
            uint32 conditionID2;                            // 5 conditionID2, References: PlayerCondition, NoValue = 0
            uint32 serverOnly;                              // 6 serverOnly, enum { false, true, }; Default: false
        } auraGenerator;
        // 31 GAMEOBJECT_TYPE_DUNGEON_DIFFICULTY
        struct
        {
            uint32 InstanceType;                            // 0 Instance Type, enum { Not Instanced, Party Dungeon, Raid Dungeon, PVP Battlefield, Arena Battlefield, Scenario, }; Default: Party Dungeon
            uint32 DifficultyNormal;                        // 1 Difficulty Normal, References: animationdata, NoValue = 0
            uint32 DifficultyHeroic;                        // 2 Difficulty Heroic, References: animationdata, NoValue = 0
            uint32 DifficultyEpic;                          // 3 Difficulty Epic, References: animationdata, NoValue = 0
            uint32 DifficultyLegendary;                     // 4 Difficulty Legendary, References: animationdata, NoValue = 0
            uint32 HeroicAttachment;                        // 5 Heroic Attachment, References: gameobjectdisplayinfo, NoValue = 0
            uint32 ChallengeAttachment;                     // 6 Challenge Attachment, References: gameobjectdisplayinfo, NoValue = 0
            uint32 DifficultyAnimations;                    // 7 Difficulty Animations, References: GameObjectDiffAnim, NoValue = 0
            uint32 LargeAOI;                                // 8 Large AOI, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 9 Gigantic AOI, enum { false, true, }; Default: false
            uint32 Legacy;                                  // 10 Legacy, enum { false, true, }; Default: false
        } dungeonDifficulty;
        // 32 GAMEOBJECT_TYPE_BARBER_CHAIR
        struct
        {
            uint32 chairheight;                             // 0 chairheight, int, Min value: 0, Max value: 2, Default value: 1
            int32 HeightOffset;                             // 1 Height Offset (inches), int, Min value: -100, Max value: 100, Default value: 0
            uint32 SitAnimKit;                              // 2 Sit Anim Kit, References: AnimKit, NoValue = 0
        } barberChair;
        // 33 GAMEOBJECT_TYPE_DESTRUCTIBLE_BUILDING
        struct
        {
            int32 Unused;                                   // 0 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 CreditProxyCreature;                     // 1 Credit Proxy Creature, References: Creature, NoValue = 0
            uint32 HealthRec;                               // 2 Health Rec, References: DestructibleHitpoint, NoValue = 0
            uint32 IntactEvent;                             // 3 Intact Event, References: GameEvents, NoValue = 0
            uint32 PVPEnabling;                             // 4 PVP Enabling, enum { false, true, }; Default: false
            uint32 InteriorVisible;                         // 5 Interior Visible, enum { false, true, }; Default: false
            uint32 InteriorLight;                           // 6 Interior Light, enum { false, true, }; Default: false
            int32 Unused1;                                  // 7 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Unused2;                                  // 8 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 DamagedEvent;                            // 9 Damaged Event, References: GameEvents, NoValue = 0
            int32 Unused3;                                  // 10 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Unused4;                                  // 11 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Unused5;                                  // 12 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Unused6;                                  // 13 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 DestroyedEvent;                          // 14 Destroyed Event, References: GameEvents, NoValue = 0
            int32 Unused7;                                  // 15 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 RebuildingTime;                          // 16 Rebuilding: Time (secs), int, Min value: 0, Max value: 65535, Default value: 0
            int32 Unused8;                                  // 17 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 DestructibleModelRec;                    // 18 Destructible Model Rec, References: DestructibleModelData, NoValue = 0
            uint32 RebuildingEvent;                         // 19 Rebuilding: Event, References: GameEvents, NoValue = 0
            int32 Unused9;                                  // 20 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Unused10;                                 // 21 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 DamageEvent;                             // 22 Damage Event, References: GameEvents, NoValue = 0
            uint32 Displaymouseoverasanameplate;            // 23 Display mouseover as a nameplate, enum { false, true, }; Default: false
            int32 Thexoffsetofthedestructiblenameplateifitisenabled;// 24 The x offset (in hundredths) of the destructible nameplate, if it is enabled, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Theyoffsetofthedestructiblenameplateifitisenabled;// 25 The y offset (in hundredths) of the destructible nameplate, if it is enabled, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            int32 Thezoffsetofthedestructiblenameplateifitisenabled;// 26 The z offset (in hundredths) of the destructible nameplate, if it is enabled, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
        } destructibleBuilding;
        // 34 GAMEOBJECT_TYPE_GUILD_BANK
        struct
        {
            uint32 conditionID1;                            // 0 conditionID1, References: PlayerCondition, NoValue = 0
        } guildbank;
        // 35 GAMEOBJECT_TYPE_TRAPDOOR
        struct
        {
            uint32 AutoLink;                                // 0 Auto Link, enum { false, true, }; Default: false
            uint32 startOpen;                               // 1 startOpen, enum { false, true, }; Default: false
            uint32 autoClose;                               // 2 autoClose (ms), int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 BlocksPathsDown;                         // 3 Blocks Paths Down, enum { false, true, }; Default: false
            int32 PathBlockerBump;                          // 4 Path Blocker Bump (ft), int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 GiganticAOI;                             // 5 Gigantic AOI, enum { false, true, }; Default: false
            uint32 InfiniteAOI;                             // 6 Infinite AOI, enum { false, true, }; Default: false
            uint32 DoorisOpaque;                            // 7 Door is Opaque (Disable portal on close), enum { false, true, }; Default: false
        } trapdoor;
        // 36 GAMEOBJECT_TYPE_NEW_FLAG
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 pickupSpell;                             // 1 pickupSpell, References: Spell, NoValue = 0
            uint32 openTextID;                              // 2 openTextID, References: BroadcastText, NoValue = 0
            uint32 requireLOS;                              // 3 require LOS, enum { false, true, }; Default: true
            uint32 conditionID1;                            // 4 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 GiganticAOI;                             // 5 Gigantic AOI, enum { false, true, }; Default: false
            uint32 InfiniteAOI;                             // 6 Infinite AOI, enum { false, true, }; Default: false
            uint32 ExpireDuration;                          // 7 Expire Duration, int, Min value: 0, Max value: 3600000, Default value: 10000
            uint32 RespawnTime;                             // 8 Respawn Time, int, Min value: 0, Max value: 3600000, Default value: 20000
            uint32 FlagDrop;                                // 9 Flag Drop, References: GameObjects, NoValue = 0
            int32 ExclusiveCategory;                        // 10 Exclusive Category (BGs Only), int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 worldState1;                             // 11 worldState1, References: WorldState, NoValue = 0
            uint32 ReturnonDefenderInteract;                // 12 Return on Defender Interact, enum { false, true, }; Default: false
            uint32 SpawnVignette;                           // 13 Spawn Vignette, References: vignette, NoValue = 0
        } newflag;
        // 37 GAMEOBJECT_TYPE_NEW_FLAG_DROP
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 SpawnVignette;                           // 1 Spawn Vignette, References: vignette, NoValue = 0
        } newflagdrop;
        // 38 GAMEOBJECT_TYPE_GARRISON_BUILDING
        struct
        {
            int32 SpawnMap;                                 // 0 Spawn Map, References: Map, NoValue = -1
        } garrisonBuilding;
        // 39 GAMEOBJECT_TYPE_GARRISON_PLOT
        struct
        {
            uint32 PlotInstance;                            // 0 Plot Instance, References: GarrPlotInstance, NoValue = 0
            int32 SpawnMap;                                 // 1 Spawn Map, References: Map, NoValue = -1
        } garrisonPlot;
        // 40 GAMEOBJECT_TYPE_CLIENT_CREATURE
        struct
        {
            uint32 CreatureDisplayInfo;                     // 0 Creature Display Info, References: CreatureDisplayInfo, NoValue = 0
            uint32 AnimKit;                                 // 1 Anim Kit, References: AnimKit, NoValue = 0
            uint32 creatureID;                              // 2 creatureID, References: Creature, NoValue = 0
        } clientCreature;
        // 41 GAMEOBJECT_TYPE_CLIENT_ITEM
        struct
        {
            uint32 Item;                                    // 0 Item, References: Item, NoValue = 0
        } clientItem;
        // 42 GAMEOBJECT_TYPE_CAPTURE_POINT
        struct
        {
            uint32 CaptureTime;                             // 0 Capture Time (ms), int, Min value: 0, Max value: 2147483647, Default value: 60000
            uint32 GiganticAOI;                             // 1 Gigantic AOI, enum { false, true, }; Default: false
            uint32 highlight;                               // 2 highlight, enum { false, true, }; Default: true
            uint32 open;                                    // 3 open, References: Lock_, NoValue = 0
            uint32 AssaultBroadcastHorde;                   // 4 Assault Broadcast (Horde), References: BroadcastText, NoValue = 0
            uint32 CaptureBroadcastHorde;                   // 5 Capture Broadcast (Horde), References: BroadcastText, NoValue = 0
            uint32 DefendedBroadcastHorde;                  // 6 Defended Broadcast (Horde), References: BroadcastText, NoValue = 0
            uint32 AssaultBroadcastAlliance;                // 7 Assault Broadcast (Alliance), References: BroadcastText, NoValue = 0
            uint32 CaptureBroadcastAlliance;                // 8 Capture Broadcast (Alliance), References: BroadcastText, NoValue = 0
            uint32 DefendedBroadcastAlliance;               // 9 Defended Broadcast (Alliance), References: BroadcastText, NoValue = 0
            uint32 worldState1;                             // 10 worldState1, References: WorldState, NoValue = 0
            uint32 ContestedEventHorde;                     // 11 Contested Event (Horde), References: GameEvents, NoValue = 0
            uint32 CaptureEventHorde;                       // 12 Capture Event (Horde), References: GameEvents, NoValue = 0
            uint32 DefendedEventHorde;                      // 13 Defended Event (Horde), References: GameEvents, NoValue = 0
            uint32 ContestedEventAlliance;                  // 14 Contested Event (Alliance), References: GameEvents, NoValue = 0
            uint32 CaptureEventAlliance;                    // 15 Capture Event (Alliance), References: GameEvents, NoValue = 0
            uint32 DefendedEventAlliance;                   // 16 Defended Event (Alliance), References: GameEvents, NoValue = 0
            uint32 SpellVisual1;                            // 17 Spell Visual 1, References: SpellVisual, NoValue = 0
            uint32 SpellVisual2;                            // 18 Spell Visual 2, References: SpellVisual, NoValue = 0
            uint32 SpellVisual3;                            // 19 Spell Visual 3, References: SpellVisual, NoValue = 0
            uint32 SpellVisual4;                            // 20 Spell Visual 4, References: SpellVisual, NoValue = 0
            uint32 SpellVisual5;                            // 21 Spell Visual 5, References: SpellVisual, NoValue = 0
            uint32 SpawnVignette;                           // 22 Spawn Vignette, References: vignette, NoValue = 0
        } capturePoint;
        // 43 GAMEOBJECT_TYPE_PHASEABLE_MO
        struct
        {
            int32 SpawnMap;                                 // 0 Spawn Map, References: Map, NoValue = -1
            int32 AreaNameSet;                              // 1 Area Name Set (Index), int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 DoodadSetA;                              // 2 Doodad Set A, int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 DoodadSetB;                              // 3 Doodad Set B, int, Min value: 0, Max value: 2147483647, Default value: 0
        } phaseableMO;
        // 44 GAMEOBJECT_TYPE_GARRISON_MONUMENT
        struct
        {
            uint32 TrophyTypeID;                            // 0 Trophy Type ID, References: TrophyType, NoValue = 0
            uint32 TrophyInstanceID;                        // 1 Trophy Instance ID, References: TrophyInstance, NoValue = 0
        } garrisonMonument;
        // 45 GAMEOBJECT_TYPE_GARRISON_SHIPMENT
        struct
        {
            uint32 ShipmentContainer;                       // 0 Shipment Container, References: CharShipmentContainer, NoValue = 0
            uint32 GiganticAOI;                             // 1 Gigantic AOI, enum { false, true, }; Default: false
            uint32 LargeAOI;                                // 2 Large AOI, enum { false, true, }; Default: false
        } garrisonShipment;
        // 46 GAMEOBJECT_TYPE_GARRISON_MONUMENT_PLAQUE
        struct
        {
            uint32 TrophyInstanceID;                        // 0 Trophy Instance ID, References: TrophyInstance, NoValue = 0
        } garrisonMonumentPlaque;
        // 47 GAMEOBJECT_TYPE_ITEM_FORGE
        struct
        {
            uint32 conditionID1;                            // 0 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 LargeAOI;                                // 1 Large AOI, enum { false, true, }; Default: false
            uint32 IgnoreBoundingBox;                       // 2 Ignore Bounding Box, enum { false, true, }; Default: false
            uint32 CameraMode;                              // 3 Camera Mode, References: CameraMode, NoValue = 0
            uint32 FadeRegionRadius;                        // 4 Fade Region Radius, int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 ForgeType;                               // 5 Forge Type, enum { Artifact Forge, Relic Forge, Heart Forge, }; Default: Relic Forge
        } itemForge;
        // 48 GAMEOBJECT_TYPE_UI_LINK
        struct
        {
            uint32 UILinkType;                              // 0 UI Link Type, enum { Adventure Journal, Obliterum Forge, Scrapping Machine, }; Default: Adventure Journal
            uint32 allowMounted;                            // 1 allowMounted, enum { false, true, }; Default: false
            uint32 GiganticAOI;                             // 2 Gigantic AOI, enum { false, true, }; Default: false
            uint32 spellFocusType;                          // 3 spellFocusType, References: SpellFocusObject, NoValue = 0
            uint32 radius;                                  // 4 radius, int, Min value: 0, Max value: 50, Default value: 10
        } UILink;
        // 49 GAMEOBJECT_TYPE_KEYSTONE_RECEPTACLE
        struct
        {
        } KeystoneReceptacle;
        // 50 GAMEOBJECT_TYPE_GATHERING_NODE
        struct
        {
            uint32 open;                                    // 0 open, References: Lock_, NoValue = 0
            uint32 chestLoot;                               // 1 chestLoot, References: Treasure, NoValue = 0
            uint32 level;                                   // 2 level, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 notInCombat;                             // 3 notInCombat, enum { false, true, }; Default: false
            uint32 trivialSkillLow;                         // 4 trivialSkillLow, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 trivialSkillHigh;                        // 5 trivialSkillHigh, int, Min value: 0, Max value: 65535, Default value: 0
            uint32 ObjectDespawnDelay;                      // 6 Object Despawn Delay, int, Min value: 0, Max value: 600, Default value: 15
            uint32 triggeredEvent;                          // 7 triggeredEvent, References: GameEvents, NoValue = 0
            uint32 requireLOS;                              // 8 require LOS, enum { false, true, }; Default: false
            uint32 openTextID;                              // 9 openTextID, References: BroadcastText, NoValue = 0
            uint32 floatingTooltip;                         // 10 floatingTooltip, enum { false, true, }; Default: false
            uint32 conditionID1;                            // 11 conditionID1, References: PlayerCondition, NoValue = 0
            uint32 XPLevelRange;                            // 12 XP Level Range, References: ContentTuning, NoValue = 0
            uint32 xpDifficulty;                            // 13 xpDifficulty, enum { No Exp, Trivial, Very Small, Small, Substandard, Standard, High, Epic, Dungeon, 5, }; Default: No Exp
            uint32 spell;                                   // 14 spell, References: Spell, NoValue = 0
            uint32 GiganticAOI;                             // 15 Gigantic AOI, enum { false, true, }; Default: false
            uint32 LargeAOI;                                // 16 Large AOI, enum { false, true, }; Default: false
            uint32 SpawnVignette;                           // 17 Spawn Vignette, References: vignette, NoValue = 0
            uint32 MaxNumberofLoots;                        // 18 Max Number of Loots, int, Min value: 1, Max value: 40, Default value: 10
            uint32 logloot;                                 // 19 log loot, enum { false, true, }; Default: false
            uint32 linkedTrap;                              // 20 linkedTrap, References: GameObjects, NoValue = 0
            uint32 PlayOpenAnimationonOpening;              // 21 Play Open Animation on Opening, enum { false, true, }; Default: false
            uint32 turnpersonallootsecurityoff;             // 22 turn personal loot security off, enum { false, true, }; Default: false
            uint32 ClearObjectVignetteonOpening;            // 23 Clear Object Vignette on Opening, enum { false, true, }; Default: false
        } gatheringNode;
        // 51 GAMEOBJECT_TYPE_CHALLENGE_MODE_REWARD
        struct
        {
            int32 Unused;                                   // 0 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 WhenAvailable;                           // 1 When Available, References: GameObjectDisplayInfo, NoValue = 0
            uint32 open;                                    // 2 open, References: Lock_, NoValue = 0
            uint32 openTextID;                              // 3 openTextID, References: BroadcastText, NoValue = 0
        } challengeModeReward;
        // 52 GAMEOBJECT_TYPE_MULTI
        struct
        {
            uint32 MultiProperties;                         // 0 Multi Properties, References: MultiProperties, NoValue = 0
        } multi;
        // 53 GAMEOBJECT_TYPE_SIEGEABLE_MULTI
        struct
        {
            uint32 MultiProperties;                         // 0 Multi Properties, References: MultiProperties, NoValue = 0
            uint32 InitialDamage;                           // 1 Initial Damage, enum { None, Raw, Ratio, }; Default: None
        } siegeableMulti;
        // 54 GAMEOBJECT_TYPE_SIEGEABLE_MO
        struct
        {
            uint32 SiegeableProperties;                     // 0 Siegeable Properties, References: SiegeableProperties, NoValue = 0
            uint32 DoodadSetA;                              // 1 Doodad Set A, int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 DoodadSetB;                              // 2 Doodad Set B, int, Min value: 0, Max value: 2147483647, Default value: 0
            uint32 DoodadSetC;                              // 3 Doodad Set C, int, Min value: 0, Max value: 2147483647, Default value: 0
            int32 SpawnMap;                                 // 4 Spawn Map, References: Map, NoValue = -1
            int32 AreaNameSet;                              // 5 Area Name Set (Index), int, Min value: -2147483648, Max value: 2147483647, Default value: 0
        } siegeableMO;
        // 55 GAMEOBJECT_TYPE_PVP_REWARD
        struct
        {
            int32 Unused;                                   // 0 Unused, int, Min value: -2147483648, Max value: 2147483647, Default value: 0
            uint32 WhenAvailable;                           // 1 When Available, References: GameObjectDisplayInfo, NoValue = 0
            uint32 open;                                    // 2 open, References: Lock_, NoValue = 0
            uint32 openTextID;                              // 3 openTextID, References: BroadcastText, NoValue = 0
        } pvpReward;
        // 56 GAMEOBJECT_TYPE_FUTURE_PATCH_1
        struct
        {
        } futurePatch1;
        // 57 GAMEOBJECT_TYPE_FUTURE_PATCH_2
        struct
        {
        } futurePatch2;
        struct
        {
            uint32 data[MAX_GAMEOBJECT_DATA];
        } raw;
    };
    CString strName;


    uint32 GetLockId() const
    {
        switch (type)
        {
        case GAMEOBJECT_TYPE_DOOR:              return door.open;
        case GAMEOBJECT_TYPE_BUTTON:            return button.open;
        case GAMEOBJECT_TYPE_QUESTGIVER:        return questgiver.open;
        case GAMEOBJECT_TYPE_CHEST:             return chest.open;
        case GAMEOBJECT_TYPE_TRAP:              return trap.open;
        case GAMEOBJECT_TYPE_GOOBER:            return goober.open;
        case GAMEOBJECT_TYPE_AREADAMAGE:        return areaDamage.open;
        case GAMEOBJECT_TYPE_CAMERA:            return camera.open;
        case GAMEOBJECT_TYPE_FLAGSTAND:         return flagStand.open;
        case GAMEOBJECT_TYPE_FISHINGHOLE:       return fishingHole.open;
        case GAMEOBJECT_TYPE_FLAGDROP:          return flagDrop.open;
        case GAMEOBJECT_TYPE_NEW_FLAG:          return newflag.open;
        case GAMEOBJECT_TYPE_NEW_FLAG_DROP:     return newflagdrop.open;
        case GAMEOBJECT_TYPE_CAPTURE_POINT:     return capturePoint.open;
        case GAMEOBJECT_TYPE_GATHERING_NODE:    return gatheringNode.open;
        case GAMEOBJECT_TYPE_CHALLENGE_MODE_REWARD: return challengeModeReward.open;
        case GAMEOBJECT_TYPE_PVP_REWARD:        return pvpReward.open;
        default: return 0;
        }
    }

    uint32 GetLootId() const
    {
        switch (type)
        {
        case GAMEOBJECT_TYPE_CHEST:                 return chest.chestLoot;
        case GAMEOBJECT_TYPE_FISHINGHOLE:           return fishingHole.chestLoot;
        case GAMEOBJECT_TYPE_GATHERING_NODE:        return gatheringNode.chestLoot;
        default: return 0;
        }
    }

    uint32 GetGossipMenuId() const
    {
        switch (type)
        {
        case GAMEOBJECT_TYPE_QUESTGIVER:    return questgiver.gossipID;
        case GAMEOBJECT_TYPE_GOOBER:        return goober.gossipID;
        default: return 0;
        }
    }
};

class CGame;
class GameObject : public WorldObject
{
public:
    ObjectGuid GetOwnerGUID() const { return m_gameObjectData.CreatedBy; }

    bool HasFlag(GameObjectFlags flags) const { return (*m_gameObjectData.Flags & flags) != 0; }
    GameobjectTypes GetGoType() const { return GameobjectTypes(*m_gameObjectData.TypeID); }
    GOState GetGoState() const { return GOState(*m_gameObjectData.State); }
    uint8 GetGoArtKit() const { return m_gameObjectData.ArtKit; }
    uint8 GetGoAnimProgress() const { return m_gameObjectData.PercentHealth; }

    uint32 GetDisplayId() const { return m_gameObjectData.DisplayID; }

    uint32 GetFaction() const { return m_gameObjectData.FactionTemplate; }

    /*virtual void* GetValue(uint16 index)
    {
        if (index == GAMEOBJECT_FIELD_CREATED_BY)
            return &m_gameObjectData.CreatedBy._value;
        else if (index == GAMEOBJECT_DISPLAYID)
            return &m_gameObjectData.DisplayID._value;
        else if (index == GAMEOBJECT_FLAGS)
            return &m_gameObjectData.Flags._value;
        else if (index == GAMEOBJECT_PARENTROTATION)
            return &m_gameObjectData.ParentRotation._value;
        else if (index == GAMEOBJECT_FACTION)
            return &m_gameObjectData.FactionTemplate._value;
        else if (index == GAMEOBJECT_LEVEL)
            return &m_gameObjectData.Level._value;
        else if (index == GAMEOBJECT_BYTES_1)
            return &m_gameObjectData.State._value;
        else if (index == GAMEOBJECT_SPELL_VISUAL_ID)
            return &m_gameObjectData.SpellVisualID._value;
        else if (index == GAMEOBJECT_STATE_SPELL_VISUAL_ID)
            return &m_gameObjectData.StateSpellVisualID._value;
        else if (index == GAMEOBJECT_STATE_ANIM_ID)
            return &m_gameObjectData.SpawnTrackingStateAnimID._value;
        else if (index == GAMEOBJECT_STATE_ANIM_KIT_ID)
            return &m_gameObjectData.SpawnTrackingStateAnimKitID._value;
        else if (index == GAMEOBJECT_STATE_WORLD_EFFECT_ID)
            return &m_gameObjectData.StateWorldEffectIDs._value;
        else
            return WoWObject::GetValue(index);
    }*/

    WorldPosition GetRealPosition(CGame& game, uint32& when, uint32 *tonext);
    uint32 GetTime();
    uint32 GetTransportTime(uint32 current);
    uint32 GetTransportCreateCycleTime();
    uint64 m_createTime = 0;
    uint32 m_serverTime = 0;
    int64 m_rotation = 0;

    UF::GameObjectData m_gameObjectData;

};

enum CorpseFlags
{
    CORPSE_FLAG_NONE = 0x00,
    CORPSE_FLAG_BONES = 0x01,
    CORPSE_FLAG_UNK1 = 0x02,
    CORPSE_FLAG_UNK2 = 0x04,
    CORPSE_FLAG_HIDE_HELM = 0x08,
    CORPSE_FLAG_HIDE_CLOAK = 0x10,
    CORPSE_FLAG_LOOTABLE = 0x20
};

class Corpse : public WorldObject
{
public:

public:

    ObjectGuid GetOwnerGUID() const { return m_corpseData.Owner; }

    /*virtual void* GetValue(uint16 index)
    {
        if (index == CORPSE_FIELD_OWNER)
            return &m_corpseData.Owner._value;
        if (index == CORPSE_FIELD_PARTY)
            return &m_corpseData.PartyGUID._value;
        if (index == CORPSE_FIELD_DISPLAY_ID)
            return &m_corpseData.DisplayID._value;
        if (index == CORPSE_FIELD_ITEM)
            return &m_corpseData.Items._values;
        //if (index == CORPSE_FIELD_BYTES_1)
        //    return &m_corpseData.._value;
        //if (index == CORPSE_FIELD_BYTES_2)
        //    return &m_corpseData.Owner._value;
        if (index == CORPSE_FIELD_FLAGS)
            return &m_corpseData.Flags._value;
        if (index == CORPSE_FIELD_DYNAMIC_FLAGS)
            return &m_corpseData.DynamicFlags._value;
        if (index == CORPSE_FIELD_FACTIONTEMPLATE)
            return &m_corpseData.FactionTemplate._value;
        else
            return WorldObject::GetValue(index);
    }*/

    UF::CorpseData m_corpseData;

private:
};
class DynamicObject : public WorldObject
{
public:
public:
    uint32 GetSpellId() const { return m_dynamicObjectData.SpellID; }
    ObjectGuid GetCasterGUID() const { return m_dynamicObjectData.Caster; }
    float GetRadius() const { return m_dynamicObjectData.Radius; }

    /*virtual void* GetValue(uint16 index)
    {
        if (index == DYNAMICOBJECT_CASTER)
            return &m_dynamicObjectData.Caster._value;
        //else if (index == DYNAMICOBJECT_BYTES)
        //    return &m_dynamicObjectData.._value;
        else if (index == DYNAMICOBJECT_SPELLID)
            return &m_dynamicObjectData.SpellID._value;
        else if (index == DYNAMICOBJECT_RADIUS)
            return &m_dynamicObjectData.Radius._value;
        else if (index == DYNAMICOBJECT_CASTTIME)
            return &m_dynamicObjectData.CastTime._value;
        else
            return WorldObject::GetValue(index);
    }*/

    UF::DynamicObjectData m_dynamicObjectData;

protected:
};


enum UnitMoveType
{
    MOVE_WALK = 0,
    MOVE_RUN = 1,
    MOVE_RUN_BACK = 2,
    MOVE_SWIM = 3,
    MOVE_SWIM_BACK = 4,
    MOVE_TURN_RATE = 5,
    MOVE_FLIGHT = 6,
    MOVE_FLIGHT_BACK = 7,
    MOVE_PITCH_RATE = 8,
    MOVE_NONE = 9,
    MAX_MOVE_TYPE = 10
};

enum eFlags
{
    eFlags_None = 0x00000000,
    // x00-x07 used as animation Ids storage in pair with Animation flag
    Unknown0 = 0x00000008,           // NOT VERIFIED
    FallingSlow = 0x00000010,
    Done = 0x00000020,
    Falling = 0x00000040,           // Affects elevation computation, can't be combined with Parabolic flag
    No_Spline = 0x00000080,
    Unknown2 = 0x00000100,           // NOT VERIFIED
    Flying = 0x00000200,           // Smooth movement(Catmullrom interpolation mode), flying animation
    OrientationFixed = 0x00000400,           // Model orientation fixed
    Catmullrom = 0x00000800,           // Used Catmullrom interpolation mode
    Cyclic = 0x00001000,           // Movement by cycled spline
    Enter_Cycle = 0x00002000,           // Everytimes appears with cyclic flag in monster move packet, erases first spline vertex after first cycle done
    Frozen = 0x00004000,           // Will never arrive
    TransportEnter = 0x00008000,
    TransportExit = 0x00010000,
    Unknown3 = 0x00020000,           // NOT VERIFIED
    Unknown4 = 0x00040000,           // NOT VERIFIED
    OrientationInversed = 0x00080000,
    SmoothGroundPath = 0x00100000,
    Walkmode = 0x00200000,
    UncompressedPath = 0x00400000,
    Unknown6 = 0x00800000,           // NOT VERIFIED
    Animation = 0x01000000,           // Plays animation after some time passed
    Parabolic = 0x02000000,           // Affects elevation computation, can't be combined with Falling flag
    Final_Point = 0x04000000,
    Final_Target = 0x08000000,
    Final_Angle = 0x10000000,
    Unknown7 = 0x20000000,           // NOT VERIFIED
    Unknown8 = 0x40000000,           // NOT VERIFIED
    Unknown9 = 0x80000000,           // NOT VERIFIED

    // Masks
    Mask_Final_Facing = Final_Point | Final_Target | Final_Angle,
    // animation ids stored here, see AnimType enum, used with Animation flag
    Mask_Animations = 0x7,
    // flags that shouldn't be appended into SMSG_MONSTER_MOVE\SMSG_MONSTER_MOVE_TRANSPORT packet, should be more probably
    Mask_No_Monster_Move = Mask_Final_Facing | Mask_Animations | Done,
    // Unused, not suported flags
    Mask_Unused = No_Spline | Enter_Cycle | Frozen | Unknown0 | Unknown2 | Unknown3 | Unknown4 | Unknown6 | Unknown7 | Unknown8 | Unknown9
};

enum UnitFlags
{
    UNIT_FLAG_SERVER_CONTROLLED = 0x00000001,           // set only when unit movement is controlled by server - by SPLINE/MONSTER_MOVE packets, together with UNIT_FLAG_STUNNED; only set to units controlled by client; client function CGUnit_C::IsClientControlled returns false when set for owner
    UNIT_FLAG_NON_ATTACKABLE = 0x00000002,           // not attackable
    UNIT_FLAG_DISABLE_MOVE = 0x00000004,
    UNIT_FLAG_PVP_ATTACKABLE = 0x00000008,           // allow apply pvp rules to attackable state in addition to faction dependent state
    UNIT_FLAG_RENAME = 0x00000010,
    UNIT_FLAG_PREPARATION = 0x00000020,           // don't take reagents for spells with SPELL_ATTR5_NO_REAGENT_WHILE_PREP
    UNIT_FLAG_UNK_6 = 0x00000040,
    UNIT_FLAG_NOT_ATTACKABLE_1 = 0x00000080,           // ?? (UNIT_FLAG_PVP_ATTACKABLE | UNIT_FLAG_NOT_ATTACKABLE_1) is NON_PVP_ATTACKABLE
    UNIT_FLAG_IMMUNE_TO_PC = 0x00000100,           // disables combat/assistance with PlayerCharacters (PC) - see Unit::_IsValidAttackTarget, Unit::_IsValidAssistTarget
    UNIT_FLAG_IMMUNE_TO_NPC = 0x00000200,           // disables combat/assistance with NonPlayerCharacters (NPC) - see Unit::_IsValidAttackTarget, Unit::_IsValidAssistTarget
    UNIT_FLAG_LOOTING = 0x00000400,           // loot animation
    UNIT_FLAG_PET_IN_COMBAT = 0x00000800,           // in combat?, 2.0.8
    UNIT_FLAG_PVP = 0x00001000,           // changed in 3.0.3
    UNIT_FLAG_SILENCED = 0x00002000,           // silenced, 2.1.1
    UNIT_FLAG_CANT_SWIM = 0x00004000,           // TITLE Can't Swim
    UNIT_FLAG_CAN_SWIM = 0x00008000,           // TITLE Can Swim DESCRIPTION shows swim animation in water
    UNIT_FLAG_NON_ATTACKABLE_2 = 0x00010000,           // removes attackable icon, if on yourself, cannot assist self but can cast TARGET_SELF spells - added by SPELL_AURA_MOD_UNATTACKABLE
    UNIT_FLAG_PACIFIED = 0x00020000,           // 3.0.3 ok
    UNIT_FLAG_STUNNED = 0x00040000,           // 3.0.3 ok
    UNIT_FLAG_IN_COMBAT = 0x00080000,
    UNIT_FLAG_TAXI_FLIGHT = 0x00100000,           // disable casting at client side spell not allowed by taxi flight (mounted?), probably used with 0x4 flag
    UNIT_FLAG_DISARMED = 0x00200000,           // 3.0.3, disable melee spells casting..., "Required melee weapon" added to melee spells tooltip.
    UNIT_FLAG_CONFUSED = 0x00400000,
    UNIT_FLAG_FLEEING = 0x00800000,
    UNIT_FLAG_PLAYER_CONTROLLED = 0x01000000,           // used in spell Eyes of the Beast for pet... let attack by controlled creature
    UNIT_FLAG_NOT_SELECTABLE = 0x02000000,
    UNIT_FLAG_SKINNABLE = 0x04000000,
    UNIT_FLAG_MOUNT = 0x08000000,
    UNIT_FLAG_UNK_28 = 0x10000000,
    UNIT_FLAG_UNK_29 = 0x20000000,           // used in Feing Death spell
    UNIT_FLAG_SHEATHE = 0x40000000,
    UNIT_FLAG_UNK_31 = 0x80000000,
    MAX_UNIT_FLAGS = 33
};
// Value masks for UNIT_FIELD_FLAGS_2
enum UnitFlags2
{
    UNIT_FLAG2_FEIGN_DEATH = 0x00000001,
    UNIT_FLAG2_UNK1 = 0x00000002,   // Hide unit model (show only player equip)
    UNIT_FLAG2_IGNORE_REPUTATION = 0x00000004,
    UNIT_FLAG2_COMPREHEND_LANG = 0x00000008,
    UNIT_FLAG2_MIRROR_IMAGE = 0x00000010,
    UNIT_FLAG2_INSTANTLY_APPEAR_MODEL = 0x00000020,   // Unit model instantly appears when summoned (does not fade in)
    UNIT_FLAG2_FORCE_MOVEMENT = 0x00000040,
    UNIT_FLAG2_DISARM_OFFHAND = 0x00000080,
    UNIT_FLAG2_DISABLE_PRED_STATS = 0x00000100,   // Player has disabled predicted stats (Used by raid frames)
    UNIT_FLAG2_DISARM_RANGED = 0x00000400,   // this does not disable ranged weapon display (maybe additional flag needed?)
    UNIT_FLAG2_REGENERATE_POWER = 0x00000800,
    UNIT_FLAG2_RESTRICT_PARTY_INTERACTION = 0x00001000,   // Restrict interaction to party or raid
    UNIT_FLAG2_PREVENT_SPELL_CLICK = 0x00002000,   // Prevent spellclick
    UNIT_FLAG2_ALLOW_ENEMY_INTERACT = 0x00004000,
    UNIT_FLAG2_DISABLE_TURN = 0x00008000,
    UNIT_FLAG2_UNK2 = 0x00010000,
    UNIT_FLAG2_PLAY_DEATH_ANIM = 0x00020000,   // Plays special death animation upon death
    UNIT_FLAG2_ALLOW_CHEAT_SPELLS = 0x00040000    // Allows casting spells with AttributesEx7 & SPELL_ATTR7_IS_CHEAT_SPELL
};
enum UnitFlags3 : uint32
{
    UNIT_FLAG3_UNK1 = 0x00000001,
    MAX_UNIT_FLAGS_3 = 1
};

#define MAX_KILL_CREDIT 2


#define MAX_FACTION_RELATIONS 4


struct CreatureTemplate
{
    uint32 entry;
    std::string name;
    std::string subname;
    std::string directions;
    uint32 flag1;
    uint32 flag2;
    uint32 type;
    uint32 family;
    uint32 rank;
    //uint32 unk1;
    uint32 SpellDataId;
    uint32 killCredit[MAX_KILL_CREDIT];
    uint32 Class;

    //float unkf1;
    //float unkf2;
    uint8 RacialLeader;
    uint32 questItems[6];
    uint32 movementId;
    CString strName;
    CString strSubname;

    uint32 expansion;
    float modHealth;
    float modMana;
};

#define MAX_AURAS 64                                        // client support up to 255, but it will cause problems with group auras updating

enum AURA_FLAGS
{
    AFLAG_NONE = 0x00,
    AFLAG_EFF_INDEX_0 = 0x01,
    AFLAG_EFF_INDEX_1 = 0x02,
    AFLAG_EFF_INDEX_2 = 0x04,
    AFLAG_NOT_CASTER = 0x08,
    AFLAG_POSITIVE = 0x10,
    AFLAG_DURATION = 0x20,
    AFLAG_SCALABLE = 0x40,
    AFLAG_NEGATIVE = 0x80
};

//m_schoolAbsorb
enum DAMAGE_ABSORB_TYPE
{
    ALL_DAMAGE_ABSORB = -2,
    ONLY_MAGIC_ABSORB = -1,
};

enum AreaAuraType
{
    AREA_AURA_PARTY,
    AREA_AURA_RAID,
    AREA_AURA_FRIEND,
    AREA_AURA_ENEMY,
    AREA_AURA_PET,
    AREA_AURA_OWNER
};

enum HitInfo
{
    HITINFO_NORMALSWING = 0x00000000,
    HITINFO_UNK1 = 0x00000001,               // req correct packet structure
    HITINFO_AFFECTS_VICTIM = 0x00000002,
    HITINFO_OFFHAND = 0x00000004,
    HITINFO_UNK2 = 0x00000008,
    HITINFO_MISS = 0x00000010,
    HITINFO_FULL_ABSORB = 0x00000020,
    HITINFO_PARTIAL_ABSORB = 0x00000040,
    HITINFO_FULL_RESIST = 0x00000080,
    HITINFO_PARTIAL_RESIST = 0x00000100,
    HITINFO_CRITICALHIT = 0x00000200,               // critical hit
    HITINFO_UNK10 = 0x00000400,
    HITINFO_UNK11 = 0x00000800,
    HITINFO_UNK12 = 0x00001000,
    HITINFO_BLOCK = 0x00002000,               // blocked damage
    HITINFO_UNK14 = 0x00004000,               // set only if meleespellid is present//  no world text when victim is hit for 0 dmg(HideWorldTextForNoDamage?)
    HITINFO_UNK15 = 0x00008000,               // player victim?// something related to blod sprut visual (BloodSpurtInBack?)
    HITINFO_GLANCING = 0x00010000,
    HITINFO_CRUSHING = 0x00020000,
    HITINFO_NO_ANIMATION = 0x00040000,
    HITINFO_UNK19 = 0x00080000,
    HITINFO_UNK20 = 0x00100000,
    HITINFO_SWINGNOHITSOUND = 0x00200000,               // unused?
    HITINFO_UNK22 = 0x00400000,
    HITINFO_RAGE_GAIN = 0x00800000,
    HITINFO_FAKE_DAMAGE = 0x01000000
};


class CGame;
class IGamePlay;
class Unit;
struct PathNode
{
    struct Node
    {
        float x, y, z;
        float GetDistance(Node& to)
        {
            float dx = to.x - x;
            float dy = to.y - y;
            return sqrt((dx * dx) + (dy * dy));
        };
        float GetDistance3D(Node& to)
        {
            float dx = to.x - x;
            float dy = to.y - y;
            float dz = to.z - z;
            return sqrt((dx * dx) + (dy * dy) + (dz * dz));
        };
        Node() : x(0.f), y(0.f), z(0.f) {}
    };
    PathNode() : start(0), time(0) {};
    void clear()
    {
        nodes.clear();
        ticks.clear();
        start = time = splineFlags = 0;
    };
    Node from;
    PathNode::Node _GetPosition(uint32 when, const WoWGUID& target);
    bool Calculate();
    uint32 start;
    uint32 time;
    uint32 splineFlags;
    list<Node> nodes;
    list<uint32> ticks;
};

enum UnitPVPStateFlags : uint8
{
    UNIT_BYTE2_FLAG_NONE = 0x00,
    UNIT_BYTE2_FLAG_PVP = 0x01,
    UNIT_BYTE2_FLAG_UNK1 = 0x02,
    UNIT_BYTE2_FLAG_FFA_PVP = 0x04,
    UNIT_BYTE2_FLAG_SANCTUARY = 0x08,
    UNIT_BYTE2_FLAG_UNK4 = 0x10,
    UNIT_BYTE2_FLAG_UNK5 = 0x20,
    UNIT_BYTE2_FLAG_UNK6 = 0x40,
    UNIT_BYTE2_FLAG_UNK7 = 0x80
};
enum UnitPetFlag : uint8
{
    UNIT_PET_FLAG_NONE = 0x0,
    UNIT_PET_FLAG_CAN_BE_RENAMED = 0x01,
    UNIT_PET_FLAG_CAN_BE_ABANDONED = 0x02
};
enum NPCFlags2 : uint32
{
    UNIT_NPC_FLAG_2_NONE = 0x000,
    UNIT_NPC_FLAG_2_ITEM_UPGRADE_MASTER = 0x001,
    UNIT_NPC_FLAG_2_GARRISON_ARCHITECT = 0x002,
    UNIT_NPC_FLAG_2_STEERING = 0x004,
    UNIT_NPC_FLAG_2_SHIPMENT_CRAFTER = 0x010,
    UNIT_NPC_FLAG_2_GARRISON_MISSION_NPC = 0x020,
    UNIT_NPC_FLAG_2_TRADESKILL_NPC = 0x040,
    UNIT_NPC_FLAG_2_BLACK_MARKET_VIEW = 0x080,
    UNIT_NPC_FLAG_2_CONTRIBUTION_COLLECTOR = 0x400
};
class Unit : public WorldObject
{
public:
    Unit() : WorldObject(), looted(false), m_nSplineId(0), threat(0), inThreatList(false)
    {
        castingSpell = 0;
        castingStartTime = 0;
        castingEndTime = 0;
        attackTime = 0;

        maxSpellRadius = 0.f;
    };

    float GetCombatReach() const { return m_unitData.CombatReach; }
    float GetBoundingRadius() const { return m_unitData.BoundingRadius; }

    uint8 GetLevel() const { return uint8(m_unitData.Level); }
    uint8 GetRace() const { return m_unitData.Race; }
    uint64 GetRaceMask() const { return UI64LIT(1) << (GetRace() - 1); }
    uint8 GetClass() const { return m_unitData.ClassId; }
    uint32 GetClassMask() const { return 1 << (GetClass() - 1); }
    uint8 GetGender() const { return m_unitData.Sex; }

    float GetStat(Stats stat) { return (float)m_unitData.Stats[stat]; }
    uint32 GetArmor() { return GetResistance(SPELL_SCHOOL_NORMAL) + GetBonusResistanceMod(SPELL_SCHOOL_NORMAL); }
    int32 GetResistance(SpellSchools school) { return m_unitData.Resistances[school]; }
    int32 GetBonusResistanceMod(SpellSchools school) { return m_unitData.ResistanceBuffModsPositive[school]; }

    uint64 GetHealth()    const { return m_unitData.Health; }
    uint64 GetMaxHealth() const { return m_unitData.MaxHealth; }

    bool IsFullHealth() const { return GetHealth() == GetMaxHealth(); }
    float GetHealthPct() const { return GetMaxHealth() ? 100.f * GetHealth() / GetMaxHealth() : 0.0f; }

    Powers GetPowerType() const { return Powers(*m_unitData.DisplayPower); }
    int32 GetMinPower(Powers power) const { return power == POWER_LUNAR_POWER ? -100 : 0; }

    uint32 GetUnitFlag() const { return m_unitData.Flags; };
    uint32 GetUnitFlag2() const { return m_unitData.Flags2; };
    bool HasUnitFlag(uint32 flags) const { return (*m_unitData.Flags & flags) != 0; }
    bool HasUnitFlag2(uint32 flags) const { return (*m_unitData.Flags2 & flags) != 0; }
    bool HasUnitFlag3(uint32 flags) const { return (*m_unitData.Flags3 & flags) != 0; }
    uint32 GetEmoteState() const { return *m_unitData.EmoteState; }

    uint8 GetSheath() const { return (*m_unitData.SheatheState); }

    // faction template id
    uint32 GetFaction() const { return m_unitData.FactionTemplate; }

    UnitPVPStateFlags GetPvpFlags() const { return UnitPVPStateFlags(*m_unitData.PvpFlags); }
    bool HasPvpFlag(UnitPVPStateFlags flags) const { return (*m_unitData.PvpFlags & flags) != 0; }
    bool IsInSanctuary() const { return HasPvpFlag(UNIT_BYTE2_FLAG_SANCTUARY); }
    bool IsPvP() const { return HasPvpFlag(UNIT_BYTE2_FLAG_PVP); }
    bool IsFFAPvP() const { return HasPvpFlag(UNIT_BYTE2_FLAG_FFA_PVP); }

    UnitPetFlag GetPetFlags() const { return UnitPetFlag(*m_unitData.PetFlags); }
    bool HasPetFlag(UnitPetFlag flags) const { return (*m_unitData.PetFlags & flags) != 0; }

    uint8 GetStandState() const { return (*m_unitData.StandState); }

    bool IsMounted() const { return HasUnitFlag(UNIT_FLAG_MOUNT); }
    uint32 GetMountDisplayId() const { return m_unitData.MountDisplayID; }

    bool HasNpcFlag(uint32 flags) const { return (m_unitData.NpcFlags[0] & flags) != 0; }
    bool HasNpcFlag2(uint32 flags) const { return (m_unitData.NpcFlags[1] & flags) != 0; }

    bool IsInCombat()  const { return HasUnitFlag((UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)); }
    bool IsPetInCombat() const { return HasUnitFlag(UNIT_FLAG_PET_IN_COMBAT); }

    ObjectGuid GetOwnerGUID() const { return m_unitData.SummonedBy; }
    ObjectGuid GetCreatorGUID() const { return m_unitData.CreatedBy; }
    ObjectGuid GetMinionGUID() const { return m_unitData.Summon; }
    ObjectGuid GetCharmerGUID() const { return m_unitData.CharmedBy; }
    ObjectGuid GetCharmGUID() const { return m_unitData.Charm; }
    ObjectGuid GetCritterGUID() const { return m_unitData.Critter; }
    ObjectGuid GetBattlePetCompanionGUID() const { return m_unitData.BattlePetCompanionGUID; }
    ObjectGuid GetDemonCreatorGUID() const { return m_unitData.DemonCreator; }

    uint32 GetCreateHealth() const { return m_unitData.BaseHealth; }
    uint32 GetCreateMana() const { return m_unitData.BaseMana; }
    float GetPosStat(Stats stat) const { return m_unitData.StatPosBuff[stat]; }
    float GetNegStat(Stats stat) const { return m_unitData.StatNegBuff[stat]; }

    uint32 GetChannelSpellId() const { return m_unitData.ChannelData->SpellID; }

    uint32 GetChannelSpellXSpellVisualId() const { return m_unitData.ChannelData->SpellXSpellVisualID; }

    uint32 GetDisplayId() const { return m_unitData.DisplayID; }
    uint32 GetNativeDisplayId() const { return m_unitData.NativeDisplayID; }
    float GetNativeDisplayScale() const { return m_unitData.NativeXDisplayScale; }


    /*virtual void* GetValue(uint16 index)
    {
        if (index == UNIT_FIELD_CHARM)
            return &m_unitData.Charm._value;
        else if (index == UNIT_FIELD_SUMMON)
            return &m_unitData.Summon._value;
        else if (index == UNIT_FIELD_CRITTER)
            return &m_unitData.Critter._value;
        else if (index == UNIT_FIELD_CHARMEDBY)
            return &m_unitData.CharmedBy._value;
        else if (index == UNIT_FIELD_SUMMONEDBY)
            return &m_unitData.SummonedBy._value;
        else if (index == UNIT_FIELD_CREATEDBY)
            return &m_unitData.CreatedBy._value;
        else if (index == UNIT_FIELD_TARGET)
            return &m_unitData.Target._value;
        else if (index == UNIT_FIELD_BATTLE_PET_COMPANION_GUID)
            return &m_unitData.BattlePetCompanionGUID._value;
        else if (index == UNIT_FIELD_BATTLE_PET_DB_ID)
            return &m_unitData.BattlePetDBID._value;
        else if (index == UNIT_FIELD_CHANNEL_OBJECT)
        //    return &m_unitData.ChannelObjects._values;
       // else if (index == UNIT_CHANNEL_SPELL)
        //    return &m_unitData.ChannelData._value;
        //else if (index == UNIT_CHANNEL_SPELL_X_SPELL_VISUAL)
        //    return &m_unitData.spell._value;
        //else if (index == UNIT_FIELD_SUMMONED_BY_HOME_REALM)
        //    return &m_unitData.SummonedByHomeRealm._value;
        //else if (index == UNIT_FIELD_BYTES_0)
            return &m_unitData.Race._value;
        else if (index == UNIT_FIELD_DISPLAY_POWER)
            return &m_unitData.DisplayPower._value;
        else if (index == UNIT_FIELD_OVERRIDE_DISPLAY_POWER_ID)
            return &m_unitData.OverrideDisplayPowerID._value;
        else if (index == UNIT_FIELD_HEALTH)
            return &m_unitData.Health._value;
        else if (index == UNIT_FIELD_POWER)
            return &m_unitData.Power._values;
        else if (index == UNIT_FIELD_MAXHEALTH)
            return &m_unitData.MaxHealth._value;
        else if (index == UNIT_FIELD_MAXPOWER)
            return &m_unitData.MaxPower._values;
        else if (index == UNIT_FIELD_POWER_REGEN_FLAT_MODIFIER)
            return &m_unitData.PowerRegenFlatModifier._values;
        else if (index == UNIT_FIELD_POWER_REGEN_INTERRUPTED_FLAT_MODIFIER)
            return &m_unitData.PowerRegenInterruptedFlatModifier._values;
        else if (index == UNIT_FIELD_LEVEL)
            return &m_unitData.Level._value;
        else if (index == UNIT_FIELD_EFFECTIVE_LEVEL)
            return &m_unitData.EffectiveLevel._value;
        else if (index == UNIT_FIELD_FACTIONTEMPLATE)
            return &m_unitData.FactionTemplate._value;
        else if (index == UNIT_VIRTUAL_ITEM_SLOT_ID)
            return &m_unitData.VirtualItems._values;
        else if (index == UNIT_FIELD_FLAGS)
            return &m_unitData.Flags._value;
        else if (index == UNIT_FIELD_FLAGS_2)
            return &m_unitData.Flags2._value;
        else if (index == UNIT_FIELD_FLAGS_3)
            return &m_unitData.Flags3._value;
        else if (index == UNIT_FIELD_AURASTATE)
            return &m_unitData.AuraState._value;
        else if (index == UNIT_FIELD_BASEATTACKTIME)
            return &m_unitData.AttackRoundBaseTime._values;
        else if (index == UNIT_FIELD_RANGEDATTACKTIME)
            return &m_unitData.RangedAttackRoundBaseTime._value;
        else if (index == UNIT_FIELD_BOUNDINGRADIUS)
            return &m_unitData.BoundingRadius._value;
        else if (index == UNIT_FIELD_COMBATREACH)
            return &m_unitData.CombatReach._value;
        else if (index == UNIT_FIELD_DISPLAYID)
            return &m_unitData.DisplayID._value;
        else if (index == UNIT_FIELD_NATIVEDISPLAYID)
            return &m_unitData.NativeDisplayID._value;
        else if (index == UNIT_FIELD_MOUNTDISPLAYID)
            return &m_unitData.MountDisplayID._value;
        else if (index == UNIT_FIELD_MINDAMAGE)
            return &m_unitData.MinDamage._value;
        else if (index == UNIT_FIELD_MAXDAMAGE)
            return &m_unitData.MaxDamage._value;
        else if (index == UNIT_FIELD_MINOFFHANDDAMAGE)
            return &m_unitData.MinOffHandDamage._value;
        else if (index == UNIT_FIELD_MAXOFFHANDDAMAGE)
            return &m_unitData.MaxOffHandDamage._value;
        else if (index == UNIT_FIELD_BYTES_1)
            return &m_unitData.StateWorldEffectIDs._value;
        else if (index == UNIT_FIELD_PETNUMBER)
            return &m_unitData.PetNumber._value;
        else if (index == UNIT_FIELD_PET_NAME_TIMESTAMP)
            return &m_unitData.PetNameTimestamp._value;
        else if (index == UNIT_FIELD_PETEXPERIENCE)
            return &m_unitData.PetExperience._value;
        else if (index == UNIT_FIELD_PETNEXTLEVELEXP)
            return &m_unitData.PetNextLevelExperience._value;
        else if (index == UNIT_MOD_CAST_SPEED)
            return &m_unitData.ModCastingSpeed._value;
        else if (index == UNIT_MOD_CAST_HASTE)
            return &m_unitData.ModSpellHaste._value;
        else if (index == UNIT_FIELD_MOD_HASTE)
            return &m_unitData.ModHaste._value;
        else if (index == UNIT_FIELD_MOD_RANGED_HASTE)
            return &m_unitData.ModRangedHaste._value;
        else if (index == UNIT_FIELD_MOD_HASTE_REGEN)
            return &m_unitData.ModHasteRegen._value;
        else if (index == UNIT_CREATED_BY_SPELL)
            return &m_unitData.CreatedBySpell._value;
        else if (index == UNIT_NPC_FLAGS)
            return &m_unitData.NpcFlags._values;
        else if (index == UNIT_NPC_EMOTESTATE)
            return &m_unitData.EmoteState._value;
        else if (index == UNIT_FIELD_STAT)
            return &m_unitData.Stats._values;
        else if (index == UNIT_FIELD_POSSTAT)
            return &m_unitData.StatPosBuff._values;
        else if (index == UNIT_FIELD_NEGSTAT)
            return &m_unitData.StatNegBuff._values;
        else if (index == UNIT_FIELD_RESISTANCES)
            return &m_unitData.Resistances._values;
        //else if (index == UNIT_FIELD_RESISTANCEBUFFMODSPOSITIVE)
        //   return &m_unitData.._value;
        //else if (index == UNIT_FIELD_RESISTANCEBUFFMODSNEGATIVE)
        //    return &m_unitData.StateWorldEffectIDs._value;
        //else if (index == UNIT_FIELD_MOD_BONUS_ARMOR)
        //    return &m_unitData.armor._value;
        else if (index == UNIT_FIELD_BASE_MANA)
            return &m_unitData.BaseMana._value;
        else if (index == UNIT_FIELD_BASE_HEALTH)
            return &m_unitData.BaseHealth._value;
        //else if (index == UNIT_FIELD_BYTES_2)
        //    return &m_unitData.._value;
        else if (index == UNIT_FIELD_ATTACK_POWER)
            return &m_unitData.AttackPower._value;
        else if (index == UNIT_FIELD_ATTACK_POWER_MOD_POS)
            return &m_unitData.AttackPowerModPos._value;
        else if (index == UNIT_FIELD_ATTACK_POWER_MOD_NEG)
            return &m_unitData.AttackPowerModNeg._value;
        else if (index == UNIT_FIELD_ATTACK_POWER_MULTIPLIER)
            return &m_unitData.AttackPowerMultiplier._value;
        else if (index == UNIT_FIELD_RANGED_ATTACK_POWER)
            return &m_unitData.RangedAttackPower._value;
        else if (index == UNIT_FIELD_RANGED_ATTACK_POWER_MOD_POS)
            return &m_unitData.RangedAttackPowerModPos._value;
        else if (index == UNIT_FIELD_RANGED_ATTACK_POWER_MOD_NEG)
            return &m_unitData.RangedAttackPowerModNeg._value;
        else if (index == UNIT_FIELD_RANGED_ATTACK_POWER_MULTIPLIER)
            return &m_unitData.RangedAttackPowerMultiplier._value;
        else if (index == UNIT_FIELD_MINRANGEDDAMAGE)
            return &m_unitData.MinRangedDamage._value;
        else if (index == UNIT_FIELD_MAXRANGEDDAMAGE)
            return &m_unitData.MaxRangedDamage._value;
        else if (index == UNIT_FIELD_POWER_COST_MODIFIER)
            return &m_unitData.PowerCostModifier._values;
        else if (index == UNIT_FIELD_POWER_COST_MULTIPLIER)
            return &m_unitData.PowerCostModifier._values;
        else if (index == UNIT_FIELD_MAXHEALTHMODIFIER)
            return &m_unitData.MaxHealthModifier._value;
        else if (index == UNIT_FIELD_HOVERHEIGHT)
            return &m_unitData.HoverHeight._value;
        else if (index == UNIT_FIELD_MIN_ITEM_LEVEL_CUTOFF)
            return &m_unitData.MinItemLevelCutoff._value;
        else if (index == UNIT_FIELD_MIN_ITEM_LEVEL)
            return &m_unitData.MinItemLevel._value;
        else if (index == UNIT_FIELD_MAXITEMLEVEL)
            return &m_unitData.MaxItemLevel._value;
        else if (index == UNIT_FIELD_WILD_BATTLEPET_LEVEL)
            return &m_unitData.WildBattlePetLevel._value;
        else if (index == UNIT_FIELD_BATTLEPET_COMPANION_NAME_TIMESTAMP)
            return &m_unitData.BattlePetCompanionNameTimestamp._value;
        else if (index == UNIT_FIELD_INTERACT_SPELLID)
            return &m_unitData.InteractSpellID._value;
        else if (index == UNIT_FIELD_STATE_SPELL_VISUAL_ID)
            return &m_unitData.StateSpellVisualID._value;
        else if (index == UNIT_FIELD_STATE_ANIM_ID)
            return &m_unitData.StateAnimID._value;
        else if (index == UNIT_FIELD_STATE_ANIM_KIT_ID)
            return &m_unitData.StateAnimKitID._value;
        else if (index == UNIT_FIELD_STATE_WORLD_EFFECT_ID)
            return &m_unitData.StateWorldEffectIDs._value;
        else if (index == UNIT_FIELD_SCALE_DURATION)
            return &m_unitData.ScaleDuration._value;
        else if (index == UNIT_FIELD_LOOKS_LIKE_MOUNT_ID)
            return &m_unitData.LooksLikeMountID._value;
        else if (index == UNIT_FIELD_LOOKS_LIKE_CREATURE_ID)
            return &m_unitData.LooksLikeCreatureID._value;
        else if (index == UNIT_FIELD_LOOK_AT_CONTROLLER_ID)
            return &m_unitData.LookAtControllerID._value;
        else if (index == UNIT_FIELD_LOOK_AT_CONTROLLER_TARGET)
            return &m_unitData.LookAtControllerTarget._value;
        else
            return WorldObject::GetValue(index);
    }*/

    UF::UnitData m_unitData;

    void SetSpeed(uint8 speednr, float speed) { _speed[speednr] = speed; }
    inline float GetSpeed(uint8 speednr) { return _speed[speednr]; }

    inline WoWGUID GetTarget() { return m_unitData.Target; };

    float GetCollisionHeight() const;


    //fix me
    BOOL IsMeleeAttacker(CGame &game);
    BOOL IsFlagAttackable()
    {
        return IsFlagAttackable(m_unitData.Flags);
    };
    BOOL IsFlagAttackable(uint32 flag);
    BOOL WillAttackMe(uint32 dynflag, uint32 unitflag);
    BOOL AttackingMe(const WoWGUID* target, uint32 count)
    {
        WoWGUID mTarget = GetTarget();
        if (!mTarget.IsEmpty())
        {
            int i = 0;
            for (; i < count; i++)
            {
                if (mTarget == target[i])
                    break;
            }
            if (i == count)
                return FALSE;
        }
        //else if (!inThreatList)
        //    return FALSE;
        else if (!inThreatList && !IsInCombat())//threat sometime lag
            return FALSE;
        if (GetHealth() == 0)
            return FALSE;
        if (m_objectData.DynamicFlags & UNIT_DYNFLAG_DEAD)
            return FALSE;
        return IsFlagAttackable() && IsMonster();
    }
    BOOL IsStateAttackable()
    {
        return GetHealth() > 0
            && !(m_objectData.DynamicFlags & (UNIT_DYNFLAG_DEAD | UNIT_DYNFLAG_TAPPED)) 
            && !(m_unitData.Flags & (UNIT_FLAG_RENAME | UNIT_FLAG_PVP_ATTACKABLE));
    }


    void OnAuraUpdate(CGame& game, bool update_all, Aura* auras, int count);//list<Aura>& auras);
    void OnMonsterMove(CGame& game, OpcodeServer cmd, ByteBuffer& packet);
    void OnStartAttack();

    uint32 GetPower() const
    {
        uint8 klass = GetClass();
        Powers type = GetPowerType();
        if (klass == CLASS_DEATH_KNIGHT && type == POWER_RUNES)
            return 0;
        uint32 index = DBStore::g_instance.m_PowersByClass[klass][type];
        if (index == MAX_POWERS)
            return 0;
        assert(index < 6);
        return m_unitData.Power[index];
    }
    uint32 GetMaxPower() const
    {
        uint8 klass = GetClass();
        Powers type = GetPowerType();
        if (klass == CLASS_DEATH_KNIGHT && type == POWER_RUNES)
            return 2;
        uint32 index = DBStore::g_instance.m_PowersByClass[klass][type];
        if (index == MAX_POWERS)
            return 0;
        assert(index < 6);
        return m_unitData.MaxPower[index];
    }
    bool IsMonster();
    bool IsNeutral();
    bool IsHostile();
    static bool IsMonster(FactionTemplateEntry const* ft);
    bool IsAtMelee()
    {
        return attackTime && attackTime > castingStartTime;
    }

    static bool IsHostile(FactionTemplateEntry const* ft);
    static bool IsNeutral(FactionTemplateEntry const* ft);

    bool IsOnPatrolPath(const WorldPosition& to, float radius);

    //both of the below functions are not thread safe, should protect by any locks
    bool IsMoving()
    {
        if (path.time != 0)
        {
            uint32 current = GetWoWTickCount();
            return current > path.start && current < path.time + path.start;
        }
        return false;
    };
    virtual WorldPosition GetRealPosition(CGame& game, uint32 when, bool o);
    //call this function must update MonsterGrid info as _wpos has changed
    inline BOOL UpdateRealPosition(uint32 when, WorldPosition& pos)
    {
        const static WoWGUID NIL_GUID = 0;
        if (path.start != 0 && path.nodes.size() > 0)
        {
            PathNode::Node node = path._GetPosition(when, NIL_GUID);
            if (_wpos.x != node.x || _wpos.y != node.y || _wpos.z != node.z)
            {
                pos.x = _wpos.x = node.x;
                pos.y = _wpos.y = node.y;
                pos.z = _wpos.z = node.z;

                return TRUE;
            }
        }
        return FALSE;
    }
    inline void UpdateFuturePosition(uint32 when, WorldPosition& pos)
    {
        const static WoWGUID NIL_GUID = 0;
        if (path.start != 0 && path.nodes.size() > 0)
        {
            PathNode::Node node = path._GetPosition(when, NIL_GUID);
            pos.x = node.x;
            pos.y = node.y;
            pos.z = node.z;
            return;
        }
        pos.x = _wpos.x;
        pos.y = _wpos.y;
        pos.z = _wpos.z;
    }
    float GetRealDistance2d(CGame& game, uint32 when, const WorldPosition& from)
    {
        WorldPosition pos = GetRealPosition(game, when, false);
        float dx = from.x - pos.x;
        float dy = from.y - pos.y;
        return sqrt((dx * dx) + (dy * dy));
    };

    BOOL WillAttackMe()
    {
        return WillAttackMe(m_objectData.DynamicFlags, m_unitData.Flags);
    }
    //0 nothing
    //1 in scort radius
    //2 warn, it will happen soon
    uint32 WillAttackMe(int playerlevel, float playerx, float playery, float playerz)
    {
        if (!WillAttackMe(m_objectData.DynamicFlags, m_unitData.Flags))
            return false;
        if (fabs(_wpos.z - playerz) > 8.f)
            return false;
        float dd = (playerx - _wpos.x) * (playerx - _wpos.x) + (playery - _wpos.y) * (playery - _wpos.y);
        int level = playerlevel - m_unitData.Level;
        /*if (level > 8)
            return dd < 100.f;
        if (level > 5)
            return dd < 144.f;
        if (level > 3)
            return dd < 225.f;//15
        if (level > 2)
            return dd < 400.f;//20
        if (level > 1)
            return dd < 500.f;//22
        if (level > -1)
            return dd < 625.f;//25
        if (level > -3)
            return dd < 800.f;//28
        return dd < 900.f;*/
        if (level > 8)
            return dd < 25.f ? 3 : (dd < 64.f ? 2 : dd < 400.f);
        if (level > 5)
            return dd < 36.f ? 3 : (dd < 100.f ? 2 : dd < 625.f);
        if (level > 3)
            return dd < 100.f ? 3 : (dd < 144.f ? 2 : dd < 900.f);
        if (level > 2)
            return dd < 145.f ? 3 : (dd < 225.f ? 2 : dd < 1225.f);
        if (level > 1)
            return dd < 225.f ? 3 : (dd < 400.f ? 2 : dd < 1600.f);
        if (level > -1)
            return dd < 325.f ? 3 : (dd < 625.f ? 2 : dd < 1600.f);
        if (level > -3)
            return dd < 400.f ? 3 : (dd < 712.f ? 2 : dd < 1600.f);//Sqr(6.6666 * DEFAULT_DANGER_RADIUS) will alway included in path calculating
        return dd < 500.f ? 3 : (dd < 900.f ? 2 : dd < 1600.f);


    }
    uint32 GetScortRadius(int playerlevel)
    {
        int level = GetLevel();
        if (level < 5)
            return 5;
        level = playerlevel - level;
        if (level > 8)
            return 5;
        if (level > 5)
            return 8;
        if (level > 3)
            return 10;
        if (level > 2)
            return 12;//20
        if (level > 1)
            return 15;//22
        if (level > -1)
            return 20;//25
        if (level > -3)
            return 25;//28
        return 30;
        /*uint32 radius = (level < 8 ? 15 + level : 25) + diff;
        if (radius < 8)
            return 8;
        if (radius > 45)
            return 45;
        return radius;*/
    }

    static float GetAttackSqr(int playerlevel, int monsterlevel)
    {
        int level = playerlevel - monsterlevel;

        if (level > 8)
            return 25.f;
        if (level > 5)
            return 36.f;
        if (level > 3)
            return 100.f;
        if (level > 2)
            return 145.f;
        if (level > 1)
            return 225.f;
        if (level > -1)
            return 325.f;
        if (level > -3)
            return 400.f;//Sqr(6.6666 * DEFAULT_DANGER_RADIUS) will alway included in path calculating
        return 500.f;
    }
    static inline uint32 IsDangerous(uint32 threat, uint32 playerhealth)
    {
        if (threat > (playerhealth << 2))
            return 4;
        if (threat > ((playerhealth >> 1) + (playerhealth << 1))) //2.5
            return 3;
        if (threat > (playerhealth + playerhealth))//2
            return 2;
        if (threat > (playerhealth + ((playerhealth >> 1))))//1.5
            return 1;
        return 0;
    }

    uint32 GetThreatHealth(int playerlevel, uint32 healthCounted)
    {
        int health = GetHealth() + healthCounted;
        int level = GetLevel();
        if (level < 5)
            health = (health >> 2);
        if (level > playerlevel)
        {
            int value = level - playerlevel;
            if (value == 1)
                health += (health >> 2);//1.25
            else if (value == 2)
                health += (health >> 1);//1.5
            else if (value == 3)
                health += health;//2
            else if (value == 4)
                health += (health << 1);//3
            else
                health = (health << 3);
        }
        else if (level < playerlevel)
        {
            int value = playerlevel - level;
            if (value == 1 || value == 2)
                health = health;
            else if (value == 3)
                health -= (health >> 3);//0.875
            else if (value == 4)
                health -= (health >> 2);//0.75
            else if (value == 5)
                health = (health >> 1);//0.5
            else if (value == 6)
                health = (health >> 1) - (health >> 3);//0.375
            else
                health = (health >> 2);
        }
        //else
        //    health *= 0.9f;
        return health;
    }

    Aura _auras[128];
    uint32 _auraCount = 0;
    bool looted;
    uint32 m_lastmovetime;
    uint32 m_nSplineId;
    PathNode path;

    WoWGUID TransportGUID;
    uint8 VehicleSeat;
    float FaceDirection;
    WoWGUID FacingGUID;

    uint32 attackTime;
    uint32 castingSpell;
    uint32 castingStartTime;
    uint32 castingEndTime;
    WoWPoint castingDest;

    float maxSpellRadius;


    uint32 threat;

    bool inThreatList = false;


protected:
    float _speed[MAX_MOVE_TYPE];
};
class MovementInfo;
class Player : public Unit
{
public:
    Player(MovementInfo* mi);
    virtual ~Player()
    {
        if (m_mi)
            delete m_mi;
    }
    virtual WorldPosition GetRealPosition(CGame& game, uint32 when, bool o);

    /*virtual void* GetValue(uint16 index)
    {
        if (index == PLAYER_DUEL_ARBITER)
            return &m_playerData.DuelArbiter._value;
        else if (index == PLAYER_WOW_ACCOUNT)
            return &m_playerData.WowAccount._value;
        else if (index == PLAYER_LOOT_TARGET_GUID)
            return &m_playerData.LootTargetGUID._value;
        else if (index == PLAYER_FLAGS)
            return &m_playerData.PlayerFlags._value;
        else if (index == PLAYER_FLAGS_EX)
            return &m_playerData.PlayerFlagsEx._value;
        else if (index == PLAYER_GUILDRANK)
            return &m_playerData.GuildRankID._value;
        else if (index == PLAYER_GUILDDELETE_DATE)
            return &m_playerData.GuildDeleteDate._value;
        else if (index == PLAYER_GUILDLEVEL)
            return &m_playerData.GuildLevel._value;
        //else if (index == PLAYER_BYTES)
        //    return &m_playerData.player._value;
        else if (index == PLAYER_DUEL_TEAM)
            return &m_playerData.DuelTeam._value;
        else if (index == PLAYER_GUILD_TIMESTAMP)
            return &m_playerData.GuildTimeStamp._value;
        else if (index == PLAYER_QUEST_LOG)
            return &m_playerData.QuestLog._values;
        else if (index == PLAYER_VISIBLE_ITEM)
            return &m_playerData.VisibleItems._values;
        else if (index == PLAYER_CHOSEN_TITLE)
            return &m_playerData.PlayerTitle._value;
        else if (index == PLAYER_FAKE_INEBRIATION)
            return &m_playerData.FakeInebriation._value;
        else if (index == PLAYER_FIELD_VIRTUAL_PLAYER_REALM)
            return &m_playerData.VirtualPlayerRealm._value;
        else if (index == PLAYER_FIELD_CURRENT_SPEC_ID)
            return &m_playerData.CurrentSpecID._value;
        else if (index == PLAYER_FIELD_TAXI_MOUNT_ANIM_KIT_ID)
            return &m_playerData.TaxiMountAnimKitID._value;
        else if (index == PLAYER_FIELD_AVG_ITEM_LEVEL)
            return &m_playerData.AvgItemLevel._values;
        else if (index == PLAYER_FIELD_CURRENT_BATTLE_PET_BREED_QUALITY)
            return &m_playerData.CurrentBattlePetBreedQuality._value;
        else if (index == PLAYER_FIELD_INV_SLOT_HEAD)
            return &m_activePlayerData.InvSlots._values;
        else if (index == PLAYER_FARSIGHT)
            return &m_activePlayerData.FarsightObject._value;
        else if (index == PLAYER_FIELD_KNOWN_TITLES)
            return &m_activePlayerData.KnownTitles._values;
        else if (index == PLAYER_FIELD_COINAGE)
            return &m_activePlayerData.Coinage._value;
        else if (index == PLAYER_XP)
            return &m_activePlayerData.XP._value;
        else if (index == PLAYER_NEXT_LEVEL_XP)
            return &m_activePlayerData.NextLevelXP._value;
        else if (index == PLAYER_SKILL_LINEID)
            return &m_activePlayerData.Skill._value;
        else if (index == PLAYER_CHARACTER_POINTS)
            return &m_activePlayerData.CharacterPoints._value;
        else if (index == PLAYER_FIELD_MAX_TALENT_TIERS)
            return &m_activePlayerData.MaxTalentTiers._value;
        else if (index == PLAYER_TRACK_CREATURES)
            return &m_activePlayerData.TrackCreatureMask._value;
        else if (index == PLAYER_TRACK_RESOURCES)
            return &m_activePlayerData.TrackResourceMask._values;
        else if (index == PLAYER_EXPERTISE)
            return &m_activePlayerData.MainhandExpertise._value;
        else if (index == PLAYER_OFFHAND_EXPERTISE)
            return &m_activePlayerData.OffhandExpertise._value;
        else if (index == PLAYER_FIELD_RANGED_EXPERTISE)
            return &m_activePlayerData.RangedExpertise._value;
        else if (index == PLAYER_FIELD_COMBAT_RATING_EXPERTISE)
            return &m_activePlayerData.CombatRatingExpertise._value;
        else if (index == PLAYER_BLOCK_PERCENTAGE)
            return &m_activePlayerData.BlockPercentage._value;
        else if (index == PLAYER_DODGE_PERCENTAGE)
            return &m_activePlayerData.DodgePercentage._value;
        else if (index == PLAYER_PARRY_PERCENTAGE)
            return &m_activePlayerData.ParryPercentage._value;
        else if (index == PLAYER_CRIT_PERCENTAGE)
            return &m_activePlayerData.CritPercentage._value;
        else if (index == PLAYER_RANGED_CRIT_PERCENTAGE)
            return &m_activePlayerData.RangedCritPercentage._value;
        else if (index == PLAYER_OFFHAND_CRIT_PERCENTAGE)
            return &m_activePlayerData.OffhandCritPercentage._value;
        else if (index == PLAYER_SPELL_CRIT_PERCENTAGE1)
            return &m_activePlayerData.SpellCritPercentage._value;
        else if (index == PLAYER_SHIELD_BLOCK)
            return &m_activePlayerData.ShieldBlock._value;
        else if (index == PLAYER_SHIELD_BLOCK_CRIT_PERCENTAGE)
            return &m_activePlayerData.ShieldBlockCritPercentage._value;
        else if (index == PLAYER_MASTERY)
            return &m_activePlayerData.Mastery._value;
        //else if (index == PLAYER_AMPLIFY)
        //    return &m_activePlayerData.ampli._value;
        //else if (index == PLAYER_MULTISTRIKE)
        //    return &m_activePlayerData.mult._value;
        //else if (index == PLAYER_MULTISTRIKE_EFFECT)
        //    return &m_activePlayerData.mul._value;
        //else if (index == PLAYER_READINESS)
        //    return &m_activePlayerData.readi._value;
        else if (index == PLAYER_SPEED)
            return &m_activePlayerData.Speed._value;
        //else if (index == PLAYER_LIFESTEAL)
        //    return &m_activePlayerData.ste._value;
        else if (index == PLAYER_AVOIDANCE)
            return &m_activePlayerData.Avoidance._value;
        else if (index == PLAYER_STURDINESS)
            return &m_activePlayerData.Sturdiness._value;
        //else if (index == PLAYER_CLEAVE)
        //    return &m_activePlayerData.clea._value;
        else if (index == PLAYER_VERSATILITY)
            return &m_activePlayerData.Versatility._value;
        else if (index == PLAYER_VERSATILITY_BONUS)
            return &m_activePlayerData.VersatilityBonus._value;
        else if (index == PLAYER_FIELD_PVP_POWER_DAMAGE)
            return &m_activePlayerData.PvpPowerDamage._value;
        else if (index == PLAYER_FIELD_PVP_POWER_HEALING)
            return &m_activePlayerData.PvpPowerHealing._value;
        else if (index == PLAYER_EXPLORED_ZONES_1)
            return &m_activePlayerData.ExploredZones._values;
        //else if (index == PLAYER_REST_STATE_EXPERIENCE)
        //    return &m_activePlayerData.rest._value;
        else if (index == PLAYER_FIELD_MOD_DAMAGE_DONE_POS)
            return &m_activePlayerData.ModDamageDonePos._values;
        else if (index == PLAYER_FIELD_MOD_DAMAGE_DONE_NEG)
            return &m_activePlayerData.ModDamageDoneNeg._values;
        else if (index == PLAYER_FIELD_MOD_DAMAGE_DONE_PCT)
            return &m_activePlayerData.ModDamageDonePercent._values;
        else if (index == PLAYER_FIELD_MOD_HEALING_DONE_POS)
            return &m_activePlayerData.ModHealingDonePos._value;
        else if (index == PLAYER_FIELD_MOD_HEALING_PCT)
            return &m_activePlayerData.ModHealingPercent._value;
        else if (index == PLAYER_FIELD_MOD_HEALING_DONE_PCT)
            return &m_activePlayerData.ModHealingDonePercent[0];
        else if (index == PLAYER_FIELD_MOD_PERIODIC_HEALING_DONE_PERCENT)
            return &m_activePlayerData.ModPeriodicHealingDonePercent._value;
        else if (index == PLAYER_FIELD_WEAPON_DMG_MULTIPLIERS)
            return &m_activePlayerData.WeaponDmgMultipliers._values;
        else if (index == PLAYER_FIELD_WEAPON_ATK_SPEED_MULTIPLIERS)
            return &m_activePlayerData.WeaponAtkSpeedMultipliers._values;
        else if (index == PLAYER_FIELD_MOD_SPELL_POWER_PCT)
            return &m_activePlayerData.ModSpellPowerPercent._value;
        else if (index == PLAYER_FIELD_MOD_RESILIENCE_PERCENT)
            return &m_activePlayerData.ModResiliencePercent._value;
        else if (index == PLAYER_FIELD_OVERRIDE_SPELL_POWER_BY_AP_PCT)
            return &m_activePlayerData.OverrideSpellPowerByAPPercent._value;
        else if (index == PLAYER_FIELD_OVERRIDE_AP_BY_SPELL_POWER_PERCENT)
            return &m_activePlayerData.OverrideAPBySpellPowerPercent._value;
        else if (index == PLAYER_FIELD_MOD_TARGET_RESISTANCE)
            return &m_activePlayerData.ModTargetResistance._value;
        else if (index == PLAYER_FIELD_MOD_TARGET_PHYSICAL_RESISTANCE)
            return &m_activePlayerData.ModTargetPhysicalResistance._value;
        else if (index == PLAYER_FIELD_LOCAL_FLAGS)
            return &m_activePlayerData.LocalFlags._value;
        //else if (index == PLAYER_FIELD_BYTES)
        //    return &m_activePlayerData.by._value;
        else if (index == PLAYER_SELF_RES_SPELL)
            return &m_activePlayerData.SelfResSpells._values;
        else if (index == PLAYER_FIELD_PVP_MEDALS)
            return &m_activePlayerData.PvpMedals._value;
        else if (index == PLAYER_FIELD_BUYBACK_PRICE_1)
            return &m_activePlayerData.BuybackPrice._values;
        else if (index == PLAYER_FIELD_BUYBACK_TIMESTAMP_1)
            return &m_activePlayerData.BuybackTimestamp._values;
        //else if (index == PLAYER_FIELD_KILLS)
        //    return &m_activePlayerData.kill._value;
        else if (index == PLAYER_FIELD_LIFETIME_HONORABLE_KILLS)
            return &m_activePlayerData.LifetimeHonorableKills._value;
        else if (index == PLAYER_FIELD_WATCHED_FACTION_INDEX)
            return &m_activePlayerData.WatchedFactionIndex._value;
        else if (index == PLAYER_FIELD_COMBAT_RATING_1)
            return &m_activePlayerData.CombatRatings._values;
        //else if (index == PLAYER_FIELD_ARENA_TEAM_INFO_1_1)
        //    return &m_activePlayerData.team._value;
        else if (index == PLAYER_FIELD_MAX_LEVEL)
            return &m_activePlayerData.MaxLevel._value;
        //else if (index == PLAYER_RUNE_REGEN_1)
        //    return &m_activePlayerData.rune._value;
        else if (index == PLAYER_NO_REAGENT_COST_1)
            return &m_activePlayerData.NoReagentCostMask._values;
        //else if (index == PLAYER_FIELD_GLYPH_SLOTS_1)
        //    return &m_activePlayerData.glyph._value;
        //else if (index == PLAYER_FIELD_GLYPHS_1)
        //    return &m_activePlayerData.LooksLikeCreatureID._value;
        //else if (index == PLAYER_GLYPHS_ENABLED)
        //    return &m_activePlayerData.LookAtControllerID._value;
        else if (index == PLAYER_PET_SPELL_POWER)
            return &m_activePlayerData.PetSpellPower._value;
        else if (index == PLAYER_FIELD_RESEARCHING_1)
            return &m_activePlayerData.Research._values;
        else if (index == PLAYER_PROFESSION_SKILL_LINE_1)
            return &m_activePlayerData.ProfessionSkillLine._values;
        else if (index == PLAYER_FIELD_UI_HIT_MODIFIER)
            return &m_activePlayerData.UiHitModifier._value;
        else if (index == PLAYER_FIELD_UI_SPELL_HIT_MODIFIER)
            return &m_activePlayerData.UiSpellHitModifier._value;
        else if (index == PLAYER_FIELD_HOME_REALM_TIME_OFFSET)
            return &m_activePlayerData.HomeRealmTimeOffset._value;
        else if (index == PLAYER_FIELD_MOD_PET_HASTE)
            return &m_activePlayerData.ModPetHaste._value;
        else if (index == PLAYER_FIELD_SUMMONED_BATTLE_PET_ID)
            return &m_activePlayerData.SummonedBattlePetGUID._value;
        //else if (index == PLAYER_FIELD_BYTES2)
        //    return &m_activePlayerData.by._value;
        //else if (index == PLAYER_FIELD_LFG_BONUS_FACTION_ID)
        //    return &m_activePlayerData.LfgBonusFactionID._value;
        else if (index == PLAYER_FIELD_LOOT_SPEC_ID)
            return &m_activePlayerData.LootSpecID._value;
        else if (index == PLAYER_FIELD_OVERRIDE_ZONE_PVP_TYPE)
            return &m_activePlayerData.OverrideZonePVPType._value;
        //else if (index == PLAYER_FIELD_ITEM_LEVEL_DELTA)
        //    return &m_activePlayerData.iteml._value;
        else if (index == PLAYER_FIELD_BAG_SLOT_FLAGS)
            return &m_activePlayerData.BagSlotFlags._values;
        else if (index == PLAYER_FIELD_BANK_BAG_SLOT_FLAGS)
            return &m_activePlayerData.BankBagSlotFlags._values;
        else if (index == PLAYER_FIELD_INSERT_ITEMS_LEFT_TO_RIGHT)
            return &m_activePlayerData.InsertItemsLeftToRight._value;
        else if (index == PLAYER_FIELD_QUEST_COMPLETED)
            return &m_activePlayerData.QuestCompleted._values;
        else
            return Unit::GetValue(index);
    }*/
    MovementInfo* m_mi;
    UF::PlayerData m_playerData;
    UF::ActivePlayerData m_activePlayerData;

};

class AreaTrigger : public WorldObject
{
public:
    AreaTrigger() : WorldObject(), _duration(0), _radius(0.f)
    {
    };

    uint32 GetSpellId() const { return m_areaTriggerData.SpellID; }
    uint32 GetTimeToTarget() const { return m_areaTriggerData.TimeToTarget; }
    uint32 GetTimeToTargetScale() const { return m_areaTriggerData.TimeToTargetScale; }
    ObjectGuid const& GetCasterGuid() const { return m_areaTriggerData.Caster; }

    uint32 GetDuration() const { return _duration; }
    void SetDuration(int32 newDuration) { _duration = newDuration; }
    void Delay(int32 delaytime) { SetDuration(_duration - delaytime); }

    /*virtual void* GetValue(uint16 index)
    {
        if (index == AREATRIGGER_OVERRIDE_SCALE_CURVE)
            return &m_areaTriggerData.OverrideScaleCurve._value;
        else if (index == AREATRIGGER_CASTER)
            return &m_areaTriggerData.Caster._value;
        else if (index == AREATRIGGER_DURATION)
            return &m_areaTriggerData.Duration._value;
        else if (index == AREATRIGGER_TIME_TO_TARGET_SCALE)
            return &m_areaTriggerData.TimeToTargetScale._value;
        else if (index == AREATRIGGER_SPELLID)
            return &m_areaTriggerData.SpellID._value;
        /*else if (index == AREATRIGGER_SPELLVISUALID)
            return &m_areaTriggerData.SpellVisual._value.SpellXSpellVisualID;
        else if (index == AREATRIGGER_BOUNDS_RADIUS_2D)
            return &m_areaTriggerData.BoundsRadius2D._value;
        else if (index == AREATRIGGER_EXPLICIT_SCALE)
            return &m_areaTriggerData.ExtraScaleCurve._value;
        else
            return WorldObject::GetValue(index);
    }*/

    UF::AreaTriggerData m_areaTriggerData;

    uint32 _duration;
    float _radius;

};

class SceneObject : public WorldObject
{
public:
    SceneObject() : WorldObject()
    {
    };
    ~SceneObject() {};
};
