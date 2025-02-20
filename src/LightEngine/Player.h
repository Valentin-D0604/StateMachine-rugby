#pragma once
#include "Entity.h"
#include "StateMachine.h"

class Player : public Entity
{

	bool mReceivePass = false, mIsDoingPass = false;
protected:
	sf::Vector2f ogPosition;
	int mTeam;
	char playerRole;
	float mTimeBeforeInvic = 0;
	float mBoostTimeHolder = 2;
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
	//bool mHasBall = false;
	const char* GetStateName(State state) const;
	char GetRole();
	void SetRole(char roleLetter);
	int GetTeam();
	void SetTeam(int team);
	void SetHasBall(bool HasBall);
	sf::Vector2f GetOriginalPosition();
	void SetOriginalPosition(float _x, float _y);
	void PassBall();
	void OnCollision(Entity* other) override;
	void setReceive(bool receive);
	virtual void OnUpdate();
	virtual void OnInitialize();
	virtual void OnDestroy();
	bool IsEnemyBehind(Player* Enemy);
	bool IsEnemyInFront(Player* Enemy);
	bool IsEnemyOnPassLine(Player* ally);
	void InitState();
	void SetBoost();
	float DistanceTo(Player* other);
	Player* GetClosestEnemy();
	Player* FindBestPassOption();
	std::vector<Player*> GetEnnemy(float radius);

protected :
	friend class PlayerCondition_GetBall;
	friend class PlayerCondition_EnnemyGetBall;
	friend class PlayerCondition_AllyGetBall;

	friend class PlayerCondition_LoseBall;
	friend class PlayerCondition_IsBallFree;
	friend class PlayerCondition_AllyDoingApass;

	friend class PlayerCondition_EnnemyDoingApass;
	friend class Ball;
	friend class PlayerAction_receiveBall;
	friend class PlayerAction_HasBall;
};

