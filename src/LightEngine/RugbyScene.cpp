#include "RugbyScene.h"
#include "Player.h"

#include "Debug.h"

void RugbyScene::OnInitialize()
{

	rugbymen = CreateEntity<Player>(35, sf::Color::Red);
	rugbymen->SetPosition(50, 50);
	rugbymen->SetRole('b');
	mRugby.push_back(rugbymen);
	rugbymen->SetTeam(1);

	rugbymen1 = CreateEntity<Player>(35, sf::Color::Yellow);
	rugbymen1->SetRole('t');
	rugbymen1->SetPosition(175,125);
	mRugby.push_back(rugbymen1);
	rugbymen1->SetTeam(1);

	rugbymen2 = CreateEntity<Player>(35, sf::Color::Magenta);
	rugbymen2->SetRole('m');
	rugbymen2->SetPosition(300, 325);
	rugbymen2->SetHasBall(true);
	mRugby.push_back(rugbymen2);
	rugbymen2->SetTeam(1);

	rugbymen3  = CreateEntity<Player>(35, sf::Color::Cyan);
	rugbymen3->SetPosition(175, 595);
	mRugby.push_back(rugbymen3);
	rugbymen3->SetTeam(1);

	rugbymen4 = CreateEntity<Player>(35, sf::Color::Cyan);
	rugbymen4->SetPosition(50, 670);
	mRugby.push_back(rugbymen4);
	rugbymen4->SetTeam(1);

	Player* pEntity1 = CreateEntity<Player>(35, sf::Color::Green);
	pEntity1->SetPosition(800, 200);
	pEntity1->SetRole('T');
	mRugby.push_back(pEntity1);
	pEntity1->SetTeam(2);

	Player* pEntity2 = CreateEntity<Player>(35, sf::Color::Green);
	pEntity2->SetPosition(400, 400);
	pEntity2->SetRole('m');
	mRugby.push_back(pEntity2);
	pEntity2->SetTeam(2);

	pEntitySelected = nullptr;
}

void RugbyScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{

		TrySetSelectedEntity(rugbymen, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(rugbymen1, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(rugbymen2, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(rugbymen3, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(rugbymen4, event.mouseButton.x, event.mouseButton.y);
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
	//Touchdown lines
	for (int i = 0; i < 5; i++) {
		//collision rectangles
		/*
		Debug::DrawRectangle(0+i, 0+i, 1280-2*i, 360-2*i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 + i, 1280 - 2 * i, 360 - 2 * i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 / 3 + i, 1280 - 2 * i, 360 + 360/3 - 2 * i, sf::Color::Yellow);*/

		Debug::DrawLine(126+i, 0, 126+i, 720, sf::Color::White);

		Debug::DrawLine(1280-126-i, 0, 1280-126-i, 720, sf::Color::White);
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
			if (position.x <= 128 + 35 && pEntitySelected->GetTeam() == 2) {
				pEntitySelected->SetPosition(1280 / 2 - 17.5, 720 / 2);
				scoreTeam2 += 1;
			}
			else if (position.x >= 1280 - 128 - 35 && pEntitySelected->GetTeam() == 1) {
				pEntitySelected->SetPosition(1280 / 2 - 17.5, 720 / 2);
				scoreTeam1 += 1;
			}
		}

		position = pEntitySelected->GetPosition();

		switch (pEntitySelected->GetRole()) {
		case 't':
			if (position.y >= 360.f-35.f) {
				pEntitySelected->SetPosition(position.x, 359-35);
			}
			break;
		case 'b':
			if (position.y <= 360.f + 35.f) {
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