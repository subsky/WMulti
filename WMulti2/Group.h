#pragma once
#include <list>

using namespace std;
class CBot;
class CGroup
{
public:
	CGroup();
	~CGroup();
	void Clear();

	void Add(CBot *bot)
	{
		for (list<CBot *>::iterator i = m_bots.begin(); i != m_bots.end(); i++)
		{
			if (*i == bot)
				return;
		}
		m_bots.push_back(bot);
	}
	list<CBot *> m_bots;
};

