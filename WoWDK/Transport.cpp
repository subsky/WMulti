#include "Transport.h"

Transport Transport::instance;

BOOL Transport::Take(CGame& game, uint32 id, int param)
{
	if (id == Subway::TRAM_ID && (param == Subway::TO_IRONFORGE || param == Subway::TO_STORMWIND))
	{
		Subway subway;
		return subway.To(game, param);
	}
	if (id == TheramoreBoat::BOAT_ID && (param == TheramoreBoat::TO_KALIMDOR || param == TheramoreBoat::TO_EASTKINGDOM))
	{
		TheramoreBoat boat;
		return boat.To(game, param);
	}
	if (id == BootyBayBoat::BOAT_ID && (param == BootyBayBoat::TO_KALIMDOR || param == BootyBayBoat::TO_EASTKINGDOM))
	{
		BootyBayBoat boat;
		return boat.To(game, param);
	}	
	return FALSE;
}


BOOL IsInZone(float x, float y, const WoWPoint& topleft, const WoWPoint& btnright)
{
	return x <= topleft.x && x >= btnright.x && y <= topleft.y && y >= btnright.y;
}

BOOL Subway::To(CGame& game, int dest)
{
	float x, y, z;
	uint32 map = game.GetMapID();
	if (map != 0 && map != DeeprunTram)
	{
		game.Log(2, _T("cant take subway from other maps(0/369)"));
		return FALSE;
	}
	game.GetPosition(&x, &y, &z, NULL, NULL);
	BOOL inIronforge = IsInZone(x, y, Ironforge_topleft, Ironforge_botright);
	BOOL inDunMorogh = IsInZone(x, y, DunMorogh_topleft, DunMorogh_botright);
	BOOL inStormwind = IsInZone(x, y, Stormwind_topleft, Stormwind_botright);
	BOOL inElwynn = IsInZone(x, y, Elwynn_topleft, Elwynn_botright);
	if (map == 0)
	{
		uint32 areaTrigger = LEAVE_IRONFORGE;
		if (dest == TO_STORMWIND)
		{
			if (inStormwind || inElwynn)
			{
				game.Log(2, _T("already at Stormwind!"));
				return TRUE;
			}
			if (!inIronforge && !inDunMorogh)
			{
				game.Log(2, _T("not from DunMorogh/Ironforge"));
				return FALSE;
			}
		}
		else if (dest == TO_IRONFORGE)
		{
			if (inIronforge || inDunMorogh)
			{
				game.Log(2, _T("already at Ironforge!"));
				return TRUE;
			}
			if (!inStormwind && !inElwynn)
			{
				game.Log(2, _T("not from Elwynn/Stormwind"));
				return FALSE;
			}
			areaTrigger = LEAVE_STORMWIND;
		}
		else
		{
			game.Log(2, _T("dont know to where"));
			return FALSE;
		}
		const AreaTriggerEntry *entry = DBStore::g_instance.m_areatrigger.LookupEntry(areaTrigger);
		z = entry->Pos.Z - entry->Radius /2;
		game.RunTo(entry->Pos.X, entry->Pos.Y, z, 1.f, 0.5f);
		game.m_world.ChangeArea(areaTrigger, false);

		map = game.GetMapID();
	}
	//phase 2:
	if (map != DeeprunTram)
	{
		game.Log(2, _T("not in DeeprunTram, cant take subway"));
		return FALSE;
	}
	WoWPoint pos;
	game.GetPosition(&pos.x, &pos.y, &pos.z, NULL, NULL);
	bool nearIronForge = abs(pos.y - 8) < 100;
	bool nearStormwind = abs(pos.y - 2490) < 100;
	if (nearIronForge && dest == TO_STORMWIND)
	{
		game.RunTo(ironforge_side.x, ironforge_side.y, ironforge_side.z, 1.f, 0.1f);
		game.RunTo(ironforge_side.x, ironforge_side.y, ironforge_side.z, 0.f, 0.1f);
		WoWGUID tram;
		WoWPoint pos;
		uint32 time;
		while (!(tram = game.GetGameObject(TRAM_ID)) || !game.GetTransportPosition(tram, pos, &time) || fabs(pos.y - ironforge_side.y) > 10.f || time < 2000)
		{
			if (game.IsGameEnd())
				return FALSE;
			Sleep(100);
		} 
		game.RunTo(ironforge_platform.x - 1.f, ironforge_platform.y, ironforge_platform.z, 0.f, 0.f);//dont update height
		game.ChangeTransport(tram, true, -1);

		while (!(tram = game.GetGameObject(TRAM_ID)) || !game.GetTransportPosition(tram, pos, &time) || fabs(pos.y - stormwind_side.y) > 10.f)
		{
			if (game.IsGameEnd())
				return FALSE;
			Sleep(100);
		}
		game.ChangeTransport(tram, false, -1);
		game.RunTo(stormwind_side.x, stormwind_side.y, stormwind_side.z, 0.f, 0.f);//dont update height

	}
	else if (nearStormwind && dest == TO_IRONFORGE)
	{
		game.RunTo(stormwind_side.x, stormwind_side.y, stormwind_side.z, 1.f, 0.1f);
		game.RunTo(stormwind_side.x, stormwind_side.y, stormwind_side.z, 0.f, 0.1f);
		WoWGUID tram;
		WoWPoint pos;
		uint32 time;
		while (!(tram = game.GetGameObject(TRAM_ID)) || !game.GetTransportPosition(tram, pos, &time) || fabs(pos.y - stormwind_side.y) > 10.f || time < 2000)
		{
			if (game.IsGameEnd())
				return FALSE;
			Sleep(100);
		}
		game.RunTo(stormwind_platform.x, stormwind_platform.y, stormwind_platform.z, 0.f, 0.f);//dont update height
		game.ChangeTransport(tram, true, -1);

		while (!(tram = game.GetGameObject(TRAM_ID)) || !game.GetTransportPosition(tram, pos, &time) || fabs(pos.y - ironforge_side.y) > 10.f)
		{
			if (game.IsGameEnd())
				return FALSE;
			Sleep(100);
		}
		game.ChangeTransport(tram, false, -1);
		game.RunTo(ironforge_side.x, ironforge_side.y, ironforge_side.z, 0.f, 0.f);//dont update height

	}
	//phase 3:
	uint32 areaTrigger = ENTER_IRONFORGE;
	if (dest == TO_STORMWIND)
		areaTrigger = ENTER_STORMWIND;

	const AreaTriggerEntry* entry = DBStore::g_instance.m_areatrigger.LookupEntry(areaTrigger);
	z = entry->Pos.Z - entry->Radius / 2;
	game.RunTo(entry->Pos.X, entry->Pos.Y, z, 1.f, 0.5f);
	game.m_world.ChangeArea(areaTrigger, false);

	return TRUE;
}
/////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////
BOOL TheramoreBoat::To(CGame& game, int dest)
{
	if (dest == TO_KALIMDOR)
	{
		if (game.GetMapID() != 0)//east_kingdom
			return true;
		game.RunTo(-3894.915039, -595.654846, 5.513146, 1.f, 0.f);
		WoWGUID boat;
		GameObjectTemplate* go;
		TransportTemplate* tt;

		WorldPosition pos;
		uint32 timeleft = 0;
		uint32 time = 0;
		while (!(boat = game.GetGameObject(BOAT_ID)) || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 0, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			Sleep(100);
		}
		//if (timeleft > 50000)
			//if the transport time too close to the aboarding time, it will get dc with CMSG_MOVE_CHANGE_TRANSPORT
		//	Sleep(3000);
		//game.RunTo(-3901.473389, -584.018860, 6.026124, 0.f, 0.f);
		game.RunTo(-3895.567871, -594.367249, 5.798739, 0.f, 0.f);
		game.RunTo(-3901.100342, -583.822937, 6.029700, 0.f, 0.f);

		//
		game.ChangeTransport(boat, true, -1);

		game.m_action.Reset(CActionState::_CHANGEAREA);
		game.m_action.Lock(120000);

		/*while (1)
		{
			int map = game.GetMapID();
			if (map == 0)
				map = 1;
			else if (map == 1)
				map = 0;
			while (game.GetMapID() != map)
				Sleep(100);
			while (!(boat = game.GetGameObject(BOAT_ID)) || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), map, pos)) < 5000)
			{
				if (game.IsGameEnd())
					return FALSE;
				Sleep(100);
			}
			if (timeleft > 55000)
				Sleep(3000);
			game.Log(2, _T("makr player ready"));
			game.MarkPlayerReadyIfOnTransport();

			game.m_action.m_type = CActionState::_CHANGEAREA;
		}*/

		//kalimdor
		while ((boat = game.GetTransportOn()).IsEmpty() || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 1, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		if (timeleft > 55000)
			Sleep(3000);
		game.MarkPlayerReadyIfOnTransport();
		//-4006.934814, -4732.107910, 5.792648
		////movement will auto get off the transport at last step
		//if not leaving transport while we are moving, we will get d/c
		game.RunTo(-4005.225342, -4734.127441, 5.809811, 0.f, 0.f);
		game.RunTo(-4004.147217, -4732.904297, 5.362406, 0.f, 0.f);
		//game.ChangeTransport(boat, false, -1);
		Sleep(5000);

	}
	else if (dest == TO_EASTKINGDOM)
	{
		if (game.GetMapID() != 1)//kalimdor
			return true;
		game.RunTo(-4004.147217, -4732.904297, 5.362406, 1.f, 0.f);
		WoWGUID boat;
		GameObjectTemplate* go;
		TransportTemplate* tt;

		WorldPosition pos;
		uint32 timeleft = 0;
		uint32 time = 0;
		while (!(boat = game.GetGameObject(BOAT_ID)) || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 1, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		//
		game.RunTo(-4005.225342, -4734.127441, 5.809811, 0.f, 0.f);
		game.RunTo(-4013.046143, -4743.643066, 6.062882, 0.f, 0.f);
		game.ChangeTransport(boat, true, -1);

		game.m_action.Reset(CActionState::_CHANGEAREA);
		game.m_action.Lock(120000);


		//east kingdom
		while ((boat = game.GetTransportOn()).IsEmpty() || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 0, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		if (timeleft > 55000)
			Sleep(3000);
		game.MarkPlayerReadyIfOnTransport();

		//-3898.282471, -595.529785, 6.144108
		//game.ChangeTransport(boat, false, -1);
		game.RunTo(-3895.567871, -594.367249, 5.798739, 0.f, 0.f);
		game.RunTo(-3894.915039, -595.654846, 5.513146, 0.f, 0.f);
	}
}
/////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////
BOOL BootyBayBoat::To(CGame& game, int dest)
{
	if (dest == TO_KALIMDOR)
	{
		if (game.GetMapID() != 0)//east_kingdom
			return true;
		game.RunTo(-14277.988281, 570.065002, 5.853936, 1.f, 0.f);
		WoWGUID boat;
		GameObjectTemplate* go;
		TransportTemplate* tt;

		WorldPosition pos;
		uint32 timeleft = 0;
		uint32 time = 0;
		while (!(boat = game.GetGameObject(BOAT_ID)) || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 0, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		//if (timeleft > 50000)
			//if the transport time too close to the aboarding time, it will get dc with CMSG_MOVE_CHANGE_TRANSPORT
		//	Sleep(3000);
		//game.RunTo(-3901.473389, -584.018860, 6.026124, 0.f, 0.f);
		game.RunTo(-14277.708984, 570.801270, 5.915485, 0.f, 0.f);
		game.RunTo(-14273.883789, 581.289673, 6.139915, 0.f, 0.f);
		//-14274.007812, 581.213013, 6.100999

		//
		game.ChangeTransport(boat, true, -1);

		game.m_action.Reset(CActionState::_CHANGEAREA);
		game.m_action.Lock(120000);

		//kalimdor
		while ((boat = game.GetTransportOn()).IsEmpty() || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 1, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		if (timeleft > 55000)
			Sleep(3000);
		game.MarkPlayerReadyIfOnTransport();

		//-4006.934814, -4732.107910, 5.792648
		//game.ChangeTransport(boat, false, -1);

		game.RunTo(-995.781921, -3832.927734, 5.749805, 0.f, 0.f);//board
		game.RunTo(-995.022339, -3831.781006, 5.594589, 0.f, 0.f);


	}
	else if (dest == TO_EASTKINGDOM)
	{
		if (game.GetMapID() != 1)//kalimdor
			return true;
		game.RunTo(-995.022339, -3831.781006, 5.594589, 1.f, 0.f);
		WoWGUID boat;
		GameObjectTemplate* go;
		TransportTemplate* tt;

		WorldPosition pos;
		uint32 timeleft = 0;
		uint32 time = 0;
		while (!(boat = game.GetGameObject(BOAT_ID)) || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 1, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		//
		game.RunTo(-995.781921, -3832.927734, 5.749805, 0.f, 0.f);
		game.RunTo(-1001.97803, -3843.72021, 6.078995, 0.f, 0.f);//middle
		game.ChangeTransport(boat, true, -1);

		game.m_action.Reset(CActionState::_CHANGEAREA);
		game.m_action.Lock(120000);
		/*while (1)
		{
			int map = game.GetMapID();
			if (map == 0) 
				map = 1;
			else if (map == 1) 
				map = 0;
			while (game.GetMapID() != map)
				Sleep(100);
			while (!(boat = game.GetGameObject(BOAT_ID)) || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), map, pos)) < 5000)
			{
				if (game.IsGameEnd())
					return FALSE;
				Sleep(100);
			}
			if (timeleft > 55000)
				Sleep(3000);
			game.Log(2, _T("makr player ready"));
			game.MarkPlayerReadyIfOnTransport();

			game.m_action.m_type = CActionState::_CHANGEAREA;
		}*/


		//east kingdom
		while ((boat = game.GetTransportOn()).IsEmpty() || !(go = game.m_object.GetGameObjectTemplate(BOAT_ID, boat, true)) || !(tt = TransportTemplate::Load(go)) || (timeleft = tt->Aboarding(time = game.m_object.GetTransportTime(boat), game.m_object.GetGameObjectLevel(boat), 0, pos)) < 5000)
		{
			if (game.IsGameEnd())
				return FALSE;
			if (game.IsDead())
				return FALSE;
			Sleep(100);
		}
		if (timeleft > 55000)
			Sleep(3000);
		game.MarkPlayerReadyIfOnTransport();

		//-3898.282471, -595.529785, 6.144108
		//game.ChangeTransport(boat, false, -1);
		game.RunTo(-14277.708984, 570.801270, 5.915485, 0.f, 0.f);
		game.RunTo(-14277.988281, 570.065002, 5.853936, 0.f, 0.f);
	}
}
////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////
class Matrix4D {
public:

	double elt[4][4];

	Matrix4D(
		double r1c1, double r1c2, double r1c3, double r1c4,
		double r2c1, double r2c2, double r2c3, double r2c4,
		double r3c1, double r3c2, double r3c3, double r3c4,
		double r4c1, double r4c2, double r4c3, double r4c4)
	{
		elt[0][0] = r1c1; elt[0][1] = r1c2; elt[0][2] = r1c3; elt[0][3] = r1c4;
		elt[1][0] = r2c1; elt[1][1] = r2c2; elt[1][2] = r2c3; elt[1][3] = r2c4;
		elt[2][0] = r3c1; elt[2][1] = r3c2; elt[2][2] = r3c3; elt[2][3] = r3c4;
		elt[3][0] = r4c1; elt[3][1] = r4c2; elt[3][2] = r4c3; elt[3][3] = r4c4;
	}
	
};
class Vector4D {
private:

public:

	// construction
	Vector4D(double fX, double fY, double fZ, double fW) {
		x = fX;
		y = fY;
		z = fZ;
		w = fW;
	}
	Vector4D operator*(const Matrix4D& M) const
	{
		return Vector4D(
			(x * M.elt[0][0]) + (y * M.elt[1][0]) + (z * M.elt[2][0]) + (w * M.elt[3][0]),
			(x * M.elt[0][1]) + (y * M.elt[1][1]) + (z * M.elt[2][1]) + (w * M.elt[3][1]),
			(x * M.elt[0][2]) + (y * M.elt[1][2]) + (z * M.elt[2][2]) + (w * M.elt[3][2]),
			(x * M.elt[0][3]) + (y * M.elt[1][3]) + (z * M.elt[2][3]) + (w * M.elt[3][3]));
	}
	double& operator[] (int i) {
		return ((double*)this)[i];
	}



	double x, y, z, w;

};
class Vector3D {
public:
	Vector3D() : x(0.0f), y(0.0f), z(0.0f) {
	}
	Vector3D(double fX, double fY, double fZ) : x(fX), y(fY), z(fZ) {
	}

	// coordinates
	double x, y, z;
	Vector3D operator*(double f) const {
		return Vector3D(x * f, y * f, z * f);
	}
	Vector3D operator+ (const Vector3D& rkVector) const {
		return Vector3D(x + rkVector.x, y + rkVector.y, z + rkVector.z);
	}
	Vector3D operator- (const Vector3D& rkVector) const {
		return Vector3D(x - rkVector.x, y - rkVector.y, z - rkVector.z);
	}
	double magnitude() const {
		return ::sqrt(x * x + y * y + z * z);
	}
	double length() const {
		return magnitude();
	}
};

static const Matrix4D s_catmullRomCoeffs(
	-0.5f, 1.5f, -1.5f, 0.5f,
	1.f, -2.5f, 2.f, -0.5f,
	-0.5f, 0.f, 0.5f, 0.f,
	0.f, 1.f, 0.f, 0.f);

void C_Evaluate(Vector3D const* vertice, double t, Matrix4D const& matr, Vector3D& result)
{
	Vector4D tvec(t * t * t, t * t, t, 1.f);
	Vector4D weights(tvec * matr);

	result = vertice[0] * weights[0] + vertice[1] * weights[1]
		+ vertice[2] * weights[2] + vertice[3] * weights[3];
}

void EvaluateCatmullRom(const std::vector<Vector3D>& points, int index, double t, Vector3D& result)
{
	C_Evaluate(&points[index - 1], t, s_catmullRomCoeffs, result);
}


void C_Evaluate_Derivative(Vector3D const* vertice, double t, Matrix4D const& matr, Vector3D& result)
{
	Vector4D tvec(3.f * t * t, 2.f * t, 1.f, 0.f);
	Vector4D weights(tvec * matr);

	result = vertice[0] * weights[0] + vertice[1] * weights[1]
		+ vertice[2] * weights[2] + vertice[3] * weights[3];
}
void EvaluateDerivativeCatmullRom(const std::vector<Vector3D>& points, int index, double t, Vector3D& result)
{
	//ASSERT(index >= index_lo && index < index_hi);
	C_Evaluate_Derivative(&points[index - 1], t, s_catmullRomCoeffs, result);
}

float SegLengthCatmullRom(std::vector<Vector3D>& points, int index)
{
	const static int stepsPerSegment = 20;

	Vector3D curPos, nextPos;
	const Vector3D* p = &points[index - 1];
	curPos = nextPos = p[1];

	int i = 1;
	double length = 0;
	while (i <= stepsPerSegment)
	{
		C_Evaluate(p, double(i) / double(stepsPerSegment), s_catmullRomCoeffs, nextPos);
		length += (nextPos - curPos).length();
		curPos = nextPos;
		++i;
	}
	return length;
}

int computeIndexInBounds(double length_, int index_lo, int index_hi, const double* lengths)
{
	int i = index_lo;
	int N = index_hi;
	while (i + 1 < N && lengths[i + 1] < length_)
		++i;

	return i;
}
void computeIndex(double length_, int index_lo, int index_hi, const double* lengths, int& out_idx, double& out_u)
{
	//ASSERT(t >= 0.f && t <= 1.f);
	//length_type length_ = t * length();
	out_idx = computeIndexInBounds(length_, index_lo, index_hi, lengths);
	ASSERT(out_idx < index_hi);
	out_u = (length_ - lengths[out_idx]) / (lengths[out_idx + 1] - lengths[out_idx]);
}

/////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////
TransportPathLeg::TransportPathLeg() = default;
TransportPathLeg::~TransportPathLeg() = default;
TransportPathLeg::TransportPathLeg(TransportPathLeg&&) noexcept = default;
TransportPathLeg& TransportPathLeg::operator=(TransportPathLeg&&) noexcept = default;

TransportTemplate::TransportTemplate() = default;
TransportTemplate::~TransportTemplate() = default;
TransportTemplate::TransportTemplate(TransportTemplate&&) noexcept = default;
TransportTemplate& TransportTemplate::operator=(TransportTemplate&&) noexcept = default;

std::map<uint32, TransportTemplate> g_templates;
TransportTemplate* TransportTemplate::Load(GameObjectTemplate const* goInfo)
{
	std::map<uint32, TransportTemplate>::iterator t = g_templates.find(goInfo->moTransport.taxiPathID);
	if (t != g_templates.end())
		return &t->second;
	g_templates[goInfo->moTransport.taxiPathID].GeneratePath(goInfo);
	return &g_templates[goInfo->moTransport.taxiPathID];
}

double TransportTemplate::CalculateDistanceMoved(double timePassedInSegment, double segmentDuration, bool isFirstSegment, bool isLastSegment) const
{
	if (isFirstSegment)
	{
		if (!isLastSegment)
		{
			double accelerationTime = std::fmin(AccelerationTime, segmentDuration);
			double segmentTimeAtFullSpeed = segmentDuration - accelerationTime;
			if (timePassedInSegment <= segmentTimeAtFullSpeed)
			{
				return timePassedInSegment * Speed;
			}
			else
			{
				double segmentAccelerationTime = timePassedInSegment - segmentTimeAtFullSpeed;
				double segmentAccelerationDistance = AccelerationRate * accelerationTime;
				double segmentDistanceAtFullSpeed = segmentTimeAtFullSpeed * Speed;
				return (2.0 * segmentAccelerationDistance - segmentAccelerationTime) * 0.5 * AccelerationRate * segmentAccelerationTime + segmentDistanceAtFullSpeed;
			}
		}

		return timePassedInSegment * Speed;
	}

	if (isLastSegment)
	{
		if (!isFirstSegment)
		{
			if (timePassedInSegment <= std::fmin(AccelerationTime, segmentDuration))
				return AccelerationRate * timePassedInSegment * 0.5 * timePassedInSegment;
			else
				return (timePassedInSegment - AccelerationTime) * Speed + AccelerationDistance;
		}

		return timePassedInSegment * Speed;
	}

	double accelerationTime = std::fmin(segmentDuration * 0.5, AccelerationTime);
	if (timePassedInSegment <= segmentDuration - accelerationTime)
	{
		if (timePassedInSegment <= accelerationTime)
			return AccelerationRate * timePassedInSegment * 0.5 * timePassedInSegment;
		else
			return (timePassedInSegment - AccelerationTime) * Speed + AccelerationDistance;
	}
	else
	{
		double segmentTimeSpentAccelerating = timePassedInSegment - (segmentDuration - accelerationTime);
		return (segmentDuration - 2 * accelerationTime) * Speed
			+ AccelerationRate * accelerationTime * 0.5 * accelerationTime
			+ (2.0 * AccelerationRate * accelerationTime - segmentTimeSpentAccelerating * AccelerationRate) * 0.5 * segmentTimeSpentAccelerating;
	}
}

uint32 TransportTemplate::Aboarding(uint32& time, uint32 level, uint32 mapId, WorldPosition &pos) const
{
	//time %= TotalPathTime;
	time %= level;
	//uint32 time = time_ % level;//now the client cant calculating the right value of x, y when the go is rotating,
								// the packet will sent with the server time, to cheat the server

	// find leg
	TransportPathLeg const* leg = GetLegForMap(mapId);
	if (!leg)
		return 0;
	//if (leg->MapId != mapId)
	//	return 0;

	// find segment
	uint32 prevSegmentTime = leg->StartTimestamp;
	auto segmentItr = leg->Segments.begin();
	double distanceMoved = 0.0;
	bool isOnPause = false;
	uint32 result = 0;
	for (; segmentItr != std::prev(leg->Segments.end()); ++segmentItr)
	{
		if (time < segmentItr->SegmentEndArrivalTimestamp)
			break;

		distanceMoved = segmentItr->DistanceFromLegStartAtEnd;
		if (time < segmentItr->SegmentEndArrivalTimestamp + segmentItr->Delay)
		{
			result = segmentItr->SegmentEndArrivalTimestamp + segmentItr->Delay - time;
			isOnPause = true;
			break;
		}

		prevSegmentTime = segmentItr->SegmentEndArrivalTimestamp + segmentItr->Delay;
	}

	if (segmentItr == std::prev(leg->Segments.end()) && time > segmentItr->SegmentEndArrivalTimestamp)
		time = segmentItr->SegmentEndArrivalTimestamp;// wet -> theramore: sniff value is 1cf98 
													//theramoe -> wet :0x38313
	if (!isOnPause)
		distanceMoved += CalculateDistanceMoved(
			double(time - prevSegmentTime) * 0.001,
			double(segmentItr->SegmentEndArrivalTimestamp - prevSegmentTime) * 0.001,
			segmentItr == leg->Segments.begin(),
			segmentItr == std::prev(leg->Segments.end()));

	int splineIndex;
	double splinePointProgress;
	//computeIndex(std::fmin(distanceMoved / leg->Spline->length(), 1.0), splineIndex, splinePointProgress);
	computeIndex(distanceMoved, 1, leg->splinePath.size() - 2, leg->distance, splineIndex, splinePointProgress);

	Vector3D _pos, dir;
	EvaluateCatmullRom(leg->splinePath, splineIndex, splinePointProgress, _pos);
	EvaluateDerivativeCatmullRom(leg->splinePath, splineIndex, splinePointProgress, dir);
	float o = std::atan2(dir.y, dir.x) + float(M_PI);
	if (o < 0)
		o += float(2 * M_PI);
	if (o > 2 * M_PI)
		o -= float(2 * M_PI);
	pos.x = _pos.x;
	pos.y = _pos.y;
	pos.z = _pos.z;
	pos.o = o;

	return result;
}

TransportPathLeg const* TransportTemplate::GetLegForTime(uint32 time) const
{
	auto legItr = PathLegs.begin();
	while (legItr->StartTimestamp + legItr->Duration <= time)
	{
		++legItr;

		if (legItr == PathLegs.end())
			return nullptr;
	}

	return &*legItr;
}
TransportPathLeg const* TransportTemplate::GetLegForMap(uint32 map) const
{
	auto legItr = PathLegs.begin();
	while (legItr->MapId != map)
	{
		++legItr;

		if (legItr == PathLegs.end())
			return nullptr;
	}

	return &*legItr;
}

uint32 TransportTemplate::GetNextPauseWaypointTimestamp(uint32 time) const
{
	TransportPathLeg const* leg = GetLegForTime(time);
	if (!leg)
		return time;

	auto segmentItr = leg->Segments.begin();
	for (; segmentItr != std::prev(leg->Segments.end()); ++segmentItr)
		if (time < segmentItr->SegmentEndArrivalTimestamp + segmentItr->Delay)
			break;

	return segmentItr->SegmentEndArrivalTimestamp + segmentItr->Delay;
}

static void InitializeLeg(TransportPathLeg* leg, std::vector<TransportPathEvent>* outEvents, std::vector<TaxiPathNodeEntry const*> const& pathPoints, std::vector<TaxiPathNodeEntry const*> const& pauses,
	std::vector<TaxiPathNodeEntry const*> const& events, GameObjectTemplate const* goInfo, uint32& totalTime)
{
	std::transform(pathPoints.begin(), pathPoints.end(), std::back_inserter(leg->splinePath), [](TaxiPathNodeEntry const* node) { return Vector3D(node->Loc[0], node->Loc[1], node->Loc[2]); });


	ASSERT(pathPoints.size() < 50);
	//distance[0] = 0;
	//distance[1] = (splinePath[1] - splinePath[0]).length();
	for (int i = 1; i < pathPoints.size() - 2; i++)
	{
		leg->distance[i + 1] = SegLengthCatmullRom(leg->splinePath, i) + leg->distance[i];
	}
	//distance[splinePath.size() - 1] = (splinePath[splinePath.size() - 1] - splinePath[splinePath.size() - 2]).length() + distance[splinePath.size() - 2];

	leg->Segments.resize(pauses.size() + 1);

	auto legTimeAccelDecel = [&](double dist)
		{
			double speed = double(goInfo->moTransport.moveSpeed);
			double accel = double(goInfo->moTransport.accelRate);
			double accelDist = 0.5 * speed * speed / accel;
			if (accelDist >= dist * 0.5)
				return uint32(std::sqrt(dist / accel) * 2000.0);
			else
				return uint32((dist - (accelDist + accelDist)) / speed * 1000.0 + speed / accel * 2000.0);
		};

	auto legTimeAccel = [&](double dist)
		{
			double speed = double(goInfo->moTransport.moveSpeed);
			double accel = double(goInfo->moTransport.accelRate);
			double accelDist = 0.5 * speed * speed / accel;
			if (accelDist >= dist)
				return uint32((std::sqrt((dist + dist) / accel) /* + 0.0005*/) * 1000.0);
			else
				return uint32(((dist - accelDist) / speed + speed / accel /* + 0.0005*/) * 1000.0);
		};

	// Init segments
	size_t pauseItr = 0;
	size_t eventItr = 0;
	double splineLengthToPreviousNode = 0.0;
	uint32 delaySum = 0;
	if (!pauses.empty())
	{
		for (; pauseItr < pauses.size(); ++pauseItr)
		{
			auto pausePointItr = std::find(pathPoints.begin(), pathPoints.end(), pauses[pauseItr]);
			if (*pausePointItr == pathPoints.back()) // last point is a "fake" spline point, its position can never be reached so transport cannot stop there
				break;

			for (; eventItr < events.size(); ++eventItr)
			{
				auto eventPointItr = std::find(pathPoints.begin(), pathPoints.end(), events[eventItr]);
				if (eventPointItr > pausePointItr)
					break;

				//double length = leg->Spline->length(std::distance(pathPoints.begin(), eventPointItr)) - splineLengthToPreviousNode;
				double length = leg->distance[eventPointItr - pathPoints.begin()] - splineLengthToPreviousNode;
				uint32 splineTime = 0;
				if (pauseItr)
					splineTime = legTimeAccelDecel(length);
				else
					splineTime = legTimeAccel(length);

				if ((*eventPointItr)->ArrivalEventID)
				{
					outEvents->emplace_back();
					TransportPathEvent& event = outEvents->back();
					event.Timestamp = totalTime + splineTime + leg->Duration;
					event.EventId = (*eventPointItr)->ArrivalEventID;
				}

				if ((*eventPointItr)->DepartureEventID)
				{
					outEvents->emplace_back();
					TransportPathEvent& event = outEvents->back();
					event.Timestamp = totalTime + splineTime + leg->Duration + (pausePointItr == eventPointItr ? (*eventPointItr)->Delay * IN_MILLISECONDS : 0);
					event.EventId = (*eventPointItr)->DepartureEventID;
				}
			}

			//leg->pausePos = G3D::Vector4(splinePath[pauseIndex].x, splinePath[pauseIndex].y, splinePath[pauseIndex].z, o);
			double splineLengthToCurrentNode = leg->distance[pausePointItr - pathPoints.begin()];//leg->Spline->length(std::distance(pathPoints.begin(), pausePointItr));			
			double length = splineLengthToCurrentNode - splineLengthToPreviousNode;
			uint32 movementTime = 0;
			if (pauseItr)
				movementTime = legTimeAccelDecel(length);
			else
				movementTime = legTimeAccel(length);

			leg->Duration += movementTime;
			leg->Segments[pauseItr].SegmentEndArrivalTimestamp = leg->Duration + delaySum;
			leg->Segments[pauseItr].Delay = (*pausePointItr)->Delay * IN_MILLISECONDS;
			leg->Segments[pauseItr].DistanceFromLegStartAtEnd = splineLengthToCurrentNode;
			delaySum += (*pausePointItr)->Delay * IN_MILLISECONDS;
			splineLengthToPreviousNode = splineLengthToCurrentNode;
		}
	}

	// Process events happening after last pause
	for (; eventItr < events.size(); ++eventItr)
	{
		auto eventPointItr = std::find(pathPoints.begin(), pathPoints.end(), events[eventItr]);
		if (*eventPointItr == pathPoints.back()) // last point is a "fake" spline node, events cannot happen there
			break;

		double length = leg->distance[eventPointItr - pathPoints.begin()] - splineLengthToPreviousNode;//leg->Spline->length(std::distance(pathPoints.begin(), eventPointItr)) - splineLengthToPreviousNode;
		uint32 splineTime = 0;
		if (pauseItr)
			splineTime = legTimeAccel(length);
		else
			splineTime = uint32(length / double(goInfo->moTransport.moveSpeed) * 1000.0);

		if ((*eventPointItr)->ArrivalEventID)
		{
			outEvents->emplace_back();
			TransportPathEvent& event = outEvents->back();
			event.Timestamp = totalTime + splineTime + leg->Duration;
			event.EventId = (*eventPointItr)->ArrivalEventID;
		}

		if ((*eventPointItr)->DepartureEventID)
		{
			outEvents->emplace_back();
			TransportPathEvent& event = outEvents->back();
			event.Timestamp = totalTime + splineTime + leg->Duration;
			event.EventId = (*eventPointItr)->DepartureEventID;
		}
	}

	// Add segment after last pause
	double length = leg->distance[pathPoints.size() - 2] - splineLengthToPreviousNode;//leg->Spline->length() - splineLengthToPreviousNode;
	uint32 splineTime = 0;
	if (pauseItr)
		splineTime = legTimeAccel(length);
	else
		splineTime = uint32(length / double(goInfo->moTransport.moveSpeed) * 1000.0);

	leg->StartTimestamp = totalTime;
	leg->Duration += splineTime + delaySum;
	leg->Segments[pauseItr].SegmentEndArrivalTimestamp = leg->Duration;
	leg->Segments[pauseItr].Delay = 0;
	leg->Segments[pauseItr].DistanceFromLegStartAtEnd = leg->distance[pathPoints.size() - 2];//leg->Spline->length();
	totalTime += leg->Segments[pauseItr].SegmentEndArrivalTimestamp + leg->Segments[pauseItr].Delay;

	for (TransportPathSegment& segment : leg->Segments)
		segment.SegmentEndArrivalTimestamp += leg->StartTimestamp;

	if (leg->Segments.size() > pauseItr + 1)
		leg->Segments.resize(pauseItr + 1);
}

void TransportTemplate::GeneratePath(GameObjectTemplate const* goInfo)
{
	uint32 pathId = goInfo->moTransport.taxiPathID;
	TaxiPathNodeList const& path = DBStore::g_instance.sTaxiPathNodesByPath[pathId];

	this->Speed = double(goInfo->moTransport.moveSpeed);
	this->AccelerationRate = double(goInfo->moTransport.accelRate);
	this->AccelerationTime = this->Speed / this->AccelerationRate;
	this->AccelerationDistance = 0.5 * this->Speed * this->Speed / this->AccelerationRate;

	std::vector<TaxiPathNodeEntry const*> pathPoints;
	std::vector<TaxiPathNodeEntry const*> pauses;
	std::vector<TaxiPathNodeEntry const*> events;
	this->PathLegs.emplace_back();
	TransportPathLeg* leg = &this->PathLegs.back();
	leg->MapId = path[0]->ContinentID;
	bool prevNodeWasTeleport = false;
	uint32 totalTime = 0;
	for (TaxiPathNodeEntry const* node : path)
	{
		if (node->ContinentID != leg->MapId || prevNodeWasTeleport)
		{
			InitializeLeg(leg, &this->Events, pathPoints, pauses, events, goInfo, totalTime);

			this->PathLegs.emplace_back();
			leg = &this->PathLegs.back();
			leg->MapId = node->ContinentID;
			pathPoints.clear();
			pauses.clear();
			events.clear();
		}

		prevNodeWasTeleport = (node->Flags & TAXI_PATH_NODE_FLAG_TELEPORT) != 0;
		pathPoints.push_back(node);
		if (node->Flags & TAXI_PATH_NODE_FLAG_STOP)
			pauses.push_back(node);

		if (node->ArrivalEventID || node->DepartureEventID)
			events.push_back(node);

		this->MapIds.insert(node->ContinentID);
	}

	InitializeLeg(leg, &this->Events, pathPoints, pauses, events, goInfo, totalTime);

	this->TotalPathTime = totalTime;
}
