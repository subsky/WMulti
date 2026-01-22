#include "ObjectManager.h"
#include "Game.h"
#include "Misc.h"
#include "NPCInfo.h"
#include "DataStores/DBStore.h"
#include "Packets/QuestMgr.h"
#include "Transport.h"

#include "G3D/Quat.h"

CObjectManager::CObjectManager(CGame &game) : m_cs(game.m_cs), m_game(game)
{
	//setspeed
}

CObjectManager::~CObjectManager(void)
{
	//before this, game destructor has call Reset function
	//Reset();
}

/*DWORD WINAPI clientProc(CObjectManager *pObject)
{
	while (1)
	{
		uint32 castingSpell = 0;
		uint32 startCastingTime = 0;
		uint32 endCastingTime = 0;
		castingSpell = pObject->GetCastingSpell(WoWGUID(512), startCastingTime, endCastingTime);
	}
	return 0;
}*/

void CObjectManager::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_MOVE_SPLINE_SET_WALK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSplineSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SPLINE_SET_RUN_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSplineSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SPLINE_SET_RUN_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSplineSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SPLINE_SET_SWIM_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSplineSpeed));
	//game.RegisterMessageHandler(SMSG_MOVE_SET_SWIM_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	//game.RegisterMessageHandler(SMSG_MOVE_SET_TURN_RATE, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SPLINE_SET_FLIGHT_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSplineSpeed));
	//game.RegisterMessageHandler(SMSG_MOVE_SET_FLIGHT_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	//game.RegisterMessageHandler(SMSG_MOVE_SET_PITCH_RATE, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));

	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_WALK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_RUN_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_RUN_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_SWIM_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_SWIM_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_TURN_RATE, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_FLIGHT_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_FLIGHT_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_PITCH_RATE, this, static_cast<MessageFunc>(&CObjectManager::OnSetSpeed));

	game.RegisterMessageHandler(SMSG_MOVE_SET_RUN_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_RUN_BACK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_SWIM_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_FLIGHT_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_WALK_SPEED, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_WATER_WALK, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_LAND_WALK, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UNROOT, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_ROOT, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_DISABLE_GRAVITY, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_ENABLE_GRAVITY, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SPLINE_ROOT, this, static_cast<MessageFunc>(&CObjectManager::OnSplineRoot));
	game.RegisterMessageHandler(SMSG_MOVE_SET_COLLISION_HEIGHT, this, static_cast<MessageFunc>(&CObjectManager::OnSetCollisionHeight));
	game.RegisterMessageHandler(SMSG_MOVE_SET_VEHICLE_REC_ID, this, static_cast<MessageFunc>(&CObjectManager::OnSetVehicleRecId));
	game.RegisterMessageHandler(SMSG_MOVE_SET_CAN_FLY, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_UNSET_CAN_FLY, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_ENABLE_TRANSITION_BETWEEN_SWIM_AND_FLY, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_DISABLE_TRANSITION_BETWEEN_SWIM_AND_FLY, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));
	game.RegisterMessageHandler(SMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT, this, static_cast<MessageFunc>(&CObjectManager::OnForceSetSpeed));

	game.RegisterMessageHandler(SMSG_MOVE_TELEPORT, this, static_cast<MessageFunc>(&CObjectManager::OnTeleport));
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE, this, static_cast<MessageFunc>(&CObjectManager::OnPlayerMove));
	
	game.RegisterMessageHandler(SMSG_MOVE_UPDATE_TELEPORT, this, static_cast<MessageFunc>(&CObjectManager::OnUpdateTeleport));

	game.RegisterMessageHandler(SMSG_UPDATE_OBJECT, this, static_cast<MessageFunc>(&CObjectManager::OnObjectUpdate));
	//game.RegisterMessageHandler(SMSG_DESTROY_OBJECT, this, static_cast<MessageFunc>(&CObjectManager::OnObjectDestroy));
	game.RegisterMessageHandler(SMSG_QUERY_CREATURE_RESPONSE, this, static_cast<MessageFunc>(&CObjectManager::OnCreatureQuery));
	game.RegisterMessageHandler(SMSG_QUERY_GAME_OBJECT_RESPONSE, this, static_cast<MessageFunc>(&CObjectManager::OnGameobjectQuery));
	game.RegisterMessageHandler(SMSG_QUERY_PLAYER_NAMES_RESPONSE, this, static_cast<MessageFunc>(&CObjectManager::OnNameQuery));
	game.RegisterMessageHandler(SMSG_REALM_QUERY_RESPONSE, this, static_cast<MessageFunc>(&CObjectManager::OnRealmQuery));

	game.RegisterMessageHandler(SMSG_ON_MONSTER_MOVE, this, static_cast<MessageFunc>(&CObjectManager::OnMonsterMove));


	game.RegisterMessageHandler(SMSG_AURA_UPDATE, this, static_cast<MessageFunc>(&CObjectManager::OnAuraUpdate));
	//game.RegisterMessageHandler(SMSG_TOTEM_CREATED, this, static_cast<MessageFunc>(&CObjectManager::OnTotemCreated));

	game.RegisterMessageHandler(SMSG_GAME_OBJECT_CUSTOM_ANIM, this, static_cast<MessageFunc>(&CObjectManager::OnGameObjectAnim));

	/*char chatmsg[] =
	{
0x0F, 0xE0, 0x91, 0xB4, 0xE9, 0x05, 0x6C, 0x4B, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4B, 0x68, 0xF9, 0x58, 0x11, 0xFC, 0x1D, 0xC6, 0xFA, 0x96, 0x19
, 0x44, 0xFE, 0xCF, 0x16, 0x42, 0xC7, 0x0E, 0x54, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04
	};
	ByteBuffer packet;
	packet.append(chatmsg, sizeof(chatmsg));
	WoWGUID guid;
	packet >> guid;
	MovementInfo mi(m_game, NULL);
	Player player(&mi);
	//game.m_player.m_movement.m_mo
	player.Create(WoWGUID(0), TYPEID_ACTIVE_PLAYER, TYPE_PLAYER | TYPE_ACTIVE_PLAYER);
	Add(&player);
	OnPlayerMove(SMSG_MOVE_UPDATE, packet);*/

	/*
	char gravity[] = { 0x0A, 0x00, 0xA0  };
	ByteBuffer packet;
	packet.append(gravity, sizeof(gravity));
	uint32 test = packet.ReadBits(9);
	test = packet.ReadBits(4);
	test = packet.ReadBits(6);
	bool src = packet.ReadBit();
	bool dst = packet.ReadBit();
	bool o = packet.ReadBit();
	uint32 test1 = packet.ReadBits(7);
	*/
	/*
	  char knockback[] = {
		  0x67, 0xFF, 0x59, 0xBB, 0x77, 0xF7, 0x01, 0xC0, 0xA7, 0x41, 0x40, 0x7C, 0x90, 0x2F, 0x1C, 0x81,
		  0xE4, 0xB5, 0xDB, 0x19, 0xCC, 0x83, 0xC5, 0xC7, 0x5C, 0x23, 0xC5, 0xF6, 0x14, 0x17, 0x42, 0x00,
		  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

};
	ByteBuffer packet;
	packet.append(knockback, sizeof(knockback));
	WorldPosition pos;
	MovementInfo mi(m_game, &pos);
	packet >> mi;
	pos.x = 3868.375732;
	pos.y=2955.135986;
	pos.z=786.532959;
	pos.o=5.438065;
	uint32 uspeed = 0x41173333;
	float speed = *(float *)&uspeed;
	float sino = sin(pos.o);
	float coso = cos(pos.o);
	float x = pos.x + coso * 0.03 * speed;
	float y = pos.y + sino * 0.03 * speed;
	 /*char monstermove[] = {
};*/
	/*char guiddata[] = {0x01, 0x83, 0x79, 0x42, 0x6C, 0xBC};
	ByteBuffer packet;
	packet.append(guiddata, sizeof(guiddata));
	WoWGUID guid;
	packet >> guid;
	uint32 type = guid.GetHigh();
	uint32 subtype = guid.GetSubType();
	uint32 count = guid.GetCounter();
	uint32 high = guid.GetHigh();
	uint32 entry = guid.GetEntry();*/

	/*char monstermove1[] = {
 0x27, 0xE3, 0x9F, 0x8C, 0x7B, 0x46, 0xC0, 0x99, 0x60, 0x4C, 0x20, 0x42, 0x1B, 0x08, 0xC6, 0x9A
, 0xF1, 0x13, 0xC5, 0xBD, 0x11, 0x1D, 0x43, 0x69, 0xE9, 0x59, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x01, 0x00, 0x00, 0x00, 0x00
, 0x07, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x80, 0x00, 0x40, 0x00
, 0x20, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x31, 0x09, 0xE6, 0x06, 0x74, 0x46, 0x08, 0x5C, 0x35
, 0x08, 0xC6, 0xD0, 0xA1, 0x13, 0xC5, 0x98, 0x83, 0x1C, 0x43, 0x00, 0x00, 0xC0, 0xFF, 0x08, 0xC8
, 0x3F, 0x00 
	};
	ByteBuffer packet;
	packet.append(monstermove1, sizeof(monstermove1));
	WoWGUID guid;
	packet >> guid;
	Unit unit;
	unit.Create(guid, TYPEID_UNIT, 0);
	unit.OnMonsterMove(m_game, SMSG_ON_MONSTER_MOVE, packet);
	
	uint32 now = GetWoWTickCount();
	unit.GetRealPosition(m_game, 0, false);
	/*char monstermove2[] = {
0x2F, 0xE2, 0x6A, 0x2D, 0x5E, 0x09, 0x85, 0xB1, 0x28, 0x4E, 0x20, 0x96, 0x4B, 0xC3, 0xC5, 0x14,
0x85, 0x3D, 0x44, 0xFB, 0x6E, 0xC1, 0x43, 0x68, 0x9A, 0x29, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x91, 0x00, 0x00, 0x00, 0x00,
0x22, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00,
0x20, 0x58, 0x5A, 0xC3, 0xC5, 0xB6, 0x8D, 0x3E, 0x44, 0x39, 0x2E, 0xC1, 0x43, 0x00, 0x00, 0xC0,
0xFF, 0x02, 0xD0, 0x3F, 0x00 };
	packet.clear();
	packet.append(monstermove2, sizeof(monstermove2));
	packet >> guid;
	Unit unit2;
	unit2.Create(guid);
	unit2.OnMonsterMove(m_game, SMSG_ON_MONSTER_MOVE, packet);
	//float o = CMovement::CalculateOrientation(-8722.016602, -92.209015, -8722.017578, -94.145630);*/
	
	/*char buf[] = {
	0x67, 0xE6, 0xA7, 0x97, 0x73, 0x77
	,0x6E, 0x88, 0x02, 0x1C, 0x4E, 0x20, 0x05, 0x10, 0x00, 0x00, 0x67, 0xE6, 0xA7, 0x97, 0x73, 0x77
	,0x6E, 0x88, 0x02, 0x1C, 0x4E, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x49, 0x1F, 0x8D, 0x27, 0x7D, 0xD1, 0xC5, 0xC4, 0x7C, 0x63, 0x04, 0xC5, 0x21, 0xA3
	,0xDF, 0x41, 0xEF, 0x46, 0x18, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x93, 0xE3, 0x78, 0x40, 0x00, 0x00, 0x00, 0x41, 0x00
	,0x00, 0x90, 0x40, 0x6D, 0x1C, 0x97, 0x40, 0x00, 0x00, 0x20, 0x40, 0x00, 0x00, 0xE0, 0x40, 0x00
	,0x00, 0x90, 0x40, 0xDB, 0x0F, 0x49, 0x40, 0xDB, 0x0F, 0x49, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x82, 0x42, 0x00, 0x00, 0x80, 0x3F, 0x00
	,0x00, 0x40, 0x40, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0xC8, 0x42, 0x00, 0x00, 0xB4, 0x42, 0x00
	,0x00, 0x0C, 0x43, 0x00, 0x00, 0x34, 0x43, 0x00, 0x00, 0xB4, 0x43, 0x00, 0x00, 0xB4, 0x42, 0x00
	,0x00, 0x87, 0x43, 0x00, 0x00, 0xF0, 0x41, 0x00, 0x00, 0xA0, 0x42, 0x00, 0x00, 0x30, 0x40, 0x00
	,0x00, 0xE0, 0x40, 0xCD, 0xCC, 0xCC, 0x3E, 0x80, 0x8A, 0xBE, 0x1F, 0x00, 0x7D, 0xD1, 0xC5, 0xC4
	,0x7C, 0x63, 0x04, 0xC5, 0x21, 0xA3, 0xDF, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x02, 0x00
	,0x00, 0x04, 0x20, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x8E, 0x06
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x8E, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x73, 0x25
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xEC, 0x06
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x01, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80
	,0x3F, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x40, 0x42, 0x0F
	,0x00, 0x40, 0x42, 0x0F, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80
	,0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80
	,0x3F, 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x5B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0xD0, 0x07, 0x00, 0x00, 0xD0, 0x07, 0x00, 0x00, 0x79, 0xE9, 0x86, 0x3E, 0x34, 0x33, 0xA3
	,0x3F, 0x00, 0x00, 0x80, 0x3F, 0x73, 0x25, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0xFF, 0xFF, 0xFF, 0x7F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x80
	,0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	,0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80
	,0x3F, 0x4F, 0x01, 0x00, 0x00

	};
	ByteBuffer packet;
	packet.append(buf, sizeof(buf));
	//packet.rpos(12);
	WoWGUID uguid = ReadPackedGuid(packet);
	WorldPosition pos;
	MovementInfo* mi = new MovementInfo(m_game, &pos);
	//GameObject go;
	uint8 objtypeid;
	packet >> objtypeid;
	//go.Create(uguid, TYPEID_GAMEOBJECT, 0);
	Unit unit;
	unit.Create(uguid, (TypeID)objtypeid, TYPEMASK_UNIT);

	MovementUpdate(&unit, objtypeid, uguid, *mi, packet);
	ValuesCreate(&unit, objtypeid, packet);
	Add(&unit);
	m_game.m_monsterGrid.OnUnitCreate(&unit);


	WorldPosition ppos(-1600.004760742, -2126.929687500, 28.073612213, -1.f);
	// x=2101.828613, y=1176.093628, z=38.344818
	//run to -8901.589844 -112.716003 81.848282
	MovementInfo mmi(m_game, &ppos);
	Player player(&mmi);
	//game.m_player.m_movement.m_mo
	player.Create(WoWGUID(0), TYPEID_ACTIVE_PLAYER, TYPE_PLAYER | TYPE_ACTIVE_PLAYER);
	game.m_player.UpdatePlayer(&player);
	player.SetSpeed(MOVE_RUN, 7.f);
	player.SetSpeed(MOVE_RUN_BACK, 4.5f);
	player.SetSpeed(MOVE_SWIM, 4.722220f);
	player.SetSpeed(MOVE_SWIM_BACK, 2.500000000);
	player.m_unitData.HoverHeight._value = 1.f;
	game.m_player.SetCollisionHeight(1.91);// 2.03);// 2.822448);
	player.m_objectData.Scale._value = 1.f;
	//game.m_map.Update(pos.x, pos.y, 654);
	game.m_world.m_mapid = 0;
	game.m_map.Update(ppos.x, ppos.y, 0);
	game.m_player.m_movement.m_mi.time = GetWoWTickCount();
	player.SetPosition(ppos.x, ppos.y, ppos.z, ppos.o);


	uint32 level = 32;
	m_game.m_monsterGrid.SetLevel(&level);
	uint32 state = 0;
	std::map<WoWGUID, uint32> gathered;
	m_game.m_monsterGrid.GetAroundMonsters(-1600.004760742, -2126.929687500, 28.073612213, 8, state, gathered);

	//unit.WillAttackMe(32, -1600.004760742, -2126.929687500, 28.073612213);


	/*char buf[] = {
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x7D, 0xF0, 0x8E, 0x2C
, 0xE8, 0x58, 0x9A, 0x01, 0x80, 0x93, 0x06, 0x18, 0x08, 0x05, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE6, 0x2C, 0x69, 0x40
, 0x98, 0x48, 0xD3, 0xBA, 0x3C, 0x80, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00
, 0x00, 0x67, 0xB0, 0x02, 0x00, 0x00, 0x00, 0x7D, 0x27, 0x00, 0x00, 0x80, 0x3F, 0xC7, 0x0B, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xEC, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00
, 0x00, 0x14, 0x83, 0x03, 0x00, 0x01, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x67, 0xE6, 0x99, 0x8F, 0x13, 0x6A, 0x1C
, 0x63, 0x01, 0x90, 0x46, 0x20, 0x05, 0x10, 0x00, 0x00, 0x67, 0xE6, 0x99, 0x8F, 0x13, 0x6A, 0x1C
, 0x63, 0x01, 0x90, 0x46, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x98, 0x48, 0xD3, 0xBA, 0x21, 0x88, 0x71, 0xC5, 0xB2, 0x57, 0x44, 0xC4, 0x70, 0x5A, 0x8E
, 0xBF, 0xC4, 0x54, 0x24, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x20, 0x40, 0x00, 0x00, 0xC0, 0x40, 0x00, 0x00
, 0x90, 0x40, 0x6D, 0x1C, 0x97, 0x40, 0x00, 0x00, 0x20, 0x40, 0x00, 0x00, 0xE0, 0x40, 0x00, 0x00
, 0x90, 0x40, 0xDB, 0x0F, 0x49, 0x40, 0xDB, 0x0F, 0x49, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x82, 0x42, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00
, 0x40, 0x40, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0xC8, 0x42, 0x00, 0x00, 0xB4, 0x42, 0x00, 0x00
, 0x0C, 0x43, 0x00, 0x00, 0x34, 0x43, 0x00, 0x00, 0xB4, 0x43, 0x00, 0x00, 0xB4, 0x42, 0x00, 0x00
, 0x87, 0x43, 0x00, 0x00, 0xF0, 0x41, 0x00, 0x00, 0xA0, 0x42, 0x00, 0x00, 0x30, 0x40, 0x00, 0x00
, 0xE0, 0x40, 0xCD, 0xCC, 0xCC, 0x3E, 0x80, 0x21, 0x52, 0xF5, 0x02, 0x21, 0x88, 0x71, 0xC5, 0xB2
, 0x57, 0x44, 0xC4, 0x70, 0x5A, 0x8E, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x02, 0x00, 0x00
, 0x04, 0x8C, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x08, 0x00, 0x00

	};
ByteBuffer packet;
	packet.append(buf, sizeof(buf));
	packet.rpos(12);
                WoWGUID uguid = ReadPackedGuid(packet);
				WorldPosition pos;
				MovementInfo* mi = new MovementInfo(m_game, &pos);
				GameObject go;
				uint8 objtypeid;
				packet >> objtypeid;
				go.Create(uguid, TYPEID_GAMEOBJECT, 0);

				MovementUpdate(&go, 8, uguid, *mi, packet);
				ValuesCreate(&go, 8, packet);
				GameObjectTemplate goInfo;
				goInfo.moTransport.taxiPathID = 292;//theramore
				//goInfo.moTransport.taxiPathID = 241;//bootybay
				goInfo.moTransport.accelRate = 1;
				goInfo.moTransport.moveSpeed = 30;


				uint32 ooo = 0x3fe4c452;
				float o = *(float*)&ooo;;

				TransportTemplate tt;
				tt.GeneratePath(&goInfo);
				uint32 when = GetWoWTickCount() - go.m_createTime + go.m_serverTime;
				uint32 time = 0xe7dcbf98 - 1000;// -350;//0x1ce9a;
				tt.Aboarding(time, go.m_gameObjectData.Level, 0, pos);


				WorldPosition playeroffset(-4.18459940, 0, 0, 1.574316);
				WorldPosition playerposition(-1002.156921, -3844.033936, 6.078995, 2.404308);
				TransportBase::CalculatePassengerPosition(playeroffset, pos);

				

				G3D::Quat quat1(G3D::Matrix3::fromEulerAnglesZYX(pos.o, 0, 0));
				G3D::Quat rotation2(quat1.x, quat1.y, quat1.z, quat1.w);
				rotation2.unitize();
				G3D::Matrix3 iRotation = rotation2.toRotationMatrix();

				G3D::Vector3 po(-0.322395, 1.406926, 6.089082);
				G3D::Vector3 tp(pos.x, pos.y, pos.z);
				tp += iRotation * po;

				//uint32 ooo = 0x40692ce6;
				//float o = *(float*)&ooo;;
				go.m_rotation = 0x1276cc;

				G3D::Quat quat(G3D::Matrix3::fromEulerAnglesZYX(o, 0, 0));
				G3D::Quat rotation1(quat.x, quat.y, quat.z, quat.w);
				rotation1.unitize();
				static const int32 PACK_YZ = 1 << 20;
				static const int32 PACK_X = PACK_YZ << 1;

				static const int32 PACK_YZ_MASK = (PACK_YZ << 1) - 1;
				static const int32 PACK_X_MASK = (PACK_X << 1) - 1;

				int8 w_sign = (rotation1.w >= 0.f ? 1 : -1);
				int64 x = int32(rotation1.x * PACK_X) * w_sign & PACK_X_MASK;
				int64 y = int32(rotation1.y * PACK_YZ) * w_sign & PACK_YZ_MASK;
				int64 z = int32(rotation1.z * PACK_YZ) * w_sign & PACK_YZ_MASK;
				uint64 m_packedRotation = z | (y << 21) | (x << 42);


				G3D::Quat rotation;
				int64 zzzz = (((int64)go.m_rotation) << 43 >> 43);
				float X = (go.m_rotation >> 42) * (1.0f / 2097152.0f);
				float Y = (((go.m_rotation << 22) >> 32) >> 11) * (1.0f / 1048576.0f);
				float Z = (((int64)go.m_rotation) << 43 >> 43) * (1.0f / 1048576.0f);

				float W = X * X + Y * Y + Z * Z;
				if (fabs(W - 1.0f) >= (1 / 1048576.0f))
					W = (float)sqrt(fabs(1.0f - W));
				else
					W = 0.0f;
				rotation = G3D::Quat(X, Y, Z, W);
				G3D::Vector3 poss = rotation.toRotationMatrix() 
					//* G3D::Matrix3::fromEulerAnglesZYX(o, 0.0f, 0.0f)
					* po +
					 G3D::Vector3(pos.x, pos.y, pos.z);				
					

				Player unit(mi);
				unit.Create(uguid, TYPEID_ACTIVE_PLAYER, 0);
				Add(&unit);
				ValuesUpdate(&unit, uguid, packet);

                //uint8 objtypeid;
                packet >> objtypeid;
				uint32 HeirFlags = packet.read<uint32>();
					MovementUpdate(&unit, objtypeid, uguid, *mi, packet);
					ValuesUpdate(&unit, uguid, packet);
					uint8 utype;
					packet >> utype;
						uguid = ReadPackedGuid(packet);
						Player player(mi);
						ValuesUpdate(&player, uguid, packet);*/
		
	//WorldPosition pos(-2299.189697, 392.638000, 61.136757, 0.f);//bad path start
//WorldPosition pos(106.672928, 4.264152, - 25.990219);
	//-6169.014160, y=346.403351, z=400.012177 bad
	//-8917.908203125, y=-207.374404907, z=82.132812500
	//WorldPosition pos(-8917.908203125, -207.374404907, 82.132812500, -1.f);//good
	//WorldPosition pos(-8909.875000, -169.669647, 81.940102, -1.f);//bad
//m_game.m_player.m_itemmanager.GetItemProto(5524);
	//WorldPosition pos(-2826.118164062, -992.720336914, -2.161014557, -1.f);//bad 
	/*WorldPosition pos(-9287.850586, -2275.931152, 67.528458, -1.f);
	// x=2101.828613, y=1176.093628, z=38.344818
	//run to -8901.589844 -112.716003 81.848282
	MovementInfo mi(m_game, &pos);
	Player player(&mi);
	//game.m_player.m_movement.m_mo
	player.Create(WoWGUID(0), TYPEID_ACTIVE_PLAYER, TYPE_PLAYER | TYPE_ACTIVE_PLAYER);
	game.m_player.UpdatePlayer(&player);
	player.SetSpeed(MOVE_RUN, 7.f);
	player.SetSpeed(MOVE_RUN_BACK, 4.5f);
	player.SetSpeed(MOVE_SWIM, 4.722220f);
	player.SetSpeed(MOVE_SWIM_BACK, 2.500000000);
	player.m_unitData.HoverHeight._value = 1.f;
	game.m_player.SetCollisionHeight(1.91);// 2.03);// 2.822448);
	player.m_objectData.Scale._value = 1.f;
	//game.m_map.Update(pos.x, pos.y, 654);
	game.m_world.m_mapid = 0;
	game.m_map.Update(pos.x, pos.y, 0);
	game.m_player.m_movement.m_mi.time = GetWoWTickCount();
	player.SetPosition(pos.x, pos.y, pos.z, pos.o);

	//game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_FALLING;
	//game.m_player.m_movement.m_startFallTime = 0x4623dab;
	//game.m_player.m_movement.FallLand(0x4623dab + 100);

	
	//LiquidData data;
	//m_game.m_map.getLiquidStatus(-2829.315673828, -1069.714599609, -4.915875912, -4.915875912, MAP_ALL_LIQUIDS, 2.8f, &data);
	//HeightStatus status = HEIGHT_STATUS_MAP;
	//float z = game.m_map.GetMyHeight(-2829.315673828, -1069.714599609, -4.915875912, 105, -90, game.m_map.GetGroundHeight(-2829.315673828, -1069.714599609), -3.276809216, status);

	//game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_SWIMMING;
	//game.m_player.m_movement.OnStart(1.656729460, 396.398437500);
	//game.m_player.m_movement.m_heightStatus = HEIGHT_STATUS_VMAP;
	//game.m_player.m_movement.Update(CMSG_MOVE_HEARTBEAT, 1.f, game.m_player.m_movement.m_mi.time + 500);
	//game.m_player.m_movement.Update(CMSG_MOVE_HEARTBEAT, 1.f, game.m_player.m_movement.m_mi.time + 500);

	//HeightStatus status = HEIGHT_STATUS_MAP;
	//float z = game.m_map.GetMyHeight(-9783.557617188, 84.905815125, 42.528732300, 42.528732300 + 3.5, 42.528732300 - 3.5, game.m_map.GetGroundHeight(-9783.557617188, 84.905815125), 42.528732300, status);
	//game.m_player.m_movement.MarkPlayerReady(true, 0, 0);
	//player.SetPosition(2101.828613, 1176.093628, 38.344818, 0);
	//game.m_map.Update(2101.828613, 1176.093628, 0);
	m_game.m_action.m_nState &= (~CActionState::STATE_PENDING);
	m_game.m_player.m_movement.m_allowmove = 1;
	m_game.m_player.m_movement.m_stepMode = false;
	m_game.m_player.m_movement.m_backward = false;
	m_game.m_nLastTimeSeqTick = 0;
	m_game.m_player.m_excludesCallback = NULL;
	m_game.m_questMgr.lastObjectiveCompleteTicks = 0;
	uint32 health = 980;
	m_game.m_monsterGrid.SetHealth(&health);
	uint32 level = 30;
	m_game.m_monsterGrid.SetLevel(&level);

	m_game.m_monsterGrid.SetPosition(&pos);

	WoWGUID guid(0x204c5c0000028440, 0x2c0a0000546885);
	Unit unit;
	unit.Create(guid, TYPEID_UNIT, 0);
	WorldPosition upos(-2227.214844, -2595.459961, 81.847275, -1.f);
	unit.m_unitData.Health._value = 950;
	unit.m_unitData.Level._value = 32;
	unit.m_unitData.FactionTemplate._value = 22;
	unit.SetPosition(upos);
	m_game.m_monsterGrid.OnUnitCreate(&unit);


	//game.m_player.m_movement.PullToSafeGround(0, 35, 25, 15);


	//m_game.m_player.m_movement.OnStart(0.008667304, 0.f, pos.z);
	//m_game.m_player.m_movement.m_mi.time = GetWoWTickCount();
	//m_game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_FORWARD;
	//m_game.m_player.m_movement.Update(CMSG_MOVE_HEARTBEAT, 1.f, m_game.m_player.m_movement.m_mi.time + 10);
	//ByteBuffer packet;
	//m_game.m_player.m_movement.m_mi.Append(CMSG_MOVE_HEARTBEAT, packet, false);

	//m_game.m_player.m_movement.m_mi.flags = MOVEMENTFLAG_SWIMMING;

	//m_game.FallTo(-2361.909912, -2471.432861, -1.447661);
	//repair
	//m_game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_SWIMMING;
	//m_game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_WATERWALKING;
	//m_game.FallTo(-4757.178711, -3401.519043, 296.057617);
	//m_game.m_player.m_movement.PullToSafeGround(0, 45, 35);
	//m_game.RunTo(-2817.991211, -990.981628, -8.999169, 1.f, 0.f, false);
	//m_game.RunTo(-3903.980713, -931.300842, -6.633122, 1.f, 0.f, false);
	
	m_game.m_questMgr.RunTo(NULL, NULL, -1, -1, NULL, NULL, -9366.480469 ,- 2472.260010, 17.027000, 15.f, false, false, m_game.m_questMgr.dangerousZone);
	//m_game.m_player.m_movement.RunToSafeGround(-9283.332031, -2410.000000, 54.344513, 0.f, true);
	//m_game.RunTo(-8671.830078, -123.338997, 92.112999, 1.f, 0.f, false);//bad
	//m_game.RunTo(-8947.642578, -132.319443, 83.719948, 1.f, 0.f, false);//good
	//m_game.RunTo(-3026.208984, - 1458.458984, 6.946000, 1.f, 0.f, false);
	
	//m_game.RunTo(-8817.240234, - 228.768005, 82.996002, 1.f, 0.f, false);//bad


	//m_game.RunTo(-8913.091796875, -140.970260620, 82.226562500, 1.f, 0.f, false);
	//m_game.RunTo(-8910.846679688, -145.584091187, 81.953125000, 1.f, 0.f, false);
	
	//m_game.m_player.m_movement.RunToSafeGround(pos.x, pos.y, pos.z, 30.f, true);


	//Add(&unit2);
	//unit2.SetUInt32Value(OBJECT_FIELD_ENTRY_ID, guid.GetEntry());
	//unit2.SetUInt32Value(UNIT_FIELD_HEALTH, 71);
	//unit2.SetUInt32Value(UNIT_FIELD_LEVEL, 3);
	//unit2.threat = 71;
	//m_game.m_monsterGrid.Add(&unit2);
	//m_game.m_monsterGrid.UpdateMonstersPositions(now + 1626);
	//m_game.m_player.m_movement.MoveToSafeFightGround(0, 30.f, true);
	//std::map<uint32, uint32> monsters;
	//monsters[guid.GetEntry()] = 0;
	//m_game.GetSafeMonsterObject(&monsters, NULL, m_game.m_player.GetPosition(), 60.f, &guid);
	//unit.SetPosition(unit.path.from.x, unit.path.from.y, unit.path.from.z, 0.f);
	//m_game.m_monsterGrid.Add(&unit);
	//m_game.m_player.m_movement.m_backward = 1;
	//game.Flee(false);
	//m_game.RunTo(-2825.915771484, -991.634521484, -1.897897243, 1.f, 0.f, false);
	//int jjjj = 0;
	/*m_game.RunTo(-5084.179688, -236.021683, 440.441010, 1.f, 0.f, false);
	m_game.Log(2, _T("##########################"));
	m_game.RunTo(-5082.410645, -239.771698, 443.565002, 1.f, 0.f, false);
	m_game.Log(2, _T("##########################"));
	m_game.RunTo(-5080.975586, -244.502380, 447.468018, 1.f, 0.f, false);
	m_game.Log(2, _T("##########################"));
	m_game.RunTo(-5080.220215, -248.144394, 448.899139, 1.f, 0.f, false);
	m_game.Log(2, _T("##########################"));*/
	//m_game.RunTo(-5078.378418, -248.322784, 450.254791, 1.f, 0.f, false);
	//Sleep(8804 - 6329);
	//m_game.m_player.RunTo(guid, false, 4.f, true, true);
	//m_game.RunTo(-5590.811035, - 523.343994, 399.734955, 1.f, 0.f, false);
	//m_game.m_player.m_movement.m_heightStatus = HEIGHT_STATUS_UNKNONW;
	//game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_SWIMMING;
	//-5085.087402, 449.890411, 409.876923
//	m_game.RunTo(-5582.022461, -423.099976, 397.408722, 1.f, 0.f, false);
//	m_game.RunTo(-5497.938965, - 455.834015, 395.437012, 1.f, false);

	/*//float z = game.GetHeight(3722.146240, 3103.360596, 817.137939);//z=58.47
	//game.m_player.m_movement.m_mi.flags |= MOVEMENTFLAG_SWIMMING;
	//game.m_player.m_movement.m_mi.jump.cosAngle = cos(pos.o);
	//game.m_player.m_movement.m_mi.jump.sinAngle = sin(pos.o); 
	//float search_radius = 40.f;
	//m_game.m_player.FindNewGround(pos.x, pos.y, pos.z, 0.432400, -9580.055664, -2310.123291, 68.705627, 0.000000, FLT_MAX, 0.000000, 0.432400, search_radius);
	m_game.m_player.m_movement.m_mi.time = GetWoWTickCount();
	m_game.m_player.m_movement.Update(CMSG_MOVE_HEARTBEAT, 1.f, m_game.m_player.m_movement.m_mi.time + 500);

	//LiquidData data;
	//ZLiquidStatus inwater = m_game.m_map.getLiquidStatus(pos.x, pos.y, pos.z, pos.z, MAP_ALL_LIQUIDS, 1.f, &data);
	//z = game.GetHeight(pos.x, pos.y, pos.z);
	//float distance = 50;
	//AreaTriggerEntry const*entry = GetClosestAreaTrigger(0, pos, distance, NULL);
	//if (entry)
	//{
		//m_game.RunTo(entry->Pos.X, entry->Pos.Y, entry->Pos.Z, 1.0f, true);
	//}
		//m_game.RunTo(-2343.437500, 390.325897, 66.264725, 1.f, true);//bad path end
	//m_game.m_nLastTimeSeqTick = 0;

	//m_game.RunTo(3713.435791, 3091.417480, 817.402527, 1.f, false);
	m_game.m_action.m_nState &= (~CActionState::STATE_PENDING);
	game.m_player.m_movement.m_mi.time = GetWoWTickCount();
	m_game.m_nLastTimeSeqTick = 0;

	//Unit unit;
	//unit.Create(WoWGUID(1));
	//unit.SetPosition(-9234.488281, -2158.748779, 64.440712, 0.f);
	//Add(&unit);
	//m_game.m_player.RunTo(WoWGUID(1), false, 3.f, false, false);

	//m_game.RunTo(107.133430, 9.582146, - 26.522892, 1.f, false);
	//game.m_map.Update(-9210.828125, -2150.70996, 0);
	m_game.RunTo(-271.089478, -513.669922, 50.75683, 1.f, false);
	//m_game.m_player.m_itemmanager.LoadItemProto(0x0b9f);*/

	/*CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)clientProc, this, 0, NULL);
	while (1)
	{
		Unit *unit = new Unit();
		unit->Create(WoWGUID(512));
		Add(unit);
		Remove(WoWGUID(512));
	}*/
}

void CObjectManager::Reset()
{
	m_monsterDiedCount = 0;
	m_cs.Lock();
	m_totems.clear();
	m_units.clear();
	m_areaTriggers.clear();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		delete i->second;
	}
	m_objects.clear();
	m_cs.Unlock();
}

WoWObject *CObjectManager::Find(const WoWGUID &guid)
{
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
	return i != m_objects.end() ? i->second : NULL;
}

//packet thread call this
void CObjectManager::Remove(const WoWGUID &guid)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
	if (i != m_objects.end())
	{
		switch(i->second->GetTypeId())
		{
			case TYPEID_ITEM:
			case TYPEID_CONTAINER:
			{
				break;
			}
			case TYPEID_PLAYER:
			case TYPEID_ACTIVE_PLAYER:
				break;
			case TYPEID_UNIT: // checked after player; this one here should cover creatures only
			{
				m_units.erase(guid);
				m_totems.erase(guid);
				Unit* unit = dynamic_cast<Unit*>(i->second);
				ASSERT(unit);
				if (unit)
					m_game.m_monsterGrid.Remove(unit);
				break;
			}
			case TYPEID_AREATRIGGER:
				m_areaTriggers.erase(guid);
				break;
			case TYPEID_GAMEOBJECT:
			case TYPEID_CORPSE:
			case TYPEID_DYNAMICOBJECT:
			{
				GameObject* go = dynamic_cast<GameObject*>(i->second);
				if (go)
					m_game.m_monsterGrid.Remove(go);
				break;
			}
		}
		if (m_units.find(guid) != m_units.end())
		{
			m_game.Log(1, _T("Error:system is not clear in unit group, unit type:%x!!!"), i->second->GetTypeId());
			m_units.erase(guid);
			m_totems.erase(guid);
			//m_areaTriggers.erase(guid);
		}
		delete i->second;
		m_objects.erase(i);
	}
	m_cs.Unlock();
}

//packet thread call this
void CObjectManager::Add(WoWObject *object)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(object->GetGUID());
	if (i != m_objects.end())
	{
		m_game.Log(1, _T("object exits while add new one"));
		Remove(object->GetGUID());
	}
	m_objects[object->GetGUID()] = object;
	switch (object->GetTypeId())
	{
		case TYPEID_ITEM:
		case TYPEID_CONTAINER:
		{
			break;
		}
		case TYPEID_PLAYER:
		case TYPEID_ACTIVE_PLAYER:
			break;
		case TYPEID_UNIT: // checked after player; this one here should cover creatures only
		{
			m_units[object->GetGUID()] = (Unit *)object;
			break;
		}
		case TYPEID_AREATRIGGER:
			m_areaTriggers[object->GetGUID()] = (AreaTrigger *)object;
			break;
		case TYPEID_GAMEOBJECT:
		case TYPEID_CORPSE:
		case TYPEID_DYNAMICOBJECT:
			break;
	}
	m_cs.Unlock();
}

void CObjectManager::OnObjectDestroy(OpcodeServer cmd, ByteBuffer &packet)
{
    WoWGUID guid;
    uint8 dummy;


    Remove(guid);
}
void CObjectManager::OnObjectUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
    uint8 utype;
	uint16 map;
    //uint8 hasTransport;
    uint32 usize, ublocks, readblocks=0;
    WoWGUID uguid;
    packet >> ublocks >> map; // >> hasTransport;
	bool HasDestroyObjects = packet.ReadBit();
	packet.ResetBits();
	if (HasDestroyObjects)
	{
		uint16 destroy_count;
		uint32 totalCount;
		packet >> destroy_count >> totalCount;
		for (uint32 i = 0; i < destroy_count; i++)
		{
			WoWGUID guid = ReadPackedGuid(packet);
			Remove(guid);
		}
		for (uint32 i = destroy_count; i < totalCount; i++)
		{
			WoWGUID outOfRangeGuid = ReadPackedGuid(packet);
			Remove(outOfRangeGuid);
		}
	}
	packet >> usize;
    //logdev("UpdateObject: blocks = %u, hasTransport = %u", ublocks, hasTransport);
    while((packet.rpos() < packet.size())&& (readblocks < ublocks))
    {
        packet >> utype;
        switch(utype)
        {
            case UPDATETYPE_VALUES:
            {
                uguid = ReadPackedGuid(packet);
                ValuesUpdate(Find(uguid), uguid, packet);
				if (m_game.GetID() == uguid)
				{
					m_game.PrintGameResult(IGameTunnel::RESULT_MAXHEALTH, m_game.m_player.GetMaxHealth());
					m_game.PrintGameResult(IGameTunnel::RESULT_MAXMANA, m_game.m_player.GetMaxPower());
					m_game.PrintGameResult(IGameTunnel::RESULT_HEALTH, m_game.m_player.GetHealth());
					m_game.PrintGameResult(IGameTunnel::RESULT_MANA, m_game.m_player.GetPower());
				}
			}
            break;

            case UPDATETYPE_CREATE_OBJECT2: // will be sent when our very own character is created
            case UPDATETYPE_CREATE_OBJECT: // will be sent on any other object creation
            {
                uguid = ReadPackedGuid(packet);
                uint8 objtypeid;
                packet >> objtypeid;
                // dont create objects if already present in memory.
                // recreate every object except ourself!
				WoWObject *object = NULL;
                if(Find(uguid))
                {
					//not same as player hiself
					Remove(uguid);
                }
                // only if the obj didnt exist or was just deleted above, create it....
				uint16 typemask = 0;
                switch(objtypeid)
                {
                case TYPEID_OBJECT: // no data to read
                            //logerror("Recieved wrong UPDATETYPE_CREATE_OBJECT to create Object base type!");
					break;
				case TYPEID_ITEM:
					object = new Item();
					typemask = TYPEMASK_ITEM;
					break;
				case TYPEID_CONTAINER:
					object = new Bag();
					typemask = TYPEMASK_ITEM | TYPEMASK_CONTAINER;
					break;
				case TYPEID_UNIT:
					object = new Unit();
					typemask = TYPEMASK_UNIT;
					break;
				case TYPEID_PLAYER:
				case TYPEID_ACTIVE_PLAYER:
				{
					 //if(GetGuid() == uguid) // objmgr.Add() would cause quite some trouble if we added ourself again
					//  break;
					MovementInfo *mi = new MovementInfo(m_game, 0);
					object = new Player(mi);
					if (m_game.GetID() == uguid)
					{
						m_game.m_player.UpdatePlayer((Player *)object);
					}
					else
						GetPlayerName(uguid);
					typemask = TYPEMASK_UNIT | TYPEMASK_PLAYER;
					break;
				}
				case TYPEID_GAMEOBJECT:
					object = new GameObject();
					typemask = TYPEMASK_GAMEOBJECT;
					break;
				case TYPEID_CORPSE:
					object = new Corpse();
					typemask = TYPEMASK_CORPSE;
					break;
				case TYPEID_DYNAMICOBJECT:
					object = new DynamicObject();
					typemask = TYPEMASK_DYNAMICOBJECT;
					break;
				case TYPEID_AREATRIGGER:
					object = new AreaTrigger();
					typemask = TYPEMASK_AREATRIGGER;
					break;
				case TYPEID_SCENEOBJECT:
					object = new SceneObject();
					typemask = TYPEMASK_SCENEOBJECT;
					break;
				}
				if (object)
				{
					object->Create(uguid, (TypeID)objtypeid, typemask);
					Add(object);
				}
				//uint32 HeirFlags = packet.read<uint32>();//8.0.1 --- 8.1.0
                // ...regardless if it was freshly created or already present, update its values and stuff now...
				uint32 rps = packet.rpos();
				if (m_game.GetID() == uguid)
				{
					m_game.Log(1, _T("player creating!"));
					m_game.ResetData();
					MovementUpdate(object, objtypeid, uguid, m_game.m_player.m_movement.m_mi, packet);
					m_game.m_player.m_movement.m_mi.UpdatePitch(0.f, m_game.m_player.m_movement.m_mi.jump.xyspeed);
					if (m_game.m_player.m_movement.m_mi.jump.fallTime)
						m_game.Log(1, _T("falltime is not 0!"));
				}
				else
				{
					WorldPosition pos;
					WorldObject *wo = dynamic_cast<WorldObject *>(object);
					MovementInfo mi(m_game, wo ? (WorldPosition *)&wo->GetPosition() : &pos); // TODO: use a reference to a MovementInfo in Unit/Player class once implemented
					MovementUpdate(object, objtypeid, uguid, mi, packet);
					Unit *unit = dynamic_cast<Unit *>(object);
					if (unit)
					{
						unit->TransportGUID = mi.transport.guid;
						if (!unit->TransportGUID.IsEmpty())
						{
							//change to relative position, make GetRealPosition work fine
							unit->SetPosition(mi.transport.pos);
						}
					}
				}
				ValuesCreate(object, objtypeid, packet);
				Unit* unit = dynamic_cast<Unit*>(object);
				if (unit && objtypeid != TYPEID_PLAYER && objtypeid != TYPEID_ACTIVE_PLAYER)
				{
					m_cs.Lock();
					m_game.m_monsterGrid.OnUnitCreate(unit);
					m_cs.Unlock();
				}
				else
				{
					GameObject* go = dynamic_cast<GameObject*>(object);
					if (go)
					{
						m_cs.Lock();
						m_game.m_monsterGrid.Add(go);
						m_cs.Unlock();
					}

				}

                // ...and ask the server for eventually missing data.
				/*uint32 extra = 0;
				if (objtypeid == TYPEID_PLAYER || objtypeid == TYPEID_ACTIVE_PLAYER)
					extra = object->GetUInt32Value(PLAYER_FIELD_VIRTUAL_PLAYER_REALM);
                QueryObjectInfo(object, uguid, extra);*/
				if (m_game.GetID() == uguid)
				{
					m_game.m_world.OnInitialUpdate();
					m_game.PrintGameResult(IGameTunnel::RESULT_MAXHEALTH, m_game.m_player.GetMaxHealth());
					m_game.PrintGameResult(IGameTunnel::RESULT_MAXMANA, m_game.m_player.GetMaxPower());
					m_game.PrintGameResult(IGameTunnel::RESULT_HEALTH, m_game.m_player.GetHealth());
					m_game.PrintGameResult(IGameTunnel::RESULT_MANA, m_game.m_player.GetPower());
					
					m_game.m_monsterGrid.SetLevel((uint32*)&m_game.m_player.m_player->m_unitData.Level._value);
					m_game.m_monsterGrid.SetHealth((uint32*)&m_game.m_player.m_player->m_unitData.Health._value);
					m_game.m_monsterGrid.SetPosition(m_game.m_player.m_player->GetPositionPtr());
				}
				if (objtypeid == TYPEID_AREATRIGGER)
				{
					if (m_game.m_player.IsOnAvoidGroundEffect(uguid))
					{
						m_game.m_player.m_spellMgr.InterruptCurrentCasting();
					}
				}
				if (objtypeid == TYPEID_GAMEOBJECT)
				{
					if (m_game.m_action.m_type == CActionState::ActionType::_WAITING_GAMEOBJECT_RESPAWN && m_game.m_action.m_nMagic == uguid.GetEntry())
						m_game.m_action.Unlock(CActionState::ActionType::_WAITING_GAMEOBJECT_RESPAWN);
				}
				else if (objtypeid == TYPEID_UNIT)
				{
					if (m_game.m_action.m_type == CActionState::ActionType::_WAITING_UNIT_RESPAWN && m_game.m_action.m_nMagic == uguid.GetEntry())
						m_game.m_action.Unlock(CActionState::ActionType::_WAITING_UNIT_RESPAWN);
				}

			}
            break;

            case UPDATETYPE_OUT_OF_RANGE_OBJECTS:
            {
                packet >> usize;
                for(uint16 i = 0;i < usize; i++)
                {
                    uguid = ReadPackedGuid(packet); // not 100% sure if this is correct

                    Remove(uguid);
                }
            }
            break;

			case UPDATETYPE_MOVEMENT:
			{
				packet >> uguid; // the guid is NOT packed here!
				uint8 tyid;
				WoWObject* obj = Find(uguid); // here we update also depleted objects, its just safer
				if (obj)
				{
					tyid = obj->GetTypeId();
					if (m_game.GetID() == uguid)
						MovementUpdate(obj, tyid, uguid, m_game.m_player.m_movement.m_mi, packet);
					else
					{
						Unit* unit = dynamic_cast<Unit*>(obj);
						if (unit)
						{
							WorldPosition from = unit->GetPosition();
							MovementInfo mi(m_game, (WorldPosition*)&unit->GetPosition()); // TODO: use a reference to a MovementInfo in Unit/Player class once implemented
							MovementUpdate(unit, tyid, uguid, mi, packet);
							if (unit && tyid != TYPEID_PLAYER && tyid != TYPEID_ACTIVE_PLAYER)
							{
								m_cs.Lock();
								m_game.m_monsterGrid.Update(unit, from, unit->GetPosition());
								m_cs.Unlock();
							}
						}
						else
						{
							WorldPosition pos;
							MovementInfo mi(m_game, &pos); // TODO: use a reference to a MovementInfo in Unit/Player class once implemented
							MovementUpdate(obj, tyid, uguid, mi, packet);
						}
						//this is not handle correctly
					}
				}
			}
			break;

            default:
			{
				m_game.Log(2, _T("Object Packet warning: not all data read correctly!"));
                return;
			}
        } // switch
	readblocks++;
    } // while

	if (m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE && m_game.m_action.IsPending())
		m_game.m_world.OnTaxiPendigUpdated();

}

void CObjectManager::MovementUpdate(WoWObject *obj, uint8 objtypeid, const WoWGUID &uguid, MovementInfo &mi, ByteBuffer& packet)
{
    uint16 flags = 0;
    // uint64 fullguid; // see below
    float speedWalk, speedRun, speedSwimBack, speedSwim, speedWalkBack, speedTurn, speedFly, speedFlyBack, speedPitchRate;
    uint32 unk32,UnkSpline_21BitsCounter,Unk22BitsCounter,Unk19BitsCounter;
    uint64 guid = 0,target_guid = 0;
	uint32 movementCount = 0, pathCount = 0;
	uint8 splineType;

    Unit *u = NULL;
    if(obj && obj->IsUnit())
        u = (Unit*)obj; // only use for Unit:: functions!!

	bool NoBirthAnim = packet.ReadBit();
	bool EnablePortals = packet.ReadBit();
	bool PlayHoverAnim = packet.ReadBit();

    bool hasMovementUpdate = packet.ReadBit();
    bool hasMovementTransport = packet.ReadBit();
    bool hasStationaryPosition = packet.ReadBit();
    bool hasCombatVictim = packet.ReadBit();
    bool hasServerTime = packet.ReadBit();
    bool hasVehicleCreate = packet.ReadBit();
    bool hasAnimKitCreate = packet.ReadBit();
    bool hasRotation = packet.ReadBit();
    bool hasAreaTrigger = packet.ReadBit();
    bool hasGameObject = packet.ReadBit();
	bool hasSmoothPhasing = packet.ReadBit();

    bool ThisIsYou = packet.ReadBit();

    bool sceneObjCreate = packet.ReadBit();
	bool playerCreateData = packet.ReadBit();
    bool hasConversation = packet.ReadBit();
	packet.ResetBits();

	//TRACE("hasMovementUpdate:%d, hasMovementTransport:%d, hasStationaryPosition:%d, hasCombatVictim:%d, hasServerTime:%d, hasVehicleCreate:%d, hasAnimKitCreate:%d, hasRotation:%d, hasAreaTrigger:%d, hasGameObject:%d\n",
	//	hasMovementUpdate, hasMovementTransport, hasStationaryPosition, hasCombatVictim, hasServerTime, hasVehicleCreate, hasAnimKitCreate, hasRotation, hasAreaTrigger, hasGameObject);
	//TRACE("sceneObjCreate:%d, scenePendingInstances:%d\n", sceneObjCreate, scenePendingInstances);

    if (hasMovementUpdate) // 392
    {
		ASSERT(u);
		ASSERT(mi.pos->x == 0.f && mi.pos->y == 0.f && mi.pos->z == 0.f);
		mi.ReadMovementInfo(SMSG_UPDATE_OBJECT, packet);
		packet >> speedWalk >> speedRun >> speedWalkBack >> speedSwim >> speedSwimBack >> speedFly >> speedFlyBack >> speedTurn >> speedPitchRate;
		//TRACE("speed turn:%f, ptich:%f\n", speedTurn, speedPitchRate);
        if(u)
        {
			u->SetPosition(mi.pos->x, mi.pos->y, mi.pos->z, mi.pos->o);
            u->SetSpeed(MOVE_WALK, speedWalk);
            u->SetSpeed(MOVE_RUN, speedRun);
            u->SetSpeed(MOVE_SWIM_BACK, speedSwimBack);
            u->SetSpeed(MOVE_SWIM, speedSwim);
            u->SetSpeed(MOVE_RUN_BACK, speedWalkBack);
            u->SetSpeed(MOVE_TURN_RATE, speedTurn);
            u->SetSpeed(MOVE_FLIGHT, speedFly);
            u->SetSpeed(MOVE_FLIGHT_BACK, speedFlyBack);
            u->SetSpeed(MOVE_PITCH_RATE, speedPitchRate);
        }

        uint32 movementForceCount;
		float MovementForcesModMagnitude;
		packet >> movementForceCount >> MovementForcesModMagnitude;
		{//10 added
			float AdvFlyingAirFriction, AdvFlyingMaxVel, AdvFlyingLiftCoefficient, AdvFlyingDoubleJumpVelMod, AdvFlyingGlideStartMinHeight, AdvFlyingAddImpulseMaxSpeed, AdvFlyingMinBankingRate, AdvFlyingMaxBankingRate;
			float AdvFlyingMinPitchingRateDown, AdvFlyingMaxPitchingRateDown, AdvFlyingMinPitchingRateUp, AdvFlyingMaxPitchingRateUp, AdvFlyingMinTurnVelocityThreshold, AdvFlyingMaxTurnVelocityThreshold, AdvFlyingSurfaceFriction, AdvFlyingOverMaxDeceleration;
			float AdvFlyingLaunchSpeedCoefficient;
			packet >> AdvFlyingAirFriction >> AdvFlyingMaxVel >> AdvFlyingLiftCoefficient >> AdvFlyingDoubleJumpVelMod >> AdvFlyingGlideStartMinHeight >> AdvFlyingAddImpulseMaxSpeed >> AdvFlyingMinBankingRate >> AdvFlyingMaxBankingRate;
			packet >> AdvFlyingMinPitchingRateDown >> AdvFlyingMaxPitchingRateDown >> AdvFlyingMinPitchingRateUp >> AdvFlyingMaxPitchingRateUp >> AdvFlyingMinTurnVelocityThreshold >> AdvFlyingMaxTurnVelocityThreshold >> AdvFlyingSurfaceFriction >> AdvFlyingOverMaxDeceleration;
			packet >> AdvFlyingLaunchSpeedCoefficient;
		}

		bool HasSplineData = packet.ReadBit();
		packet.ResetBits();

        for (uint32 i = 0; i < movementForceCount; ++i)
        {
			WoWGUID guid;
			float x, y, z, Magnitude;
			float transport_x, transport_y, transport_z;
			uint32 TransportID, Unused910;
			uint8 type;
            guid = ReadPackedGuid(packet);
			packet >> x >> y >> z;
			//if (ClientVersion.AddedInVersion(ClientVersionBuild.V6_1_2_19802)) // correct?
			packet >> transport_x >> transport_y >> transport_z;
			packet >> TransportID >> Magnitude >> Unused910;
			type = packet.ReadBits(2);
			packet.ResetBits();
		}

        if (HasSplineData) //
        {
			uint32 duration,time,start_time, full_time, SpecialTime, Mode, facing, pointsCount;
			float x,y,z,vertical_acceleration,modifyDuration, maxModifyDuration;
			float FaceSpot_x, FaceSpot_y, FaceSpot_z;
			PathNode::Node end;
			packet >> mi.splineId >> end.x >> end.y >> end.z;//Destination
			u->path.from.x = mi.pos->x;
			u->path.from.y = mi.pos->y;
			u->path.from.z = mi.pos->z;
			u->path.start = GetWoWTickCount();

			bool MovementSplineMove = packet.ReadBit();
			packet.ResetBits();
            if (MovementSplineMove)//
            {
				packet >> u->path.splineFlags >> u->path.time >> duration >> modifyDuration >> maxModifyDuration;

				facing = packet.ReadBits(2);
				bool hasSpecialTime = packet.ReadBit();
				pointsCount = packet.ReadBits(16);
				//Mode = packet.ReadBits(2);
				bool hasSplineFilterKey = packet.ReadBit();
				bool hasSpellEffectExtraData = packet.ReadBit();
				bool hasJumpExtraData = packet.ReadBit();
				 
				bool hasAnimationTierTransition = packet.ReadBit();
				bool hasUnknown901 = packet.ReadBit();
				packet.ResetBits();
				
				if (hasSplineFilterKey)
				{
					uint32 filterKeysCount;
					packet >> filterKeysCount;
					for (uint32 i = 0; i < filterKeysCount; ++i)
					{
						float in, out;
						packet >> in >> out;
					}
					//TRACE("filterKeysCount:%d\n", filterKeysCount);

					uint32 FilterFlags = packet.ReadBits(2);
					packet.ResetBits();
				}

				u->path.start -= duration;
				u->FaceDirection = 0.f;
				u->FacingGUID.Clear();
				const WorldPosition &_wpos = u->GetPosition();
				if (facing == 1) // FaceSpot
				{
					packet >> FaceSpot_x >> FaceSpot_y >> FaceSpot_z;
					u->FaceDirection = CMovement::CalculateOrientation(_wpos.x, _wpos.y, FaceSpot_x, FaceSpot_y, false);
					u->SetOrient(u->FaceDirection);
				}
				else if (facing == 2) // FaceGUID
				{
					u->FacingGUID = ReadPackedGuid(packet);
				}
				else if (facing == 3) // FaceDirection
				{
					packet >> u->FaceDirection;
					u->SetOrient(u->FaceDirection);
				}
				if (hasSpecialTime)
					packet >> SpecialTime;
                for (uint32 i = 0; i < pointsCount; ++i)
				{
					PathNode::Node node;
					packet >> node.x >> node.y >> node.z;
					u->path.nodes.push_back(node);
					//TRACE("x:%f, y:%f, z:%f\n", x1, y1, z1);
				}
				if (hasSpellEffectExtraData)
				{
					WoWGUID TargetGUID;
					uint32 SpellVisualID, ProgressCurveID, ParabolicCurveID;
					float JumpGravity;
					packet >> TargetGUID >> SpellVisualID >> ProgressCurveID >> ParabolicCurveID;
					packet >> JumpGravity;
				}

				if (hasJumpExtraData)
					packet >> vertical_acceleration >> start_time >> duration;
				if (hasAnimationTierTransition)
				{
					uint32 TierTransitionID, StartTime, EndTime;
					uint8 AnimTier;
					packet >> TierTransitionID >> StartTime >> EndTime >> AnimTier;
				}

				if (hasUnknown901)
				{
					for (uint32 i = 0; i < 16; ++i)
					{
						uint32 Unknown1, Unknown2, Unknown3, Unknown4;
						packet >> Unknown1 >> Unknown2 >> Unknown3 >> Unknown4;
					}
				}


				//TRACE("MODE:%d, hasJumpGravity:%d, hasSpecialTime:%d, pointsCount:%d\n", Mode, hasJumpGravity, hasSpecialTime, pointsCount);
            }
			u->path.nodes.push_back(end);
        }
    }
	uint32 pauseTimesCount = packet.read<uint32>();
	if (hasStationaryPosition)
	{
		packet >> *mi.pos;//
		if (objtypeid == TYPEID_GAMEOBJECT || objtypeid == TYPEID_CORPSE || objtypeid == TYPEID_DYNAMICOBJECT || objtypeid == TYPEID_AREATRIGGER)
			((WorldObject*)obj)->SetPosition(mi.pos->x, mi.pos->y, mi.pos->z, mi.pos->o);
	}

	if (hasCombatVictim)
	{
		WoWGUID CombatVictim = ReadPackedGuid(packet);
	}

	if (hasServerTime)
	{
		packet >> mi.time;
		if (obj && obj->IsGameObject())
		{
			((GameObject*)obj)->m_serverTime = mi.time;
			((GameObject*)obj)->m_createTime = GetWoWTickCount();
		}
	}
	if (hasVehicleCreate)
	{
		uint32 RecID;
		float InitialRawFacing;
		packet >> RecID >> InitialRawFacing;
	}

	if (hasAnimKitCreate)
	{
		uint16 AiID, MovementID, MeleeID;
		packet >> AiID >> MovementID >> MeleeID;
	}

	if (hasRotation) // 552
	{
		uint64 rotation;;
		packet >> rotation;
		if (obj && obj->IsGameObject())
		{
			((GameObject*)obj)->m_rotation = rotation; 
		}
	}

	for (uint32 i = 0; i < pauseTimesCount; ++i)
	{
		uint32 PauseTimes;
		packet >> PauseTimes;
	}

    if (hasMovementTransport) // 456
    {
			mi.transport.guid = ReadPackedGuid(packet);
			packet >> mi.transport.pos >> mi.transport.seat;
			packet >> mi.transport.time;

            bool hasPrevMoveTime = packet.ReadBit();
            bool hasVehicleRecID = packet.ReadBit();
            packet.ResetBits();

			if (hasPrevMoveTime)
				packet >> mi.transport.prevTime;//PrevMoveTime

            if (hasVehicleRecID)
				packet >> mi.transport.vehicleId;//VehicleRecID
    }


	if (hasAreaTrigger)
	{
		// CliAreaTrigger
		uint32 ElapsedMs;
		float RollPitchYaw1_x, RollPitchYaw1_y, RollPitchYaw1_z;
		packet >> ElapsedMs >> RollPitchYaw1_x >> RollPitchYaw1_y >> RollPitchYaw1_z;
		packet.ResetBits();

		bool HasAbsoluteOrientation = packet.ReadBit();
		bool HasDynamicShape = packet.ReadBit();
		bool HasAttached = packet.ReadBit();
		bool HasFaceMovementDir = packet.ReadBit();
		bool HasFollowsTerrain = packet.ReadBit();
		bool HasUnkn = packet.ReadBit();
#ifdef CTM
		bool Unk1025 = packet.ReadBit();
#else
		bool Unk1025 = false;// packet.ReadBit();
#endif

		bool hasTargetRollPitchYaw = packet.ReadBit();

		bool hasScaleCurveID = packet.ReadBit();
		bool hasMorphCurveID = packet.ReadBit();
		bool hasFacingCurveID = packet.ReadBit();
		bool hasMoveCurveID = packet.ReadBit();

#ifdef CTM
		bool HasPositionalSoundKitID = packet.ReadBit();
#else
		bool HasPositionalSoundKitID = false;// packet.ReadBit();
#endif
		bool HasAnimID = packet.ReadBit();
		bool HasAnimKitID = packet.ReadBit();
		bool unkbit50 = packet.ReadBit();
		bool hasAnimProgress = packet.ReadBit();

		bool hasAreaTriggerSphere = packet.ReadBit();
		bool hasAreaTriggerBox = packet.ReadBit();
		bool hasAreaTriggerPolygon = packet.ReadBit();
		bool hasAreaTriggerCylinder = packet.ReadBit();

		//9.2
		bool HasAreaTriggerDisk = packet.ReadBit();
		//10.0
		bool HasAreaTriggerBoundedPlane = packet.ReadBit();

		bool hasAreaTriggerSpline = packet.ReadBit();
		bool HasAreaTriggerOrbit = packet.ReadBit();
		bool HasAreaTriggerMovementScript = packet.ReadBit();

		if (unkbit50)
			packet.ReadBit();

		packet.ResetBits();

		if (hasAreaTriggerSpline)
		{
			uint32 TimeToTarget, ElapsedTimeForMovement, VerticesCount;
			packet >> TimeToTarget >> ElapsedTimeForMovement;
			VerticesCount = packet.ReadBits(16);
			packet.ResetBits();
			for (uint32 i = 0; i < VerticesCount; ++i)
			{
				float x, y, z;
				packet >> x >> y >> z;
			}
		}

		if (hasTargetRollPitchYaw)
		{
			float x, y, z;
			packet >> x >> y >> z;//TargetRollPitchYaw
		}
		if (hasScaleCurveID)
		{
			uint32 ScaleCurveID;
			packet >> ScaleCurveID;
		}

		if (hasMorphCurveID)//
		{
			uint32 MorphCurveID;
			packet >> MorphCurveID;
		}

		if (hasFacingCurveID)
		{
			uint32 FacingCurveID;
			packet >> FacingCurveID;
		}

		if (hasMoveCurveID)
		{
			uint32 MoveCurveID;
			packet >> MoveCurveID;
		}
		if (HasPositionalSoundKitID)
		{
			uint32 PositionalSoundKitID;
			packet >> PositionalSoundKitID;
		}
		if (HasAnimID)
		{
			uint32 AnimId;
			packet >> AnimId;
		}
		if (HasAnimKitID)
		{
			uint32 AnimKitId;
			packet >> AnimKitId;
		}
		if (hasAnimProgress)
		{
			uint32 AnimProgress;
			packet >> AnimProgress;
		}

        if (hasAreaTriggerSphere)
        {
			float Radius, RadiusTarget;
			packet >> Radius >> RadiusTarget;
			if (obj->GetTypeId() == TYPEID_AREATRIGGER)
				((AreaTrigger *)obj)->_radius = Radius;
        }

        if (hasAreaTriggerBox)
        {
			float x, y, z;
			packet >> x >> y >> z;//Extents
			packet >> x >> y >> z;//ExtentsTarget
        }

        if (hasAreaTriggerPolygon)
        {
			uint32 VerticesCount, VerticesTargetCount;
			float Height, HeightTarget;
			packet >> VerticesCount >> VerticesTargetCount >> Height >> HeightTarget;

            for (uint32 i = 0; i < VerticesCount; ++i)
			{
				float x, y;
				packet >> x >> y;
			}

            for (uint32 i = 0; i < VerticesTargetCount; ++i)
			{
				float x, y;
				packet >> x >> y;
			}
		}

        if (hasAreaTriggerCylinder)
        {
			float Radius, RadiusTarget, Height, HeightTarget, LocationZOffset, LocationZOffsetTarget;
			packet >> Radius >> RadiusTarget >> Height >> HeightTarget >> LocationZOffset >> LocationZOffsetTarget;
        }
		if (HasAreaTriggerDisk)
		{
			float InnerRadius, InnerRadiusTarget, OuterRadius, OuterRadiusTarget, Height, HeightTarget, LocationZOffset, LocationZOffsetTarget;
			packet >> InnerRadius >> InnerRadiusTarget >> OuterRadius >> OuterRadiusTarget >> Height >> HeightTarget >> LocationZOffset >> LocationZOffsetTarget;
		}
		if (HasAreaTriggerBoundedPlane)
		{
			float Extentsx, Extentsy, extentsTargetX, extentsTargetY;
			packet >> Extentsx >> Extentsy >> extentsTargetX >> extentsTargetY;
		}
		if (HasAreaTriggerMovementScript)
		{
			uint32 SpellScriptID;
			float x, y, z;
			packet >> SpellScriptID >> x >> y >> z;
		}
		if (HasAreaTriggerOrbit)
		{
			bool hasPathTarget = packet.ReadBit();
			bool hasCenter = packet.ReadBit();
			bool CounterClockwise = packet.ReadBit();
			bool CanLoop = packet.ReadBit();

			uint32 TimeToTarget = packet.read<uint32>();
			uint32 ElapsedTimeForMovement = packet.read<uint32>();
			uint32 StartDelay = packet.read<uint32>();
			float Radius = packet.read<float>();
			float BlendFromRadius = packet.read<float>();
			float InitialAngel = packet.read<float>();
			float ZOffset = packet.read<float>();

			if (hasPathTarget)
			{
				WoWGUID PathTarget;
				packet >> PathTarget;
			}

			if (hasCenter)
			{
				float x, y, z;
				packet >> x >> y >> z;
			}
		}
    }

    if (hasGameObject)
    {
		uint32 WorldEffectID, Int1;
		packet >> WorldEffectID;

        if (packet.ReadBit())
			packet >> Int1;
		packet.ResetBits();
    }

	if (hasSmoothPhasing)
	{
		bool ReplaceActive = packet.ReadBit();
		//wotlk
		bool StopAnimKits = packet.ReadBit();
		bool replaceObject = packet.ReadBit();
		packet.ResetBits();
		if (replaceObject)
		{
			WoWGUID ReplaceObject;
			packet >> ReplaceObject;
		}
	}

    if (sceneObjCreate) // 1184
    {
        bool hasSceneLocalScriptData = packet.ReadBit();
        bool petBattleFullUpdate = packet.ReadBit();
        packet.ResetBits();

        if (hasSceneLocalScriptData)
        {
            uint32 dataLength = packet.ReadBits(7);
            packet.ResetBits();
			string Data;
            packet.read_string(Data, dataLength);
        }

        if (petBattleFullUpdate)
        {
            for (uint32 i = 0; i < 2; ++i)
            {
				WoWGUID CharacterID = ReadPackedGuid(packet);
				uint32 TrapAbilityID, TrapStatus;
				packet >> TrapAbilityID >> TrapStatus;
				uint16 RoundTimeSecs;
				packet >> RoundTimeSecs;
				uint8 FrontPet, InputFlags;
				packet >> FrontPet >> InputFlags;

				uint32 petBattlePetUpdateCount = packet.ReadBits(2);
                packet.ResetBits();
                for (uint32 j = 0; j < petBattlePetUpdateCount; ++j)
                {
					WoWGUID BattlePetGUID = ReadPackedGuid(packet);
					uint32 SpeciesID, DisplayID, CollarID;
					uint16 Level, Xp;
					packet >> SpeciesID >> DisplayID >> CollarID >> Level >> Xp;
					uint32 CurHealth, MaxHealth, Power, Speed, NpcTeamMemberID;
					uint16 BreedQuality, StatusFlags;
					uint8 Slot;
					uint32 PetBattleActiveAbility, PetBattleActiveAura, PetBattleActiveState;
					packet >> CurHealth >> MaxHealth >> Power >> Speed >> NpcTeamMemberID >> BreedQuality >> StatusFlags >> Slot;
					packet >> PetBattleActiveAbility >> PetBattleActiveAura >> PetBattleActiveState;
                    for (uint32 k = 0; k < PetBattleActiveAbility; ++k)
                    {
						uint32 AbilityID;
						uint16 CooldownRemaining, LockdownRemaining;
						uint8 AbilityIndex, Pboid;
						packet >> AbilityID >> CooldownRemaining >> LockdownRemaining;
						packet >> AbilityIndex >> Pboid;
                    }

                    for (uint32 k = 0; k < PetBattleActiveAura; ++k)
                    {
						uint32 AbilityID, InstanceID, RoundsRemaining, CurrentRound;
						uint8 CasterPBOID;
						packet >> AbilityID >> InstanceID >> RoundsRemaining >> CurrentRound >> CasterPBOID;
                    }

                    for (uint32 k = 0; k < PetBattleActiveState; ++k)
                    {
						uint32 StateID, StateValue;
						packet >> StateID >> StateValue;
                    }

                    uint32 bits57 = packet.ReadBits(7);
                    packet.ResetBits();
                    string CustomName;
					packet.read_string(CustomName, bits57);
                }
            }

            for (uint32 i = 0; i < 3; ++i)
            {
				uint32 petBattleActiveAura, petBattleActiveState;
				packet >> petBattleActiveAura >> petBattleActiveState;

                for (uint32 j = 0; j < petBattleActiveAura; ++j)
                {
					uint32 AbilityID, InstanceID, RoundsRemaining, CurrentRound;
					uint8 CasterPBOID;
					packet >> AbilityID >> InstanceID >> RoundsRemaining >> CurrentRound >> CasterPBOID;
                }

                for (uint32 j = 0; j < petBattleActiveState; ++j)
                {
					uint32 StateID, StateValue;
					packet >> StateID >> StateValue;
                }
            }

			uint16 WaitingForFrontPetsMaxSecs, PvpMaxRoundTime;
			packet >> WaitingForFrontPetsMaxSecs >> PvpMaxRoundTime;
			uint32 CurRound, NpcCreatureID, NpcDisplayID;
			packet >> CurRound >> NpcCreatureID >> NpcDisplayID;
			uint8 CurPetBattleState, ForfeitPenalty;
			packet >> CurPetBattleState >> ForfeitPenalty;

            WoWGUID InitialWildPetGUID = ReadPackedGuid(packet);

            bool IsPVP = packet.ReadBit();
            bool CanAwardXP= packet.ReadBit();
			packet.ResetBits();
        }
    }
	if (playerCreateData)
	{
		bool hasSceneInstanceIDs = packet.ReadBit();
		bool hasRuneState = packet.ReadBit();
		bool hasActionButtons = packet.ReadBit();
		packet.ResetBits();

		if (hasSceneInstanceIDs)
		{
			uint32 sceneInstanceIDs = packet.read<uint32>();
			for (uint32 i = 0; i < sceneInstanceIDs; ++i)
				uint32 SceneInstanceIDs = packet.read<uint32>();
		}

		if (hasRuneState)
		{
			uint8 RechargingRuneMask = packet.read<uint8>();
			uint8 UsableRuneMask = packet.read<uint8>();
			uint32 runeCount = packet.read<uint32>();
			for (uint32 i = 0; i < runeCount; ++i)
				uint8 RuneCooldown = packet.read<uint8>();
		}
		if (hasActionButtons)
		{
			for (int i = 0; i < 132 + 48; i++)
				packet.read<int32>();
		}
	}
	if (hasConversation)
	{
		if (packet.ReadBit())
		{
			uint32 TextureKitID = packet.read<uint32>();
		}
		packet.ResetBits();
	}
}

class CStatUpdate : public IStatUpdate
{
public:
	CStatUpdate(CGame& g, WoWObject *obj, bool me) : IStatUpdate(obj, me), m_game(g) {}
	CGame& m_game;
	virtual void OnObjectDynamicFlags(uint32 oldvalue, uint32 value)
	{
		if (value & UNIT_DYNFLAG_LOOTABLE && obj->GetGUID() == m_game.m_action.m_nMagicGuid)
		{
			m_game.Log(5, _T("monster lootable"));
			m_game.m_action.Unlock(CActionState::_WAIT_LOOTABLE);
		}
	}
	virtual void OnUnitLevel(uint32 oldvalue, uint32 value)
	{
		if (me)
			m_game.PrintGameResult(IGameTunnel::RESULT_LEVEL, value);
	}
	virtual void OnUnitHealth(uint32 oldvalue, uint32 value)
	{
		if (me)
		{
			if (value == 0)
				m_game.OnDeathStateUpdate(value);
			else if (value == 1)
			{
				m_game.Log(3, _T("Health==1, ActionType is %x"), m_game.m_action.m_type);
				if (m_game.m_action.m_type == CActionState::_RELEASESPIRIT)
					//CorpseInfo &corpse = m_game.m_player.m_corpseMgr.m_corpse;
					//if (corpse.corpseMap == corpse.ghostMap && corpse.corpseMap != -1)//let the PickCorpse function go correctly
					//{
						//m_game.m_action.m_type = CActionState::_CORPSEQUERY;
						//ByteBuffer pp;
						//m_game.SendPacket(CMSG_CORPSE_QUERY, pp);
					m_game.OnDeathStateUpdate(value);
				//}
			}
			else if (m_game.m_action.m_type >= CActionState::_CORPSE && m_game.m_action.m_type < CActionState::_CORPSE_END && value > 1)//if 1 we got ghost state
			{
				m_game.Log(3, _T("ActionType is %x"), m_game.m_action.m_type);
				m_game.OnDeathStateUpdate(value);
			}
			m_game.PrintGameResult(IGameTunnel::RESULT_HEALTH, value);
		}
		else
		{
			if (value == 0)
			{
				m_game.m_object.m_monsterDiedCount++;
				if (me)
				{
					m_game.Log(3, _T("Monster %x%x dead!"), obj->GetGUID());
					m_game.m_action.Unlock(CActionState::_ATTACK);
				}
			}
			Unit* unit = dynamic_cast<Unit*>(obj);
			if (unit && !unit->IsPlayer())
			{
				m_game.m_cs.Lock();
				m_game.m_monsterGrid.OnHealthUpdate(unit, value);
				m_game.m_cs.Unlock();
			}
		}
	}
	virtual void OnUnitPower(uint32 oldvalue, uint32 value, uint32 index)
	{
		if (me)
		{
			Powers type = m_game.m_player.m_player->GetPowerType();
			uint32 i = DBStore::g_instance.m_PowersByClass[m_game.m_player.GetClass()][type];
			if (i != MAX_POWERS)
			{
				assert(i < 6);
				if (i == index)
				{
					m_game.m_player.m_lastPowerUpdateTick[i] = GetWoWTickCount();
				}
			}
		}
	}
	virtual void OnUnitFlags(uint32 oldvalue, uint32 value)
	{
		if (me)
		{
			if (value & UNIT_FLAG_TAXI_FLIGHT)
			{
				if (m_game.m_player.m_movement.m_allowmove != 1)
					m_game.m_action.Reset128(CActionState::_TAXI_ACTIVATE, m_game.m_action.m_nMagicGuid);
			}
			m_game.Log(5, _T("combat: %d"), (value & UNIT_FLAG_IN_COMBAT) != 0);
			if ((value & UNIT_FLAG_IN_COMBAT) != 0)
				m_game.m_questMgr.OnEnterCombat();
			if ((value & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)) && !(oldvalue & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)))
				m_game.m_action.Unlock(CActionState::_RUN, SMSG_HIGHEST_THREAT_UPDATE);
		}
		else
		{
			if (!(oldvalue & UNIT_FLAG_FLEEING) && (value & UNIT_FLAG_FLEEING))
				m_game.Log(5, _T("monster Fleeing"), (value & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)) != 0);
			bool newcombat = (value & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT));
			bool oldcombat = (oldvalue & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT));
			if (newcombat != oldcombat)
			{
				Unit* unit = dynamic_cast<Unit*>(obj);
				if (unit && !unit->IsPlayer())
				{
					m_game.Log(5, _T("monster combat changed: %d"), (value & (UNIT_FLAG_IN_COMBAT | UNIT_FLAG_PET_IN_COMBAT)) != 0);
					m_game.m_cs.Lock();
					m_game.m_monsterGrid.OnCombatChanged(unit, value);
					m_game.m_cs.Unlock();
				}
			}
		}
	}
	virtual void OnUnitDisplayId(uint32 oldvalue, uint32 value)
	{
		if (me)
		{
			Unit* unit = dynamic_cast<Unit*>(obj);
			m_game.m_player.SetCollisionHeight(unit->GetCollisionHeight());
		}
	}
	virtual void OnUnitAreaId(uint32 oldvalue, uint32 newvalue)
	{
		if (me)
		{
			m_game.Log(2, _T("Area Changed!!!"));
			//m_game.m_world.OnAreaChanged();SMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT
		}
	}
	virtual void OnUnitSheatheState(uint8 oldvalue, uint8 newvalue)
	{
		if (!me)
			m_game.Log(2, _T("monster sheathe state Changed old:%d new:%d"), oldvalue, newvalue);
	}
	virtual void OnUnitTarget(const WoWGUID& oldvalue, const WoWGUID& newvalue)
	{
		if (!me && oldvalue != newvalue)
			m_game.Log(2, _T("monster target Changed: %I64x %I64x"), newvalue._high, newvalue._low);
	}

	virtual void OnFactionTemplate(uint32 oldvalue, uint32 newvalue)
	{
		m_game.Log(2, _T("FactionTemplate old:%d   new:%d"), oldvalue, newvalue);
	}

	virtual void OnPlayerQuestLogId(uint32 oldvalue, uint32 value, uint32 i)
	{
		if (me)
		{

			/* will updated by UpdateFields::QuestCompleted bit set (OnActivePlayerQuestCompleted), because that function called after this
			if (value == 0)//quest removed
			{
				//sever not tell us to clear the left datas
				//for (int j = i + 1; j < i + MAX_QUEST_OFFSET; j ++)
				//	obj->SetUInt32Value(j, 0);
				if (m_game.m_questMgr.nextQuests.find(oldvalue) == m_game.m_questMgr.nextQuests.end() //if has next quest, will accept that quest and unlock
					&&  m_game.m_action.m_type == CActionState::_QUEST_SESSION)
				{
					//if (value)// new quest or remove quest
					m_game.m_action.Unlock(CActionState::_QUEST_SESSION, value);
				}
			}
			else*/
			if (value == 0 && oldvalue == m_game.m_action.m_nMagic)
			{
				m_game.m_action.Unlock(CActionState::_QUEST_REMOVE, value);
			}
			else
			{
				if (m_game.m_action.m_type == CActionState::_QUEST_ACCEPT && value == m_game.m_action.m_nMagic)
					m_game.m_questMgr.OnQuestAccepted(value);
			}

		}
	}
	virtual void OnPlayerQuestLogCount(uint32 oldvalue, uint32 value, uint32 index, uint32 objective)
	{
		if (me)
		{
			Player* player = obj->ToPlayer();
			ASSERT(player);
			uint32 questid = player->m_playerData.QuestLog[index].QuestID;
			if (oldvalue != value)
				m_game.m_questMgr.OnQuestUpdate(questid, objective, value);
		}
	}

	virtual void OnActivePlayerSkillLineId(uint32 oldvalue, uint32 value, uint32 index)
	{
		if (value)
			m_game.m_profession.Load(index);
		if (m_game.m_action.m_type == CActionState::_TRAINER_PROFESSION && value)
			m_game.m_action.Unlock(CActionState::_TRAINER_PROFESSION);
	}
	virtual void OnActivePlayerQuestCompleted(uint32 oldvalue, uint64 value, uint32 index)
	{
		if (me)
		{
			if (m_game.m_action.m_type == CActionState::_QUEST_SESSION)
			{
				if ((m_game.m_action.m_nMagic >> 6) == index && (((uint64)1 << (m_game.m_action.m_nMagic & 0x03F)) & value))
					m_game.m_questMgr.OnQuestTurnedIn(m_game.m_action.m_nMagic);

			}
		}
	}
	virtual void OnActivePlayerInvSlot(uint32 oldvalue, uint32 value, uint32 index)
	{
		if (me)
		{
			if (m_game.m_action.m_type == CActionState::_DESTROYITEM && value == 0)
			{
				if (index == m_game.m_action.m_nMagic)
					m_game.m_action.Unlock(CActionState::_DESTROYITEM);
			}
			else if (m_game.m_action.m_type == CActionState::_SWAPITEM && index == m_game.m_action.m_nMagic && obj->GetGUID() == m_game.m_action.m_nMagicGuid)
				m_game.m_action.Unlock(CActionState::_SWAPITEM);
		}
	}
	virtual void OnActivePlayerCoinage(uint32 oldvalue, uint32 value)
	{
		if (m_game.m_action.m_type == CActionState::_REPAIR)
		{
			m_game.Log(5, _T("Repair succeeded!"));
			m_game.m_action.Unlock(CActionState::_REPAIR);
		}
		else if (m_game.m_action.m_type == CActionState::_LOOT_MONEY)
			m_game.m_action.Unlock(CActionState::_LOOT_MONEY);
		Player* player = obj->ToPlayer();
		ASSERT(player);
		m_game.PrintGameResult(IGameTunnel::RESULT_COINAGE, player->m_activePlayerData.Coinage);
	}
	virtual void OnContainerSlots(uint32 oldvalue, uint32 value, uint32 index)
	{
		if (m_game.m_action.m_type == CActionState::_DESTROYITEM && value == 0)
		{
			if (index == m_game.m_action.m_nMagic)
				m_game.m_action.Unlock(CActionState::_DESTROYITEM);
		}
		else if (m_game.m_action.m_type == CActionState::_SWAPITEM && index == m_game.m_action.m_nMagic && obj->GetGUID() == m_game.m_action.m_nMagicGuid)
			m_game.m_action.Unlock(CActionState::_SWAPITEM);
	}
};

void CObjectManager::ValuesUpdate(WoWObject* obj, const WoWGUID& uguid, ByteBuffer& packet)
{
	CStatUpdate stateUpdate(m_game, obj, uguid == m_game.m_player.m_id);
	uint32 updatefieldSize = packet.read<uint32>();
	uint32 rpos = packet.rpos();
START:
	uint32 updateTypeFlag = packet.read<uint32>();
	if ((updateTypeFlag & (1 << TYPEID_OBJECT)) != 0)
		obj->m_objectData.ReadUpdate(packet, stateUpdate);
	if ((updateTypeFlag & (1 << TYPEID_ITEM)) != 0)
		((Item*)obj)->m_itemData.ReadUpdate(packet);
	if ((updateTypeFlag & (1 << TYPEID_CONTAINER)) != 0)
	{
		((Bag*)obj)->m_containerData.ReadUpdate(packet, stateUpdate);
	}
	/*if ((updateTypeFlag & (1 << TYPEID_AZERITE_EMPOWERED_ITEM)) != 0)
	{
		UF::AzeriteEmpoweredItemData data;
		data.ReadUpdate(packet);
	}
	if ((updateTypeFlag & (1 << TYPEID_AZERITE_ITEM)) != 0)
	{
		UF::AzeriteItemData data;
		data.ReadUpdate(packet);
	}*/
	if ((updateTypeFlag & (1 << TYPEID_UNIT)) != 0)
		((Unit*)obj)->m_unitData.ReadUpdate(packet, stateUpdate);
	if ((updateTypeFlag & (1 << TYPEID_PLAYER)) != 0)
		((Player*)obj)->m_playerData.ReadUpdate(packet, stateUpdate);
	if ((updateTypeFlag & (1 << TYPEID_ACTIVE_PLAYER)) != 0)
		((Player*)obj)->m_activePlayerData.ReadUpdate(packet, stateUpdate);
	if ((updateTypeFlag & (1 << TYPEID_GAMEOBJECT)) != 0)
		((GameObject*)obj)->m_gameObjectData.ReadUpdate(packet);
	if ((updateTypeFlag & (1 << TYPEID_DYNAMICOBJECT)) != 0)
		((DynamicObject*)obj)->m_dynamicObjectData.ReadUpdate(packet);
	if ((updateTypeFlag & (1 << TYPEID_CORPSE)) != 0)
		((Corpse*)obj)->m_corpseData.ReadUpdate(packet);
	if ((updateTypeFlag & (1 << TYPEID_AREATRIGGER)) != 0)
		((AreaTrigger*)obj)->m_areaTriggerData.ReadUpdate(packet);
	if ((updateTypeFlag & (1 << TYPEID_SCENEOBJECT)) != 0)
	{
		UF::SceneObjectData data;
		data.ReadUpdate(packet);
	}
	if ((updateTypeFlag & (1 << TYPEID_CONVERSATION)) != 0)
	{
		UF::ConversationData data;
		data.ReadUpdate(packet);
	}

	//ASSERT(rpos + updatefieldSize == packet.rpos());
	if (rpos + updatefieldSize != packet.rpos())
	{
		packet.rpos(rpos);
		packet.ResetBits();
		goto  START;
	}
	packet.rpos(rpos + updatefieldSize);
}
void CObjectManager::ValuesCreate(WoWObject* obj, uint8 type, ByteBuffer& packet) // ...
{
	uint32 updatefieldSize = packet.read<uint32>();
	uint32 rpos = packet.rpos();
	EnumFlag<UF::UpdateFieldFlag> flags((UF::UpdateFieldFlag)packet.read<uint8>());
	CStatUpdate stateUpdate(m_game, obj, obj->GetGUID() == m_game.m_player.m_id);
	obj->m_objectData.ReadCreate(packet, flags, stateUpdate);
	switch (type)
	{
	case TYPEID_ITEM:
		((Item*)obj)->m_itemData.ReadCreate(packet, flags);
		break;
	case TYPEID_CONTAINER:
		((Item*)obj)->m_itemData.ReadCreate(packet, flags);
		((Bag*)obj)->m_containerData.ReadCreate(packet, flags, stateUpdate);
		break;
	/*case TYPEID_AZERITE_EMPOWERED_ITEM:
	{
		UF::ItemData itemData;
		itemData.ReadCreate(packet, flags);
		UF::AzeriteEmpoweredItemData data;
		data.ReadCreate(packet, flags);
		break;
	}
	case TYPEID_AZERITE_ITEM:
	{
		UF::ItemData itemData;
		itemData.ReadCreate(packet, flags);
		UF::AzeriteItemData data;
		data.ReadCreate(packet, flags);
		break;
	}*/
	case TYPEID_UNIT:
		((Unit*)obj)->m_unitData.ReadCreate(packet, flags, stateUpdate);
		break;
	case TYPEID_PLAYER:
		((Unit*)obj)->m_unitData.ReadCreate(packet, flags, stateUpdate);
		((Player*)obj)->m_playerData.ReadCreate(packet, flags, stateUpdate);
		break;
	case TYPEID_ACTIVE_PLAYER:
		((Unit*)obj)->m_unitData.ReadCreate(packet, flags, stateUpdate);
		((Player*)obj)->m_playerData.ReadCreate(packet, flags, stateUpdate);
		((Player*)obj)->m_activePlayerData.ReadCreate(packet, flags, stateUpdate);
		break;
	case TYPEID_GAMEOBJECT:
		((GameObject*)obj)->m_gameObjectData.ReadCreate(packet, flags);
		break;
	case TYPEID_DYNAMICOBJECT:
		((DynamicObject*)obj)->m_dynamicObjectData.ReadCreate(packet, flags);
		break;
	case TYPEID_CORPSE:
		((Corpse*)obj)->m_corpseData.ReadCreate(packet, flags);
		break;
	case TYPEID_AREATRIGGER:
		((AreaTrigger*)obj)->m_areaTriggerData.ReadCreate(packet, flags);
		break;
	case TYPEID_SCENEOBJECT:
	{
		UF::SceneObjectData data;
		data.ReadCreate(packet, flags);
		break;
	}
	case TYPEID_CONVERSATION:
	{
		UF::ConversationData data;
		data.ReadCreate(packet, flags);
		break;
	}
	default:
		break;
	}
	ASSERT(rpos + updatefieldSize == packet.rpos());
	packet.rpos(rpos + updatefieldSize);
}

/*uint32 CObjectManager::GetObjectValue(const WoWGUID& id, uint32 index)
{
	uint32 result = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(id);
	if (i != m_objects.end())
	{
		result = i->second->GetIndexValue<uint32>(index);
	}
	m_cs.Unlock();
	return result;
}
uint64 CObjectManager::GetObjectValue64(const WoWGUID& id, uint32 index)
{
	uint64 result = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(id);
	if (i != m_objects.end())
	{
		result = i->second->GetIndexValue<uint64>(index);
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetObjectGUID(const WoWGUID& id, uint32 index)
{
	WoWGUID result;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(id);
	if (i != m_objects.end())
	{
		result = i->second->GetIndexValue<WoWGUID>(index);
	}
	m_cs.Unlock();
	return result;
}*/

void CObjectManager::QueryAllObjectTemplates()
{
	map<uint32, WoWGUID> objects;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT)
			objects[i->second->GetEntry()] = i->first;
	}
	m_cs.Unlock();
	for (map<uint32, WoWGUID>::iterator i = objects.begin(); i != objects.end(); i ++)
		GetGameObjectTemplate(i->first, i->second, true);
}
void CObjectManager::QueryAllCreatureTemplates()
{
	map<uint32, WoWGUID> objects;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_UNIT)
			objects[i->second->GetEntry()] = i->first;
	}
	m_cs.Unlock();
	for (map<uint32, WoWGUID>::iterator i = objects.begin(); i != objects.end(); i ++)
		GetCreatureTemplate(i->first, true);
}

WoWGUID CObjectManager::GetClosestObject(LPCTSTR name, const WorldPosition &from, bool health, float maxdistance, MonsterExcludeCallback *excludes)
{
	return GetClosestObject(&name, 1, from, health, maxdistance, excludes);
}
WoWGUID CObjectManager::GetClosestObject(LPCTSTR *name, int len, const WorldPosition &from, bool health, float maxdistance, MonsterExcludeCallback *excludes)
{
	WoWGUID result, tmp;
	//m_game.Log(5, "Query Object Temeplates");
	//QueryAllObjectTemplates();
	//m_game.Log(5, "Query Creature Temeplates");
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	//m_game.Log(5, "Iterate all objects");
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i++)
	{
		uint8 type = i->second->GetTypeId();
		if (type != TYPEID_UNIT && type != TYPEID_GAMEOBJECT)
			continue;
		if (type == TYPEID_UNIT)
		{	
			if (((Unit*)i->second)->HasUnitFlag2(UNIT_FLAG2_UNK1))// Hide unit model
				continue;
			if (((Unit*)i->second)->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
				continue;
			CreatureTemplate *ct = GetCreatureTemplate(i->second->GetEntry(), false);
			//m_game.Log(5, "get creature template %s", ct == NULL ? "" : ct->name.c_str());
			for (int j = 0; j < len; j++)
			{
				if (ct && _tcscmp((LPCTSTR)ct->strName, name[j]) == 0)
				{
					Unit *unit = dynamic_cast<Unit *>(i->second);
					if (unit == NULL)
						m_game.Log(2, _T("Unit type cast error: NULL"));
					if (health && unit->GetHealth() == 0)
						continue;
					if (excludes && excludes->Callback(&m_game, i->first, false))
						continue;
					//m_game.Log(5, "got the unit:%s, calculating distance now", ct->name.c_str());
					float d2d = unit ? unit->GetRealDistance2d(m_game, 0, from) : FLT_MAX;
					if (d2d < maxdistance)
					{
						result = i->first;
						maxdistance = d2d;
					}
					break;
				}
			}
		}
		else if (type == TYPEID_GAMEOBJECT)
		{
			GameObjectTemplate *go = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, false);
			//m_game.Log(5, "get gameobject template %s", go == NULL ? "" : go->name.c_str());
			for (int j = 0; j < len; j++)
			{
				if (go && _tcscmp((LPCTSTR)go->strName, name[j]) == 0)
				{
					GameObject *gObject = dynamic_cast<GameObject *>(i->second);
					if (gObject == NULL)
						m_game.Log(2, _T("GameObject type cast error: NULL"));
					if (excludes && excludes->Callback(&m_game, i->first, false))
						continue;
					float d2d = gObject ? gObject->GetDistance(from.x, from.y, from.z) : FLT_MAX;
					if (d2d < maxdistance)
					{
						result = i->first;
						maxdistance = d2d;
					}
					break;
				}
			}
		}
	}
	m_cs.Unlock();
	return result;
}
int CObjectManager::GetObjects(LPCTSTR name, WoWGUID *results, int nLen)
{
	WoWGUID tmp;
	int result = 0;
	if (result >= nLen)
		return result;
	//QueryAllObjectTemplates();
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		uint8 type = i->second->GetTypeId();
		if (type == TYPEID_UNIT)
		{	
			if (((Unit*)i->second)->HasUnitFlag2(UNIT_FLAG2_UNK1))// Hide unit model
				continue;
			if (((Unit*)i->second)->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
				continue;
			CreatureTemplate *ct = GetCreatureTemplate(i->second->GetEntry(), true);
			if (ct && _tcscmp(ct->strName, name) == 0)
			{
				results[result ++] = i->first;
				if (result >= nLen)
					break;
			}
		}
		else if (type == TYPEID_GAMEOBJECT)
		{
			GameObjectTemplate *go = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, true);
			if (go && _tcscmp(go->strName, name) == 0)
			{
				results[result ++] = i->first;
				if (result >= nLen)
					break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::IsOnMonsterPatrolPath(LPCTSTR monster, float distance, float guard_radius, const WorldPosition &from, MonsterExcludeCallback *exclude)
{
	WoWGUID result, tmp;
	//QueryAllObjectTemplates();
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		uint8 type = i->second->GetTypeId();
		if (i->second->HasUnitFlag2(UNIT_FLAG2_UNK1))// Hide unit model
			continue;
		if (i->second->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
			continue;
		CreatureTemplate *ct = GetCreatureTemplate(i->second->GetEntry(), true);
		//m_game.Log(5, "get creature template %s", ct == NULL ? "" : ct->name.c_str());
		if (ct && _tcscmp((LPCTSTR)ct->strName, monster) == 0)
		{
			Unit *unit = i->second;
			if (unit->GetHealth() == 0)
				continue;
			if (exclude && exclude->Callback(&m_game, i->first, false))
				continue;
			float d2d = unit->GetRealDistance2d(m_game, 0, from);
			if (d2d > distance)
				continue;
			if (unit->IsOnPatrolPath(from, guard_radius))
			{
				result = i->first;
				break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}

int CObjectManager::GetAuras(const WoWGUID &target, Aura* auras, int len)
{
	int result = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(target);
	if (i != m_objects.end() && (i->second->isType(TYPEMASK_UNIT) || i->second->isType(TYPEMASK_PLAYER) || i->second->isType(TYPEMASK_ACTIVE_PLAYER)))
	{
		//for (list<Aura>::iterator j = ((Unit *)i->second)->_auras.begin(); j != ((Unit *)i->second)->_auras.end(); j ++)
		//		auras.push_back(*j);
		result = min(len, (int)((Unit*)i->second)->_auraCount);
		memcpy(auras, ((Unit*)i->second)->_auras, result * sizeof(Aura));
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::HasAura(const WoWGUID& target, LPCTSTR aura)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(target);
	if (i != m_objects.end() && (i->second->isType(TYPEMASK_UNIT) || i->second->isType(TYPEMASK_PLAYER) || i->second->isType(TYPEMASK_ACTIVE_PLAYER)))
	{
		for (int j = 0; j < ((Unit*)i->second)->_auraCount; j++)
		{
			if (_tcscmp(((Unit*)i->second)->_auras[j].entry->strDisplayName, aura) == 0)
			{
				result = true;
				break;
			}

		}
	}
	m_cs.Unlock();
	return result;
}

int CObjectManager::GetTotem(const WoWGUID &owner, Aura* auras, int len)
{
	m_cs.Lock();
	int result = 0;
	for (map<WoWGUID, Aura>::iterator i = m_totems.begin(); i != m_totems.end(); i ++)
	{
		map<WoWGUID, Unit *>::iterator unit = m_units.find(i->first);
		if (unit == m_units.end())
			continue;
		if (unit->second->m_unitData.CreatedBy._value != owner)
			continue;
		//totems.push_back(i->second);
		if (result + 1 > len)
			break;
		auras[result++] = i->second;
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::HasPet(const WoWGUID &owner, LPCSTR spellName)
{
	WoWGUID result;
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		if (i->second->m_unitData.CreatedBy._value != owner)
			continue;
		uint32 spell = i->second->m_unitData.CreatedBySpell;
		if (spell == 0 && strncmp("Call Pet", spellName, 8) == 0 && m_game.HasGuardianPet() == i->first)
		{
			result = i->first;
			break;
		}
		if (spell == 0 || spell >= DBStore::g_instance.m_SpellStore.GetNumRows())
			continue;
		_SpellEntry &spellentry = DBStore::g_instance.m_spells[spell];
		if (spellentry.spell_entry && strcmp(spellentry.strSpellName, spellName) == 0)
		{
			result = i->first;
			break;
		}
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::HasPet(const WoWGUID &owner, uint32 entryid)
{
	bool result = false;
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->second->m_unitData.CreatedBy._value != owner)
			continue;
		if (i->second->GetEntry() == entryid)
		{
			result = true;
			break;
		}
	}
	m_cs.Unlock();
	return result;
}

void CObjectManager::GetMonsters(uint32 lid, WorldPosition &from, float radius, list<WoWGUID> &result)
{

}
void CObjectManager::GetHostileMonsters(WorldPosition& from, float radius, float minradius, list<WoWGUID>& result)
{
	uint32 flags;
	radius = radius * radius;
	minradius = minradius * minradius;
	m_cs.Lock();
	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->second->HasUnitFlag2(UNIT_FLAG2_UNK1))// Hide unit model
			continue;
		if (i->second->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
			continue;
		if (!i->second->GetTarget().IsEmpty())
			continue;
		if (i->second->IsInCombat())
			continue;
		if (i->second->GetHealth() > 0
			&& i->second->IsHostile()
			&& !i->second->HasDynamicFlag(UNIT_DYNFLAG_DEAD))
		{
			const WorldPosition& pos = i->second->GetPosition();
			float x = from.x - pos.x;
			float y = from.y - pos.y;
			float z = from.z - pos.z;
			float r = x * x + y * y + z * z;
			if (r < radius && r > minradius)
				result.push_back(i->first);
		}
	}
	m_cs.Unlock();
}
void CObjectManager::GetMonsterAttackme(const WoWGUID& me, const WoWGUID& target, list<WoWGUID>& result)
{
	uint32 flags;
	m_cs.Lock();
	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->first == target)
			continue;
		if (i->second->GetTarget() == me)
			result.push_back(i->first);
	}
	m_cs.Unlock();
}
WoWGUID CObjectManager::GetRangeMonsterAttackingme(const WoWGUID& me)
{
	WoWGUID result;
	m_cs.Lock();
	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (!i->second->IsInCombat())
			continue;
		WoWGUID mTarget = i->second->GetTarget();
		if (!mTarget.IsEmpty())
		{
			if (mTarget != me)
				continue;
		}
		else if (!i->second->inThreatList)//threat sometime lag
			continue;
		else if (i->second->m_objectData.DynamicFlags & UNIT_DYNFLAG_TAPPED)
			continue;
		else if (i->second->GetHealth() == 0 ||
			(i->second->m_objectData.DynamicFlags & UNIT_DYNFLAG_DEAD))
			continue;

		map<uint32, float>::iterator ite;
		if (i->second->maxSpellRadius > 5.f 
			|| ((ite = m_game.m_maxSpellRadius.find(i->second->GetEntry())) != m_game.m_maxSpellRadius.end() && ite->second > 5.f))
		{
			result = i->first;
			break;
		}
	}
	m_cs.Unlock();
	return result;
}

#define TARGET_LENGTH	2	
uint32 CObjectManager::GetMonsterAttackMeThreat(const WoWGUID target)
{
	uint32 result = 0;
	uint32 healthCounted = 0;
	int playerlevel = m_game.GetLevel();
	WoWGUID me[TARGET_LENGTH] = { m_game.GetID(), target };
	m_cs.Lock();
	if (!target.IsEmpty())
	{
		map<WoWGUID, Unit*>::iterator i = m_units.find(target);
		if (i != m_units.end())
			result = healthCounted = i->second->GetThreatHealth(playerlevel, 0);
	}
	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->first == target)
			continue;
		if (i->second->AttackingMe(me, TARGET_LENGTH))
		{
			healthCounted += i->second->GetThreatHealth(playerlevel, healthCounted);
			result = healthCounted;
		}
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetMonsterAttackMeCount(const WoWGUID target, uint32* enemyHealth)
{
	uint32 result = 0;
	uint32 healthCounted = 0;
	WoWGUID me[TARGET_LENGTH] = { m_game.GetID(), target };
	int playerlevel = enemyHealth ? m_game.GetLevel() : 0;
	m_cs.Lock();
	if (enemyHealth && !target.IsEmpty())
	{
		map<WoWGUID, Unit*>::iterator i = m_units.find(target);
		if (i != m_units.end())
			*enemyHealth = healthCounted = i->second->GetThreatHealth(playerlevel, 0);
	}

	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->second->AttackingMe(me, TARGET_LENGTH))
		{
			result++;
			if (i->first == target)
				continue;
			if (enemyHealth)
			{
				healthCounted += i->second->GetThreatHealth(playerlevel, healthCounted);
				*enemyHealth = healthCounted;
			}
		}
	}
	m_cs.Unlock();
	return result;
}


inline bool IsNameInList(LPCTSTR name, list<LPCTSTR> *names)
{
	uint32 name_len = name == NULL ? 0 : _tcslen(name);
	for (list<LPCTSTR>::iterator i = names->begin(); i != names->end(); i++)
	{
		if (_tcsncmp(name, *i, _tcslen(*i)) == 0)
			return true;
	}
	return false;
}
inline bool IsLidInList(uint32 lid, list<uint32> *lids)
{
	for (list<uint32>::iterator i = lids->begin(); i != lids->end(); i++)
	{
		if (lid == *i)
			return true;
	}
	return false;
}
LPCTSTR CObjectManager::GetObjectName(const WoWGUID &obj)
{
	LPCTSTR result = NULL;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(obj);
	if (i != m_objects.end())
	{
		uint8 type = i->second->GetTypeId();
		if (type == TYPEID_UNIT)
		{	
			CreatureTemplate *ct = GetCreatureTemplate(i->second->GetEntry(), true);
			if (ct)
				result = ct->strName;
		}
		else if (type == TYPEID_GAMEOBJECT)
		{
			GameObjectTemplate *go = GetGameObjectTemplate(i->second->GetEntry(), obj, true);
			if (go)
				result = go->strName;
		}
	}
	m_cs.Unlock();
	return result;
}
LPCSTR CObjectManager::GetObjectName_singlechar(const WoWGUID &obj)
{
	LPCSTR result = NULL;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(obj);
	if (i != m_objects.end())
	{
		uint8 type = i->second->GetTypeId();
		if (type == TYPEID_UNIT)
		{
			CreatureTemplate *ct = GetCreatureTemplate(i->second->GetEntry(), true);
			if (ct)
				result = ct->name.c_str();
		}
		else if (type == TYPEID_GAMEOBJECT)
		{
			GameObjectTemplate *go = GetGameObjectTemplate(i->second->GetEntry(), obj, true);
			if (go)
				result = go->name.c_str();
		}
	}
	m_cs.Unlock();
	return result;
}
inline bool SearchGUIDInArray(const WoWGUID &guid, WoWGUID *guids, int size)
{
	if (guid.IsEmpty())
		return false;
	for (int i = 0; i < size; i++)
	{
		if (guid == guids[i])
			return true;
	}
	return false;
}

bool CObjectManager::GetClosestMonster(list<uint32> *lid, 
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
										WorldPosition *monsterPos)
{
	bool bresult = false;
	WoWGUID guid;
	//uint32 name_len = name == NULL ? 0 : _tcslen(name);
	uint32 flags = 0;
	radius = radius * radius;
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		CreatureTemplate* ct = NULL;
		if (targets_count && SearchGUIDInArray(i->second->GetTarget(), targets, targets_count) && i->second->GetHealth() > 0)
		{
			//if (!exclude || !exclude->Callback(&m_game, i->first, false))
			{
				ct = GetCreatureTemplate(i->second->GetEntry(), false);
				m_game.Log(2, _T("found monster' target is me: %s %d %I64x %I64x, flag:%x flag2:%x, ismonster:%d"), 
					ct ? (LPCTSTR)ct->strName : _T(""), 
					i->second->GetEntry(), 
					i->first._high, i->first._low, 
					i->second->m_unitData.Flags._value, 
					i->second->m_unitData.Flags2._value, 
					i->second->IsMonster());
			}
		}

		if (targets_count == 0 && !i->second->IsFlagAttackable())
			continue;

		if ((!lid || IsLidInList(i->second->GetEntry(), lid))
			&& (!names || names->size() == 0 || ((ct = GetCreatureTemplate(i->second->GetEntry(), true)) != NULL && IsNameInList(ct->strName, names)))
			&& (nMinLevel == -1 || i->second->GetLevel() >= nMinLevel)
			&& (nMaxLevel == -1 || i->second->GetLevel() <= nMaxLevel)
			&& ((targets_count == 0 || SearchGUIDInArray(i->second->GetTarget(), targets, targets_count)) 
				|| (imInTheThreat && i->second->inThreatList))
			&& i->second->GetHealth() > 0
			&& i->second->IsMonster()
			//&& !(i->second->m_unitData.Flags._value & (UNIT_FLAG_IN_COMBAT| UNIT_FLAG_PET_IN_COMBAT))
			&& !((flags = i->second->m_objectData.DynamicFlags) & UNIT_DYNFLAG_DEAD)
			&& (targets_count > 0 || !(flags & UNIT_DYNFLAG_TAPPED))//attacking me or not tapped
			&& ((ct || (ct = GetCreatureTemplate(i->second->GetEntry(), false))) ? (ct->type != CREATURE_TYPE_CRITTER) : true))
		{	
			guid = i->first;
			if (targets_count)
			{
				if (exclude)
					exclude->Remove(guid);
			}
			else if (exclude && exclude->Callback(&m_game, guid, false))
				continue;
			//float z = from.z - i->second->GetPosition().z;
			//if (z < 0) z = - z;
			//if (z > 5) continue;
			WorldPosition unitpos = i->second->GetRealPosition(m_game, 0, false);
			float dx = from.x - unitpos.x;
			float dy = from.y - unitpos.y;
			float d2d = dx*dx + dy*dy;
			//range caster first
			if (!i->second->IsMeleeAttacker(m_game))
				d2d = 0.f;
			if (d2d <= radius)
			{
				if (result != NULL)
					*result = guid;
				if (monsterPos)
					*monsterPos = unitpos;
				//if (lid == 0)
				//	lid = i->second->GetEntry();
				bresult = true;
				radius = d2d;
			}
		}
	}
	m_cs.Unlock();
	return bresult;
}

int CObjectManager::GetClosestMonsterObject(map<uint32, uint32>* lid,
	map<uint32, uint32>* objects,
	const WorldPosition& from,
	const WorldPosition* dest,
	const WorldPosition* nextStep,
	float radius,
	WoWGUID* result,
	MonsterExcludeCallback* exclude,
	WorldPosition* monsterPos)
{
	float vector1x, vector1y, ddest, angle;
	float nextx, nexty, dnext;
	float monsterScortRadius = 2500.f;
	WoWGUID scortMonster;
	WorldPosition scortPos;
	uint8 level = m_game.GetLevel();
	if (dest)
	{
		vector1x = dest->x - from.x;
		vector1y = dest->y - from.y;
		ddest = vector1x * vector1x + vector1y * vector1y;
	}
	if (nextStep)
	{
		nextx = nextStep->x - from.x;
		nexty = nextStep->y - from.y;
		dnext = nextx * nextx + nexty * nexty;
	}

	//ASSERT((lid ? lid->size() : 0) + (objects ? objects->size() : 0) > 0);
	bool bresult = false;
	WoWGUID guid;
	//uint32 name_len = name == NULL ? 0 : _tcslen(name);
	uint32 dynflag = 0;
	radius = radius * radius;
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	if (lid && lid->size() > 0)
	{
		for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
		{
			if (i->second->GetHealth() == 0)
				continue;
			if (((dynflag = i->second->m_objectData.DynamicFlags) & UNIT_DYNFLAG_DEAD))
				continue;
			if (dynflag & UNIT_DYNFLAG_TAPPED)
				continue;
			uint32 unitflag = i->second->GetUnitFlag();
			if ((unitflag & UNIT_FLAG_RENAME))
				continue;
			if (unitflag & UNIT_FLAG_PVP_ATTACKABLE)//for those pets
				continue;
			if (exclude && exclude->Callback(&m_game, i->first, false))
				continue;
			map<uint32, uint32>::iterator j = lid->find(i->second->GetEntry());
			if (j != lid->end())
			{
				guid = i->first;
				WorldPosition unitpos = i->second->GetRealPosition(m_game, 0, false);
				//if (fabs(unitpos.z - from.z) > 8.f)
				//	continue;
				float dx = unitpos.x - from.x;
				float dy = unitpos.y - from.y;
				float d2d = dx * dx + dy * dy;
				if (d2d <= radius)
				{
					if (j->second != 0 && dest && d2d > 900.f)
					{
						float t = ((vector1x) * (dx)+(vector1y) * (dy)) / sqrt(ddest * d2d);
						if (t < -1.f && t > -2.f)
							t = -1.f;
						else if (t > 1.f && t < 2.f)
							t = 1.f;
						angle = acos(t);
					}
					if (j->second == 0 || d2d <= 900.f || !dest || (angle >= 0.f && angle <= 1.35f))//
					{
						if (result != NULL)
							*result = guid;
						if (monsterPos)
							*monsterPos = unitpos;
						//if (lid == 0)
						//	lid = i->second->GetEntry();
						bresult = true;
						radius = d2d;
					}
				}
			}
			//result save the last scort
			/*else if (!bresult && result && i->first != *result && nextStep && i->second->WillAttackMe(dynflag, unitflag))
			{
				WorldPosition unitpos = i->second->GetRealPosition(m_game, 0, false);
				if (fabs(unitpos.z - from.z) > 8.f)
					continue;
				float dx = unitpos.x - from.x;
				float dy = unitpos.y - from.y;
				float d2d = dx * dx + dy * dy;
				float scortRaidus = i->second->GetScortRadius(level);
				if (d2d <= monsterScortRadius && d2d < (scortRaidus + 20) * (scortRaidus + 20))
				{
					float t = ((nextx) * (dx)+(nexty) * (dy)) / sqrt(dnext * d2d);
					if (t < -1.f && t > -2.f)
						t = -1.f;
					else if (t > 1.f && t < 2.f)
						t = 1.f;
					angle = acos(t);

					if (angle >= 0.f && angle <= 1.35f)
					{
						scortMonster = i->first;
						if (monsterPos)
							scortPos = unitpos;
						monsterScortRadius = d2d;
					}
				}
			}*/
		}
	}
	if (objects && objects->size() > 0)
	{
		float d2d = 0;
		for (map<WoWGUID, WoWObject*>::iterator i = m_objects.begin(); i != m_objects.end(); i++)
		{
			if (i->second->GetTypeId() == TYPEID_GAMEOBJECT)
			{
				if (exclude && exclude->Callback(&m_game, i->first, false))
					continue;
				map<uint32, uint32>::iterator j = objects->find(((GameObject*)i->second)->GetEntry());
				if (j != objects->end())
				{
					WorldPosition unitpos = ((GameObject*)i->second)->GetPosition();
					float dx = unitpos.x - from.x;
					float dy = unitpos.y - from.y;
					float d2d = dx * dx + dy * dy;
					if (d2d <= radius)
					{
						if (j->second != 0 && dest && d2d > 900.f)
						{
							float t = ((vector1x) * (dx)+(vector1y) * (dy)) / sqrt(ddest * d2d);
							if (t < -1.f && t > -2.f)
								t = -1.f;
							else if (t > 1.f && t < 2.f)
								t = 1.f;
							angle = acos(t);
						}
						if (j->second == 0 || d2d <= 900.f || !dest || (angle >= 0.f && angle <= 1.35f))//
						{
							if (result != NULL)
								*result = i->first;
							if (monsterPos)
								*monsterPos = ((WorldObject*)i->second)->GetPosition();
							bresult = true;
							radius = d2d;
						}
					}
				}
			}
		}
	}
	m_cs.Unlock();
	int r = 0;
	if (bresult)
		r = 1;
	else if(!scortMonster.IsEmpty())
	{
		if (result != NULL)
			*result = scortMonster;
		if (monsterPos)
			*monsterPos = scortPos;
		r = 2;
	}
	if (r)
		m_game.Log(5, _T("GetClosestMonsterObject got result:%d"), r);
	return r;
}
WoWGUID CObjectManager::GetAttackingTargetWhileAssist(
	float radius,
	const WoWGUID assistnpc,
	WoWGUID* targets,
	int targets_count)
{
	if (targets == NULL || targets_count == 0)
		return 0;
	WoWGUID result;
	//uint32 name_len = name == NULL ? 0 : _tcslen(name);
	uint32 flags = 0;
	radius = radius * radius;
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	map<WoWGUID, Unit*>::iterator assist = m_units.find(assistnpc);
	if (assist == m_units.end())
	{
		m_cs.Unlock();
		return 0;
	}
	WorldPosition npcpos = assist->second->GetRealPosition(m_game, 0, false);

	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->second->GetHealth() == 0 || ((flags = i->second->m_objectData.DynamicFlags) & UNIT_DYNFLAG_DEAD))
			continue;
		WoWGUID target = i->second->GetTarget();
		if (target == assistnpc)
		{
			result = i->first;
			break;
		}
		if (!SearchGUIDInArray(target, targets, targets_count))
			continue;
		WorldPosition unitpos = i->second->GetRealPosition(m_game, 0, false);
		float dx = npcpos.x - unitpos.x;
		float dy = npcpos.y - unitpos.y;
		float d2d = dx * dx + dy * dy;
		if (d2d <= radius)
		{
			radius = d2d;
			result = i->first;
		}
	}
	m_cs.Unlock();
	return result;
}

bool CObjectManager::IsUnitStateAttackable(const WoWGUID& guid)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit*>::iterator i = m_units.find(guid);
	if (i != m_units.end())
		result = i->second->IsStateAttackable();
	m_cs.Unlock();
	return result;
}
bool CObjectManager::IsUnitAtMelee(const WoWGUID& guid)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit*>::iterator i = m_units.find(guid);
	if (i != m_units.end())
		result = i->second->IsAtMelee();
	m_cs.Unlock();
	return result;
}
bool CObjectManager::IsLootable(const WoWGUID &unit)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(unit);
	if (i != m_units.end())
	{
		result = !i->second->looted && (i->second->m_objectData.DynamicFlags & UNIT_DYNFLAG_LOOTABLE);
	}
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetLootableMonster(const WorldPosition &from, float distance, MonsterExcludeCallback *exclude)
{
	float d2d;
	WoWGUID result;
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		if (!i->second->looted
			&& (i->second->m_objectData.DynamicFlags & UNIT_DYNFLAG_LOOTABLE)
			&& (!exclude || !exclude->Callback(&m_game, i->first, true))
			&& (d2d = i->second->GetDistance(from.x, from.y, from.z)) < distance)
		{
			distance = d2d;
			result = i->first;
		}
	}
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetSpecialMerchant(NPCFlags flag)
{
	WoWGUID result;
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		if (i->second->m_unitData.NpcFlags[0] & flag)
		{
			result = i->first;
			break;
		}
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::IsNpcHasFlag(const WoWGUID &npc, NPCFlags flag)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i  = m_units.find(npc);
	if (i != m_units.end() && i->second->m_unitData.NpcFlags[0] & flag)
		result = true;
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetGameObject(uint32 type)
{
	WoWGUID result;
	WorldPosition pos = m_game.m_player.GetPosition();
	float distance = 100000;
	float d2d;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT && ((GameObject *)i->second)->GetGoType() == (GameobjectTypes)type
			&& (d2d = ((GameObject *)i->second)->GetDistance(pos.x, pos.y, pos.z)) < distance)
		{
			result = i->first;
			distance = d2d;
		}
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetUnitByEntry(uint32 entry)
{
	WoWGUID result;
	m_cs.Lock();
	for (map<WoWGUID, Unit*>::iterator i = m_units.begin(); i != m_units.end(); i++)
	{
		if (i->first.GetEntry() == entry)
			result = i->first;
	}
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetGameObjectByEntry(uint32 entry)
{
	WoWGUID result, tmp;
	WorldPosition pos = m_game.m_player.GetPosition();
	//QueryAllObjectTemplates();
	float distance = FLT_MAX;
	float d2d;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT)
		{
			if (i->second->GetEntry() == entry)
			{
				if ((d2d = ((GameObject *)i->second)->GetDistance(pos.x, pos.y, pos.z)) < distance)
				{
					result = i->first;
					distance = d2d;
				}
			}
		}
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetGameObject(LPCTSTR name)
{
	WoWGUID result, tmp;
	WorldPosition pos = m_game.m_player.GetPosition();
	//QueryAllObjectTemplates();
	float distance = FLT_MAX;
	float d2d;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT)
		{
			GameObjectTemplate *got = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, true);
			if (!got)
				continue;
			if (_tcscmp(name, got->strName) == 0)
			{
				if ((d2d = ((GameObject *)i->second)->GetDistance(pos.x, pos.y, pos.z)) < distance)
				{
					result = i->first;
					distance = d2d;
				}
			}
		}
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetGameObjectLevel(const WoWGUID& guid)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	uint32 result = 0;
	if (i != m_objects.end())
		result = ((GameObject*)i->second)->m_gameObjectData.Level;
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetDoor(uint32 entry, uint32 &lock)
{
	WoWGUID result, tmp;
	//QueryAllObjectTemplates();
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT && ((GameObject *)i->second)->GetGoType() == GAMEOBJECT_TYPE_DOOR)
		{
			if (entry == i->second->GetEntry())
			{
				GameObjectTemplate *got = GetGameObjectTemplate(entry, tmp = i->first, true);
				result = i->first;
				lock = got->GetLockId();
				break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetDoor(LPCTSTR name, uint32 &lock)
{
	WoWGUID result, tmp;
	//QueryAllObjectTemplates();
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT && ((GameObject *)i->second)->GetGoType() == GAMEOBJECT_TYPE_CHEST)
		{
			GameObjectTemplate *got = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, true);
			if (!got)
				continue;
			if (_tcscmp(name, got->strName) == 0)
			{
				result = i->first;
				lock = got->GetLockId();
				break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetChest(LPCTSTR name, uint32 &lock)
{
	WoWGUID result, tmp;
	//QueryAllObjectTemplates();
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT && ((GameObject *)i->second)->GetGoType() == GAMEOBJECT_TYPE_CHEST)
		{
			GameObjectTemplate *got = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, false);
			if (!got)
				continue;
			if (_tcscmp(name, got->strName) == 0)
			{
				result = i->first;
				lock = got->GetLockId();
				break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetSpellFocusObject(const WorldPosition& from, uint32 focusId)
{
	QueryAllObjectTemplates();
	WoWGUID result, tmp;
	float distance = FLT_MAX;
	float d2d;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject*>::iterator i = m_objects.begin(); i != m_objects.end(); i++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT && ((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_SPELL_FOCUS)
		{
			GameObjectTemplate* got = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, false);
			if (!got || got->spellFocus.spellFocusType != focusId)
				continue;
			if ((d2d = ((GameObject*)i->second)->GetDistance(from.x, from.y, from.z)) < distance)
			{
				result = i->first;
				distance = d2d;
			}
		}
	}
	m_cs.Unlock();
	return result;
}


WoWGUID CObjectManager::GetUnitOwner(LPCTSTR name, const WoWGUID &owner)
{
	WoWGUID result, tmp;
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		if (i->second->m_unitData.SummonedBy._value == owner)
		{
			CreatureTemplate *ct = GetCreatureTemplate(i->second->GetEntry(), true);
			if (!ct)
				continue;
			if (_tcscmp(name, ct->strName) == 0)
			{
				result = i->first;
				break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetObjectOwner(LPCTSTR name, const WoWGUID &owner)
{
	WoWGUID result, tmp;
	//QueryAllObjectTemplates();
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_GAMEOBJECT && ((GameObject*)i->second)->m_gameObjectData.CreatedBy._value == owner)
		{
			GameObjectTemplate *got = GetGameObjectTemplate(i->second->GetEntry(), tmp = i->first, true);
			if (!got)
				continue;
			if (_tcscmp(name, got->strName) == 0)
			{
				result = i->first;
				break;
			}
		}
	}
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetCorpse(const WoWGUID &playerid)
{
	WoWGUID result;
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		if (i->second->GetTypeId() == TYPEID_CORPSE && ((Corpse*)i->second)->m_corpseData.Owner._value == playerid && (CORPSE_FLAG_BONES & ((Corpse*)i->second)->m_corpseData.Flags) == 0)
		{
			result = i->first;
			break;
		}
	}
	m_cs.Unlock();
	return result;
}

uint32 CObjectManager::GetClosestPlayer(WoWGUID *guid, float *d, uint32 len, list<LPCTSTR> &excludes)
{
	WoWGUID tmp;
	uint32 result = 0;
	if (result >= len)
		return FALSE;
	g_cs.Lock();
	m_cs.Lock();
	for (map<WoWGUID, WoWObject *>::iterator i = m_objects.begin(); i != m_objects.end(); i ++)
	{
		uint8 type = i->second->GetTypeId();
		if (type == TYPEID_PLAYER)
		{	
			list<LPCTSTR>::iterator j = excludes.begin();
			for (; j != excludes.end(); j ++)
			{
				map<WoWGUID, CString>::iterator name = g_playernames.find(i->first);
				if (name != g_playernames.end() && name->second == *j)
					break;
			}
			if (j != excludes.end())
				continue;
			guid[result] = i->first;
			d[result] = ((Player *)i->second)->GetDistance(m_game.m_player.m_player);
			if (++result >= len)
				break;
		}
	}
	m_cs.Unlock();
	g_cs.Unlock();
	return result;
}
float CObjectManager::GetPlayerDistance(WoWGUID& guid)
{
	float result = FLT_MAX;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	if (i != m_objects.end())
		result = ((Player*)i->second)->GetDistance(m_game.m_player.m_player);
	m_cs.Unlock();
	return result;
}

WoWGUID CObjectManager::GetPlayer(LPCTSTR name)
{
	WoWGUID result;
	g_cs.Lock();
	for (map<WoWGUID, CString>::iterator i = g_playernames.begin(); i != g_playernames.end(); i ++)
	{
		if (i->second.Compare(name) == 0)
		{
			result = i->first;
			break;
		}
	}
	g_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetAreaTrigger(WorldPosition &pos)
{
	uint32 result = 0;
	float min = FLT_MAX;
	WorldPosition rpos;
	m_cs.Lock();
	for (map<WoWGUID, AreaTrigger *>::iterator i = m_areaTriggers.begin(); i != m_areaTriggers.end(); i ++)
	{
		float d = i->second->GetDistance(pos.x, pos.y, pos.z);
		if (d < min)
		{
			result = i->second->GetEntry();
			min = d;
			rpos = i->second->GetPosition();
		}
	}
	m_cs.Unlock();
	if (result)
		pos = rpos;
	return result;
}
AreaTriggerEntry const*CObjectManager::GetClosestAreaTrigger(uint32 mapid, const WorldPosition &pos, float &range, const WorldPosition *relative, bool entrance)
{
	map<uint32, list<AreaTriggerEntry *>>::iterator entries = DBStore::g_instance.m_areatriggers.find(mapid);
	if (entries == DBStore::g_instance.m_areatriggers.end())
		return NULL;
	float min_distance = FLT_MAX;
	AreaTriggerEntry const*result = NULL;

	for (list<AreaTriggerEntry *>::iterator i = entries->second.begin(); i != entries->second.end(); i ++)
	{
		//if (entrance && (*i)->Radius > 0.f)//not those ground triggers
		//	continue;
		float x = pos.x - (*i)->Pos.X;
		float y = pos.y - (*i)->Pos.Y;
		float z = pos.z - (*i)->Pos.Z;
		if (fabs(z) > 30.f)
			continue;
		float d = sqrt(x * x + y * y + z * z);
		if (d < range)
		{
			if (relative)
			{
				x = relative->x - (*i)->Pos.X;
				y = relative->y - (*i)->Pos.Y;
				z = relative->z - (*i)->Pos.Z;
				d = sqrt(x * x + y * y + z * z);
				if (d < min_distance)
				{
					min_distance = d;
					result = *i;
				}
			}
			else 
			{
				range = d;
				result = *i;
			}
		}
	}
	return result;
}
bool CObjectManager::IsOnGroundEffect(float x, float y, float z, map<string, uint32> &spells)
{
	bool result = false;
	m_cs.Lock();
	for (map<WoWGUID, AreaTrigger *>::iterator i = m_areaTriggers.begin(); i != m_areaTriggers.end(); i ++)
	{
		const _SpellEntry *entry = &DBStore::g_instance.m_spells[i->second->GetSpellId()];
		if (entry->spell_entry == NULL)
			continue;
		//m_game.Log(5, "ground effect:%s", entry->spell_name->Name_lang);
		map<string, uint32>::iterator j = spells.begin();
		for (; j != spells.end(); j ++)
		{
			if (strncmp(entry->strSpellName, j->first.c_str(), j->second) == 0)
				break;
		}
		if (j == spells.end())
			continue;
		if (i->second->GetDistance2d(x, y) < i->second->_radius)
		{
			result = true;
			break;
		}
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::IsOnGroundEffect(float x, float y, float z, map<string, uint32> &spells, const WoWGUID &at)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, AreaTrigger *>::iterator i = m_areaTriggers.find(at);
	if (i != m_areaTriggers.end())
	{
		const _SpellEntry *entry = &DBStore::g_instance.m_spells[i->second->GetSpellId()];
		if (entry->spell_entry != NULL)
		{
			map<string, uint32>::iterator j = spells.begin();
			for (; j != spells.end(); j++)
			{
				if (strncmp(entry->strSpellName, j->first.c_str(), j->second) == 0)
					break;
			}
			if (j != spells.end() && i->second->GetDistance2d(x, y) < i->second->_radius)
			{
				m_game.Log(2, _T("the position x:%f y:%f z:%f is under the ground effect:%s entry id:%x"), x, y, z, entry->strSpellName, i->second->GetEntry());
				result = true;
			}
		}
	}
	m_cs.Unlock();
	return result;
}

bool CObjectManager::IsInUnitRadius(float x, float y, float z, map<uint32, list<UnitSpellAvoid>> &avoids)
{
	bool result = false;
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		map<uint32, list<UnitSpellAvoid>>::iterator j = avoids.find(i->second->GetEntry());
		if (j == avoids.end())
			continue;
		WorldPosition upos;
		bool bpos = false;
		for (list<UnitSpellAvoid>::iterator k = j->second.begin(); k != j->second.end(); k++)
		{
			if (k->spell.length() > 0)
			{
				if (k->aura)
				{
					//list<Aura>::iterator l = i->second->_auras.begin();
					int l = 0;
					for (; l < i->second->_auraCount; l++)
					{
						if (!i->second->_auras[l].entry)
							continue;
						if (strcmp(i->second->_auras[l].entry->strSpellName, k->spell.c_str()) == 0)
							break;
					}
					if (l == i->second->_auraCount)
						continue;
				}
				else if (i->second->castingSpell)
				{
					const _SpellEntry *entry = &DBStore::g_instance.m_spells[i->second->castingSpell];
					if (entry->spell_entry == NULL)
						continue;
					if (strcmp(entry->strSpellName, k->spell.c_str()) != 0)
						continue;
					//if not has specific destination, use the unit position
					if (i->second->castingDest.x != 0.f && i->second->castingDest.y != 0.f)
					{
						float dx = i->second->castingDest.x - x;
						float dy = i->second->castingDest.y - y;
						float sizefactor = i->second->GetObjectSize();
						float dist = sqrt((dx*dx) + (dy*dy)) - sizefactor;
						if (entry->RadiusMax != 0.f && dist < entry->RadiusMax)
						{
							m_game.Log(2, _T("position x:%f y:%f z:%f player is in avoid spell range, need to avoid it:%s"), x, y, z, entry->strSpellName);
							result = true;
							break;
						}
						else
							continue;
					}
				}
				else
					continue;
			}
			if (!bpos)
			{
				upos = i->second->GetRealPosition(m_game, 0, false);
				bpos = true;
			}
			float dx = x - upos.x;
			float dy = y - upos.y;
			if (k->radius != 0.f && sqrt((dx*dx) + (dy*dy)) < k->radius)
			{
				m_game.Log(2, _T("position x:%f y:%f z:%f is in avoid unit range, need to avoid it:%s"), x, y, z, k->spell.c_str());
				result = true;
				break;
			}
		}
		if (result)
			break;
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::IsInUnitRadius(float x, float y, float z, map<uint32, list<UnitSpellAvoid>> &avoids, const WoWGUID &unit, uint32 spell)
{
	bool result = false;
	const _SpellEntry *entry = &DBStore::g_instance.m_spells[spell];
	if (entry->spell_entry == NULL)
		return false;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(unit);
	if (i != m_units.end())
	{
		WorldPosition upos;
		bool bpos = false;
		map<uint32, list<UnitSpellAvoid>>::iterator j = avoids.find(i->second->GetEntry());
		if (j != avoids.end())
		{
			for (list<UnitSpellAvoid>::iterator k = j->second.begin(); k != j->second.end(); k++)
			{
				if (k->spell.length() > 0 && !k->aura)
				{
					if (strcmp(entry->strSpellName, k->spell.c_str()) != 0)
						continue;
					if (i->second->castingDest.x != 0.f && i->second->castingDest.y != 0.f)
					{
						float dx = i->second->castingDest.x - x;
						float dy = i->second->castingDest.y - y;
						float dist = sqrt((dx*dx) + (dy*dy));
						if (entry->RadiusMax != 0.f && dist < entry->RadiusMax)
						{
							m_game.Log(2, _T("unit is casting spell:%s that player will be affected, should avoid it"), entry->strSpellName);
							result = true;
							break;
						}
						else
							continue;
					}
					else 
					{
						if (!bpos)
						{
							upos = i->second->GetRealPosition(m_game, 0, false);
							bpos = true;
						}
						float dx = upos.x - x;
						float dy = upos.y - y;
						float dist = sqrt((dx*dx) + (dy*dy));
						if (k->radius != 0.f && i->second->GetTrueDistance2d(x, y) < k->radius)
						{
							m_game.Log(2, _T("unit is casting spell:%s that player is around the unit, should avoid the unit"), entry->strSpellName);
							result = true;
							break;
						}
					}
				}
			}
		}
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::IsUnitMoving(const WoWGUID &unit)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(unit);
	if (i != m_units.end())
	{
		result = i->second->IsMoving();
	}
	m_cs.Unlock();
	return result;
}

uint32 CObjectManager::GetCastingSpell(const WoWGUID &unit, uint32 &start, uint32 &end)
{
	uint32 result = 0;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(unit);
	if (i != m_units.end())
	{
		result = i->second->castingSpell;
		start = i->second->castingStartTime;
		end = i->second->castingEndTime;
	}
	m_cs.Unlock();
	return result;
}
float CObjectManager::GetObjectDistance2D(const WoWGUID &guid1, const WoWGUID &guid2)
{
	float result = 0.f;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid1);
	map<WoWGUID, WoWObject *>::iterator j = m_objects.find(guid2);
	if (i != m_objects.end() && j != m_objects.end())
	{
		result = ((WorldObject *)i->second)->GetDistance2d((WorldObject *)j->second);
	}
	m_cs.Unlock();
	return result;
}

uint32  CObjectManager::GetObjectEntryId(const WoWGUID& id)
{
	uint32 result = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(id);
	if (i != m_objects.end())
	{
		result = i->second->m_objectData.EntryID;
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetGameObjectFlags(const WoWGUID& id)
{
	uint32 result = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(id);
	if (i != m_objects.end())
	{
		result = i->second->ToGameObject()->m_gameObjectData.Flags;
	}
	m_cs.Unlock();
	return result;
}
uint8 CObjectManager::GetGameObjectState(const WoWGUID& id)
{
	uint32 result = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(id);
	if (i != m_objects.end())
	{
		result = i->second->ToGameObject()->m_gameObjectData.State;
	}
	m_cs.Unlock();
	return result;
}
WoWGUID CObjectManager::GetUnitTarget(const WoWGUID &target)
{
	WoWGUID result;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(target);
	if (i != m_units.end())
		result = i->second->GetTarget();
	else
	{
		map<WoWGUID, WoWObject *>::iterator i = m_objects.find(target);
		if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
		{
			result = ((Player *)i->second)->GetTarget();
		}
	}
	m_cs.Unlock();
	return result;
}
int CObjectManager::GetUnitLevel(const WoWGUID &unit)
{
	int level = -1;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(unit);
	if (i != m_objects.end() && i->second->IsUnit())
	{
		level = i->second->ToUnit()->GetLevel();
	}
	m_cs.Unlock();
	return level;
}
uint64 CObjectManager::GetUnitMaxHealth(const WoWGUID& unit)
{
	int maxHealth = 0;
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(unit);
	if (i != m_objects.end() && i->second->IsUnit())
	{
		maxHealth = i->second->ToUnit()->GetMaxHealth();
	}
	m_cs.Unlock();
	return maxHealth;
}

bool CObjectManager::GetPlayerInfo(const WoWGUID &player, int &level, uint8 &klass)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(player);
	if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
	{
		result = true;
		level = ((Player *)i->second)->GetLevel();
		klass = ((Player *)i->second)->GetClass();
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::GetPlayerInfo2(const WoWGUID &player, bool &dead, bool &combat)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(player);
	if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
	{
		result = true;
		dead = ((Player*)i->second)->GetHealth() == 0 || (((Player*)i->second)->m_playerData.PlayerFlags & PLAYER_FLAGS_GHOST);
		combat = ((Player*)i->second)->HasUnitFlag(UNIT_FLAG_IN_COMBAT);
	}
	m_cs.Unlock();
	return result;
}

bool CObjectManager::IsDead(const WoWGUID &guid)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(guid);
	if (i != m_units.end())
		result = (i->second->m_objectData.DynamicFlags & UNIT_DYNFLAG_DEAD);
	else
	{
		map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
		if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
		{
			result = (((Player*)i->second)->GetHealth() == 0) || (((Player*)i->second)->m_playerData.PlayerFlags & PLAYER_FLAGS_GHOST);
		}
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::GetUnitHealth(const WoWGUID &guid, uint32 &health)
{
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(guid);
	bool result = (i != m_units.end());
	if (result)
		health = i->second->GetHealth();
	else
	{
		map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
		if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
		{
			result = true;
			health = ((Player *)i->second)->GetHealth();
		}
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::GetUnitMana(const WoWGUID &guid, uint32 &mana)
{
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(guid);
	bool result = (i != m_units.end());
	if (result)
		mana = i->second->GetPower();
	m_cs.Unlock();
	return result;
}

int CObjectManager::GetUnitHealthPercentage(const WoWGUID &target)
{
	int result = 100;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(target);
	if (i != m_units.end())
	{
		uint32 max = i->second->GetMaxHealth();
		if (max == 0)
			result = 0;
		else
			result = i->second->GetHealth() * 100 / max;
	}
	else
	{
		map<WoWGUID, WoWObject *>::iterator i = m_objects.find(target);
		if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
		{
			uint32 max = ((Player*)i->second)->GetMaxHealth();
			if (max == 0)
				result = 0;
			else
				result = ((Player*)i->second)->GetHealth() * 100 / max;
		}
	}
	m_cs.Unlock();
	return result;
}

int CObjectManager::GetUnitManaPercentage(const WoWGUID &target)
{
	int result = 100;
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(target);
	if (i != m_units.end())
	{
		int max = i->second->GetMaxPower();
		if (max != 0)
			result = i->second->GetPower() * 100 / max;
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::GetUnitPosition(const WoWGUID &guid, WorldPosition &pos, float *size, uint32 when, bool o)
{
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(guid);
	bool result = (i != m_units.end());
	if (result)
	{
		pos = i->second->GetRealPosition(m_game, when, o);
		if (size)
			*size = i->second->GetObjectSize();
	}
	else
	{
		map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
		if (i != m_objects.end() && i->second->isType(TYPEMASK_PLAYER))
		{
			result = true;
			pos = ((Player *)i->second)->GetRealPosition(m_game, when, o);
			if (size)
				*size = i->second->GetObjectSize();
		}
	}
	m_cs.Unlock();
	return result;
}

bool CObjectManager::GetObjectPosition(const WoWGUID &guid, WorldPosition &pos, float *size)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
	if (i != m_objects.end())
	{
		WorldObject* wo = dynamic_cast<WorldObject*>(i->second);
		if (wo)
		{
			pos = wo->GetPosition();
			if (size)
				*size = wo->GetObjectSize();
			result = true;
		}
	}
	m_cs.Unlock();
	return result;
}

bool CObjectManager::GetTransportPosition(const WoWGUID& guid, WorldPosition& pos, uint32& time, uint32* tonext)
{
	m_game.Log(2, _T("get transport position use time:%x"), time);

	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	bool result = false;
	if (i != m_objects.end() && i->second->GetTypeId() == TYPEID_GAMEOBJECT)
	{
		result = ((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_TRANSPORT;
		if (result)
			pos = ((GameObject*)i->second)->GetRealPosition(m_game, time, tonext);
		else if (((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT)
		{
			uint32 entry = ((GameObject*)i->second)->GetEntry();
			GameObjectTemplate* go = GetGameObjectTemplate(entry, guid, true);
			TransportTemplate* tt = go ? TransportTemplate::Load(go) : NULL;
			m_game.Log(2, _T("get transport position use server time:%x gen tick:%x"), ((GameObject*)i->second)->m_serverTime, ((GameObject*)i->second)->m_createTime);
			time = time == 0 ? ((GameObject*)i->second)->GetTime() : ((GameObject*)i->second)->GetTransportTime(time);
			m_game.Log(2, _T("get transport position use time:%x level:%x"), time, ((GameObject*)i->second)->m_gameObjectData.Level._value);

			if (tt)
			{
				tt->Aboarding(time, ((GameObject*)i->second)->m_gameObjectData.Level, m_game.GetMapID(), pos);
				//time = time % ((GameObject*)i->second)->m_gameObjectData.Level;
				result = true;
			}
		}
	}
	m_cs.Unlock();
	return result;
}

uint32 CObjectManager::GetTransportTime(const WoWGUID& guid)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	uint32 result = 0;
	if ((i != m_objects.end() && i->second->GetTypeId() == TYPEID_GAMEOBJECT && (((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_TRANSPORT || ((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT)))
	{
		result = ((GameObject*)i->second)->GetTime();
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetTransportCycleTime(const WoWGUID& guid, uint32 current)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	uint32 result = 0;
	if ((i != m_objects.end() && i->second->GetTypeId() == TYPEID_GAMEOBJECT && (((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_TRANSPORT || ((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT)))
	{
		result = ((GameObject*)i->second)->GetTransportTime(current);
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetTransportCreateCycleTime(const WoWGUID& guid)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	uint32 result = 0;
	if ((i != m_objects.end() && i->second->GetTypeId() == TYPEID_GAMEOBJECT && (((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_TRANSPORT || ((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT)))
	{
		result = ((GameObject*)i->second)->GetTransportCreateCycleTime();
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetTransportServerTime(const WoWGUID& guid)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	uint32 result = 0;
	if ((i != m_objects.end() && i->second->GetTypeId() == TYPEID_GAMEOBJECT && (((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_TRANSPORT || ((GameObject*)i->second)->GetGoType() == GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT)))
	{
		result = ((GameObject*)i->second)->m_serverTime;
	}
	m_cs.Unlock();
	return result;
}

void CObjectManager::WaitTransportTillStop(const WoWGUID& guid)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject*>::iterator i = m_objects.find(guid);
	if (i == m_objects.end())
	{
		m_cs.Unlock();
		return;
	}
	uint32 entry = ((GameObject*)i->second)->GetEntry();
	GameObjectTemplate* go = m_game.m_object.GetGameObjectTemplate(entry, i->first, true);
	uint32 gotype = ((GameObject*)i->second)->GetGoType();
	if (go)
	{

	}
	m_cs.Unlock();
	if (gotype == GAMEOBJECT_TYPE_TRANSPORT)
	{

	}
	else if (gotype == GAMEOBJECT_TYPE_MAP_OBJ_TRANSPORT)
	{
		TransportTemplate* tt = go ? TransportTemplate::Load(go) : NULL;
		if (!tt)
			return;
		WorldPosition pos;
		while (1)
		{
			uint32 time = GetTransportTime(guid);
			uint32 aboarding = tt->Aboarding(time, GetGameObjectLevel(guid), m_game.GetMapID(), pos);
			if (aboarding > 5000 && aboarding < 55000)
				return;
			Sleep(100);
		}
	}
}

bool CObjectManager::GetUnitFlag(const WoWGUID &guid, uint32 &flag, uint32 &flag2)
{
	m_cs.Lock();
	map<WoWGUID, Unit *>::iterator i = m_units.find(guid);
	bool result = (i != m_units.end());
	if (result)
	{
		flag = i->second->m_unitData.Flags;
		flag2 = i->second->m_unitData.Flags2;
	}
	m_cs.Unlock();
	return result;
}
bool CObjectManager::GetUnitFlags(const WoWGUID& guid, uint32& flag, uint32& flag2, uint32& flag3, uint32& npcflag, uint32& npcflag2, uint32& dyncFlags)
{
	m_cs.Lock();
	map<WoWGUID, Unit*>::iterator i = m_units.find(guid);
	bool result = (i != m_units.end());
	if (result)
	{
		flag = i->second->m_unitData.Flags;
		flag2 = i->second->m_unitData.Flags2;
		flag3 = i->second->m_unitData.Flags3;
		npcflag = i->second->m_unitData.NpcFlags[0];
		npcflag2 = i->second->m_unitData.NpcFlags[1];
		dyncFlags = i->second->m_objectData.DynamicFlags;
	}
	m_cs.Unlock();
	return result;

}

bool CObjectManager::IsFleeing(const WoWGUID& unit)
{
	bool result = false;
	m_cs.Lock();
	map<WoWGUID, Unit*>::iterator i = m_units.find(unit);
	if (i != m_units.end())
		result = i->second->HasUnitFlag(UNIT_FLAG_FLEEING);
	m_cs.Unlock();
	return result;
}

bool CObjectManager::GetObjectDynamicFlag(const WoWGUID &guid, uint32 &flag)
{
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(guid);
	bool result = (i != m_objects.end());
	if (result)
	{
		flag = i->second->m_objectData.DynamicFlags;
	}
	m_cs.Unlock();
	return result;
}
uint32 CObjectManager::GetAttackInfomation(const WoWGUID &target, const WorldPosition &from, float radius, float angle)
{
	return 0;
}

uint32 CObjectManager::GetAttackInfomation(const WoWGUID &target1, WoWGUID &other, const WorldPosition &from, list<float> &distances)
{
	uint32 result = 0;
	uint32 flags = 0;
	//QueryAllCreatureTemplates();
	m_cs.Lock();
	for (map<WoWGUID, Unit *>::iterator i = m_units.begin(); i != m_units.end(); i ++)
	{
		if (i->second->GetHealth() == 0
			|| !i->second->IsMonster()
			|| (((flags = i->second->m_objectData.DynamicFlags) & UNIT_DYNFLAG_TAPPED))
			|| (flags & UNIT_DYNFLAG_DEAD))
			continue;
		WoWGUID target = i->second->GetTarget();
		if ((target1.IsEmpty() || target == target1))
		{
			result ++;
			if (i->second->IsMeleeAttacker(m_game))
				distances.push_back(i->second->GetRealDistance2d(m_game, 0, from));
		}
		else if (!target.IsEmpty() && m_game.IsInParty(target))
			other = i->second->GetGUID();
	}
	m_cs.Unlock();
	return result;
}
float CObjectManager::MaxSpellRadius(const WoWGUID& target)
{
	float result = 0.f;
	m_cs.Lock();
	map<WoWGUID, Unit*>::iterator i = m_units.find(target);
	if (i != m_units.end())
	{
		uint32 entryId = i->second->GetEntry();
		map<uint32, float>::iterator ite = m_game.m_maxSpellRadius.find(entryId);
		if (ite == m_game.m_maxSpellRadius.end())
			result = i->second->maxSpellRadius;
		else
			result = ite->second;
	}
	m_cs.Unlock();
	return result;
}


//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////
void CObjectManager::OnSetSplineSpeed(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	float speed;
	uint8 movetype;
	packet >> guid >> speed;
	switch (cmd)
	{
	case SMSG_MOVE_SPLINE_SET_WALK_SPEED:
		movetype = MOVE_WALK;
		break;
	case SMSG_MOVE_SPLINE_SET_RUN_SPEED:
		movetype = MOVE_RUN;
		break;
	case SMSG_MOVE_SPLINE_SET_RUN_BACK_SPEED:
		movetype = MOVE_RUN_BACK;
		break;
	case SMSG_MOVE_SPLINE_SET_SWIM_SPEED:
		movetype = MOVE_SWIM;
		break;
	case SMSG_MOVE_SPLINE_SET_FLIGHT_SPEED:
		movetype = MOVE_FLIGHT;
		break;
	default:
		return;
	}
	m_cs.Lock();
    Unit* unit = (Unit *)Find(guid);
	if (unit)
		unit->SetSpeed(movetype, speed);
	m_cs.Unlock();

}

void CObjectManager::OnSetSpeed(OpcodeServer cmd, ByteBuffer &packet)
{
    float speed;
	uint8 movetype;
	uint32 unk;
	WorldPosition pos;
	MovementInfo mi(m_game, &pos);
    //static MovementStatusElements const speedVal = MSEExtraFloat;
	//ExtraMovementStatusElement extra(&speedVal);
	//ReadMovementInfo(cmd, packet, mi, &extra);
	switch (cmd)
	{
	case SMSG_MOVE_UPDATE_WALK_SPEED:
		movetype = MOVE_WALK;
		break;
	case SMSG_MOVE_UPDATE_RUN_SPEED:
		movetype = MOVE_RUN;
		break;
	case SMSG_MOVE_UPDATE_RUN_BACK_SPEED:
		movetype = MOVE_RUN_BACK;
		break;
	case SMSG_MOVE_UPDATE_SWIM_SPEED:
		movetype = MOVE_SWIM;
		break;
	case SMSG_MOVE_UPDATE_SWIM_BACK_SPEED:
		movetype = MOVE_SWIM_BACK;
		break;
	case SMSG_MOVE_UPDATE_TURN_RATE:
		movetype = MOVE_TURN_RATE;
		break;
	case SMSG_MOVE_UPDATE_FLIGHT_SPEED:
		movetype = MOVE_FLIGHT;
		break;
	case SMSG_MOVE_UPDATE_FLIGHT_BACK_SPEED:
		movetype = MOVE_FLIGHT_BACK;
		break;
	case SMSG_MOVE_UPDATE_PITCH_RATE:
		movetype = MOVE_PITCH_RATE;
		break;
	}

	packet >> mi;
	packet >> speed;

	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(mi.guid);
	if (i != m_objects.end() && i->second->IsUnit())
	{
		Unit* unit = dynamic_cast<Unit*>(i->second);
		if (unit)
		{
			unit->SetSpeed(movetype, speed);
			if (mi.guid.GetTypeId() != TYPEID_PLAYER && mi.guid.GetTypeId() != TYPEID_ACTIVE_PLAYER)
			{
				m_cs.Lock();
				m_game.m_monsterGrid.Update(unit, unit->GetPosition(), *mi.pos);
				m_cs.Unlock();
			}
			unit->SetPosition(mi.pos->x, mi.pos->y, mi.pos->z, mi.pos->o);
		}
    }
}
void CObjectManager::OnUpdateTeleport(OpcodeServer cmd, ByteBuffer &packet)
{
	WorldPosition pos;
	MovementInfo mi(m_game, &pos);
	mi.ReadMovementInfo(cmd, packet);
	uint32 forceCount;
	packet >> forceCount;

    bool HasWalkSpeed = packet.ReadBit();
    bool HasRunSpeed = packet.ReadBit();
    bool HasRunBackSpeed = packet.ReadBit();
    bool HasSwimSpeed = packet.ReadBit();
    bool HasSwimBackSpeed = packet.ReadBit();
    bool HasFlightSpeed = packet.ReadBit();
    bool HasFlightBackSpeed = packet.ReadBit();
    bool HasTurnRate = packet.ReadBit();
    bool HasPitchRate = packet.ReadBit();
	packet.ResetBits();

	for (uint32 i = 0; i < forceCount; i++)
	{
		WoWGUID id;
		uint32 TransportID;
		float x, y, z, Magnitude;
		float dx, dy, dz;
		packet >> id >> x >> y >> z;
		packet >> dx >> dy >> dz;
		packet >> TransportID >> Magnitude;
		uint32 type = packet.ReadBits(2);
		packet.ResetBits();
	}

	float speed;
	m_cs.Lock();
	map<WoWGUID, WoWObject *>::iterator i = m_objects.find(mi.guid);
	if (i != m_objects.end() && i->second->IsUnit())
	{
		Unit* unit = dynamic_cast<Unit*>(i->second);
		if (unit)
		{
			if (mi.guid.GetTypeId() != TYPEID_PLAYER && mi.guid.GetTypeId() != TYPEID_ACTIVE_PLAYER)
				m_game.m_monsterGrid.Update(unit, unit->GetPosition(), *mi.pos);
			unit->SetPosition(mi.pos->x, mi.pos->y, mi.pos->z, mi.pos->o);
			if (HasWalkSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_WALK, speed);
			}
			if (HasRunSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_RUN, speed);
			}
			if (HasRunBackSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_RUN_BACK, speed);
			}
			if (HasSwimSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_SWIM, speed);
			}
			if (HasSwimBackSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_SWIM_BACK, speed);
			}
			if (HasFlightSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_FLIGHT, speed);
			}
			if (HasFlightBackSpeed)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_FLIGHT_BACK, speed);
			}
			if (HasTurnRate)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_TURN_RATE, speed);
			}
			if (HasPitchRate)
			{
				packet >> speed;
				unit->SetSpeed(MOVE_PITCH_RATE, speed);
			}
		}
    }
	m_cs.Unlock();

}
void CObjectManager::OnTeleport(OpcodeServer cmd, ByteBuffer &packet)
{
    WoWGUID guid = ReadPackedGuid(packet);
	uint32 index, count, unk;
	uint8 PreloadWorld;
	WorldPosition pos;
	packet >> index >> pos >> PreloadWorld;
    bool HasTransport = packet.ReadBit();
    bool HasVehicleTeleport = packet.ReadBit();
	packet.ResetBits();

	// VehicleTeleport
	if (HasVehicleTeleport)
	{
		uint8 VehicleSeatIndex;
		packet >> VehicleSeatIndex;
		bool VehicleExitVoluntary = packet.ReadBit();
		bool VehicleExitTeleport = packet.ReadBit();
		packet.ResetBits();
	}
	if (HasTransport)
		WoWGUID transport = ReadPackedGuid(packet);

	if (guid == m_game.m_player.m_id)
	{
		m_cs.Lock();
		//m_game.m_player.GetPosition() = pos;
		//m_game.Log(2, _T("after teleport, player at pos x:%f, y:%f, z:%f, with o:%f"), m_game.m_player.GetPosition().x, m_game.m_player.GetPosition().y, m_game.m_player.GetPosition().z, m_game.m_player.GetPosition().o);
		m_game.m_map.Update(pos.x, pos.y, m_game.GetMapID());
		//as the root flag is not useful follow. we dont set it
		m_cs.Unlock();
		//m_game.m_player.OnSpeedChange(cmd, index, 0);
		m_game.m_player.m_movement.OnAckMessage(cmd, index, 0, *(uint32 *)&pos.x, *(uint32 *)&pos.y, *(uint32 *)&pos.z, *(uint32 *)&pos.o);
	}
}

void CObjectManager::OnForceSetSpeed(OpcodeServer cmd, ByteBuffer &packet)
{
    WoWGUID guid;
    uint32 index;
    float speed;
    uint8 movetype;

    switch(cmd)
    {
    case SMSG_MOVE_SET_WALK_SPEED:
        movetype = MOVE_WALK;
        break;
    case SMSG_MOVE_SET_RUN_SPEED:
        movetype = MOVE_RUN;
        break;
    case SMSG_MOVE_SET_RUN_BACK_SPEED:
        movetype = MOVE_RUN_BACK;
        break;
	case SMSG_MOVE_SET_SWIM_SPEED:
		movetype = MOVE_SWIM;
		break;
	case SMSG_MOVE_SET_FLIGHT_SPEED:
		movetype = MOVE_FLIGHT;
		break;
    default:
		movetype = MOVE_NONE;
        break;
    }

    guid = ReadPackedGuid(packet);
    packet >> index;
	
	if (cmd == SMSG_MOVE_ROOT ||
		cmd == SMSG_MOVE_UNROOT ||
		cmd == SMSG_MOVE_DISABLE_GRAVITY ||
		cmd == SMSG_MOVE_ENABLE_GRAVITY ||
		cmd == SMSG_MOVE_SET_CAN_FLY ||
		cmd == SMSG_MOVE_UNSET_CAN_FLY ||
		cmd == SMSG_MOVE_ENABLE_TRANSITION_BETWEEN_SWIM_AND_FLY ||
		cmd == SMSG_MOVE_DISABLE_TRANSITION_BETWEEN_SWIM_AND_FLY ||
		cmd == SMSG_MOVE_SET_ADV_FLYING_LAUNCH_SPEED_COEFFICIENT)
		speed = 0;
	else if (cmd == SMSG_MOVE_SET_WATER_WALK)
		*(uint32*)&speed = 0x3F800000;
	else if (cmd == SMSG_MOVE_SET_LAND_WALK)
		speed = 0;
	else 
	{
		packet >> speed;
		if (guid != m_game.m_player.m_id)
		{
			m_cs.Lock();
			Unit *unit = (Unit*)Find(guid);
			if (unit)
				unit->SetSpeed(movetype, speed);
			m_cs.Unlock();
		}
	}
	if (guid == m_game.m_player.m_id)
		m_game.m_player.OnSpeedChange(cmd, index, speed);
}


void CObjectManager::QueryObjectInfo(WoWObject *obj, const WoWGUID &guid, uint32 extra)
{
    if(obj)
    {
        switch(obj->GetTypeId())
        {
        case TYPEID_ITEM:
        case TYPEID_CONTAINER:
            {
				//ItemProto *proto = m_game.m_player.m_itemmanager.GetItemProto(obj->GetEntry());
                //if(proto)
                {
                }
                break;
            }
        case TYPEID_PLAYER:
            {
				GetPlayerName(guid);
				GetRealmName(extra);
                break;
            }
        case TYPEID_UNIT: // checked after player; this one here should cover creatures only
            {
				GetCreatureTemplate(obj->GetEntry(), false);
                break;
            }
        case TYPEID_GAMEOBJECT:
            {
                GetGameObjectTemplate(obj->GetEntry(), guid, false);
                break;
            }
        //case...
        }
    }
}

LPCTSTR CObjectManager::GetPlayerName(const WoWGUID &guid, bool wait)
{
	g_cs.Lock();
	map<WoWGUID, CString>::iterator i = g_playernames.find(guid);
	g_cs.Unlock();
	if (i == g_playernames.end()/* && m_game.m_world.m_bStartInitilaRequest*/)
	{
		ByteBuffer packet(13);
		packet << (uint32)1;
		WritePackedGuid(packet, guid);
		/*packet.WriteBit(1);//VirtualRealmAddress
		packet.WriteBit(0);//NativeRealmAddress
		packet.FlushBits();
		packet << realmid;*/
		if (wait)
		{
			m_game.m_action.Reset(CActionState::_QUERYPLAYERNAME);
			m_game.SendPacket(CMSG_QUERY_PLAYER_NAMES, packet, false);
			if (m_game.m_action.Lock())
			{
			}
			g_cs.Lock();
			i = g_playernames.find(guid);
			g_cs.Unlock();
		}
		else
			m_game.SendPacket(CMSG_QUERY_PLAYER_NAMES, packet, false);
	}
	return i != g_playernames.end() ? (LPCTSTR)i->second : NULL;
}
LPCTSTR CObjectManager::GetRealmName(uint32 id, bool wait)
{
	g_cs.Lock();
	map<uint32, CString>::iterator i = g_realmnames.find(id);
	g_cs.Unlock();
	if (i == g_realmnames.end() && m_game.m_world.m_bStartInitilaRequest)
	{
		ByteBuffer packet(4);
		packet << id;
		if (wait)
		{
			m_game.m_action.Reset(CActionState::_QUERYREALMNAME);
			m_game.SendPacket(CMSG_QUERY_REALM_NAME, packet, false);
			if (m_game.m_action.Lock())
			{
			}
			g_cs.Lock();
			i = g_realmnames.find(id);
			g_cs.Unlock();
		}
		else
			m_game.SendPacket(CMSG_QUERY_REALM_NAME, packet, false);
	}
	return i != g_realmnames.end() ? (LPCTSTR)i->second : NULL;
}
LPCTSTR CObjectManager::GetRealmName(const WoWGUID &player, bool wait)
{
	uint32 realmId = 0;
	m_cs.Lock();
	WoWObject *o = Find(player);
	if (o != NULL && o->isType(TYPEMASK_PLAYER))
		realmId = o->ToPlayer()->m_playerData.VirtualPlayerRealm;
	m_cs.Unlock();
	return realmId == 0 ? NULL : GetRealmName(realmId, wait);
}

#define MAX_DECLINED_NAME_CASES 5
void CObjectManager::OnNameQuery(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID player_guid, bnet_guid, account_guid, player_guid2;
	std::string name;
	uint8 race, gender, Class, level, Unused915;
	uint32 count = 0;
    packet >> count;
	for (uint32 i = 0; i < count; i++)
	{
		uint8 result;
		packet >> result;
		player_guid = ReadPackedGuid(packet);
		bool hasPlayerGuidLookupData = packet.ReadBit();
		bool hasThingy = packet.ReadBit();
		packet.ResetBits();
		if (hasPlayerGuidLookupData)
		{
			bool IsDeleted = packet.ReadBit();
			uint32 name_len = packet.ReadBits(6);
			uint32 count[MAX_DECLINED_NAME_CASES] = { 0 };
			std::string names[MAX_DECLINED_NAME_CASES];
			for (int i = 0; i < MAX_DECLINED_NAME_CASES; ++i)
				count[i] = packet.ReadBits(7);

			for (int i = 0; i < MAX_DECLINED_NAME_CASES; ++i)
				packet.read_string(names[i], count[i]);
			packet.ResetBits();

			account_guid = ReadPackedGuid(packet);
			bnet_guid = ReadPackedGuid(packet);
			player_guid2 = ReadPackedGuid(packet);
			uint64 GuildClubMemberID;
			packet >> GuildClubMemberID;
			uint32 realmId;
			packet >> realmId;

			packet >> race >> gender >> Class >> level >> Unused915;
			packet.read_string(name, name_len);
			wchar_t display[0x200] = { 0 };
			assert(MultiByteToWideChar(CP_UTF8, 0, name.c_str(), -1, display, sizeof(display)) != 0);
			g_cs.Lock();
			g_playernames[player_guid] = display;
			g_cs.Unlock();
			m_game.m_action.Unlock(CActionState::_QUERYPLAYERNAME);

		}
		if (hasThingy)
		{
			uint32 Unused1;
			WoWGUID Unused2;
			string Unused3;
			packet >> Unused1 >> Unused2;
			uint32 length = packet.ReadBits(7);
			packet.ResetBits();
			packet.read_string(Unused3, length);
		}


		if (player_guid == m_game.GetID())
		{
			//m_game.OnInitialRequestUpdate(cmd, packet);
		}
	}
}
void CObjectManager::OnRealmQuery(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 VirtualRealmAddress, len1, len2;
	uint8 LookupState;
	packet >> VirtualRealmAddress >> LookupState;
	if (LookupState != 0)
		return;
	bool IsLocal = packet.ReadBit();
	bool IsInternalRealm = packet.ReadBit();
	len1 = packet.ReadBits(8);
	len2 = packet.ReadBits(8);
	packet.ReadBit();
	string realmName;
	string realmNameNormalized;
	packet.read_string(realmName, len1);
	packet.read_string(realmNameNormalized, len2);
	wchar_t display[0x200] = { 0 };
	assert(MultiByteToWideChar(CP_UTF8, 0, realmName.c_str(), -1, display, sizeof(display)) != 0);
	g_cs.Lock();
	g_realmnames[VirtualRealmAddress] = display;
	g_cs.Unlock();
	m_game.m_action.Unlock(CActionState::_QUERYPLAYERNAME);
}

CCriticalSection CObjectManager::g_cs;
map<uint32, CreatureTemplate> CObjectManager::g_creaturetemplates;	
map<uint32, GameObjectTemplate> CObjectManager::g_gameobjecttemplates;	
map<WoWGUID, CString> CObjectManager::g_playernames;
map<uint32, CString> CObjectManager::g_realmnames;
CreatureTemplate *CObjectManager::GetCreatureTemplate(uint32 entry, bool wait)
{
	CreatureTemplate *result = NULL;
	g_cs.Lock();
	map<uint32, CreatureTemplate>::iterator i = g_creaturetemplates.find(entry);
	if (i != g_creaturetemplates.end())
	{
		if (i->second.entry == -1 && !wait)
		{
			g_cs.Unlock();
			return NULL;
		}
		result = &i->second;
	}
	g_cs.Unlock();
	if (result == NULL || (wait && result->entry == -1))
	{
		ByteBuffer packet(12);
		packet << entry;// << guid;
		if (wait)
		{
			m_game.m_action.Reset(CActionState::_QUERYCREATURETEMPLATE, entry);
			m_game.SendPacket(CMSG_QUERY_CREATURE, packet);
			if (m_game.m_action.Lock())
			{
			}
			g_cs.Lock();
			i = g_creaturetemplates.find(entry);
			if (i != g_creaturetemplates.end())
				result = &i->second;
			g_cs.Unlock();
		}
		else
		{
			g_cs.Lock();
			g_creaturetemplates[entry].entry = -1;
			m_game.SendPacket(CMSG_QUERY_CREATURE, packet);
			g_cs.Unlock();
		}
	}
	return result;
}
GameObjectTemplate *CObjectManager::GetGameObjectTemplate(uint32 entry, const WoWGUID &guid, bool wait)
{
	GameObjectTemplate *result = NULL;
	g_cs.Lock();
	map<uint32, GameObjectTemplate>::iterator i = g_gameobjecttemplates.find(entry);
	if (i != g_gameobjecttemplates.end())
	{
		if (i->second.entry == -1 && !wait)
		{
			g_cs.Unlock();
			return NULL;
		}
		result = &i->second;
	}
	g_cs.Unlock();
	if (result == NULL || (wait && result->entry == -1))
	{
		ByteBuffer packet(12);
		packet << entry;
		WritePackedGuid(packet, guid);
		if (wait)
		{
			m_game.m_action.Reset(CActionState::_QUERYGAMEOBJECTTEMPLATE, entry);
			m_game.SendPacket(CMSG_QUERY_GAME_OBJECT, packet);
			if (m_game.m_action.Lock())
			{
			}
			g_cs.Lock();
			i = g_gameobjecttemplates.find(entry);
			if (i != g_gameobjecttemplates.end())
				result = &i->second;
			g_cs.Unlock();
		}
		else
		{
			g_cs.Lock();
			g_gameobjecttemplates[entry].entry = -1;
			m_game.SendPacket(CMSG_QUERY_GAME_OBJECT, packet);
			g_cs.Unlock();
		}
	}
	return result;
}

struct CreatureXDisplay
{
	uint32 CreatureDisplayID = 0;
	float Scale = 1.0f;
	float Probability = 1.0f;
};
struct CreatureDisplayStats
{
	float TotalProbability = 0.0f;
	std::vector<CreatureXDisplay> CreatureDisplay;
};

void CObjectManager::OnCreatureQuery(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 entry;
    packet >> entry;
	g_cs.Lock();
	map<uint32, CreatureTemplate>::iterator i = g_creaturetemplates.find(entry);
	if (i == g_creaturetemplates.end())
	{
		g_creaturetemplates[entry] = CreatureTemplate();
		i = g_creaturetemplates.find(entry);
	}
	CreatureTemplate *ct = &i->second;
    std::string s;
    //uint32 unk;
    float unkf;
    ct->entry = entry;

	if (!packet.ReadBit()) // last bit marks that entry is invalid / does not exist on server side
	{
		g_cs.Unlock();
		m_game.m_action.Unlock(CActionState::_QUERYCREATURETEMPLATE);
		return;
	}
	packet.ResetBits();

	uint32 length = packet.ReadBits(11);
    uint32 count = packet.ReadBits(11);        // Quest items
    uint32 icon = packet.ReadBits(6);
	bool Civilian = packet.ReadBit();
	ct->RacialLeader = packet.ReadBit();
	uint32 lengths[8];
	std::string names[8];
	int name_index = -1;
    for (int i = 0; i < 8; i++)
    {
		lengths[i] = packet.ReadBits(11);//female,male                       // Name2, ..., name8
    }
	packet.ResetBits();
	for (int i = 0; i < 8; i ++)
	{
		if (lengths[i] > 1)
		{
			packet.read_string(names[i], lengths[i]);
			if (name_index == -1)
				name_index = i;
		}
	}
	packet >> ct->flag1;                     // Flags
	packet >> ct->flag2;                    // Flags2
    packet >> ct->type;                           // CreatureType.dbc
    packet >> ct->family;                         // CreatureFamily.dbc
    packet >> ct->rank;                           // Creature Rank (elite, boss, etc)
	uint32 PetSpellDataID;
	packet >> PetSpellDataID;
	packet >> ct->killCredit[0];                  // New in 3.1, kill credit
	packet >> ct->killCredit[1];                  // New in 3.1, kill credit
	uint32 size = packet.read<uint32>();
	CreatureDisplayStats displaystats;
	packet >> displaystats.TotalProbability;
	for (uint32 i = 0; i < size; i++)
	{
		CreatureXDisplay xdisplay;
		packet >> xdisplay.CreatureDisplayID >> xdisplay.Scale >> xdisplay.Probability;
	}

	packet >> ct->modHealth;                       // Hp modifier
	packet >> ct->modMana;                         // Mana modifier

	uint32 questItems, RequiredExpansion, VignetteID, Class, WidgetSetID, WidgetSetUnitConditionID;
	float FadeRegionRadius;
	packet >> questItems;
    packet >> ct->movementId;                     // CreatureMovementInfo.dbc
    packet >> ct->expansion;                      // Expansion Required
	packet >> RequiredExpansion;
	packet >> VignetteID;
	packet >> ct->Class;
	//packet >> FadeRegionRadius;
	uint32 CreatureDifficultyID;
	packet >> CreatureDifficultyID;
	packet >> WidgetSetID;
	packet >> WidgetSetUnitConditionID;

    if (length > 1)
		packet.read_string(ct->subname, length);
	if (count > 1)
		packet.read_string(ct->name, count);
	if (icon > 1)
		packet.read_string(ct->directions, icon);// "Directions" for guard, string for Icons 2.3.0

	memset(ct->questItems, 0, sizeof(ct->questItems));
    for (uint32 i = 0; i < questItems; ++i)
        packet >> ct->questItems[i];              // ItemId[6], quest drop

	if (ct->name.length() == 0)
	{
		if (name_index != -1)
			ct->name = names[name_index];
	}
	wchar_t display[0x200] = {0};
	int lllength = MultiByteToWideChar(CP_UTF8, 0, ct->name.c_str(), -1, display, sizeof(display));
	assert(lllength != 0);
	ct->strName = display;
	lllength = MultiByteToWideChar(CP_UTF8, 0, ct->subname.c_str(), -1, display, sizeof(display));
	assert(lllength != 0);
	ct->strSubname = display;
	g_cs.Unlock();

	m_game.m_action.Unlock(CActionState::_QUERYCREATURETEMPLATE);
}

void CObjectManager::OnGameobjectQuery(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
    uint32 entry, size;
	uint8 count;
	packet >> entry >> guid;
	bool allow = packet.ReadBit();
	packet.ResetBits();
	if (!allow)
	{
		m_game.m_action.Unlock(CActionState::_QUERYGAMEOBJECTTEMPLATE);
		return;
	}
	g_cs.Lock();
	map<uint32, GameObjectTemplate>::iterator i = g_gameobjecttemplates.find(entry);
	if (i == g_gameobjecttemplates.end())
	{
		g_gameobjecttemplates[entry] = GameObjectTemplate();
		i = g_gameobjecttemplates.find(entry);
	}
	GameObjectTemplate *go = &i->second;
    std::string other_names, icon;

	packet >> size;//data size
	if (size == 0)
	{
		g_cs.Unlock();
		m_game.m_action.Unlock(CActionState::_QUERYGAMEOBJECTTEMPLATE);
		return;
	}

    go->entry = entry;
    packet >> go->type;
    packet >> go->displayId;
    packet >> go->name;
 	wchar_t display[0x200] = {0};
	int length = MultiByteToWideChar(CP_UTF8, 0, go->name.c_str(), -1, display, sizeof(display));
	assert(length != 0);
	go->strName = display;
	packet >> other_names; // name1
    packet >> other_names; // name2
    packet >> other_names; // name3 (all unused)

    packet >> icon;
    packet >> go->castBarCaption;
    packet >> go->unk1;
    for(uint32 i = 0; i < GAMEOBJECT_DATA_FIELDS; i++)
        packet >> go->raw.data[i];
    packet >> go->size;
	packet >> count;
    for(uint32 i = 0; i < count; i++)
        packet >> go->questItems[i];
	packet >> go->RequiredLevel;//expansion

	g_cs.Unlock();

	m_game.m_action.Unlock(CActionState::_QUERYGAMEOBJECTTEMPLATE);
}

void CObjectManager::OnMonsterMove(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
    guid = ReadPackedGuid(packet);

	m_cs.Lock();
	Unit *unit = dynamic_cast<Unit *>(Find(guid));
	if (unit)
	{
		WorldPosition from = unit->GetPosition();
		unit->OnMonsterMove(m_game, cmd, packet);
		//m_game.Log(2, _T("move spline flags:%x"), unit->path.splineFlags);
		if (unit->IsCreature() && guid.GetTypeId() != TYPEID_PLAYER && guid.GetTypeId() != TYPEID_ACTIVE_PLAYER)
			m_game.m_monsterGrid.Update(unit, from, unit->GetPosition());

		if (guid == m_game.GetID() && unit->m_nSplineId)
		{
			//add m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE condition because this packet sent before allowmove packet(SMSG_CONTROL_UPDATE)
			//need record it down
			if (m_game.m_hClientThread && ((m_game.m_player.m_movement.AllowMove() && !m_game.m_action.IsPending()) || m_game.m_action.m_type == CActionState::_TAXI_ACTIVATE))
			{
				//this message is necessary after out of control
				WorldPosition wpos;
				if (unit->path.splineFlags & TransportEnter)
				{
					WorldPosition pos(unit->path.from.x, unit->path.from.y, unit->path.from.z);
					m_game.m_player.m_movement.ChangeTransport(unit->TransportGUID, unit->path.splineFlags & TransportEnter, unit->VehicleSeat, pos);
					pos.x = unit->path.nodes.rbegin()->x;
					pos.y = unit->path.nodes.rbegin()->y;
					pos.z = unit->path.nodes.rbegin()->z;
					if (unit->FaceDirection != 0.f)
						pos.o = unit->FaceDirection;
					m_game.m_player.UpdateTransportPos(pos);
				}
				else if (unit->path.splineFlags & TransportExit)
					m_game.m_player.m_movement.ChangeTransport(unit->TransportGUID, false, unit->VehicleSeat, unit->GetPosition());
				if ((unit->path.start <= GetWoWTickCount() + unit->path.time && unit->path.nodes.size() > 0) && !(unit->path.splineFlags & TransportEnter))
				{
					//Sleep(GetWoWTickCount() + unit->path.time - unit->path.start);//any good solutions?
					//WorldPosition &pos = unit->GetPosition();
					wpos.x = unit->path.nodes.rbegin()->x;
					wpos.y = unit->path.nodes.rbegin()->y;
					wpos.z = unit->path.nodes.rbegin()->z;
					if (unit->FaceDirection != 0.f)
						wpos.o = unit->FaceDirection;
				}
				m_game.m_player.m_movement.OnAckMessage(cmd, unit->m_nSplineId, 0.f, *(uint32 *)&wpos.x, *(uint32 *)&wpos.y, *(uint32 *)&wpos.z, *(uint32 *)&wpos.o);//after this, maybe we will still receive SMSG_MONSTER_MOVE/spline msg, and if so, how to handle?
			}
		}
	}
	m_cs.Unlock();
}

void CObjectManager::OnSplineRoot(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID monster;
	packet >> monster;
	if (m_game.m_player.m_player && monster == m_game.m_player.m_player->TransportGUID && !monster.IsEmpty())//this means the transport stop, and we need update the spline pos at the transport
	{
		WorldPosition pos(m_game.m_player.m_player->path.nodes.begin()->x, m_game.m_player.m_player->path.nodes.begin()->y, m_game.m_player.m_player->path.nodes.begin()->z, m_game.m_player.m_player->FaceDirection);
		m_game.m_player.UpdateTransportPos(pos);
	}
}
void CObjectManager::OnSetCollisionHeight(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	packet >> guid;
	if (m_game.GetID() != guid)
		return;
	uint32 index, mountId, ScaleDuration;
	uint8 reason;
	float scale, height;
	packet >> index >> height >> scale;
	packet >> reason;
	packet >> mountId >> ScaleDuration;
	m_game.m_player.m_movement.OnSetCollisionHeight(SMSG_MOVE_SET_COLLISION_HEIGHT, index, height, scale, mountId, reason);
}
void CObjectManager::OnSetVehicleRecId(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	packet >> guid;
	if (m_game.GetID() != guid)
		return;
	uint32 index, recId;
	packet >> index >> recId;
	m_game.m_player.m_movement.OnAckMessage(SMSG_MOVE_SET_VEHICLE_REC_ID, index, 0.f, recId, 0);
}

void CObjectManager::OnPlayerMove(OpcodeServer cmd, ByteBuffer &packet)
{
    WoWGUID guid = ReadPackedGuid(packet);
	m_cs.Lock();
	WoWObject *p = (WoWObject *)Find(guid);
	if (p && (p->GetTypeId() == TYPEID_ACTIVE_PLAYER || p->GetTypeId() == TYPEID_PLAYER))
	{
		packet.rpos(0);
		MovementInfo *mi = ((Player *)p)->m_mi;
		mi->ReadMovementInfo(cmd, packet);
		//m_game.Log(5, "player at position:%f %f %f o:%f flags:%d", mi->pos->x, mi->pos->y, mi->pos->z, mi->pos->o, mi->flags);
	}
	//else
	//	m_game.Log(2, "Player Move: not found the player via the UUID");
	m_cs.Unlock();
}

ByteBuffer& operator>>(ByteBuffer& data, ContentTuningParams& contentTuningParams);

void CObjectManager::OnAuraUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
    bool all = packet.ReadBit();
	uint32 count = packet.ReadBits(9);
	//uint32 count = packet.ReadBits(countbits);
	packet.ResetBits();
	uint32 ticks = GetWoWTickCount();
	//list<Aura> auras;
	ASSERT(count < 129);
	Aura auras[128];
	for (uint32 i = 0; i < count; ++i)
	{
		Aura& aura = auras[i];
		packet >> aura.slot;

		aura.has = packet.ReadBit();
		packet.ResetBits();
		if (aura.has)
		{
			WoWGUID castId = ReadPackedGuid(packet);
			packet >> aura.id >> aura.SpellXSpellVisualID >> aura.flags >> aura.ActiveFlags >> aura.level >> aura.charges >> aura.ContentTuningID;

			bool hasCastUnit = packet.ReadBit();
			bool hasDuration = packet.ReadBit();
			bool hasRemaining = packet.ReadBit();
			bool hasTimeMod = packet.ReadBit();
			aura.count = packet.ReadBits(6);
			aura.effCount = packet.ReadBits(6);

			bool hasContentTuning = packet.ReadBit();
			packet.ResetBits();
			if (hasContentTuning)
			{
				ContentTuningParams ctp;
				packet >> ctp;
			}
			if (hasCastUnit)
				aura.guid = ReadPackedGuid(packet);
			aura.duration = hasDuration ? packet.read<uint32>() : 0;
			aura.maxduration = hasRemaining ? packet.read<uint32>() : 0;
			if (hasTimeMod)
			{
				float timemode;
				packet >> timemode;
			}

			for (uint32 j = 0; j < aura.count; ++j)
			{
				float Float15;
				packet >> Float15;
			}
			for (uint32 j = 0; j < aura.effCount; ++j)
			{
				float EffectValue;
				packet >> EffectValue;
				//aura.effects.push_back(EffectValue);
				if (j < 3)
					aura.effects[j] = EffectValue;
			}
		}
		//auras.push_back(aura);
	}
    WoWGUID guid = ReadPackedGuid(packet);

	m_cs.Lock();
	Unit *unit = (Unit *)Find(guid);
	if (unit)
	{
		unit->OnAuraUpdate(m_game, all, auras, count);
		//check for player avoid units, if have, interrupt current casting
		list<string> auraNames;
		//for (list<Aura>::iterator i = auras.begin(); i != auras.end(); i++)
		for (int i = 0; i < count; i++)
		{
			if (!auras[i].has)
				continue;
			if (auras[i].id >= DBStore::g_instance.m_SpellStore.GetNumRows())
				continue;
			_SpellEntry &spellentry = DBStore::g_instance.m_spells[auras[i].id];
			if (!spellentry.spell_entry)
				continue;
			auraNames.push_back((string)spellentry.strSpellName);
		}
		if (auraNames.size() > 0 && m_game.m_player.IsUnitAtAvoidState(guid, unit->GetEntry(), auraNames))
		{
			m_game.Log(5, _T("unit is in special state, should interrupt current casting"));
			m_game.m_player.m_spellMgr.InterruptCurrentCasting();
		}
	}
	m_cs.Unlock();
	//if (guid == m_game.m_player.m_id && all)
	//	m_game.OnPlayerAuraUpdate();
}

float const DEFAULT_COLLISION_HEIGHT = 2.03128f; // Most common value in dbc
float Unit::GetCollisionHeight() const
{
	float scaleMod = m_objectData.Scale; // 99% sure about this

	//if (IsMounted())
	if (GetMountDisplayId())
	{
		if (CreatureDisplayInfoEntry const* mountDisplayInfo = DBStore::g_instance.m_CreatureDisplayInfoStore.LookupEntry(GetMountDisplayId()))
		{
			if (CreatureModelDataEntry const* mountModelData = DBStore::g_instance.m_CreatureModelDataStore.LookupEntry(mountDisplayInfo->ModelID))
			{
				CreatureDisplayInfoEntry const* displayInfo = DBStore::g_instance.m_CreatureDisplayInfoStore.AssertEntry(GetDisplayId());
				CreatureModelDataEntry const* modelData = DBStore::g_instance.m_CreatureModelDataStore.AssertEntry(displayInfo->ModelID);
				float const collisionHeight = scaleMod * (mountModelData->MountHeight + modelData->CollisionHeight * modelData->ModelScale * displayInfo->CreatureModelScale * 0.5f);
				return collisionHeight == 0.0f ? DEFAULT_COLLISION_HEIGHT : collisionHeight;
			}
		}
	}

	//! Dismounting case - use basic default model data
	CreatureDisplayInfoEntry const* displayInfo = DBStore::g_instance.m_CreatureDisplayInfoStore.AssertEntry(GetDisplayId());
	CreatureModelDataEntry const* modelData = DBStore::g_instance.m_CreatureModelDataStore.AssertEntry(displayInfo->ModelID);

	float const collisionHeight = scaleMod * modelData->CollisionHeight * modelData->ModelScale * displayInfo->CreatureModelScale;
	return collisionHeight == 0.0f ? DEFAULT_COLLISION_HEIGHT : collisionHeight;
}

BOOL Unit::IsMeleeAttacker(CGame& game)
{
	/*
	//if (m_unitData.Flags2._value & UNIT_FLAG2_REGENERATE_POWER)
	//	return TRUE;
	Powers powers = GetPowerType();
	if (powers != POWER_MANA)
		return TRUE;
	//return GetClass() == CLASS_PALADIN;
	return FALSE;*/
	float radius = 0.f;
	uint32 entryId = GetEntry();
	map<uint32, float>::iterator ite = game.m_maxSpellRadius.find(entryId);
	if (ite == game.m_maxSpellRadius.end())
		radius = maxSpellRadius;
	else
		radius = ite->second;
	return radius <= 5.f;

}
BOOL Unit::IsFlagAttackable(uint32 flag1)
{
	if ((flag1 & UNIT_FLAG_NOT_SELECTABLE) || (flag1 & UNIT_FLAG_NON_ATTACKABLE) || (flag1 & UNIT_FLAG_NOT_ATTACKABLE_1) || (flag1 & UNIT_FLAG_IMMUNE_TO_PC))//not attackable
		return FALSE;
	if (flag1 & UNIT_FLAG_RENAME)//monster before 3# boss@Deadmines Defias watcher or Defias Reaper
		return FALSE;
	else if (HasUnitFlag2(UNIT_FLAG2_UNK1))// Hide unit model
		return FALSE;
	FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(m_unitData.FactionTemplate);
	if (!ft || (ft->FactionGroup & FACTION_MASK_MONSTER))
		return true;
	if ((m_unitData.NpcFlags[0] & (~(UNIT_NPC_FLAG_SPIRITHEALER | UNIT_NPC_FLAG_SPIRITGUIDE))) != 0)
	// in case of quest 1249, i need defeat quest giver npc 4962 Tapoke "Slim" Jahn
		return FALSE;
	return true;
}
BOOL Unit::WillAttackMe(uint32 dynflag, uint32 unitflag)
{
	if (GetHealth() == 0)
		return FALSE;
	if (dynflag & UNIT_DYNFLAG_DEAD)
		return FALSE;
	FactionTemplateEntry const* ft = CObjectManager::GetFactionTemplate(m_unitData.FactionTemplate);
	return IsFlagAttackable(unitflag) && IsMonster(ft) && IsHostile(ft) && GetTarget().IsEmpty() && !IsInCombat();
}

void Unit::OnAuraUpdate(CGame& game, bool update_all, Aura* auras, int count)// list<Aura>& auras)
{
	if (update_all)
		_auraCount = 0;//_auras.clear();
	for (int itr = 0; itr < count; itr++)
    {
		Aura& aura = auras[itr];//*itr;
		if (aura.has && aura.id)
		{
			if (aura.id < DBStore::g_instance.m_SpellStore.GetNumRows())
				aura.entry = &DBStore::g_instance.m_spells[aura.id];
			else
				aura.entry = 0;
		}
		bool slotfound = false;
		for (int i = 0; i < _auraCount; i ++)
		{
			if (_auras[i].slot == aura.slot)
			{
				if (!aura.has && _auras[i].id == game.m_action.m_nMagic && GetGUID() == game.GetID())
					game.m_action.Unlock(CActionState::_WAITAURA_REMOVE);
				//aura.id = _auras[i].id;//for OnAuraUpdate use
				//_auras.erase(i);
				_auras[i] = aura;
				slotfound = true;
				break;
			}
		}
		if (aura.has && aura.id != 0)
		{
			if (!slotfound)
			{
				int index = 0;
				for (; index < _auraCount; index++)
				{
					if (!_auras[index].has || _auras[index].id == 0)
						break;
					if (_auras[index].slot == aura.slot)
						break;
				}
				_auras[index] = aura;
				if (index == _auraCount)
					_auraCount++;
				ASSERT(_auraCount <= 128);
			}
			if (aura.id == game.m_action.m_nMagic && GetGUID() == game.GetID())
				game.m_action.Unlock(CActionState::_WAITAURA);

			if (GetGUID() == game.GetID())
			{
				//for (int i = 0; i < _auraCount; i++)
				{
					//Aura& aura = _auras[i];
					game.m_player.m_spellMgr.OnAuraUpdate(aura);
				}
			}

		}
	}
}

void CObjectManager::OnTotemCreated(OpcodeServer cmd, ByteBuffer &packet)
{
	Aura totem;
	uint64 guid;
	packet >> totem.slot >> guid >> totem.duration >> totem.id;
	totem.entry = CPlayer::GetSpellEntry(totem.id);
	m_cs.Lock();
	m_totems[guid] = totem;
	m_cs.Unlock();
}
void CObjectManager::OnGameObjectAnim(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	uint32 CustomAnim;
	packet >> CustomAnim;
	bool PlayAsDespawn = packet.ReadBit();
	WoWObject *object = Find(guid);
	if (object && object->ToGameObject()->m_gameObjectData.CreatedBy._value == m_game.GetID())
		m_game.m_action.Unlock64(CActionState::_FISHING, guid._low);
}
