#pragma once
#include "Entity.h"

class Ball : public Entity
{
	float time = 0;
public:
	void BallStop();
	void OnCollision(Entity* other) override;
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
};

