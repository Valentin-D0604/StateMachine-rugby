#include "PlayerAction.h"
#include "RugbyScene.h"
#include "Ball.h"
#include <iostream>

//---------------------------------------------------------------------
void PlayerAction_HasBall::OnStart(Player* player) {
//	std::cout << "\nStating PlayerAction_HasBall";
}

void PlayerAction_HasBall::OnUpdate(Player* player) {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	if (player->GetTeam() == scene->Team1) {
		player->GoToDirection(player->GetPosition().x + 10, player->GetPosition().y, 100);
		if (player->GetEnnemy(100).size() >= 2){
				player->PassBall();
		}
	}
	else if (player->GetTeam() == scene->Team2) {
		player->GoToDirection(player->GetPosition().x - 10, player->GetPosition().y, 100);
		if (player->GetEnnemy(100).size() >= 2) {
				player->PassBall();
		}
	}

	// need to do the pass
}

void PlayerAction_HasBall::OnEnd(Player* player) {
	//std::cout << "\nEnding PlayerAction_HasBall";
}
//---------------------------------------------------------------------
void PlayerAction_EnnemyHasBall::OnStart(Player* player) {
	//std::cout << "\nStating PlayerAction_EnnemyHasBall";
}

void PlayerAction_EnnemyHasBall::OnUpdate(Player* player) {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	Ball* ball = scene->GetBall();
	//for (int i = 0; i < scene->GetRugbyMen().size(); i++) {
	//	if (Teamate[i]->IsTag(player->GetTeam())) return; 
		//if (ball->GetHolder() != Teamate[i]) return;
		player->GoToDirection(ball->GetHolder()->GetPosition().x, ball->GetHolder()->GetPosition().y);
	//}
}

void PlayerAction_EnnemyHasBall::OnEnd(Player* player) {
	//std::cout << "\nEnding PlayerAction_EnnemyHasBall";
}
//---------------------------------------------------------------------
void PlayerAction_AllyHasBall::OnStart(Player* player) {
	//std::cout << "\nStating PlayerAction_AllyHasBall";
}

void PlayerAction_AllyHasBall::OnUpdate(Player* player) {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	Ball* ball = scene->GetBall();
	if (player->GetTeam() == scene->Team1) {
		player->GoToDirection(ball->GetHolder()->GetPosition().x - 50, player->GetPosition().y);
	}
	else if (player->GetTeam() == scene->Team2) {
		player->GoToDirection(ball->GetHolder()->GetPosition().x + 50, player->GetPosition().y);
	}
}

void PlayerAction_AllyHasBall::OnEnd(Player* player) {
	//std::cout << "\nEnding PlayerAction_AllyHasBall";
}
//---------------------------------------------------------------------
void PlayerAction_BallOnTheGround::OnStart(Player* player){
	//std::cout << "\nStating PlayerAction_BallOnTheGround";
}

void PlayerAction_BallOnTheGround::OnUpdate(Player* player){
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	Ball* ball = scene->GetBall();
	player->GoToDirection(ball->GetPosition().x, ball->GetPosition().y);
}

void PlayerAction_BallOnTheGround::OnEnd(Player* player){
	//std::cout << "\nEnding PlayerAction_BallOnTheGround";
}
//---------------------------------------------------------------------
void PlayerAction_receiveBall::OnStart(Player* player)
{
//	std::cout << "\nStating PlayerAction_receiveBall";
}

void PlayerAction_receiveBall::OnUpdate(Player* player)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	Ball* ball = scene->GetBall();
	if (player->mReceivePass){
		player->GoToDirection(ball->GetPosition().x, ball->GetPosition().y,100);
	}
}

void PlayerAction_receiveBall::OnEnd(Player* player)
{
	//std::cout << "\nEnding PlayerAction_receiveBall";
}
//---------------------------------------------------------------------
void PlayerAction_AllyDoingApass::OnStart(Player* player)
{
	//std::cout << "\nStating PlayerAction_AllyDoingApass";
}

void PlayerAction_AllyDoingApass::OnUpdate(Player* player)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	Ball* ball = scene->GetBall();
	player->GoToPosition(ball->GetPosition().x, ball->GetPosition().y, 100);
}

void PlayerAction_AllyDoingApass::OnEnd(Player* player)
{
	//std::cout << "\nEnding PlayerAction_receiveBall";
}
//---------------------------------------------------------------------
void PlayerAction_EnnemyDoingApass::OnStart(Player* player)
{
	//std::cout << "\nStating PlayerAction_EnnemyDoingApass";
}

void PlayerAction_EnnemyDoingApass::OnUpdate(Player* player)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(player->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	Ball* ball = scene->GetBall();
	player->GoToPosition(ball->GetPosition().x, ball->GetPosition().y, 100);
}

void PlayerAction_EnnemyDoingApass::OnEnd(Player* player)
{
	//std::cout << "\nEnding PlayerAction_receiveBall";
}
//---------------------------------------------------------------------