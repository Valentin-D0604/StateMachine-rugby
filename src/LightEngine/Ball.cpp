#include "Ball.h"
#include "Player.h"
#include "RugbyScene.h"
#include <iostream>

void Ball::OnCollision(Entity* other)
{
	if (time <= 0.2f) {
		time += GetDeltaTime();
		return;
	}
	
	Player* otherPlayer = dynamic_cast<Player*>(other);
	//otherPlayer->SetHasBall(true);
	otherPlayer->setReceive(false);
	time = 0;

}

void Ball::OnUpdate() {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		if (!Teamate[i]->mHasBall) continue;
		SetPosition(Teamate[i]->GetPosition().x, Teamate[i]->GetPosition().y);
	}
}

void Ball::OnInitialize() {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	SetTag(scene->Ballon);
}

void Ball::OnDestroy() {

}

void Ball::BallStop() {
	GoToPosition(GetPosition().x, GetPosition().y);
}