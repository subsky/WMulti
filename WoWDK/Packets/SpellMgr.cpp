#include "../stdafx.h"
#include "SpellMgr.h"
#include "../Game.h"
#include "../Player.h"
#include "../DataStores/DBStore.h"

/////////////////////////////////////////////////////////
////
/////////////////////////////////////////////////////////
ByteBuffer& operator<<(ByteBuffer& data, CancelAura const& aura)
{
	data << aura.SpellID << aura.CasterGUID;
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, PetCancelAura const& aura)
{
	data << aura.PetGUID << aura.SpellID;
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, CancelChannelling const& cancel)
{
	data << cancel.ChannelSpell << cancel.Reason;
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, CategoryCooldownInfo& category)
{
	uint32 size;
	data >> size;
	for (uint32 i = 0; i < size; i++)
	{
		CategoryCooldown cooldown;
		data >> cooldown.category >> cooldown.cooldown;
		category.CategoryCooldowns.push_back(cooldown);
	}
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, SendKnownSpells& spells)
{
	spells.InitialLogin = data.ReadBit();
	uint32 known, favorite, spell;
	data >> known >> favorite;
	for (uint32 i = 0; i < known; i++)
	{
		data >> spell;
		spells.KnownSpells.push_back(spell);
	}
	for (uint32 i = 0; i < favorite; i++)
	{
		data >> spell;
		spells.FavoriteSpells.push_back(spell);
	}
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, UpdateActionButtons& buttons)
{
	data.read((uint8*)buttons.ActionButtons.data(), buttons.ActionButtons.size() * sizeof(uint64));
	data >> buttons.Reason;
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, SetActionButton const& button)
{
	data << button.Action << button.Index;
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, SendUnlearnSpells & spells)
{
	uint32 size, spell;
	data >> size;
	for (uint32 i = 0; i < size; i++)
	{
		data >> spell;
		spells.Spells.push_back(spell);
	}
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, ContentTuningParams& contentTuningParams)
{
	data >> int16(contentTuningParams.PlayerLevelDelta);
	data >> uint16(contentTuningParams.PlayerItemLevel);
	//data >> uint16(contentTuningParams.TargetItemLevel);
	data >> uint16(contentTuningParams.ScalingHealthItemLevelCurveID);
	data >> uint8(contentTuningParams.TargetLevel);
	data >> uint8(contentTuningParams.Expansion);
	data >> uint8(contentTuningParams.TargetMinScalingLevel);
	data >> uint8(contentTuningParams.TargetMaxScalingLevel);
	data >> (uint8&)(contentTuningParams.TargetScalingLevelDelta);
	uint8 unknown;
	data >> unknown;
	contentTuningParams.Type = data.ReadBits(4);
	contentTuningParams.ScalesWithItemLevel = data.ReadBit();
	data.ResetBits();
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, AuraDataInfo& auraData)
{
	data >> auraData.CastID;
	data >> int32(auraData.SpellID);
	data >> int32(auraData.SpellXSpellVisualID);
	data >> uint8(auraData.Flags);
	data >> uint32(auraData.ActiveFlags);
	data >> uint16(auraData.CastLevel);
	data >> uint8(auraData.Applications);
	data >> int32(auraData.ContentTuningID);
	bool isCastUnit = data.ReadBit();
	bool isDuration = data.ReadBit();
	bool isRemaining = data.ReadBit();
	bool isTimeMod = data.ReadBit();
	uint32 pointSize = data.ReadBits(6);
	uint32 EstimatedPointsSize = data.ReadBits(6);
	bool isContentTuning = data.ReadBit();

	if (isContentTuning)
		data >> *auraData.ContentTuning;

	if (isCastUnit)
		data >> *auraData.CastUnit;

	if (isDuration)
		data >> (uint32&)(*auraData.Duration);

	if (isRemaining)
		data >> (uint32&)(*auraData.Remaining);

	if (isTimeMod)
		data >> (float&)(*auraData.TimeMod);

	if (pointSize)
		data.read((uint8*)auraData.Points.data(), auraData.Points.size() * sizeof(float));

	if (EstimatedPointsSize)
		data.read((uint8*)auraData.EstimatedPoints.data(), auraData.EstimatedPoints.size() * sizeof(float));

	return data;
}

ByteBuffer& operator>>(ByteBuffer& data, AuraInfo& aura)
{
	data >> aura.Slot;
	data.WriteBit(aura.AuraData.is_initialized());
	data.FlushBits();

	if (aura.AuraData)
		data >> *aura.AuraData;

	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, AuraUpdate& aura)
{
	aura.UpdateAll = data.ReadBit();
	uint32 size = data.ReadBits(9);
	for (uint32 i = 0; i < size; i++)
	{
		AuraInfo info;
		data >> info;
		aura.Auras.push_back(info);
	}
	data >> aura.UnitGUID;
	return data;
}

ByteBuffer& operator<<(ByteBuffer& buffer, Optional<TargetLocation> const& location)
{
	buffer << location->Transport;
	buffer << location->Location.x;
	buffer << location->Location.y;
	buffer << location->Location.z;
	return buffer;
}

ByteBuffer& operator<<(ByteBuffer& data, SpellTargetData const& spellTargetData)
{
	data.WriteBits(spellTargetData.Flags, 28);
	data.WriteBit(spellTargetData.SrcLocation.is_initialized());
	data.WriteBit(spellTargetData.DstLocation.is_initialized());
	data.WriteBit(spellTargetData.Orientation.is_initialized());
	data.WriteBit(spellTargetData.MapID.is_initialized());
	data.WriteBits(spellTargetData.Name.size(), 7);
	data.FlushBits();

	data << spellTargetData.Unit;
	data << spellTargetData.Item;

	if (spellTargetData.SrcLocation)
		data << *spellTargetData.SrcLocation;

	if (spellTargetData.DstLocation)
		data << *spellTargetData.DstLocation;

	if (spellTargetData.Orientation)
		data << *spellTargetData.Orientation;

	if (spellTargetData.MapID)
		data << *spellTargetData.MapID;

	data.write_string(spellTargetData.Name);

	return data;
}

ByteBuffer& operator>>(ByteBuffer& buffer, MissileTrajectoryRequest& trajectory)
{
	buffer >> trajectory.Pitch;
	buffer >> trajectory.Speed;
	return buffer;
}
ByteBuffer& operator<<(ByteBuffer& buffer, MissileTrajectoryRequest const& trajectory)
{
	buffer << trajectory.Pitch;
	buffer << trajectory.Speed;
	return buffer;
}

ByteBuffer& operator<<(ByteBuffer& buffer, SpellCastRequest& request)
{
	uint32 optionalReagentCount = 0, optionalCurrenciesCount = 0, RemovedModificationsCount = 0;
	buffer << request.CastID;
	buffer << request.Misc[0];
	buffer << request.Misc[1];
	buffer << request.SpellID;
	buffer << request.SpellXSpellVisualID;
	buffer << request.MissileTrajectory;
	buffer << request.CraftingNPC;
	buffer << optionalReagentCount << optionalCurrenciesCount << RemovedModificationsCount;
#ifdef ERA
	uint8 CraftingFlags = 0;
	buffer << CraftingFlags;
#endif
	buffer.WriteBits(request.SendCastFlags, 5);
	buffer.WriteBit(request.MoveUpdate.is_initialized());
	buffer.WriteBits(request.Weight.size(), 2);
	buffer.WriteBit(false);//HasCrafingOrderID
	buffer.FlushBits();

	buffer << request.Target;

	if (request.MoveUpdate.is_initialized())
	{
		buffer << *request.MoveUpdate;
	}
	for (uint32 i = 0; i < request.Weight.size(); i++)
	{
		buffer.ResetBits();
		buffer.WriteBits(request.Weight[i].Type, 2);
		buffer << request.Weight[i].ID;
		buffer << request.Weight[i].Quantity;
	}

	return buffer;
}

ByteBuffer& operator>>(ByteBuffer& data, TargetLocation& targetLocation)
{
	data >> targetLocation.Transport;
	data >> (targetLocation.Location.x);
	data >> (targetLocation.Location.y);
	data >> (targetLocation.Location.z);
	return data;
}

ByteBuffer& operator>>(ByteBuffer& buffer, SpellTargetData& targetData)
{
	buffer.ResetBits();

	targetData.Flags = buffer.ReadBits(28);
	bool hasSrcLocation = buffer.ReadBit();
	bool hasDstLocation = buffer.ReadBit();
	bool hasOrientation = buffer.ReadBit();
	bool hasMapID = buffer.ReadBit();
	uint32 nameLength = buffer.ReadBits(7);
	buffer.ResetBits();

	buffer >> targetData.Unit;
	buffer >> targetData.Item;

	if (hasSrcLocation)
	{
		targetData.SrcLocation.emplace();
		buffer >> *targetData.SrcLocation;
	}
	if (hasDstLocation)
	{
		targetData.DstLocation.emplace();
		buffer >> *targetData.DstLocation;
	}
	if (hasOrientation)
	{
		targetData.Orientation.emplace();
		targetData.Orientation = buffer.read<float>();
	}
	if (hasMapID)
	{
		targetData.MapID.emplace();
		targetData.MapID = buffer.read<int32>();
	}
	buffer.read_string(targetData.Name, nameLength);

	return buffer;
}

ByteBuffer& operator<<(ByteBuffer& data, SpellMissStatus const& spellMissStatus)
{
	data.WriteBits(spellMissStatus.Reason, 4);
	if (spellMissStatus.Reason == SPELL_MISS_REFLECT)
		data.WriteBits(spellMissStatus.ReflectStatus, 4);

	data.FlushBits();
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, SpellMissStatus& spellMissStatus)
{
	spellMissStatus.Reason = data.ReadBits(4);
	if (spellMissStatus.Reason == SPELL_MISS_REFLECT)
		spellMissStatus.ReflectStatus = data.ReadBits(4);

	data.ResetBits();
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, SpellHitStatus const& spellHitStatus)
{
	data << uint8(spellHitStatus.Reason);
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, SpellHitStatus& spellHitStatus)
{
	data >> uint8(spellHitStatus.Reason);
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, SpellPowerData const& spellPowerData)
{
	data << int32(spellPowerData.Cost);
	data << int8(spellPowerData.Type);
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, SpellPowerData& spellPowerData)
{
	data >> int32(spellPowerData.Cost);
	data >> (uint8&)(spellPowerData.Type);
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, RuneData const& runeData)
{
	data << uint8(runeData.Start);
	data << uint8(runeData.Count);
	data << uint32(runeData.Cooldowns.size());
	if (!runeData.Cooldowns.empty())
		data.append(runeData.Cooldowns.data(), runeData.Cooldowns.size());

	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, RuneData& runeData)
{
	data >> uint8(runeData.Start);
	data >> uint8(runeData.Count);
	uint32 size;
	data >> size;
	runeData.Cooldowns.resize(size);
	data.read(runeData.Cooldowns.data(), size);
	return data;
}

ByteBuffer& operator<<(ByteBuffer& data, MissileTrajectoryResult const& missileTrajectory)
{
	data << uint32(missileTrajectory.TravelTime);
	data << float(missileTrajectory.Pitch);
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, MissileTrajectoryResult& missileTrajectory)
{
	data >> uint32(missileTrajectory.TravelTime);
	data >> float(missileTrajectory.Pitch);
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, SpellAmmo const& spellAmmo)
{
	data << int32(spellAmmo.DisplayID);
	data << int8(spellAmmo.InventoryType);
	return data;
}

ByteBuffer& operator<<(ByteBuffer& data, CreatureImmunities const& immunities)
{
	data << int32(immunities.School);
	data << int32(immunities.Value);
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, CreatureImmunities& immunities)
{
	data >> uint32(immunities.School);
	data >> uint32(immunities.Value);
	return data;
}
ByteBuffer& operator<<(ByteBuffer& data, SpellHealPrediction const& spellPred)
{
	data << int32(spellPred.Points);
	data << uint8(spellPred.Type);
	data << spellPred.BeaconGUID;
	return data;
}
ByteBuffer& operator>>(ByteBuffer& data, SpellHealPrediction& spellPred)
{
	data >> uint32(spellPred.Points);
	data >> uint8(spellPred.Type);
	data >> spellPred.BeaconGUID;
	return data;
}

ByteBuffer& operator>>(ByteBuffer& data, SpellCastData& spellCastData)
{
	data >> spellCastData.CasterGUID;
	data >> spellCastData.CasterUnit;
	data >> spellCastData.CastID;
	data >> spellCastData.OriginalCastID;
	data >> int32(spellCastData.SpellID);
	data >> uint32(spellCastData.SpellXSpellVisualID);
	data >> uint32(spellCastData.CastFlags);
	data >> uint32(spellCastData.CastFlagsEx);
	data >> uint32(spellCastData.CastTime);
	data >> spellCastData.MissileTrajectory;
	//data >> int32(spellCastData.Ammo.DisplayID);//cleared
	data >> uint8(spellCastData.DestLocSpellCastIndex);
	data >> spellCastData.Immunities;
	data >> spellCastData.Predict;
	uint32 hitsize = data.ReadBits(16);
	uint32 missSize = data.ReadBits(16);
	//uint32 hitstatusSize = data.ReadBits(16);//cleared
	uint32 missstatusSize = data.ReadBits(16);
	uint32 powerSize = data.ReadBits(9);
	bool rune = data.ReadBit();
	uint32 targetSize = data.ReadBits(16);

	bool hasAmmoDisplayId = data.ReadBit();
	bool hasAmmoInventoryType = data.ReadBit();

	data.ResetBits();

	data >> spellCastData.Target;

	for (uint32 i = 0; i < hitsize; i++)
	{
		ObjectGuid target;
		data >> target;
		spellCastData.HitTargets.push_back(target);
	}
	for (uint32 i = 0; i < missSize; i++)
	{
		ObjectGuid miss;
		data >> miss;
		spellCastData.MissTargets.push_back(miss);
	}
	for (uint32 i = 0; i < missstatusSize; i++)
	{
		SpellMissStatus status;
		data >> status;
		spellCastData.MissStatus.push_back(status);
	}

	/*for (uint32 i = 0; i < hitstatusSize; i++)
	{
		SpellHitStatus status;
		data >> status;
		spellCastData.HitStatus.push_back(status);
	}*/
	for (uint32 i = 0; i < powerSize; i++)
	{
		SpellPowerData power;
		data >> power;
		spellCastData.RemainingPower.push_back(power);
	}

	if (rune)
	{
		spellCastData.RemainingRunes.emplace();
		data >> *spellCastData.RemainingRunes;
	}
	for (uint32 i = 0; i < targetSize; i++)
	{
		TargetLocation loc;
		data >> loc;
		spellCastData.TargetPoints.push_back(loc);
	}
	if (hasAmmoDisplayId)
		auto AmmoDisplayId = data.read<uint32>();
	if (hasAmmoInventoryType)
		auto AmmoInventoryType = data.read<uint32>();

	return data;
}


SpellMgr::SpellMgr(CGame &game) : m_game(game)
{
	Reset();
}


SpellMgr::~SpellMgr(void)
{
}

void SpellMgr::RegisterMessageHandler(CGame &game)
{
	game.RegisterMessageHandler(SMSG_SPELL_PREPARE, this, static_cast<MessageFunc>(&SpellMgr::OnSpellPrepare));
	game.RegisterMessageHandler(SMSG_SPELL_START, this, static_cast<MessageFunc>(&SpellMgr::OnSpellStart));
	game.RegisterMessageHandler(SMSG_SPELL_GO, this, static_cast<MessageFunc>(&SpellMgr::OnSpellGo));
	game.RegisterMessageHandler(SMSG_SPELL_CHANNEL_START, this, static_cast<MessageFunc>(&SpellMgr::OnChannelStart));
	game.RegisterMessageHandler(SMSG_SPELL_CHANNEL_UPDATE, this, static_cast<MessageFunc>(&SpellMgr::OnChannelUpdate));
	game.RegisterMessageHandler(SMSG_CAST_FAILED, this, static_cast<MessageFunc>(&SpellMgr::OnCastFailed));
	game.RegisterMessageHandler(SMSG_SPELL_FAILURE, this, static_cast<MessageFunc>(&SpellMgr::OnSpellFailure));

	game.RegisterMessageHandler(SMSG_SEND_KNOWN_SPELLS, this, static_cast<MessageFunc>(&SpellMgr::OnInitialSpell));
  	game.RegisterMessageHandler(SMSG_LEARNED_SPELLS, this, static_cast<MessageFunc>(&SpellMgr::OnLearnedSpell));
	game.RegisterMessageHandler(SMSG_UNLEARNED_SPELLS, this, static_cast<MessageFunc>(&SpellMgr::OnUnlearnedSpell));
	
	game.RegisterMessageHandler(SMSG_SUPERCEDED_SPELLS, this, static_cast<MessageFunc>(&SpellMgr::OnSupercededSpell));
	game.RegisterMessageHandler(SMSG_SPELL_COOLDOWN, this, static_cast<MessageFunc>(&SpellMgr::OnSpellCooldown));
 	game.RegisterMessageHandler(SMSG_SEND_SPELL_HISTORY, this, static_cast<MessageFunc>(&SpellMgr::OnSpellHistory));
 	game.RegisterMessageHandler(SMSG_REFRESH_SPELL_HISTORY, this, static_cast<MessageFunc>(&SpellMgr::OnSpellHistory));
  	game.RegisterMessageHandler(SMSG_COOLDOWN_EVENT, this, static_cast<MessageFunc>(&SpellMgr::OnCooldownEvent));
  	game.RegisterMessageHandler(SMSG_CLEAR_COOLDOWN, this, static_cast<MessageFunc>(&SpellMgr::OnClearCooldown));
  	game.RegisterMessageHandler(SMSG_CLEAR_COOLDOWNS, this, static_cast<MessageFunc>(&SpellMgr::OnClearCooldown));
  	game.RegisterMessageHandler(SMSG_SET_PCT_SPELL_MODIFIER, this, static_cast<MessageFunc>(&SpellMgr::OnSpellModifierFlat));
  	game.RegisterMessageHandler(SMSG_SET_FLAT_SPELL_MODIFIER, this, static_cast<MessageFunc>(&SpellMgr::OnSpellModifierFlat));
}


SpellInfo *SpellMgr::GetSpell(LPCTSTR strSpell)
{
	map<CString, list<SpellInfo *>>::iterator spells = m_spellgroups.find(strSpell);
	if (spells != m_spellgroups.end())
	{
		if (spells->second.size() > 0)
		{
			list<SpellInfo *>::iterator spell = spells->second.end();
			spell --;
			return *spell;
		}
		return NULL;
	}
	return NULL;
}

BOOL SpellMgr::IsSpellLearned(LPCTSTR spell)
{
	set<CString>::iterator i = m_learnedspellNames.find(spell);
	return (i != m_learnedspellNames.end());
}

SpellInfo *SpellMgr::GetSpell(uint32 spell)
{
	map<uint32, SpellInfo*>::iterator i = m_learnedspell.find(spell);
	if (i == m_learnedspell.end())
		return NULL;
	return i->second;
}

ObjectGuid CreateWorldObject(HighGuid type, uint8 subType, uint16 mapId, uint32 serverId, uint32 entry, ObjectGuid::LowType counter)
{
	return ObjectGuid(uint64((uint64(type) << 58)
		| (uint64(/*realm.Id.Realm*/0 & 0x1FFF) << 42)
		| (uint64(mapId & 0x1FFF) << 29)
		| (uint64(entry & 0x7FFFFF) << 6)
		| (uint64(subType) & 0x3F)),
		uint64((uint64(serverId & 0xFFFFFF) << 40)
			| (counter & UI64LIT(0xFFFFFFFFFF))));
}

enum SpellCastSource : uint8
{
	SPELL_CAST_SOURCE_PLAYER = 2,
	SPELL_CAST_SOURCE_NORMAL = 3,
	SPELL_CAST_SOURCE_ITEM = 4,
	SPELL_CAST_SOURCE_PASSIVE = 7,
	SPELL_CAST_SOURCE_PET = 9,
	SPELL_CAST_SOURCE_AURA = 13,
	SPELL_CAST_SOURCE_SPELL = 16,
};
ObjectGuid CreateCastGUID(uint16 mapId, uint32 spell, SpellCastSource source, uint32 counter)
{
	return CreateWorldObject(HighGuid_Cast, source, mapId, 0, spell, counter);
}

int SpellMgr::Cast(uint32 spell, uint32 spellVisual, const WoWGUID &target, const WoWGUID &item, const WoWPoint *pos, uint32 targetFlags, BOOL wait)
{
	m_game.Dismount();

	ByteBuffer packet(20);
	if (m_castIndex == 0xFF)//jump 0,it's special for us
		m_castIndex = 0;
	SpellCastRequest spellMsg(spell, spellVisual, targetFlags);
	spellMsg.CastID = CreateCastGUID(m_game.GetMapID(), spell, SPELL_CAST_SOURCE_PLAYER, ++m_castIndex);
	spellMsg.Target.Unit = target;
	spellMsg.Target.Item = item;
	if (pos)
	{
		spellMsg.Target.DstLocation.emplace();
		spellMsg.Target.DstLocation->Location.x = pos->x;
		spellMsg.Target.DstLocation->Location.y = pos->y;
		spellMsg.Target.DstLocation->Location.z = pos->z;
	}
	packet << spellMsg;
	if (wait)
	{
		m_game.m_action.Reset(CActionState::_CAST, spell);
		m_game.m_action.m_nMagic = spell;
	}
	m_game.m_action.m_nMagic64 = m_castIndex;
	m_game.SendPacket(CMSG_CAST_SPELL, packet);
	if (wait)
	{
		if (!m_game.m_action.Lock(15000))//some channel spells take long time
			return -1;
		return m_game.m_action.m_nMagic;
	}
	return SPELL_FAILED_SUCCESS;
}

int SpellMgr::Cast(const SpellInfo *spell, const WoWGUID &target, const WoWGUID &item, const WoWPoint *pos, uint32 targetFlags, BOOL wait)
{
	return Cast(spell->id, spell->entry->GetSpellXSpellVisualId(), target, item, pos, targetFlags, wait);
}
int SpellMgr::UseItem(uint8 bag, uint8 slot, const WoWGUID &item, uint32 spell, const WoWGUID &target, uint32 targetFlags, uint32 waitTime)
{
	m_game.Dismount();
	if (m_castIndex == 0xFF)//jump 0,it's special for us
		m_castIndex = 0;
	ByteBuffer packet(20);
	_SpellEntry& sEntry = DBStore::g_instance.m_spells[spell];
	SpellCastRequest spellMsg(spell, sEntry.GetSpellXSpellVisualId(), targetFlags);
	spellMsg.CastID = CreateCastGUID(m_game.GetMapID(), spell, /*SPELL_CAST_SOURCE_ITEM*/SPELL_CAST_SOURCE_PLAYER, ++m_castIndex);
	spellMsg.Target.Unit = target;
	packet << bag << slot << item;
	packet << spellMsg;
	if (waitTime)
	{
		m_game.m_action.Reset(CActionState::_CAST, spell);
		m_game.m_action.m_nMagic64 = m_castIndex;
	}
	m_game.SendPacket(CMSG_USE_ITEM, packet);
	if (targetFlags == TARGET_FLAG_OBJECT)
		ObjectReportUse(target);

	if (waitTime && !m_game.m_action.Lock(waitTime))//some channel spells take long time
		return -1;
	//m_lastcastick = GetWoWTickCount();
	return waitTime ? m_game.m_action.m_nMagic : SPELL_FAILED_SUCCESS;
}
void SpellMgr::ObjectReportUse(const WoWGUID &target)
{
	ByteBuffer packet;
	packet << target;
	m_game.SendPacket(CMSG_GAME_OBJ_REPORT_USE, packet);
}
void SpellMgr::InterruptCurrentCasting()
{
	//if (!m_game.m_action.Unlock(CActionState::_CAST, SPELL_FAILED_INTERRUPTED))
	//	m_game.m_action.Unlock(CActionState::_CHANNELING, SPELL_FAILED_INTERRUPTED);
	if (m_game.m_action.m_type == CActionState::_CAST)
	{
		if (m_game.m_action.m_nMagic == 0)
		{
			//we are waiting for gcd
			m_game.m_action.Unlock(CActionState::_CAST, SPELL_FAILED_INTERRUPTED);
			return;
		}
		ByteBuffer packet;
		packet << m_game.m_action.m_nMagicGuid;
		packet << (uint32)m_game.m_action.m_nMagic;
		m_game.SendPacket(CMSG_CANCEL_CAST, packet, true);
	}
	else if (m_game.m_action.m_type == CActionState::_CHANNELING)
	{
		if (m_game.m_action.m_nMagic == 0)
		{
			//we are waiting for gcd
			m_game.m_action.Unlock(CActionState::_CHANNELING, SPELL_FAILED_INTERRUPTED);
			return;
		}
		ByteBuffer packet;
		packet << (uint32)m_game.m_action.m_nMagic;
		packet << (uint32)0;
		m_game.SendPacket(CMSG_CANCEL_CHANNELLING, packet, true);
	}
}

bool SpellMgr::CheckSpellSpecial(WoWGUID &caster, uint32 spell)
{
	if (m_game.m_player.IsInterruptSpell(spell) ||
		(m_game.m_player.IsAvoidCastingSpell(spell) && m_game.m_player.IsInAvoidSpellArea(caster, spell)) ||
		m_game.m_player.IsInUnitRadius(caster, spell))
		return true;;
	return false;
}
void SpellFaceTargetModule::Do(CGame *pGame)
{
	if (!target.IsEmpty())
	{
		if (pGame->GetUnitHealth(target) == 0)
		{
			pGame->m_player.m_spellMgr.InterruptCurrentCasting();
			return;
		}
		pGame->m_player.SetFaceToTarget(target);
	}
}
void SpellMgr::OnSpellPrepare(OpcodeServer cmd, ByteBuffer& packet)
{
	ObjectGuid clientId;
	ObjectGuid serverId;
	packet >> clientId >> serverId;
	//if (m_game.m_action.m_type == CActionState::_CAST)
	{
		if ((clientId._low & UI64LIT(0xFFFFFFFFFF)) == m_game.m_action.m_nMagic64)
			m_game.m_action.m_nMagic64 = (serverId._low & UI64LIT(0xFFFFFFFFFF));
	}
}

void SpellMgr::OnSpellStart(OpcodeServer cmd, ByteBuffer &packet)
{
	OnSpellGo(SMSG_SPELL_START, packet);
}
inline bool CompareSpell(uint32 spell1, uint32 spell2)
{
	if (spell1 == spell2)
		return true;
	if (spell1 >= DBStore::g_instance.m_SpellStore.GetNumRows() ||
		spell2 >= DBStore::g_instance.m_SpellStore.GetNumRows())
		return false;
	_SpellEntry &spellentry1 = DBStore::g_instance.m_spells[spell1];
	_SpellEntry &spellentry2 = DBStore::g_instance.m_spells[spell2];
	return strcmp(spellentry1.strSpellName, spellentry2.strSpellName) == 0;
}
void SpellMgr::OnSpellGo(OpcodeServer cmd, ByteBuffer &packet)
{
	SpellCastData msg;
	packet >> msg;
    if (cmd == SMSG_SPELL_GO)
    {
        packet.ResetBits();
        if (packet.ReadBit()) //SpellCastLogData
		{
			uint64 Health;
			uint32 AttackPower, SpellPower, Armor;
			packet >> Health >> AttackPower >> SpellPower >> Armor;
			packet.ResetBits();
			uint32 SpellLogPowerData = packet.ReadBits(9);
			// SpellLogPowerData
			for (uint32 i = 0; i < SpellLogPowerData; ++i)
			{
				uint32 PowerType, Amount, Cost;
				packet >> PowerType >> Amount >> Cost;
			}
		}
    }
	m_game.Lock();
	WoWObject *object = m_game.m_object.Find(msg.CasterGUID);
	if (object && (object->IsUnit() || object->IsPlayer()))
	{
		if (cmd == SMSG_SPELL_GO)
		{
			((Unit *)object)->castingSpell = 0;
			((Unit *)object)->castingStartTime = 0;
			((Unit *)object)->castingEndTime = 0;
			//update spell cast info
			if (msg.CasterUnit == m_game.GetID())
			{
				_SpellEntry &spellentry1 = DBStore::g_instance.m_spells[msg.SpellID];
				SpellInfo *info = NULL;
				if (spellentry1.spell_entry && (info = GetSpell(spellentry1.strDisplayName)))
				{
					m_game.Log(4, _T("Update spell:%s cast tick with cooldown:%d"), spellentry1.strDisplayName, info->cooldown);
					uint32 now = GetWoWTickCount();
					info->lastcast = now + info->cooldown;
					if (info->category)
						info->category->lastcast = now + info->category->cooldown;
				}
				else //for item spells
				{
					if (spellentry1.Category && spellentry1.CategoryRecoveryTime)
					m_categoryCooldowns[spellentry1.Category].lastcast = GetWoWTickCount() + spellentry1.CategoryRecoveryTime;
				}
				if (spellentry1.Attributes & (SPELL_ATTR0_ON_NEXT_SWING | SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE))
					m_game.m_fight->m_lastNextMeleeSpell = 0;
			}
		}
		else
		{
			if (msg.CasterGUID == m_game.m_player.GetID())
				m_game.m_action.m_nMagicGuid = msg.CastID;
			((Unit *)object)->castingSpell = msg.SpellID;
			((Unit *)object)->castingStartTime = GetWoWTickCount();
			((Unit *)object)->castingEndTime = ((Unit *)object)->castingStartTime + msg.CastTime;
			if (msg.SpellID < DBStore::g_instance.m_SpellNameStore.GetNumRows())
			{
				_SpellEntry& spellentry = DBStore::g_instance.m_spells[msg.SpellID];
				float radius = fmax(spellentry.RadiusMax, spellentry.MaxRangeHostile);
				if (radius > ((Unit*)object)->maxSpellRadius)
					((Unit*)object)->maxSpellRadius = radius;
			}

			if (msg.Target.DstLocation.is_initialized())
			{
				((Unit*)object)->castingDest.x = msg.Target.DstLocation->Location.x;
				((Unit*)object)->castingDest.y = msg.Target.DstLocation->Location.y;
				((Unit*)object)->castingDest.z = msg.Target.DstLocation->Location.z;
			}
			if (CheckSpellSpecial(msg.CasterGUID, msg.SpellID))
			{
				m_game.Log(2, _T("unit is casting specical spell, interrupt current casting"));
				InterruptCurrentCasting();
			}
		}
	}
	m_game.Unlock();
	
	if (msg.CasterUnit == m_game.GetID())
	{
		//update mana now!
		//UpdateMana(spellid);
		if (msg.RemainingRunes.is_initialized())
		{
			m_game.m_player.OnRuneCost(msg.RemainingRunes->Count, msg.RemainingRunes->Cooldowns.data());
		}
		if (msg.RemainingPower.size() > 0)
		{
			for (SpellPowerData const&i : msg.RemainingPower)
			{
				m_game.m_player.OnPowerRemaining(i);
			}
		}
		if (m_game.m_action.m_type == CActionState::_CAST /*&& CompareSpell(m_game.m_action.m_nMagic, msg.SpellID)*/ && (msg.CastID._low & UI64LIT(0xFFFFFFFFFF)) == (uint64)m_game.m_action.m_nMagic64)
		{
			if (cmd == SMSG_SPELL_GO)
			{
				if (m_game.GetAssistModule() == &m_facetarget)
					m_game.SetAssistModule(NULL);
				if (msg.MissStatus.size() == 0)
					m_game.Log(5, _T("spell casted successfully!"));
				else
				{
					for (SpellMissStatus const& i : msg.MissStatus)
					{
						if (i.Reason == SPELL_MISS_EVADE)
						{
							m_game.Log(2, _T("monster is in evade mode!"));
							m_game.m_action.Unlock(CActionState::_CAST, SPELL_FAILED_EVADE);
							return;
						}
					}
				}
				m_game.m_action.Unlock(CActionState::_CAST, SPELL_FAILED_SUCCESS);
			}
			else
			{
				uint32 now = GetWoWTickCount();
				m_game.Log(2, _T("player casting spell is start within:%d milliseconds with cast_time:%d"), now - m_game.m_player.m_lastcastime, msg.CastTime);
				m_game.m_player.m_lastcastime = now;
				if (msg.CastTime > 100)
				{
					_SpellEntry &spellentry1 = DBStore::g_instance.m_spells[m_game.m_action.m_nMagic];
					if (spellentry1.spell_entry && spellentry1.FacingCasterFlags && !msg.CasterUnit.IsEmpty())
					{
						m_facetarget.target = msg.Target.Unit;
						m_game.SetAssistModule(&m_facetarget);
					}
				}
			}
		}
	}

}
void SpellMgr::OnChannelStart(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	uint32 spell, SpellXSpellVisualID, duration;
	packet >> spell >> SpellXSpellVisualID >> duration;
	m_game.Lock();
	WoWObject *object = m_game.m_object.Find(guid);
	if (object && (object->IsUnit() || object->IsPlayer()))
	{
		((Unit *)object)->castingSpell = spell;
		((Unit *)object)->castingStartTime = GetWoWTickCount();
		((Unit *)object)->castingEndTime = ((Unit *)object)->castingStartTime + duration;
		if (CheckSpellSpecial(guid, spell))
		{
			m_game.Log(2, _T("unit is casting specical spell, interrupt current casting"));
			InterruptCurrentCasting();
		}
		if (spell < DBStore::g_instance.m_SpellNameStore.GetNumRows())
		{
			_SpellEntry& spellentry = DBStore::g_instance.m_spells[spell];
			float radius = fmax(spellentry.RadiusMax, spellentry.MaxRangeHostile);
			if (radius > ((Unit*)object)->maxSpellRadius)
			{
				((Unit*)object)->maxSpellRadius = radius;
				uint32 entryId = object->GetEntry();
				map<uint32, float>::iterator ite = m_game.m_maxSpellRadius.find(entryId);
				if (ite == m_game.m_maxSpellRadius.end())
					m_game.m_maxSpellRadius[entryId] = radius;
				else if (ite->second < radius)
					ite->second = radius;
			}
		}
	}
	m_game.Unlock();

    bool HasInterruptImmunities = packet.ReadBit();
    bool HasHealPrediction = packet.ReadBit();
	packet.ResetBits();

    // SpellChannelStartInterruptImmunities
    if (HasInterruptImmunities)
    {
		uint32 SchoolImmunities, Immunities;
		packet >> SchoolImmunities >> Immunities;
    }

    // SpellTargetedHealPrediction
    if (HasHealPrediction)
    {
        WoWGUID TargetGUID = ReadPackedGuid(packet);
		uint32 points;
		uint8 Type;
		packet >> points >> Type;
        // SpellHealPrediction
        WoWGUID BeaconGUID = ReadPackedGuid(packet);
    }
	if (guid == m_game.GetID() && CompareSpell(m_game.m_action.m_nMagic, spell) && m_game.m_action.m_type == CActionState::_CAST)
	{
		//UpdateMana(spell);
		m_game.m_action.m_type = CActionState::_CHANNELING;
	}
}
void SpellMgr::OnChannelUpdate(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid = ReadPackedGuid(packet);
	uint32 time = 0;
	packet >> time;
	m_game.Lock();
	WoWObject *object = m_game.m_object.Find(guid);
	if (object && (object->IsUnit() || object->IsPlayer()))
	{
		((Unit *)object)->castingEndTime = GetWoWTickCount() + time;
		if (CheckSpellSpecial(guid, ((Unit *)object)->castingSpell))
			m_game.m_action.Unlock(CActionState::_CHANNELING, SPELL_FAILED_INTERRUPTED);
	}
	m_game.Unlock();

	if (guid == m_game.GetID() && time == 0)
	{
		m_game.Log(5, _T("spell casted successfully!"));
		m_game.m_action.Unlock(CActionState::_CHANNELING);
	}
}

void SpellMgr::OnCastFailed(OpcodeServer cmd, ByteBuffer &packet)
{
	ObjectGuid castId;
    uint32 spellid, visualId, Reason = 0, FailedArg1, FailedArg2;
    packet >> castId >> spellid >> visualId >> Reason >> FailedArg1 >> FailedArg2;
	if (Reason == SPELL_FAILED_NOT_STANDING)
	{
		ByteBuffer tosend;
		tosend << (uint32)UNIT_STAND_STATE_STAND;
		m_game.SendPacket(CMSG_STAND_STATE_CHANGE, tosend);
	}

	if (/* && CompareSpell(m_game.m_action.m_nMagic, spellid)*/ (castId._low & UI64LIT(0xFFFFFFFFFF)) == (uint64)m_game.m_action.m_nMagic64)
	{
		if (m_game.m_action.m_type == CActionState::_CAST)
		{
			if (m_game.GetAssistModule() == &m_facetarget)
				m_game.SetAssistModule(NULL);
			m_game.Log(2, _T("Cast failed:%d"), Reason);
			if (Reason == SPELL_FAILED_INTERRUPTED_COMBAT)
				m_game.Log(2, _T("ActionType:%d"), m_game.m_action.m_type);
			if (Reason == SPELL_FAILED_NO_POWER)
				m_game.Log(2, _T("Player has mana:%d power:%d!"), m_game.GetManaPercentage(), m_game.GetPower());
			//m_game.m_action.Unlock(CActionState::_CAST, Reason);
			if (m_game.m_action.m_type == CActionState::_CAST)
				m_game.m_action.Unlock(CActionState::_CAST, Reason);
		}
		else if (m_game.m_action.m_type == CActionState::_START_LOOT)
		{
			m_game.m_action.m_nMagic64 = Reason;
			m_game.m_action.Unlock(CActionState::_START_LOOT, SMSG_CAST_FAILED);
		}

		return;
	}
}

void SpellMgr::OnSpellFailure(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 spellid, visualSpellId;
	uint16 Reason = 0;
	WoWGUID CasterUnit = ReadPackedGuid(packet);
	WoWGUID castId = ReadPackedGuid(packet);
	packet >> spellid >> visualSpellId >> Reason;
	m_game.Lock();
	WoWObject *object = m_game.m_object.Find(CasterUnit);
	if (object && (object->IsUnit() || object->IsPlayer()))
	{
		((Unit *)object)->castingSpell = 0;
		((Unit *)object)->castingStartTime = 0;
		((Unit *)object)->castingEndTime = 0;
	}
	m_game.Unlock();
	if (/*spellid == m_game.m_action.m_nMagic && */CasterUnit == m_game.GetID() && (castId._low & UI64LIT(0xFFFFFFFFFF)) == (uint64)m_game.m_action.m_nMagic64)
	{
		if (m_game.GetAssistModule() == &m_facetarget)
			m_game.SetAssistModule(NULL);
		m_game.Log(2, _T("Cast failed:%d"), Reason);
		//if (Reason == 0x54)
		if (Reason == SPELL_FAILED_INTERRUPTED_COMBAT)
		{
			m_game.Log(2, _T("ActionType:%d"), m_game.m_action.m_type);
		}
		if (Reason == SPELL_FAILED_NO_POWER)
			m_game.Log(2, _T("Player has power:%d!"), m_game.GetPower());
		if (m_game.m_action.m_type == CActionState::_CAST)
			m_game.m_action.Unlock(CActionState::_CAST, Reason);
		else if (m_game.m_action.m_type == CActionState::_START_LOOT)
		{
			m_game.m_action.m_nMagic64 = Reason;
			m_game.m_action.Unlock(CActionState::_START_LOOT, SMSG_CAST_FAILED);
		}
		else if (m_game.m_action.m_type == CActionState::_QUEST_SESSION)
		{
			m_game.m_action.m_nMagic64 = Reason;
			m_game.m_action.Unlock(CActionState::_QUEST_SESSION, SMSG_CAST_FAILED);
		}
		else if (m_game.m_action.m_type == CActionState::_USE_HOMESTONE)
		{
			m_game.m_action.m_nMagic64 = Reason;
			m_game.m_action.Unlock(CActionState::_USE_HOMESTONE, SMSG_CAST_FAILED);
		}
	}
}

void SpellMgr::OnAuraUpdate(Aura &aura)
{
	//check if spell override
	if (aura.has && aura.entry && aura.entry->spell_entry)
	{
		if (aura.entry->EffectAura[0] == SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS ||
			aura.entry->EffectAura[0] == SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS_2)
		{
			assert(aura.entry->EffectBasePoints[0] < DBStore::g_instance.m_SpellStore.GetNumRows());
			_SpellEntry *entry = &DBStore::g_instance.m_spells[aura.entry->EffectBasePoints[0]];
			if (entry->spell_entry)//replace the old spell
			{
				map<CString, list<SpellInfo*>>::iterator spells = m_spellgroups.find(entry->strDisplayName);
				if (spells != m_spellgroups.end())
				{
					if (spells->second.size() > 0)
					{
						list<SpellInfo *>::iterator spell = spells->second.end();
						spell --;
						LoadSpell(**spell, *entry);
					}
				}
			}
		}
	}

	map<uint32, uint32>::iterator i = m_auraPowerMap.find(aura.id);
	if (i == m_auraPowerMap.end())
		return;
	if (aura.has)
		m_auraPowerMap[aura.id] = 1;
	else
		m_auraPowerMap[aura.id] = 0;
	//update power
	/*map<uint32, list<_SpellPowerEntry*>>::iterator i = m_auraPowerMap.find(aura.id);
	if (i == m_auraPowerMap.end())
		return;
	for (list<_SpellPowerEntry*>::iterator j = i->second.begin(); j != i->second.end(); j++)
	{
		map<uint32, SpellInfo*>::iterator k = m_learnedspell.find((*j)->SpellID);
		if (aura.has)
		{
			if (k->second->manacost >= (*j)->ManaCost && k->second->manacostpercentage >= (*j)->PowerCostPct)
			{
				k->second->powerid = (*j)->ID;
				k->second->powertype = (*j)->PowerType;
				k->second->manacost = (*j)->ManaCost;
				k->second->manacostpercentage = (*j)->PowerCostPct;
			}
		}
		else
		{
			if (k->second->powerid == (*j)->ID)
			{
				k->second->powerid = -1;
				k->second->powertype = 0;
				k->second->manacost = -1;
				k->second->manacostpercentage = FLT_MAX;
				//update now
				list<Aura> auras;
				m_game.GetAuras(auras);
				_SpellPowerEntry const*entry = DBStore::g_instance.m_spellPowerMap[(*j)->SpellID];
				while (entry)
				{
					if (entry->RequiredAuraSpellID == 0 && k->second->manacost >= entry->ManaCost && k->second->manacostpercentage >= entry->PowerCostPct)
					{
						k->second->powerid = entry->ID;
						k->second->powertype = entry->PowerType;
						k->second->manacost = entry->ManaCost;
						k->second->manacostpercentage = entry->PowerCostPct;
						continue;
					}
					for (list<Aura>::iterator i = auras.begin(); i != auras.end(); i ++)
					{
						if (i->id == entry->RequiredAuraSpellID && k->second->manacost >= entry->ManaCost && k->second->manacostpercentage >= entry->PowerCostPct)
						{
							k->second->powerid = entry->ID;
							k->second->powertype = entry->PowerType;
							k->second->manacost = entry->ManaCost;
							k->second->manacostpercentage = entry->PowerCostPct;
							break;
						}
					}
					entry = entry->next;
				}
			}
		}
	}*/
}

SpellInfo* SpellMgr::FindLockSpell(LockEntry const* lockInfo)
{
	for (map<uint32, SpellInfo*>::iterator i = m_openspells.begin(); i != m_openspells.end(); i++)
	{
		for (int j = 0; j < MAX_LOCK_CASE; ++j)
		{
			switch (lockInfo->Type[j])
			{
				// check key item (many fit cases can be)
			/*case LOCK_KEY_ITEM:
				if (lockInfo->Index[j] && m_CastItem && int32(m_CastItem->GetEntry()) == lockInfo->Index[j])
					return SPELL_CAST_OK;
				reqKey = true;
				break;*/
				// check key skill (only single first fit case can be)
			case LOCK_KEY_SKILL:
				if (i->second->entry->EffectMiscValue[0] != lockInfo->Index[j])
					continue;
				return i->second;
			}
		}
	}
	return NULL;
}

_SpellEntry *SpellMgr::GetSpellEntry(uint32 id)
{
	return &DBStore::g_instance.m_spells[id];
}

void SpellMgr::LoadSpell(uint32 spell)
{
	if (spell >= DBStore::g_instance.m_SpellNameStore.GetNumRows())
	{
		m_game.Log(2, _T("Spell:%d not loaded"), spell);
		return;
	}
	m_allspells.emplace_back(spell, 0);
	m_learnedspell[spell] = &(*(m_allspells.rbegin()));
	_SpellEntry &spellentry = DBStore::g_instance.m_spells[spell];
	LoadSpell(*m_learnedspell[spell], spellentry);
	if ((spellentry.Effect[0] == SPELL_EFFECT_WEAPON || spellentry.Effect[0] == SPELL_EFFECT_PROFICIENCY) && DBStore::g_instance.m_SpellEquippedItems[spell])
	{
		const SpellEquippedItemsEntry* entry = DBStore::g_instance.m_SpellEquippedItems[spell];
		if (entry)
		{
			uint32 mask = entry->EquippedItemSubclass;
			uint32 count = 0;
			while (mask)
			{
				if (mask & 1)
					count++;
				mask = mask >> 1;
			}
			if (count == 1)
				m_game.m_player.m_canEquipItems.push_back(entry);
		}
	}
	else if (spellentry.Effect[0] == SPELL_EFFECT_DUAL_WIELD)
		m_game.m_player.m_bDualWield = true;
	else if (spellentry.Effect[0] == SPELL_EFFECT_RESURRECT)
		m_resurrectSpell = m_learnedspell[spell];
	else if (spellentry.Effect[0] == SPELL_EFFECT_ATTACK_ME)
		m_tauntSpell = m_learnedspell[spell];
	else if (spellentry.Effect[0] == SPELL_EFFECT_INTERRUPT_CAST)
		m_interruptSpell = m_learnedspell[spell];
	else if (spellentry.Effect[0] == SPELL_EFFECT_DISPEL)
		m_dispelSpell = m_learnedspell[spell];
	else if (spellentry.Effect[0] == SPELL_EFFECT_OPEN_LOCK)
		m_openspells[spell] = m_learnedspell[spell];
}
void SpellMgr::LoadSpell(SpellInfo &info, _SpellEntry &spellentry)
{
	if (spellentry.spell_entry != 0)
	{
		info.cooldown = spellentry.RecoveryTime;
		if (spellentry.Category && spellentry.CategoryRecoveryTime)
		{
			if (m_categoryCooldowns.find(spellentry.Category) == m_categoryCooldowns.end())
			{
				m_categoryCooldowns[spellentry.Category].category = spellentry.Category;
				m_categoryCooldowns[spellentry.Category].cooldown = spellentry.CategoryRecoveryTime;
				m_categoryCooldowns[spellentry.Category].lastcast = 0;
			}
			info.category = &m_categoryCooldowns[spellentry.Category];
		}
		info.startRecoveryTime = spellentry.StartRecoveryTime;
		info.entry = &spellentry;
		info.radius = spellentry.RadiusMax;
		info.range = spellentry.MaxRangeHostile;
		info.castTime = spellentry.SpellCastTime;

		if (!(spellentry.Attributes & (SPELL_ATTR0_PASSIVE + SPELL_ATTR0_DO_NOT_DISPLAY_SPELLBOOK_AURA_ICON_COMBAT_LOG))//spell not show in spellbook or passive spell
			&& ((spellentry.Attributes & SPELL_ATTR0_IS_ABILITY) || !(spellentry.Attributes & SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL)))// or cant use in combat
		{
			//if(m_spellgroups.find(spellentry.strSpellName) == m_spellgroups.end())
			m_spellgroups[CString(spellentry.strDisplayName)].push_back(&info);
			//else if (!(spellentry.Attributes & 0x10000000))
				//m_spellgroups[CString(spellentry.strSpellName)].push_back(&info);
		}
		//update aura power
		_SpellPowerEntry *entry = DBStore::g_instance.m_spellPowerMap[info.id];
		while (entry)
		{
			if (entry->RequiredAuraSpellID == 0)
			{
				//info.powerid = entry->ID;
				//info.powertype = entry->PowerType;
				//info.manacost = entry->ManaCost;
				//info.manacostpercentage = entry->PowerCostPct;
			}
			else
				//m_auraPowerMap[entry->RequiredAuraSpellID].push_back(*entry);
				m_auraPowerMap[entry->RequiredAuraSpellID] = 0;
			entry = entry->next;
		}
#ifdef UNICODE
		m_learnedspellNames.insert(CString(spellentry.strDisplayName));
#else
		m_learnedspellNames.insert(CString(spellentry.strSpellName));
#endif
	}
	else
		m_game.Log(2, _T("spell not found:%x"), info.id);
}
void SpellMgr::RemoveSpell(uint32 spell)
{
	/*_SpellEntry& spellentry = DBStore::g_instance.m_spells[spell];
	map<CString, list<SpellInfo*>>::iterator i = m_spellgroups.find(CString(spellentry.strDisplayName));
	if (i == m_spellgroups.end())
		return;
	for (list<SpellInfo*>::iterator j = i->second.begin(); j != i->second.end(); j++)
	{
		if ((*j)->id == spell)
		{
			i->second.erase(j);
			break;
		}
	}*/
	//new spell will added to the end
	m_learnedspell.erase(spell);
}

void SpellMgr::OnInitialSpell(OpcodeServer cmd, ByteBuffer &packet)
{
	//uint32 basemana = m_player->GetUInt32Value(UNIT_FIELD_BASE_MANA);
	uint8 unk;
	uint16 spellslot;
	uint32 count, favoriteSpells, spellid;
	unk = packet.ReadBit();
	packet.ResetBits();
	packet >> count >> favoriteSpells;
	for(uint32 i = 0; i < count; i++)
	{
		packet >> spellid;// >> spellslot;
		LoadSpell(spellid);
	}
	for (uint32 i = 0; i < favoriteSpells; i++)
	{
		uint32 FavoriteSpellId;
		packet >> FavoriteSpellId;// >> spellslot;
	}
}
#include "../Fight.h"
void SpellMgr::OnLearnedSpell(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 count;// , //FavoriteSpellCount;
	uint32 SpecializationID;
	packet >> count /* >> FavoriteSpellCount*/ >> SpecializationID;
	bool SuppressMessaging = packet.ReadBit();
	packet.ResetBits();
	for (uint32 i = 0; i < count; ++i)
	{
		uint32 spellid;
		packet >> spellid;
		bool IsFavorite = packet.ReadBit();
		bool hasField8 = packet.ReadBit();
		bool hasSuperceded = packet.ReadBit();
		bool hasTraitDefinition = packet.ReadBit();
		packet.ResetBits();
		if (hasField8)
		{
			uint32 field8;
			packet >> field8;
		}
		if (hasSuperceded)
		{
			uint32 Superceded;
			packet >> Superceded;
		}
		if (hasTraitDefinition)
		{
			uint32 TraitDefinitionID;
			packet >> TraitDefinitionID;
		}
		LoadSpell(spellid);
	}
	/*for (uint32 i = 0; i < FavoriteSpellCount; ++i)
	{
		uint32 spellid;
		packet >> spellid;
	}*/


	if (count > 0)
		m_game.m_fight->UpdateSpell(m_game, NULL);

	m_game.m_player.LearnTalent();

}
void SpellMgr::OnUnlearnedSpell(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count;
	packet >> count;

	for (uint32 i = 0; i < count; ++i)
	{
		uint32 spellid;
		packet >> spellid;

		//RemoveSpell(spellid);
	}
	bool Unk612 = packet.ReadBit();
	packet.ResetBits();

	//if (count > 0)
	//	m_game.m_fight->UpdateSpell(m_game, NULL);
}
void SpellMgr::OnSupercededSpell(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count;
	packet >> count;
	list<uint32> toremove;
	for (uint32 i = 0; i < count; ++i)
	{
		uint32 spellid;
		packet >> spellid;
		bool IsFavorite = packet.ReadBit();
		bool hasField8 = packet.ReadBit();
		bool hasSuperceded = packet.ReadBit();
		bool hasTraitDefinition = packet.ReadBit();
		packet.ResetBits();

		if (hasField8)
			packet.read<uint32>();

		if (hasSuperceded)
		{
			uint32 Superceded = packet.read<uint32>();
			toremove.push_back(Superceded);
			RemoveSpell(Superceded);
			//m_learnedspell.erase(Superceded);
		}

		if (hasTraitDefinition)
			uint32 TraitDefinitionID = packet.read<uint32>();

		LoadSpell(spellid);
	}
	if (count > 0)
		m_game.m_fight->UpdateSpell(m_game, &toremove);
}

void SpellMgr::OnSpellCooldown(OpcodeServer cmd, ByteBuffer &packet)
{
	WoWGUID guid;
	uint8 flags;
	uint32 count, spell, time;
	float ModRate;
	uint32 tick = GetWoWTickCount();
	packet >> guid >> flags >> count;
	if (guid != m_game.GetID())//not player
		return;
	for (uint32 i = 0; i < count; i ++)
	{
		packet >> spell;
		packet >> time;
		packet >> ModRate;
		map<uint32, SpellInfo*>::iterator ii = m_learnedspell.find(spell);
		if (ii != m_learnedspell.end())
			ii->second->lastcast = tick + time;
	}
}
void SpellMgr::OnSpellHistory(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 tick = GetWoWTickCount();
	uint32 count;
	packet >> count;
	for (uint32 i = 0; i < count; i ++)
	{
		uint32 spell, item, category, recoveryTime, categoryRecoveryTime;
		float ModRate;
		packet >> spell >> item >> category >> recoveryTime >> categoryRecoveryTime;
		packet >> ModRate;
		bool OnHold = packet.ReadBit();
		packet.ResetBits();
		map<uint32, SpellInfo*>::iterator ii = m_learnedspell.find(spell);
		if (ii != m_learnedspell.end())
			ii->second->lastcast = tick + recoveryTime;
		//map<uint32, CategoryCooldown>::iterator jj = m_categoryCooldowns.find(category);
		//if (jj != m_categoryCooldowns.end())
			//jj->second.lastcast = tick + categoryRecoveryTime;
		//this is because item catalog cds, we need record it down
		m_categoryCooldowns[category].lastcast = tick + categoryRecoveryTime;
	}
}
bool SpellMgr::IsCatalogCooldown(uint32 spell)
{
	_SpellEntry& spellentry1 = DBStore::g_instance.m_spells[spell];
	map<uint32, CategoryCooldown>::iterator i = m_categoryCooldowns.find(spellentry1.Category);
	if (i == m_categoryCooldowns.end())
		return true;
	return i->second.lastcast <= GetWoWTickCount();
}

void SpellMgr::OnSpellCatalogCooldown(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count, category, time;
	uint32 tick = GetWoWTickCount();
	packet >> count;
	for (uint32 i = 0; i < count; i ++)
	{
		packet >> category;
		packet >> time;
		map<uint32, CategoryCooldown>::iterator ii = m_categoryCooldowns.find(category);
		if (ii != m_categoryCooldowns.end())
			ii->second.lastcast = tick + time;
	}
}
//server tells client the spell is CD
void SpellMgr::OnCooldownEvent(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 spell;
	packet >> spell;
	bool isPet = packet.ReadBit();
	packet.ResetBits();
	//map<uint32, SpellInfo>::iterator ii = m_learnedspell.find(spell);
	//if (ii != m_learnedspell.end())
	//	ii->second.lastcast = GetWoWTickCount();// - i->second.cooldown;
}
void SpellMgr::OnClearCooldown(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 count, spell;
	uint32 tick = GetWoWTickCount();
	if (cmd == SMSG_CLEAR_COOLDOWNS)
	{
		WoWGUID guid;
		packet >> guid;
		packet >> count;
		if (guid != m_game.GetID())//not player
			return;
	}
	else
		count = 1;
	for (uint32 i = 0; i < count; i ++)
	{
		packet >> spell;
		map<uint32, SpellInfo*>::iterator ii = m_learnedspell.find(spell);
		if (ii != m_learnedspell.end())
			ii->second->lastcast = tick;// - i->second.cooldown;
	}
	if (cmd == SMSG_CLEAR_COOLDOWN)
	{
		bool ClearOnHold = packet.ReadBit();
		bool unk = packet.ReadBit();
		packet.ResetBits();
	}

}

void SpellMgr::OnSpellModifierFlat(OpcodeServer cmd, ByteBuffer &packet)
{
	uint32 count;
	packet >> count;
	
    for (uint32 i = 0; i < count; ++i)
    {
		uint8 mod;
		uint32 modCount;
		packet >> mod >> modCount;;
		if (mod == SPELLMOD_RANGE/* || mod == SPELLMOD_GLOBAL_COOLDOWN || mod == SPELLMOD_COST*/)
		{
	        for (uint32 j = 0; j < modCount; ++j)
		    {
				uint32 value;
				float amount;
				uint8 bitpos;
				packet >> amount >> bitpos;
				if (cmd == SMSG_SET_FLAT_SPELL_MODIFIER)
					value = *(uint32 *)&amount;
				uint32 bit = ((uint32)1) << (bitpos % 32);
				uint32 index = bitpos / 32;
				/*for (map<CString, list<SpellInfo *>>::iterator i = m_spellgroups.begin(); i != m_spellgroups.end(); i ++)
				{
					for(list<SpellInfo *>::iterator j = i->second.begin(); j != i->second.end(); j ++)
					{
						if ((*j)->entry->SpellFamilyFlags[index] & bit)
						{
							float *p = NULL;
							if (mod == SPELLMOD_RANGE)
								p = &(*j)->range;
							if (cmd == SMSG_SET_PCT_SPELL_MODIFIER)
							{
								*p = (*p) * amount;
							}
						}
					}
				}*/
			}
        }
		else // fro speed up
		{
	        for (uint32 j = 0; j < modCount; ++j)
		    {
				float amount;
				uint8 bitpos;
				packet >> amount >> bitpos;
			}
		}
    }
}
