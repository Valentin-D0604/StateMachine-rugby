#pragma once
#include "Entity.h"

class PlayerState;
class Player : public Entity
{
	bool mHasBall = false;
	int mTeam;
	float mTimeBeforeInvic = 0;
	float mBoostTime = 2;
	bool mHasBoost = false;
	PlayerState* mState;

	enum State
	{
		HasBall,
		EnnemyHasBall,
		AllyHasBall
	};
public:
	void SetTeam(int team);
	void SetHasBall(bool HasBall);
	bool EnnemyHasBall();
	void PassBall();
	void OnCollision(Entity* other) override;
	void SetState(PlayerState* newState);
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
};

