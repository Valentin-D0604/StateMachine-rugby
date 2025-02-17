#pragma once
#include "Entity.h"

class Player : public Entity
{
	bool mHasBall = false;
	int mTeam;
	char playerRole;
	float mTimeBeforeInvic = 0;
public:
	char GetRole();
	void SetRole(char roleLetter);
	void SetTeam(int team);
	void SetHasBall(bool HasBall);
	bool EnnemyHasBall();
	void OnCollision(Entity* other) override;
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
};

