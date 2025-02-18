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
		if (!Teamate[i]->IsColliding(this)) continue;
		Holder = Teamate[i];
		SetPosition(Holder->GetPosition().x, Holder->GetPosition().y);
	}
}

void Ball::OnInitialize() {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	Holder = scene->GetRugbyMen()[2];
	SetTag(scene->Ballon);
}

void Ball::OnDestroy() {

}

void Ball::BallStop() {
	GoToPosition(GetPosition().x, GetPosition().y);
}

Player* Ball::GetHolder() {
	if (Holder != nullptr) {
		return Holder;
	}
	return 0;
}