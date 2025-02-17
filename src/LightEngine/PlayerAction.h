#pragma once
#include "Action.h"
#include "Player.h"

class PlayerAction_HasBall : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

class PlayerAction_EnnemyHasBall : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

class PlayerAction_AllyHasBall : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

class PlayerAction_BallOnTheGround : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

class PlayerAction_receiveBall : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

class PlayerAction_AllyDoingApass : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

class PlayerAction_EnnemyDoingApass : public Action<Player>
{
public:
	void OnStart(Player* player) override;
	void OnUpdate(Player* player) override;
	void OnEnd(Player* player) override;
};

