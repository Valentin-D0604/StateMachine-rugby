#pragma once
#include "Entity.h"
#include "StateMachine.h"


class Player : public Entity
{
protected:
	sf::Vector2f ogPosition;
	int mTeam;
	char playerRole;
	float mTimeBeforeInvic = 0;
	float mBoostTime = 2;
	bool mHasBoost = false;
	StateMachine<Player>* mpStateMachine;

	enum State
	{
		HasBall,
		EnnemyHasBall,
		AllyHasBall,
		BallOnTheGround,
		AllyDoingPass,
		EnnemyDoingPass,

		Count
	};
public:
	bool mHasBall = false;

	char GetRole();
	void SetRole(char roleLetter);
	int GetTeam();
	void SetTeam(int team);
	void SetHasBall(bool HasBall);
	sf::Vector2f GetOriginalPosition();
	void SetOriginalPosition(float _x, float _y);
	bool DoesEnnemyHasBall();
	void PassBall();
	void OnCollision(Entity* other) override;
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();

protected :
	friend class PlayerAction_HasBall;
	friend class PlayerAction_EnnemyHasBall;
	friend class PlayerAction_AllyHasBall;

	friend class PlayerCondition_GetBall;
	friend class PlayerCondition_EnnemyGetBall;
	friend class PlayerCondition_AllyGetBall;
};

