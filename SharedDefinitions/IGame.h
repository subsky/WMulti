#if !defined IGAME_H
#define IGAME_H

#pragma once

#include "ByteBuffer.h"
#include <string>
#include "RaceMask.h"
#include "Opcodes.h"

using namespace std;

struct PlayerEnumItem
{
	unsigned long displayId;
	unsigned char inventorytype;
	unsigned long enchantId;
};

class PlayerEnum {
public:
	WoWGUID m_guid;
	WoWGUID m_guild;
	string m_name;
	unsigned char m_ListPosition;
	unsigned char m_race;
	unsigned char m_class;
	unsigned char m_gender;
	unsigned char m_slot;
	unsigned char m_hairStyles;
	unsigned char m_face;
	unsigned char m_skin;
	unsigned char m_hairColor;
	unsigned char m_facialHair;
	unsigned char m_level;
	unsigned long m_zoneId;
	unsigned long m_mapId;
	float m_x;
	float m_y;
	float m_z;
	unsigned long m_flags;
	unsigned long m_flags2;
	unsigned long m_flags3;
	unsigned long m_profession1;
	unsigned long m_profession2;
	unsigned long m_petInfoId;
	unsigned long m_petLevel;
	unsigned long m_petFamilyId;
	PlayerEnumItem m_items[35];

};

struct RealmNameInfo
{
	unsigned long m_id;
	std::string m_name;
	bool m_home;
	RealmNameInfo(unsigned long id, char *name, bool home) : m_id(id), m_name(name), m_home(home) {};
	RealmNameInfo(unsigned long id, std::string name, bool home) : m_id(id), m_name(name), m_home(home) {};
};

class IGame;
class WOWNETEXPORT IGameListener
{
public:
    IGameListener() {};
	virtual void OnEnter() = 0;
	virtual void OnLeave() = 0;
	virtual void OnGameClose(int code) = 0;
	virtual void OnPacket(OpcodeServer cmd, ByteBuffer &packet) = 0;
	virtual void OnPing(unsigned long nPing) = 0;
	virtual void OnAuthQueue(unsigned long pos) = 0;
	virtual void OnRealmNameList(list<RealmNameInfo> &ri) = 0;
	virtual void OnServerSwitching() = 0;
	virtual void OnServerSwitched() = 0;
	virtual void OnSessionStarted() = 0;
	virtual void OnSessionEnded() = 0;

};
typedef IGameListener *LPGameListener;

class WOWNETEXPORT IGame  
{
public:
	virtual int ListCharacters(PlayerEnum charaters[], int nLen, bool refresh = true) = 0;

	virtual bool LogonCharater(const char *character, WoWGUID &id) = 0;

	virtual int GenerateRandomName(char *name, uint8 race, uint8 sex, int nLen) = 0;
	virtual int CreateCharacter(const char* character,
		unsigned char race, unsigned char klass,
    	unsigned char gender, 
		unsigned char skin, unsigned char face, 
		unsigned char hairStyle, unsigned char hairColor, unsigned char facialHair, 
		unsigned char outfitId = 0
		) = 0;

	virtual bool DeleteCharacter(const char *character) = 0;

	virtual void Disconnect() = 0;

	virtual int SendGamePacket(OpcodeClient cmd, ByteBuffer &packet) = 0;
	virtual int SendAssistPacket(OpcodeClient cmd, ByteBuffer &packet) = 0;

	virtual ~IGame() {};

};

#endif
