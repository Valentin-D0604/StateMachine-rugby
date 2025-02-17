#pragma once
#include "Entity.h"

class Player : public Entity
{
	bool mHasBall = false;
	int mTeam;
	float mTimeBeforeInvic = 0;
public:
	void SetTeam(int team);
	void SetHasBall(bool HasBall);
	bool EnnemyHasBall();
	void PassBall();
	void OnCollision(Entity* other) override;
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
};

