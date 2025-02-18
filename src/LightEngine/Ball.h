#pragma once
#include "Entity.h"

class Player;
class Ball : public Entity
{
	Player* Holder;
	float time = 0;
	bool Shooting = false;
public:
	void BallStop();
	void OnCollision(Entity* other) override;
	void SetHolder(Player* player);
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
	void ShootBall();
	Player* GetHolder();
};

