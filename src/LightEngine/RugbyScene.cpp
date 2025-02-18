#include "RugbyScene.h"
#include "Player.h"
#include "Ball.h"

#include "Debug.h"

#include <iostream>

void RugbyScene::OnInitialize()
{

	//Team 1 - RED
	{
		Player* rugbymen = CreateEntity<Player>(35, sf::Color(250,210,20));
		rugbymen->SetOriginalPosition(50, 720 / 10);
		rugbymen->SetRole('t');
		rugbymen->SetTeam(1);
		mRugby.push_back(rugbymen);

		Player* rugbymen1 = CreateEntity<Player>(35, sf::Color(250, 210, 20));
		rugbymen1->SetOriginalPosition(175, (720 / 10) * 2);
		rugbymen1->SetRole('t');
		rugbymen1->SetTeam(1);
		mRugby.push_back(rugbymen1);

		Player* rugbymen2 = CreateEntity<Player>(35, sf::Color(250,20,20));
		rugbymen2->SetRole('m');
		rugbymen2->SetOriginalPosition(300, (720 / 10) * 5);
		rugbymen2->SetHasBall(true);
		rugbymen2->SetTeam(1);
		mRugby.push_back(rugbymen2);

		Player* rugbymen3 = CreateEntity<Player>(35, sf::Color(230, 70, 20));
		rugbymen3->SetOriginalPosition(175, (720 / 10) * 8);
		rugbymen3->SetRole('b');
		rugbymen3->SetTeam(1);
		mRugby.push_back(rugbymen3);

		Player* rugbymen4 = CreateEntity<Player>(35, sf::Color(230, 70,20));
		rugbymen4->SetOriginalPosition(50, (720 / 10) * 9);
		rugbymen4->SetRole('b');
		rugbymen4->SetTeam(1);
		mRugby.push_back(rugbymen4);
	}

	//Team 2 - BLUE
	{
		Player* rugbymen2a = CreateEntity<Player>(35, sf::Color(100,50,240));
		rugbymen2a->SetOriginalPosition(1280-50, 720 / 10);
		rugbymen2a->SetRole('t');
		rugbymen2a->SetTeam(2);
		mRugby.push_back(rugbymen2a);

		Player* rugbymen2b = CreateEntity<Player>(35, sf::Color(100, 50, 240));
		rugbymen2b->SetOriginalPosition(1280-175, (720 / 10) * 2);
		rugbymen2b->SetRole('t');
		rugbymen2b->SetTeam(2);
		mRugby.push_back(rugbymen2b);

		Player* rugbymen2c = CreateEntity<Player>(35, sf::Color(20,70,255));
		rugbymen2c->SetRole('m');
		rugbymen2c->SetOriginalPosition(1280-300, (720 / 10) * 5);
		rugbymen2c->SetTeam(2);
		mRugby.push_back(rugbymen2c);

		Player* rugbymen2d = CreateEntity<Player>(35, sf::Color(0,255,200));
		rugbymen2d->SetOriginalPosition(1280-175, (720 / 10) * 8);
		rugbymen2d->SetRole('b');
		rugbymen2d->SetTeam(2);
		mRugby.push_back(rugbymen2d);

		Player* rugbymen2e = CreateEntity<Player>(35, sf::Color(0, 255, 200));
		rugbymen2e->SetOriginalPosition(1280-50, (720 / 10) * 9);
		rugbymen2e->SetRole('b');
		rugbymen2e->SetTeam(2);
		mRugby.push_back(rugbymen2e);

	}
	ball = CreateEntity<Ball>(20, sf::Color::White);
	pEntitySelected = nullptr;
}

void RugbyScene::ResetPositions() {
	for (Player* player : mRugby) {
		player->SetPosition(player->GetOriginalPosition().x, player->GetOriginalPosition().y);
	}
}

void RugbyScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		for (Player* player : mRugby) TrySetSelectedEntity(player, event.mouseButton.x, event.mouseButton.y);
	}

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100.f);
			pEntitySelected->PassBall();
		
		}
	}
}

void RugbyScene::TrySetSelectedEntity(Player* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return;

	pEntitySelected = pEntity;
}

void RugbyScene::OnUpdate()
{
	Debug::DrawText(0, 0, "Score RED : " + std::to_string(scoreTeam1) + " | Score BLUE : " 
		+ std::to_string(scoreTeam2), sf::Color::White);
	//Touchdown lines
	for (int i = 0; i < 5; i++) {
		//collision rectangles
		/*
		Debug::DrawRectangle(0+i, 0+i, 1280-2*i, 360-2*i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 + i, 1280 - 2 * i, 360 - 2 * i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 / 3 + i, 1280 - 2 * i, 360 + 360/3 - 2 * i, sf::Color::Yellow);*/

		Debug::DrawLine(126+i, 0, 126+i, 720, sf::Color(255, 50, 50, 150));

		Debug::DrawLine(1280-126-i, 0, 1280-126-i, 720, sf::Color(50,50,255,150));
	}

	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition();
		if (position.y > 720 - 35) {
			pEntitySelected->SetPosition(position.x, 720 - 35);
		}
		else if (position.y < 0 + 35) {
			pEntitySelected->SetPosition(position.x, 35);
		}

		//TOUCHDOWNS
		{
			//VVV faire ca avec la balle plutot que toutes les entity 

			if (pEntitySelected->mHasBall) {
				if (position.x <= 128 + 35 && pEntitySelected->GetTeam() == 2) {
					ResetPositions();
					scoreTeam2 += 1;

					//Give ball to lead team 1
					for (Player* player : mRugby) {
						if (player->GetTeam() == 1 && player->GetRole() == 'm') {
							pEntitySelected->mHasBall = false;
							player->mHasBall = true;
						}
					}
				}
				else if (position.x >= 1280 - 128 - 35 && pEntitySelected->GetTeam() == 1) {
					ResetPositions();
					scoreTeam1 += 1;

					//Give ball to lead team 2
					for (Player* player : mRugby) {
						if (player->GetTeam() == 2 && player->GetRole() == 'm') {
							pEntitySelected->mHasBall = false;
							player->mHasBall = true;
						}
					}
				}

			}
		}

		position = pEntitySelected->GetPosition();

		//Players movement limits
		switch (pEntitySelected->GetRole()) {
		case 't':
			if (position.y >= 360-35) {
				pEntitySelected->SetPosition(position.x, 359-35);
			}
			break;
		case 'b':
			if (position.y <= 360 + 35) {
				pEntitySelected->SetPosition(position.x, 361 + 35);
			}
			break;
		case 'm':
			if (position.y <= 360 / 3 + 35) {
				pEntitySelected->SetPosition(position.x, 360 / 3 + 1 + 35);
			}
			else if (position.y >= 360 + 2 * (360 / 3) - 35) {
				pEntitySelected->SetPosition(position.x,359 + 2*(360 / 3) - 35);
			}
		}

		//Debug::DrawCircle(position.x, position.y, 10, sf::Color::Blue);
	}

}

std::vector<Player*> RugbyScene::GetRugbyMen() {
	return mRugby;
}

Ball* RugbyScene::GetBall() {
	return ball;
}