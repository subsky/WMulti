#pragma once
class CGame;
class AssistModule
{
public:
	AssistModule() {};
	virtual ~AssistModule() {};
	virtual void Do(CGame *pGame) = 0;
};

