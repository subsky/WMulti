// ActionState.cpp: implementation of the CActionState class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ActionState.h"
#include "Game.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CActionState::CActionState(CGame &game) : m_game(game), m_nState(STATE_NORMAL)
{
	ResetDatas();
}

CActionState::~CActionState()
{

}
void CActionState::ResetDatas()
{
	m_nTimeOut = -1;
	m_nState = CActionState::STATE_PENDING;
	m_type = _NONE;
	m_nMagic = 0;
	m_nMagic64 = 0;
	m_nMagicGuid = 0;
	m_event.ResetEvent();
}

void CActionState::Reset(ActionType type, int nMagic)
{
	m_type = type;
	m_nMagic = nMagic;
	m_nMagic64 = 0;
	m_nMagicGuid = 0;
	m_event.ResetEvent();
}
void CActionState::Reset64(ActionType type, __int64 nMagic)
{
	m_type = type;
	m_nMagic64 = nMagic;
	m_event.ResetEvent();
}
void CActionState::Reset128(ActionType type, const WoWGUID &guid)
{
	m_type = type;
	m_nMagicGuid = guid;
	m_event.ResetEvent();
}

BOOL CActionState::Lock(int nTicks)
{
	if (IsActionEnd(m_type)) return FALSE;
	BOOL bResult = m_event.Lock(nTicks);
	if (!bResult)//if not succeed, magic is not reset
		m_nMagic = 0;
	return bResult;
}
BOOL CActionState::Lock(ActionType type, int nTicks)
{
	if (IsActionEnd(type)) return FALSE;
	m_type = type;
	BOOL bResult = m_event.Lock(nTicks);
	if (!bResult)//if not succeed, magic is not reset
		m_nMagic = 0;
	return bResult;
}

BOOL CActionState::Unlock(ActionType type, int nMagic)
{
	return Unlock(type, nMagic, _NONE);
}
BOOL CActionState::Unlock(ActionType type, int nMagic, ActionType newtype)
{
	if (m_type == type)
	{
		m_nMagic = nMagic;
		m_type = newtype;
		m_event.SetEvent();
		return TRUE;
	}
	return FALSE;
}

void CActionState::Unlock64(ActionType type, __int64 nMagic)
{
	if (m_type == type) 
	{
		m_nMagic64 = nMagic;
		m_type = _NONE;
		m_event.SetEvent();
	}
}
