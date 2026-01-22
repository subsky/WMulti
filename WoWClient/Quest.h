#pragma once
#include "Game.h"
#include <list>

struct QuestSingle
{
	uint32 keepitem;
	uint32 keepcount;

	uint32 uniqueCreature;

	int questId;
	int prev;
	CString description;
	uint32 type;
	uint32 action;
	uint32 level;
	uint32 objective;
	uint32 extraValue;
	uint32 extraValue2;
	CString klass;
	QuestSingle() : questId(0), type(0), action(QuestAction::AUTO), level(0), objective(0), extraValue(0), extraValue2(0), keepitem(0), keepcount(0), uniqueCreature(0) {}
};
struct QuestGroup
{
	CString tag;
	list<QuestSingle> quests;
};

class CQuest : public CGame
{
public:
	CQuest(CConfig *config) : CGame(config)
	{
	};
	~CQuest(void) {};

	void OnMessage(IGamePlay *pGame, int type, const WoWGUID &player, LPCTSTR strMsg);

	virtual LPCTSTR GetModuleName() {return _T("Quest");};
	void Load(IBotConfig *config);
	BOOL Run(IGamePlay *pGame);

	CString m_strLastZone;
	CString m_strLastGroup;
	CString m_friend;
	std::list<QuestGroup> m_questsToGo;
	std::list<CString> m_allZones;

	IBotConfig* m_botConfig;

	void LoadGroupFile(IGamePlay* pGame, LPCTSTR fname);

	void SaveLastZone(LPCTSTR lastZone);
	void SaveLastGroup(IGamePlay* pGame, LPCTSTR lastGroup);

};

