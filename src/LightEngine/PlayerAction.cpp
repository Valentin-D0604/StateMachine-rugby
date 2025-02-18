#include "PlayerAction.h"
#include <iostream>

//---------------------------------------------------------------------
void PlayerAction_HasBall::OnStart(Player* player) {
	std::cout << "\nStating PlayerAction_HasBall";
}

void PlayerAction_HasBall::OnUpdate(Player* player) {
	std::cout << "Action";
	player->GoToDirection(player->GetPosition().x+10, player->GetPosition().y, 500);
}

void PlayerAction_HasBall::OnEnd(Player* player) {
	std::cout << "\nEnding PlayerAction_HasBall";
}
//---------------------------------------------------------------------
void PlayerAction_EnnemyHasBall::OnStart(Player* player) {
	std::cout << "\nStating PlayerAction_EnnemyHasBall";
}

void PlayerAction_EnnemyHasBall::OnUpdate(Player* player) {

}

void PlayerAction_EnnemyHasBall::OnEnd(Player* player) {
	std::cout << "\nEnding PlayerAction_EnnemyHasBall";
}
//---------------------------------------------------------------------
void PlayerAction_AllyHasBall::OnStart(Player* player) {
	std::cout << "\nStating PlayerAction_AllyHasBall";
}

void PlayerAction_AllyHasBall::OnUpdate(Player* player) {

}

void PlayerAction_AllyHasBall::OnEnd(Player* player) {
	std::cout << "\nEnding PlayerAction_AllyHasBall";
}
//---------------------------------------------------------------------
void PlayerAction_BallOnTheGround::OnStart(Player* player){
	std::cout << "\nStating PlayerAction_BallOnTheGround";
}

void PlayerAction_BallOnTheGround::OnUpdate(Player* player){

}

void PlayerAction_BallOnTheGround::OnEnd(Player* player){
	std::cout << "\nEnding PlayerAction_BallOnTheGround";
}
//---------------------------------------------------------------------
void PlayerAction_receiveBall::OnStart(Player* player)
{
	std::cout << "\nStating PlayerAction_receiveBall";
}

void PlayerAction_receiveBall::OnUpdate(Player* player)
{
}

void PlayerAction_receiveBall::OnEnd(Player* player)
{
	std::cout << "\nEnding PlayerAction_receiveBall";
}
//---------------------------------------------------------------------
void PlayerAction_AllyDoingApass::OnStart(Player* player)
{
	std::cout << "\nStating PlayerAction_AllyDoingApass";
}

void PlayerAction_AllyDoingApass::OnUpdate(Player* player)
{
}

void PlayerAction_AllyDoingApass::OnEnd(Player* player)
{
	std::cout << "\nEnding PlayerAction_receiveBall";
}
//---------------------------------------------------------------------
void PlayerAction_EnnemyDoingApass::OnStart(Player* player)
{
	std::cout << "\nStating PlayerAction_EnnemyDoingApass";
}

void PlayerAction_EnnemyDoingApass::OnUpdate(Player* player)
{
}

void PlayerAction_EnnemyDoingApass::OnEnd(Player* player)
{
	std::cout << "\nEnding PlayerAction_receiveBall";
}
//---------------------------------------------------------------------