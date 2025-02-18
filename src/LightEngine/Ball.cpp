#include "Ball.h"
#include "Player.h"
#include <iostream>

void Ball::OnCollision(Entity* other)
{
	if (time <= 0.2f) {
		time += GetDeltaTime();
		std::cout << "\n" << time;
		return;
	}
	
	Player* otherPlayer = dynamic_cast<Player*>(other);
	std::cout << "\nBallIsColliding";
	otherPlayer->SetHasBall(true);
	otherPlayer->setReceive(false);
	Destroy();
	time = 0;

}

void Ball::OnUpdate() {

}

void Ball::OnInitialize() {

}

void Ball::OnDestroy() {

}

void Ball::BallStop() {
	SetPosition(GetPosition().x, GetPosition().y);
}