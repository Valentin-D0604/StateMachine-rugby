#pragma once
#include "Player.h"

class PlayerState
{
public:
	virtual void Start(Player* player) = 0;
	virtual void Update(Player* player, float dt) = 0;
};

class HasBallState : public PlayerState
{
public :
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
};

class EnnemyBallState : public PlayerState
{
public:
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
};

class AllyBallState : public PlayerState
{
public:
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
};