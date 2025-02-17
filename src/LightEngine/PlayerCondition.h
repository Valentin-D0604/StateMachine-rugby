#pragma once
#include "Condition.h"
#include "Player.h"

class PlayerCondition_GetBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_EnnemyGetBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_AllyGetBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_LoseBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_EnnemyLoseBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_AllyLoseBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};


class PlayerCondition_AllyDoingApass : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_EnnemyDoingApass : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};


