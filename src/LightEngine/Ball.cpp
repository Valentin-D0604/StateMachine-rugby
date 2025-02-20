#include "Ball.h"
#include "Player.h"
#include "RugbyScene.h"
#include <iostream>

void Ball::OnCollision(Entity* other)
{
	//if (!other->IsTag(Holder->mTag)) {
	if (time <= 0.2f) {
		time += GetDeltaTime();
		return;
	}

	Player* otherPlayer = dynamic_cast<Player*>(other);
	//otherPlayer->SetHasBall(true);
	if (otherPlayer && otherPlayer != OldHolder) {
		SetHolder(otherPlayer);
		otherPlayer->setReceive(false);
		Holder->mIsDoingPass = false;
	}
	time = 0;
}

void Ball::OnUpdate() {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();

	if (Shooting == false) {

		if (Holder != nullptr) {
			SetPosition(Holder->GetPosition().x, Holder->GetPosition().y);
		}
		else if (Holder == nullptr) {
			SetPosition(GetPosition().x, GetPosition().y);
		}
	}
}

void Ball::OnInitialize() {
	RugbyScene* scene = dynamic_cast<RugbyScene*>(GetScene());
	//Holder = scene->GetRugbyMen()[2];
	SetTag(scene->Ballon);
}

void Ball::SetHolder(Player* player)
{
	Holder = player;
	Shooting = false;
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

void Ball::ShootBall(Player* target) {
	Shooting = true;

	sf::Vector2f direction = target->GetPosition() - GetPosition();

	float length = sqrt(direction.x * direction.x + direction.y * direction.y);
	if (length > 0) {
		direction.x /= length;
		direction.y /= length;
	}
	float speed = 200.0f;

	GoToDirection(target->GetPosition().x, target->GetPosition().y, 200);
	SetOldHolder(nullptr);
}

void Ball::SetOldHolder(Player* player) {
	OldHolder = player;
}