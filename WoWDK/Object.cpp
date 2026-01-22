#include "Object.h"
#include "Game.h"



float __cdecl WoWObject::GetObjectSize(void)const 
{
	return IsUnit() ? ToUnit()->GetBoundingRadius() : 0.39f;
}

bool Unit::IsMonster()
{
	return IsMonster(CObjectManager::GetFactionTemplate(m_unitData.FactionTemplate));
}
bool Unit::IsMonster(FactionTemplateEntry const* ft)
{
	return ft == NULL ? false : (ft->FactionGroup & FACTION_MASK_MONSTER) || (!(ft->FactionGroup & (FACTION_MASK_ALLIANCE | FACTION_MASK_HORDE)) && (IsHostile(ft) || IsNeutral(ft)));
}
bool Unit::IsNeutral()
{
	return IsNeutral(CObjectManager::GetFactionTemplate(m_unitData.FactionTemplate));
}
bool Unit::IsHostile()
{
	return IsHostile(CObjectManager::GetFactionTemplate(m_unitData.FactionTemplate));
}
bool Unit::IsHostile(FactionTemplateEntry const*ft)
{
	return ft == NULL ? false : (ft->EnemyGroup & FACTION_MASK_PLAYER/* && !(ft->EnemyMask & FACTION_MASK_ALLIANCE || ft->EnemyMask & FACTION_MASK_HORDE)*/);
}
bool Unit::IsNeutral(FactionTemplateEntry const*ft)
{
	return ft == NULL ? false : (ft->EnemyGroup == 0 && ft->FriendGroup == 0);
}


bool PathNode::Calculate()
{
	if (ticks.size() > 0 || nodes.size() == 0)
		return true;
	float total = 0;
	list<float> distances;
	Node *last = &from;
	for (list<Node>::iterator i = nodes.begin(); i != nodes.end(); i ++)
	{
		float d = 0;
		if (splineFlags & SmoothGroundPath)
			d = last->GetDistance3D(*i);
		else 
			d = last->GetDistance(*i);
		distances.push_back(d);
		total += d;
		last = &(*i);
	}
	uint32 lastick = start;


	//fix:time is not correct, we should calculated it by ourself?
	//uint32 oldtime = time;
	//time = time = total * 1000 / ((path.splineFlags & Walkmode) ? GetSpeed(MOVE_WALK) : GetSpeed(MOVE_RUN));
	//game.Log(4, _T("After we calculation, is doesnt need to take such time:%d to run to the destination, new value is:%d"), oldtime, time);
	for (list<float>::iterator i = distances.begin(); i != distances.end(); i ++)
	{
		uint32 endtick = ((*i) / total) * time + lastick;
		ticks.push_back(endtick);
		lastick = endtick;
		//list<float>::iterator ii = i;
		//if (!target || (++ii != distances.end() && ++ii != distances.end()))
		//	lastick = endtick;
	}
	return true;
}
PathNode::Node PathNode::_GetPosition(uint32 when, const WoWGUID &target)
{
	if (start == 0 || nodes.size() == 0)
		return from;
	if (when >= start + time || (Calculate() && !target && nodes.size() > 0 && when >= *ticks.rbegin()))
	{
	/*	if (another && target && nodes.size() > 1)
		{
			list<Node>::iterator i = nodes.end();
			--(--i);
			return *i;
		}*/
		
		return *nodes.rbegin();
	}
	uint32 last = start;
	Node result = from;
	list<Node>::iterator j = nodes.begin();
	for (list<uint32>::iterator i = ticks.begin(); i != ticks.end(); i ++)
	{
		if (when <= *i)
		{
			if (*i != last)
			{
				result.x += (j->x - result.x) * (when - last) / (*i - last);
				result.y += (j->y - result.y) * (when - last) / (*i - last);
				result.z += (j->z - result.z) * (when - last) / (*i - last);
			}
			break;
		}
		last = *i;
		result = *j++;
	}
	return result;
}

WorldPosition Unit::GetRealPosition(CGame &game, uint32 when, bool o)
{
	WorldPosition result = _wpos;
	if (path.start != 0 && path.nodes.size() > 0)
	{
		PathNode::Node node = path._GetPosition(GetWoWTickCount() + when, WoWGUID());
		result.x = node.x;
		result.y = node.y;
		result.z = node.z;
	}
	if (o)
	{
		if (FacingGUID.IsEmpty())
		{
			WoWPoint upos;
			if (game.GetUnitPosition(FacingGUID, upos))
			{
				result.o = CMovement::CalculateOrientation(result.x, result.y, upos.x, upos.y, false);
				_wpos.o = result.o;
			}
		}
		else if (FaceDirection != 0.f)
			result.o = FaceDirection;
		else
			result.o = _wpos.o;
	}
	if (!TransportGUID.IsEmpty())
	{
		WoWPoint upos;
		if (game.GetUnitPosition(TransportGUID, upos))
		{
			result.x += upos.x;
			result.y += upos.y;
			result.z += upos.z;
			//result.o += upos.o;
		}
	}
	return result;
}
bool Unit::IsOnPatrolPath(const WorldPosition &to, float radius)
{
	if (path.nodes.size() == 0)
		return false;
	const WorldPosition *from = GetPositionPtr();
	for (list<PathNode::Node>::iterator i = path.nodes.begin(); i != path.nodes.end(); i++)
	{
		float x1 = to.x - from->x;
		float x2 = to.x - i->x;
		float y1 = to.y - from->y;
		float y2 = to.y - i->y;
		if (fabs(x1) < 3.f && fabs(y1) < 3.f)
			return true;
		if (fabs(x2) < 3.f && fabs(y2) < 3.f)
		{
			return true;
		}
		if ((x1 > 0.f && x2 > 0.f) || (x1 < 0.f && x2 < 0.f) || (y1 > 0.f && y2 > 0.f) || (y1 < 0.f && y2 < 0.f))
			continue;
		float dx = i->x - from->x;
		float dy = i->y - from->y;
		float value = 0.f;
		if (fabs(dx) > fabs(dy))
		{
			if (fabs(to.y - ((to.x - from->x) * dy / dx + from->y)) < radius)
				return true;
		}
		else
		{
			if (fabs(to.x - ((to.y - from->y) * dx / dy + from->x)) < radius)
				return true;
		}
	}
	return false;
}


void Unit::OnStartAttack()
{
	if (path.start == 0 || path.nodes.size() == 0)
		return;
	/*PathNode::Node pos = path.GetPosition(GetWoWTickCount());
	_wpos.x = pos.x;
	_wpos.y = pos.y;
	_wpos.z = pos.z;
	path.start = 0;*/
}

void Unit::OnMonsterMove(CGame &game, OpcodeServer cmd, ByteBuffer &packet)
{
	//reset the path state
	path.clear();
	//WorldPosition dest;
	uint8 Mode, VehicleExitVoluntary;
	uint32 Elapsed, FadeObjectTime, Waypoints, packedDeltas;

	WorldPosition pos;
	packet >> pos.x >> pos.y >> pos.z;
	path.from.x = pos.x;
	path.from.y = pos.y;
	path.from.z = pos.z;
	packet >> m_nSplineId;
	//ctm disappear?
#ifdef WLK
	WorldPosition dest;
	packet >> dest.x >> dest.y >> dest.z;
#endif

	bool CrzTeleport = packet.ReadBit();
	uint32  StopDistanceTolerance = packet.ReadBits(3);
	packet.ResetBits();

	// >> m_lastmovetime >> type
	packet >> path.splineFlags;
	//packet >> AnimTier;
	//packet >> TierTransStartTime;
	packet >> Elapsed >> path.time >> FadeObjectTime;
	packet >> Mode;
	//packet >> VehicleExitVoluntary;

	path.start = GetWoWTickCount() - Elapsed;

    TransportGUID = ReadPackedGuid(packet);
	packet >> VehicleSeat;

	uint32 type = packet.ReadBits(2);
	Waypoints = packet.ReadBits(16);
	//shadowland
	VehicleExitVoluntary = packet.ReadBit();
	bool Interpolate = packet.ReadBit();

	packedDeltas = packet.ReadBits(16);
	bool HasSplineFilter = packet.ReadBit();
	bool HasSpellEffectExtraData = packet.ReadBit();
	bool HasJumpExtraData = packet.ReadBit();
	//shadowland
	bool hasAnimTier = packet.ReadBit();
	bool hasUnk901 = false;//packet.ReadBit();

	packet.ResetBits();

	if (HasSplineFilter)
	{
		uint32 count, FilterFlags;
		float BaseSpeed, DistToPrevFilterKey;
		uint16 StartOffset, AddedToStart;
		packet >> count >> BaseSpeed >> StartOffset >> DistToPrevFilterKey >> AddedToStart;

		for (uint32 i = 0; i < count; i++)
		{
			uint16 IDx, Speed;
			packet >> IDx >> Speed;
		}
		FilterFlags = packet.ReadBits(2);
		packet.ResetBits();
	}
	FaceDirection = 0.f;
	FacingGUID.Clear();
	WorldPosition FaceSpot;
	switch (type)
	{
		case 1:
		{
			packet >> FaceSpot.x >> FaceSpot.y >> FaceSpot.z;
			FaceDirection = CMovement::CalculateOrientation(_wpos.x, _wpos.y, FaceSpot.x, FaceSpot.y, false);
			_wpos.o = FaceDirection;
			break;
		}
		case 2:
		{
			packet >> FaceDirection;
			FacingGUID = ReadPackedGuid(packet);
			break;
		}
		case 3:
		{
			packet >> FaceDirection;
			_wpos.o = FaceDirection;
			break;
		}
	}
	PathNode::Node end;
    for (uint32 i = 0; i < Waypoints; i++)
    {
		PathNode::Node step;
		packet >> step.x >> step.y >> step.z;
		path.nodes.push_back(step);//last was the first step
		if (i == 0)
			end = step;
    }
	PathNode::Node mid;
	if (packedDeltas > 0)
	{
		mid.x = (pos.x + end.x) * 0.5f;
		mid.y = (pos.y + end.y) * 0.5f;
		mid.z = (pos.z + end.z) * 0.5f;
		path.nodes.clear();
	}
    for (uint32 i = 0; i < packedDeltas; i++)
    {
		int32 delta;
		packet >> delta;
		PathNode::Node step;
		step.x = mid.x - ((delta & 0x7FF) << 21 >> 21) * 0.25f;
		step.y = mid.y - ((((delta >> 11) & 0x7FF) << 21) >> 21) * 0.25f;
		step.z = mid.z - ((delta >> 22 << 22) >> 22) * 0.25f;
		path.nodes.push_back(step);
    }
	if (HasSpellEffectExtraData)
	{
		WoWGUID target = ReadPackedGuid(packet);
		uint32 SpellVisualID, ProgressCurveID, ParabolicCurveID;
		float JumpGravity;
		packet >> SpellVisualID >> ProgressCurveID >> ParabolicCurveID >> JumpGravity;
	}
	if (HasJumpExtraData)
	{
		float JumpGravity;
		uint32 StartTime, Duration;
		packet >> JumpGravity >> StartTime >> Duration;
	}
	if (hasAnimTier)
	{
		uint32 TierTransitionID, StartTime, EndTime;
		uint8 AnimTier;
		packet >> TierTransitionID >> StartTime >> EndTime >> AnimTier;
	}

	if (hasUnk901)
	{
		for (int i = 0; i < 16; ++i)
		{
			uint32 Unknown1, Unknown2, Unknown3, Unknown4;
			packet >> Unknown1 >> Unknown2 >> Unknown3 >> Unknown4;
		}
	}

	if (packedDeltas > 0)
		path.nodes.push_back(end);

	if (!(path.splineFlags & TransportEnter))//if enter, the pos is relative
	{
		_wpos.x = pos.x;
		_wpos.y = pos.y;
		_wpos.z = pos.z;
		if (!(path.splineFlags & TransportExit) && Elapsed && Elapsed >= path.time && Waypoints > 0)
		{
			_wpos.x = end.x;
			_wpos.y = end.y;
			_wpos.z = end.z;
		}
	}
	if (type == 0)
	{
		if (path.nodes.size() == 1)
		{
			_wpos.o = CMovement::CalculateOrientation(pos.x, pos.y, end.x, end.y, false);
		}
		if ((path.splineFlags & OrientationInversed) && _wpos.o != 0.f)
			_wpos.o = -_wpos.o;
	}

	//game.Log(5, "x:%f y:%f z:%f dest x:%f, dest y:%f, dest z:%f elapsed:%d, total:%d, waypoints:%d", pos.x, pos.y, pos.z, dest.x, dest.y, dest.z, Elapsed, path.time, Waypoints);
	//game.Log(5, "end pos.x:%f end pos.y:%f end pos.z:%f face mode:%d face direction:%f, face guid:%d %d %d %d, get orientation:%f", end.x, end.y, end.z, type, FaceDirection, FacingGUID, _wpos.o);
}
//////////////////////////////////////////////////////////////////////////
////
//////////////////////////////////////////////////////////////////////////
WorldPosition Player::GetRealPosition(CGame &game, uint32 when, bool o)
{
	if (!m_mi || !(m_mi->flags & MOVEMENTFLAG_FORWARD) || (m_mi->flags & MOVEMENTFLAG_ROOT) || (m_mi->flags & MOVEMENTFLAG_PENDING_ROOT))
		return _wpos;
	float speed = GetSpeed(MOVE_RUN);
	if (m_mi->flags & MOVEMENTFLAG_SWIMMING)
		speed = GetSpeed(MOVE_SWIM);
	else if (m_mi->flags & MOVEMENTFLAG_FLYING)
		speed = GetSpeed(MOVE_FLIGHT);
	else if (m_mi->flags & MOVEMENTFLAG_WALKING)
		speed = GetSpeed(MOVE_WALK);
	uint32 current = GetWoWTickCount();
	float cosAngle = cos(m_mi->pos->o);
	float sinAngle = sin(m_mi->pos->o);
	float step = speed * (current - m_mi->time) / 1000.0f;
	WorldPosition result;
	result.x = _wpos.x + step * cosAngle;
	result.y = _wpos.y + step * sinAngle;
	result.z = game.m_map.GetHeight(result.x, result.y, _wpos.z, DEFAULT_FROM_HEIGHT, DEFAULT_HEIGHT_SEARCH);
	result.o = _wpos.o;
	//update transport position...
	return result;
}

//////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////
TransportAnimationEntry const* TransportAnimation::GetAnimNode(uint32& time) const
{
	auto itr = Path.lower_bound(time);
	if (itr != Path.end())
	{
		time = itr->first - time;
		itr--;
		if (itr != Path.end())
			return itr->second;
		return Path.begin()->second;
	}
	return nullptr;
}
#include "G3D/Quat.h"
WorldPosition GameObject::GetRealPosition(CGame& game, uint32 &when, uint32* tonext)
{
	uint32 entry = GetEntry();
	TransportAnimationContainer::iterator i = DBStore::g_instance.m_transportAnimations.find(entry);
	if (i == DBStore::g_instance.m_transportAnimations.end())
		return _wpos;
	WorldPosition result = _wpos;
	when = (m_serverTime + GetWoWTickCount() - m_createTime) % i->second.TotalTime;
	uint32 to = when;
	TransportAnimationEntry const* node = i->second.GetAnimNode(to);
	if (tonext)
		*tonext = to;
	if (node)
	{
		if (m_rotation)
		{
			G3D::Quat rotation;
			float X = (m_rotation >> 42) * (1.0f / 2097152.0f);
			float Y = (((m_rotation << 22) >> 32) >> 11) * (1.0f / 1048576.0f);
			float Z = (m_rotation << 43 >> 43) * (1.0f / 1048576.0f);

			float W = X * X + Y * Y + Z * Z;
			if (fabs(W - 1.0f) >= (1 / 1048576.0f))
				W = (float)sqrt(1.0f - W);
			else
				W = 0.0f;
			rotation = G3D::Quat(X, Y, Z, W);

			G3D::Vector3 pos = rotation.toRotationMatrix()
				* G3D::Matrix3::fromEulerAnglesZYX(_wpos.o, 0.0f, 0.0f)
				* G3D::Vector3(node->Pos[0], node->Pos[1], node->Pos[2]);
			result.x += pos.x;
			result.y += pos.y;
			result.z += pos.z;
		}
		else
		{
			//subway looks like this
			result.x += node->Pos[0];
			result.y -= node->Pos[1];
			result.z += node->Pos[2];
		}
		//maybe we need add the left time
	}
	return result;
}
uint32 GameObject::GetTime()
{
	return (m_serverTime + GetWoWTickCount() - m_createTime);
}
uint32 GameObject::GetTransportTime(uint32 current)
{
	return (m_serverTime + current - m_createTime);
}
uint32 GameObject::GetTransportCreateCycleTime()
{
	return m_serverTime % m_gameObjectData.Level._value;
}
