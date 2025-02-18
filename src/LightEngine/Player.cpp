
#include <iostream>

#include "Player.h"
#include "RugbyScene.h"
#include "Ball.h"

#include "Debug.h"
#include "StateMachine.h"

#include "PlayerAction.h"
#include "PlayerCondition.h"

/* TODO
- bool "receive a pass" + "is doing a pass" if a player is targeted for a pass by an ally/ an ally or ennemly is doing a pass ? maybe allow another state
*/

void Player::OnInitialize() {
	mpStateMachine = new StateMachine<Player>(this, State::Count);
	SetRigidBody(true);

	//PlayerHasBall
	 {
		Action<Player>* pHasBall = mpStateMachine->CreateAction<PlayerAction_HasBall>(State::HasBall);
		{//ball on the ground
			auto transition = pHasBall->CreateTransition(State::BallOnTheGround);
			auto condition = transition->AddCondition<PlayerCondition_LoseBall>();
		}
	 }
	//EnnemyHasBall
	{
		Action<Player>* pEnnemyHasBall = mpStateMachine->CreateAction<PlayerAction_EnnemyHasBall>(State::EnnemyHasBall);
		{//ball on the ground
			auto transition = pEnnemyHasBall->CreateTransition(State::BallOnTheGround);
			auto condition = transition->AddCondition<PlayerCondition_IsBallFree>();
		}
	}
	//AllyHasBall
	{
		Action<Player>* pAllyHasBall = mpStateMachine->CreateAction<PlayerAction_AllyHasBall>(State::AllyHasBall);
		{//ball on the ground
			auto transition = pAllyHasBall->CreateTransition(State::BallOnTheGround);
			auto condition = transition->AddCondition<PlayerCondition_IsBallFree>();
		}
		{//ally give you the ball
			auto transition = pAllyHasBall->CreateTransition(State::HasBall);
			auto condition = transition->AddCondition<PlayerCondition_GetBall>();
		}
	}
	//BallOnTheGround
	{
		Action<Player>* pBallOnGround = mpStateMachine->CreateAction<PlayerAction_BallOnTheGround>(State::BallOnTheGround);
		{
			{//ally obtain ball
				auto transition = pBallOnGround->CreateTransition(State::HasBall);
				auto condition = transition->AddCondition<PlayerCondition_GetBall>();
			}
			{// ennemy obtain ball
				auto transition = pBallOnGround->CreateTransition(State::EnnemyHasBall);
				auto condition = transition->AddCondition<PlayerCondition_EnnemyGetBall>();
			}
			{// you obtain ball
				auto transition = pBallOnGround->CreateTransition(State::AllyHasBall);
				auto condition = transition->AddCondition<PlayerCondition_AllyGetBall>();
			}
		}
	}
	//Ally doing a pass
	{
		Action<Player>* pAllypass = mpStateMachine->CreateAction<PlayerAction_AllyDoingApass>(State::AllyDoingPass);
		{
			{//Pass to you
				auto transition = pAllypass->CreateTransition(State::HasBall);
				auto condition = transition->AddCondition<PlayerCondition_GetBall>();
			}
			{ //Pass to another ally
				auto transition = pAllypass->CreateTransition(State::AllyHasBall);
				auto condition = transition->AddCondition<PlayerCondition_GetBall>();
			}
			{ //ball fall on the ground
				auto transition = pAllypass->CreateTransition(State::BallOnTheGround);
				auto condition = transition->AddCondition<PlayerCondition_IsBallFree>();
			}
			
		}
	}
	//Ennemy doing a pass
	{
		Action<Player>* pEnnemyPass = mpStateMachine->CreateAction<PlayerAction_EnnemyDoingApass>(State::EnnemyDoingPass);
		{
			{ //Pass to another ennemy
				auto transition = pEnnemyPass->CreateTransition(State::EnnemyHasBall);
				auto condition = transition->AddCondition<PlayerCondition_EnnemyGetBall>();
			}
			{ //ball fall on the ground
				auto transition = pEnnemyPass->CreateTransition(State::BallOnTheGround);
				auto condition = transition->AddCondition<PlayerCondition_IsBallFree>();
			}
	
		}
	}

}
void Player::OnCollision(Entity* other)
{

		if (mTimeBeforeInvic >= 0) {
			mTimeBeforeInvic -= GetDeltaTime();
			return;
		}
		if (!mHasBoost) {
			if (!other->IsTag(mTag)) {
				std::cout << "Collision detected" << std::endl;
				Player* otherPlayer = dynamic_cast<Player*>(other);
				if (otherPlayer) {
					if (!mHasBall && otherPlayer->mHasBall) {
						SetHasBall(true);
						otherPlayer->SetHasBall(false); // Assurer le transfert de la balle
						std::cout << "GetBall" << std::endl;
					}
					else if (mHasBall) {
						SetHasBall(false);
						otherPlayer->SetHasBall(true);
						std::cout << "LostBall" << std::endl;
					}
				}
			}
		}
		mTimeBeforeInvic = 1.5f;
	
}


 void Player::OnUpdate() {
	 if (mHasBall) {
		 Debug::DrawCircle(GetPosition().x, GetPosition().y, 10, sf::Color::White);
	 }
	 if (mHasBoost) {
		 if (mBoostTime >= 0) {
			 mBoostTime -= GetDeltaTime();
			 SetSpeed(150);
		 }
		 else if (mBoostTime < 0) {
			 mHasBoost = false;
		 }
	 }

 }

 void Player::PassBall() {
	 Player* selectedTeamate = nullptr;
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	 std::vector<Player*> Teamate = scene->GetRugbyMen();
	 for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		 if (!mHasBall) return;
		 if (mHasBoost) return;
		 if (!Teamate[i]->IsTag(mTag)) continue;
		 if (Teamate[i]->GetPosition().x >= GetPosition().x ) continue;
		 if (selectedTeamate == nullptr) {
			 selectedTeamate = Teamate[i]; 
		 }
		 else if (selectedTeamate != nullptr && Teamate[i]->GetPosition().x < selectedTeamate->GetPosition().x) {
			selectedTeamate = Teamate[i];
			}
	}
	 if (selectedTeamate != nullptr) {
		 SetHasBall(false);
		 Ball* ball = CreateEntity<Ball>(10, sf::Color::White);
		 ball->SetPosition(GetPosition().x, GetPosition().y);
		 ball->GoToPosition(selectedTeamate->GetPosition().x, selectedTeamate->GetPosition().y, 200);
	 }
 }
 
 char Player::GetRole() {
	 return playerRole;
 }

 void Player::SetRole(char roleLetter) {
	 switch (roleLetter) {
	 case 'm':
	 case 'M':
		 playerRole = 'm';
		 break;
	 case 't':
	 case 'T':
		 playerRole = 't';
		 break;
	 case 'b':
	 case 'B':
		 playerRole = 'b';
		 break;
	 default:
		 return;
	 }
 }

 int Player::GetTeam() {
	 return mTeam;
 }

 void Player::SetTeam(int team) {
	 mTeam = team;
	 if (mTeam == 1) SetTag(RugbyScene::Tag::Team1);
	 else if (mTeam == 2) SetTag(RugbyScene::Tag::Team2);
 }

 void Player::OnDestroy() {
	 std::cout << "destroyed";
 }

 void Player::SetHasBall(bool ball) {
	 mHasBall = ball;
	if (mHasBall) {
		mHasBoost = true;
	 }
 }

 sf::Vector2f Player::GetOriginalPosition()
 {
	 return ogPosition;
 }

 void Player::SetOriginalPosition(float _x, float _y)
 {
	 ogPosition = sf::Vector2f(_x, _y);
	 SetPosition(ogPosition.x, ogPosition.y);
 }

 bool Player::DoesEnnemyHasBall() {
	 return mHasBall;
 }