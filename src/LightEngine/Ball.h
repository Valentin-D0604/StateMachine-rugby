#pragma once
#include "Entity.h"

class Player;
class Ball : public Entity
{
	Player* Holder;
	float time = 0;
public:
	void BallStop();
	void OnCollision(Entity* other) override;
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
	Player* GetHolder();
};

