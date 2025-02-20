#include "RugbyScene.h"
#include "Player.h"
#include "Ball.h"

#include "Debug.h"

#include <iostream>

void RugbyScene::OnInitialize()
{
	Player* player = nullptr;
	ball = CreateEntity<Ball>(20, sf::Color::White);
	//Team 1 - RED
	{
		Player* rugbymen = CreateEntity<Player>(35, sf::Color(250,210,20)); // it trigger GetHolder
		rugbymen->SetOriginalPosition(50, 720 / 10);
		rugbymen->SetRole('t');
		rugbymen->SetHasBall(true);
		rugbymen->SetTeam(1);
		rugbymen->InitState();
		mRugby.push_back(rugbymen);

		Player* rugbymen1 = CreateEntity<Player>(35, sf::Color(250, 210, 20));
		rugbymen1->SetOriginalPosition(175, (720 / 10) * 2);
		rugbymen1->SetRole('t');
		rugbymen1->SetHasBall(true);
		rugbymen1->SetTeam(1);
		rugbymen1->InitState();
		mRugby.push_back(rugbymen1);

		Player* rugbymen2 = CreateEntity<Player>(35, sf::Color(250,20,20));
		rugbymen2->SetRole('m');
		rugbymen2->SetHasBall(true);
		player = rugbymen2;
		rugbymen2->SetOriginalPosition(300, (720 / 10) * 5);
		rugbymen2->SetTeam(1);
		rugbymen2->InitState();
		mRugby.push_back(rugbymen2);

		Player* rugbymen3 = CreateEntity<Player>(35, sf::Color(230, 70, 20));
		rugbymen3->SetOriginalPosition(175, (720 / 10) * 8);
		rugbymen3->SetRole('b');
		rugbymen3->SetHasBall(false);
		rugbymen3->SetTeam(1);
		rugbymen3->InitState();
		mRugby.push_back(rugbymen3);

		Player* rugbymen4 = CreateEntity<Player>(35, sf::Color(230, 70,20));
		rugbymen4->SetOriginalPosition(50, (720 / 10) * 9);
		rugbymen4->SetRole('b');
		rugbymen4->SetHasBall(false);
		rugbymen4->SetTeam(1);
		rugbymen4->InitState();
		mRugby.push_back(rugbymen4);

	}
	//Team 2 - BLUE
	{
		Player* rugbymen2a = CreateEntity<Player>(35, sf::Color(100,50,240));
		rugbymen2a->SetOriginalPosition(1280-50, 720 / 10);
		rugbymen2a->SetRole('t');
		rugbymen2a->SetHasBall(false);
		rugbymen2a->SetTeam(2);
		rugbymen2a->InitState();
		mRugby.push_back(rugbymen2a);

		Player* rugbymen2b = CreateEntity<Player>(35, sf::Color(100, 50, 240));
		rugbymen2b->SetOriginalPosition(1280-175, (720 / 10) * 2);
		rugbymen2b->SetRole('t');
		rugbymen2b->SetHasBall(false);
		rugbymen2b->SetTeam(2);
		rugbymen2b->InitState();
		mRugby.push_back(rugbymen2b);

		Player* rugbymen2c = CreateEntity<Player>(35, sf::Color(20,70,255));
		rugbymen2c->SetRole('m');
		rugbymen2c->SetOriginalPosition(1280-300, (720 / 10) * 5);
		rugbymen2c->SetHasBall(false);
		rugbymen2c->SetTeam(2);
		rugbymen2c->InitState();
		mRugby.push_back(rugbymen2c);

		Player* rugbymen2d = CreateEntity<Player>(35, sf::Color(0,255,200));
		rugbymen2d->SetOriginalPosition(1280-175, (720 / 10) * 8);
		rugbymen2d->SetRole('b');
		rugbymen2d->SetHasBall(false);
		rugbymen2d->SetTeam(2);
		rugbymen2d->InitState();
		mRugby.push_back(rugbymen2d);

		Player* rugbymen2e = CreateEntity<Player>(35, sf::Color(0, 255, 200));
		rugbymen2e->SetOriginalPosition(1280-50, (720 / 10) * 9);
		rugbymen2e->SetRole('b');
		rugbymen2e->SetHasBall(false);
		rugbymen2e->SetTeam(2);
		rugbymen2e->InitState();
		mRugby.push_back(rugbymen2e);

	}
	ball->Destroy();
	ball = CreateEntity<Ball>(20, sf::Color::White);
	ball->SetHolder(player);
	pEntitySelected = nullptr;
}

void RugbyScene::ResetPositions() {
	for (Player* player : mRugby) {
		player->SetSpeed(100);
		player->SetPosition(player->GetOriginalPosition().x, player->GetOriginalPosition().y);
	}
}

void RugbyScene::OnEvent(const sf::Event& event)
{
	
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		if (pEntitySelected != nullptr) {
			pEntitySelected->GoToPosition(pEntitySelected->GetPosition().x, pEntitySelected->GetPosition().y);
		}
		for (Player* player : mRugby) TrySetSelectedEntity(player, event.mouseButton.x, event.mouseButton.y);
	}

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100.f);
		
		}
	}
	if (event.mouseButton.button == sf::Mouse::Button::Middle) {
		if (pEntitySelected != nullptr)
		{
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

	//Field
	for (int i = 0; i < 5; i++) {
		//Role collision rectangles
		/*Debug::DrawRectangle(0 + i, 0 + i, 1280 - 2 * i, 360 - 2 * i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 + i, 1280 - 2 * i, 360 - 2 * i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 / 3 + i, 1280 - 2 * i, 360 + 360/3 - 2 * i, sf::Color::Yellow);*/
		
		//Touchdown lines
		Debug::DrawLine(126+i, 0, 126+i, 720, sf::Color(255, 50, 50, 150));
		Debug::DrawLine(1280-126-i, 0, 1280-126-i, 720, sf::Color(50,50,255,150));
	}

	if (pEntitySelected != nullptr)
	{
			sf::Vector2f position = pEntitySelected->GetPosition();

		//Debug::DrawCircle(position.x, position.y, 10, sf::Color::Blue);
	}

	//TOUCHDOWNS
	for (Player* player : mRugby)
	{
		sf::Vector2f position = player->GetPosition();

		// Gestion de la zone de but (touchdown)
		if (GetBall()->GetHolder() == player)
		{
			if (position.x <= 128 + 35 && player->GetTeam() == Tag::Team2)
			{
				ResetPositions();
				scoreTeam2 += 1;
				//Give ball to lead team 1
				for (Player* player : mRugby) {
					player->SetBoost();
					if (player->GetTeam() == Tag::Team1 && player->GetRole() == 'm') {
						//pEntitySelected->mHasBall = false;
						player->SetHasBall(true);
					}
				}
			}
			else if (position.x >= 1280 - 128 - 35 && player->GetTeam() == Tag::Team1)
			{
				ResetPositions();
				scoreTeam1 += 1;
				//Give ball to lead team 2
				for (Player* player : mRugby) {
					player->SetBoost();
					if (player->GetTeam() == Tag::Team2 && player->GetRole() == 'm') {
						//pEntitySelected->mHasBall = false;
						player->SetHasBall(true);
					}
				}
			}
		}

		// Gestion des limites du terrain
	}

	//All players movement limits
	for (Player* player : mRugby) {
		sf::Vector2f position = player->GetPosition();

		//Out of bounds
		{
			if (position.y > 720 - 35 && position.x > 1280 - 35) {
				player->SetPosition(1280 - 35, 720 - 35);
			}//Bot right corner
			else if (position.y < 0 + 35 && position.x > 1280 - 35) {
				player->SetPosition(1280 - 35, 35);
			}//Top right corner
			else if (position.y < 0 + 35 && position.x < 0 + 35) {
				player->SetPosition(35, 35);
			}//Top left corner
			else if (position.y > 720 - 35 && position.x < 0 + 35) {
				player->SetPosition(35, 720-35);
			}//Bot left corner

			else if (position.y > 720 - 35) {
				player->SetPosition(position.x, 720 - 35);
			}//Bot
			else if (position.y < 0 + 35) {
				player->SetPosition(position.x, 35);
			}//Top
			else if (position.x < 0 + 35) {
				player->SetPosition(35, position.y);
			}//Left
			else if (position.x > 1280 - 35) {
				player->SetPosition(1280 - 35, position.y);
			}//Right
		}

		position = player->GetPosition();

		//Role limits
		switch (player->GetRole()) {
		case 't':
			if (position.y >= 360 - 35) {
				player->SetPosition(position.x, 359 - 35);
			}
			break;
		case 'b':
			if (position.y <= 360 + 35) {
				player->SetPosition(position.x, 361 + 35);
			}
			break;
		case 'm':
			if (position.y <= 360 / 3 + 35) {
				player->SetPosition(position.x, 360 / 3 + 1 + 35);
			}
			else if (position.y >= 360 + 2 * (360 / 3) - 35) {
				player->SetPosition(position.x, 359 + 2 * (360 / 3) - 35);
			}
		}
	}
	for (Player* player : mRugby) {
		player->OnUpdate();
	}
}

std::vector<Player*> RugbyScene::GetRugbyMen() {
	return mRugby;
}

Ball* RugbyScene::GetBall() {
	return ball;
}