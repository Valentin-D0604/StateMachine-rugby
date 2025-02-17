#pragma once
#include "Entity.h"

class PlayerState;
class Player : public Entity
{
	bool mHasBall = false;
	int mTeam;
	char playerRole;
	float mTimeBeforeInvic = 0;
	float mBoostTime = 2;
	bool mHasBoost = false;
	PlayerState* mState;
	//StateMachine<Player>* mpStateMachine;

	enum State
	{
		HasBall,
		EnnemyHasBall,
		AllyHasBall,

		Count
	};
public:
	char GetRole();
	void SetRole(char roleLetter);
	int GetTeam();
	void SetTeam(int team);
	void SetHasBall(bool HasBall);
	bool DoesEnnemyHasBall();
	void PassBall();
	void OnCollision(Entity* other) override;
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
};

