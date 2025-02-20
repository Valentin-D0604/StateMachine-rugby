#pragma once
#include "Entity.h"

class Player;
class Ball : public Entity
{
	Player* Holder;
	Player* OldHolder;
	float time = 0;
	bool Shooting = false;
public:
	void BallStop();
	void OnCollision(Entity* other) override;
	void SetHolder(Player* player);
	void SetOldHolder(Player* player);
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
	void ShootBall(Player* target);
	Player* GetHolder();
protected:
	friend class PlayerAction_EnnemyHasBall;
};

