
#include <iostream>
//#define USE_AI

#include "Player.h"
#include "RugbyScene.h"
#include "Ball.h"

#include "Debug.h"
#include "StateMachine.h"
#include "Utils.h"

#include "PlayerAction.h"
#include "PlayerCondition.h"


void Player::OnInitialize() {
	mpStateMachine = new StateMachine<Player>(this, State::Count);
	SetRigidBody(true);
	mHasBoost = false;
	//PlayerHasBall
	 {
		Action<Player>* pHasBall = mpStateMachine->CreateAction<PlayerAction_HasBall>(State::HasBall);
		{//balls on the ground
			auto transition = pHasBall->CreateTransition(State::BallOnTheGround);
			auto condition = transition->AddCondition<PlayerCondition_LoseBall>();
		}
		{//Pass to ally
			auto transition = pHasBall->CreateTransition(State::AllyHasBall);
			auto condition = transition->AddCondition<PlayerCondition_AllyDoingApass>();
		}
	 }

	//EnnemyHasBall
	{
		Action<Player>* pEnnemyHasBall = mpStateMachine->CreateAction<PlayerAction_EnnemyHasBall>(State::EnnemyHasBall);
		{//ball on the ground
			auto transition = pEnnemyHasBall->CreateTransition(State::BallOnTheGround);
			auto condition = transition->AddCondition<PlayerCondition_IsBallFree>();
		}
		{//Ennemy doing a pass
			auto transition = pEnnemyHasBall->CreateTransition(State::EnnemyDoingPass);
			auto condition = transition->AddCondition<PlayerCondition_EnnemyDoingApass>();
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
		{//ally give you the ball
			auto transition = pAllyHasBall->CreateTransition(State::AllyDoingPass);
			auto condition = transition->AddCondition<PlayerCondition_AllyDoingApass>();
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

void Player::InitState() {

	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	Player* holder = scene->GetBall()->GetHolder();

	if (holder == this && mpStateMachine->GetCurrentState() != State::HasBall) {
		std::cout << "Player now has the ball" << std::endl;
		mpStateMachine->SetState(State::HasBall);
	}
	else if (holder && holder != this) {
		if (holder->IsTag(mTag)) {
			mpStateMachine->SetState(State::AllyHasBall);
		}
		else {
			mpStateMachine->SetState(State::EnnemyHasBall);
		}
	}
	else if (!holder) {
		mpStateMachine->SetState(State::BallOnTheGround);
	}
}



void Player::OnCollision(Entity* other)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
		if (mTimeBeforeInvic >= 0) {
			mTimeBeforeInvic -= GetDeltaTime();
			return;
		}

		if (!mHasBoost) {
			if (!other->IsTag(mTag) && !other->IsTag(scene->Ballon)) {
				Player* otherPlayer = dynamic_cast<Player*>(other);
				if (otherPlayer) {
					if (scene->GetBall()->GetHolder() == otherPlayer && !otherPlayer->mIsDoingPass) {
						if (mTimeBeforeInvic <= 0) { 
							SetHasBall(true);
							otherPlayer->SetHasBall(false);
							mTimeBeforeInvic = 1.5f;
						}
					}
					else if (scene->GetBall()->GetHolder() == this) {
						SetHasBall(false);
						otherPlayer->SetHasBall(true);
						std::cout << "LostBall" << std::endl;
					}
				}
			}
			else if (other->IsTag(scene->Ballon) && scene->GetBall()->GetHolder() != this) {
				std::cout << "gotBall"; 
				scene->GetBall()->SetOldHolder(nullptr);
				SetHasBall(true);
			}
		}

		mTimeBeforeInvic = 1.5f;
	
}

std::vector<Player*> Player::GetEnnemy(float radius)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	std::vector<Player*> enemies;
	for (int i = 0; i < scene->GetRugbyMen().size(); i++) {
		if (Teamate[i]->IsTag(mTag)) continue;
		if (Utils::GetDistance(this->GetPosition().x, this->GetPosition().y,
			Teamate[i]->GetPosition().x, Teamate[i]->GetPosition().y) <= radius) {
			enemies.push_back(Teamate[i]);
		}
	}
	return enemies;
}

const char* Player::GetStateName(State state) const
{
	switch (state)
	{
	case HasBall: return "HasBall";
	case AllyHasBall: return "AllyHasBall";
	case EnnemyHasBall: return "EnnemyHasBall";
	case BallOnTheGround: return "BallOnTheGround";
	case AllyDoingPass: return "AllyDoingPass";
	case EnnemyDoingPass: return "EnnemyDoingPass";
	default: return "Unknown";
	}
}

 void Player::OnUpdate() {
	 const char* stateName = GetStateName((Player::State)mpStateMachine->GetCurrentState());
	 Debug::DrawText(GetPosition().x, GetPosition().y - 50, stateName, 0.5f, 0.5f, sf::Color::Red);
	 if (mHasBoost) {
		 if (mBoostTime >= 0) {
			 mBoostTime -= GetDeltaTime();
			 SetSpeed(400);
		 }
		 else if (mBoostTime < 0) {
			 SetSpeed(100);
			 mHasBoost = false;
			 mBoostTime = mBoostTimeHolder;
		 }
	 }
	 if (mIsDoingPass) {
		 int PassTime=0;
		 if (PassTime >= 2) {
			// mIsDoingPass = false;
		 }
		 else { PassTime += GetDeltaTime(); }
	 }
	 Player* selectedTeamate = nullptr;
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	 std::vector<Player*> Teamate = scene->GetRugbyMen();
	 for (int i = 0; i < scene->GetRugbyMen().size(); i++) {
		 if (scene->GetBall()->GetHolder() != this) continue;
		 if (mHasBoost) continue;
		 if (!Teamate[i]->IsTag(mTag)) continue;
		 if (Teamate[i]->GetTeam() == scene->Team1) { if (Teamate[i]->GetPosition().x >= GetPosition().x) continue; }
		 if (Teamate[i]->GetTeam() == scene->Team2) { if (Teamate[i]->GetPosition().x <= GetPosition().x) continue; }
		 if (selectedTeamate == nullptr) {
			 selectedTeamate = Teamate[i];
		 }
		 else if (selectedTeamate != nullptr && Teamate[i]->GetPosition().x >= selectedTeamate->GetPosition().x) {
			 selectedTeamate = Teamate[i];
		 }
		 Debug::DrawLine(GetPosition().x, GetPosition().y, selectedTeamate->GetPosition().x, selectedTeamate->GetPosition().y, sf::Color::Magenta);
	 }
	 InitState();
#ifdef USE_AI
	 mpStateMachine->Update();
#else
	// mpStateMachine->Update();
#endif
 }

 void Player::PassBall() {
	 Player* selectedTeamate = nullptr;
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	 std::vector<Player*> Teamate = scene->GetRugbyMen();
	 for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		 if (scene->GetBall()->GetHolder() != this) return;
		 if (mHasBoost) return; 
		 if (!Teamate[i]->IsTag(mTag)) continue;
		 if (Teamate[i]->GetTeam() == scene->Team1) { if (Teamate[i]->GetPosition().x >= GetPosition().x) continue; }
		 if (Teamate[i]->GetTeam() == scene->Team2) { if (Teamate[i]->GetPosition().x <= GetPosition().x) continue; }
		 if (IsEnemyOnPassLine(Teamate[i])) continue;
		 if (Teamate[i]->GetEnnemy(100).size() >= 2) continue;
		 if (selectedTeamate == nullptr) {
			 selectedTeamate = Teamate[i]; 
		 }
		 else if (selectedTeamate != nullptr && Teamate[i]->GetPosition().x >= selectedTeamate->GetPosition().x) {
			selectedTeamate = Teamate[i];
			}
		 Debug::DrawLine(GetPosition().x, GetPosition().y, selectedTeamate->GetPosition().x, selectedTeamate->GetPosition().y, sf::Color::Magenta);
	}
	 if (selectedTeamate != nullptr) {
		 mIsDoingPass = true;
		 selectedTeamate->setReceive(true);
		 Ball* ball = scene->GetBall();
		 ball->SetHolder(nullptr);
		 ball->SetOldHolder(this);
		 ball->ShootBall();
		 ball->GoToDirection(selectedTeamate->GetPosition().x, selectedTeamate->GetPosition().y, 200);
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
	 return mTag;
 }

 float DistancePointSegment(const sf::Vector2f& point, const sf::Vector2f& A, const sf::Vector2f& B)
 {
	 sf::Vector2f AB = B - A;
	 sf::Vector2f AP = point - A;

	 float ab2 = AB.x * AB.x + AB.y * AB.y; 
	 float ap_ab = AP.x * AB.x + AP.y * AB.y;
	 float t = ap_ab / ab2; 

	 if (t < 0.0f) t = 0.0f;
	 if (t > 1.0f) t = 1.0f; 

	 sf::Vector2f projection = A + t * AB;
	 sf::Vector2f diff = point - projection;

	 return std::sqrt(diff.x * diff.x + diff.y * diff.y); 
 }

 bool Player::IsEnemyOnPassLine(Player* ally) {
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	 std::vector<Player*> enemies = GetEnnemy(500); 

	 sf::Vector2f startPos = GetPosition();
	 sf::Vector2f endPos = ally->GetPosition();

	 for (Player* enemy : enemies) {
		 sf::Vector2f enemyPos = enemy->GetPosition();


		 float distance = DistancePointSegment(enemyPos, startPos, endPos);
		 if (distance < 20.0f) {
			 return true;
		 }
	 }
	 return false;
 }
 void Player::SetTeam(int team) {
	 mTeam = team;
	 if (mTeam == 1) SetTag(RugbyScene::Tag::Team1);
	 else if (mTeam == 2) SetTag(RugbyScene::Tag::Team2);
 }

 void Player::OnDestroy() {
	 std::cout << "destroyed";
 }

 bool Player::IsEnemyBehind(Player* Enemy)
 {
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	 if (GetTeam() == scene->Team1) {
		 if (Enemy->GetPosition().x < GetPosition().x) {
			 return true;
		 }
		 return false;
	 }
	 else if (GetTeam() == scene->Team2) {
		 if (Enemy->GetPosition().x > GetPosition().x) {
			 return true;
		 }
		 return false;
	 }
 }

 bool Player::IsEnemyInFront(Player* Enemy)
 {
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	 if (GetTeam() == scene->Team1) {
		 if (Enemy->GetPosition().x > GetPosition().x) {
			 return true;
		 }
		 return false;
	 }
	 else if (GetTeam() == scene->Team2) {
		 if (Enemy->GetPosition().x < GetPosition().x) {
			 return true;
		 }
		 return false;
	 }
 }

 float Player::DistanceTo(Player* other) {
	 if (!other) return 0; // Éviter les erreurs

	 float dx = this->GetPosition().x - other->GetPosition().x;
	 float dy = this->GetPosition().y - other->GetPosition().y;

	 return std::sqrt(dx * dx + dy * dy); // Distance Euclidienne
 }

 Player* Player::GetClosestEnemy() {
	 RugbyScene* scene = dynamic_cast<RugbyScene*>(this->GetScene());
	 std::vector<Player*> enemies = this->GetEnnemy(200); 

	 if (enemies.empty()) return nullptr; 

	 Player* closestEnemy = nullptr;
	 float minDistance = 0; 

	 for (Player* enemy : enemies) {
		 float distance = this->DistanceTo(enemy); 

		 if (distance < minDistance) {
			 minDistance = distance;
			 closestEnemy = enemy;
		 }
	 }

	 return closestEnemy;
 }

 void Player::SetHasBall(bool ball) {
	 if (ball) {
		mHasBoost = true;
			RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
			scene->GetBall()->SetHolder(this);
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

 void Player::setReceive(bool receive) {
	 mReceivePass = receive;
 }

 void Player::SetBoost()
 {
	 mHasBoost = false;
 }