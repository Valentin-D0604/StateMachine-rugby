#include "Player.h"
#include <iostream>
#include "RugbyScene.h"
#include "Debug.h"

void Player::OnInitialize() {

}
void Player::OnCollision(Entity* other)
{

		if (mTimeBeforeInvic >= 0) {
			mTimeBeforeInvic -= GetDeltaTime();
			return;
		}
	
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
		mTimeBeforeInvic = 1.5f;
	
}


 void Player::OnUpdate() {
	 if (mHasBall) {
		 Debug::DrawCircle(GetPosition().x, GetPosition().y, 10, sf::Color::Yellow);
	 }
	 else if (!mHasBall){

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
	 std::cout << (ball ? "Now has the ball" : "Lost the ball") << std::endl;
 }

 bool Player::EnnemyHasBall() {
	 return mHasBall;
 }