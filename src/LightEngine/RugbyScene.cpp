#include "RugbyScene.h"
#include "Player.h"

#include "Debug.h"

void RugbyScene::OnInitialize()
{

	pEntity1 = CreateEntity<Player>(50, sf::Color::Cyan);
	pEntity1->SetRole('T');
	pEntity1->SetPosition(100, 100);
	pEntity1->SetRigidBody(true);
	pEntity1->SetHasBall(false);
	pEntity1->SetTeam(1);

    rugbymen = CreateEntity<Player>(50, sf::Color::Green);
	rugbymen->SetRole('b');
	rugbymen->SetPosition(300,100);
	rugbymen->SetRigidBody(true);
	rugbymen->SetHasBall(false);
	rugbymen->SetTeam(1);

	pEntity2 = CreateEntity<Player>(50, sf::Color::Magenta);
	pEntity2->SetRole('m');
	pEntity2->SetPosition(100, 300);
	pEntity2->SetRigidBody(true);
	pEntity2->SetHasBall(true);
	pEntity2->SetTeam(2);

	rugbymen1 = CreateEntity<Player>(50, sf::Color::Blue);
	rugbymen1->SetPosition(300, 300);
	rugbymen1->SetRigidBody(true);
	rugbymen1->SetHasBall(false);
	rugbymen1->SetTeam(2);

	pEntitySelected = nullptr;
}

void RugbyScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		TrySetSelectedEntity(pEntity1, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(pEntity2, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(rugbymen, event.mouseButton.x, event.mouseButton.y);
		TrySetSelectedEntity(rugbymen1, event.mouseButton.x, event.mouseButton.y);
	}

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100.f);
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
		Debug::DrawRectangle(0+i, 0+i, 1280-2*i, 360-2*i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 + i, 1280 - 2 * i, 360 - 2 * i, sf::Color::Red);
		Debug::DrawRectangle(0 + i, 360 / 3 + i, 1280 - 2 * i, 360 + 360/3 - 2 * i, sf::Color::Yellow);

		Debug::DrawLine(126+i, 0, 126+i, 720, sf::Color::White);

		Debug::DrawLine(1280-126-i, 0, 1280-126-i, 720, sf::Color::White);
	}

	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition();
		if (position.y > 720 - 35 - 17.5) {
			pEntitySelected->SetPosition(position.x, 720 - 35 - 17.5);
		}
		else if (position.y < 0 + 35 + 17.5) {
			pEntitySelected->SetPosition(position.x, 35 + 17.5);
		}
		//TOUCHDOWNS
		{
			//VVV faire ça avec la balle plutôt que toutes les entity 
			if (position.x <= 128 + 35 + 17.5) {
				pEntitySelected->SetPosition(1280 / 2 - 17.5, 720 / 2 - 17.5);
				scoreTeam2 += 1;
			}
			else if (position.x >= 1280 - 128 - 35 - 17.5) {
				pEntitySelected->SetPosition(1280 / 2 - 17.5, 720 / 2 - 17.5);
				scoreTeam1 += 1;
			}
		}

		position = pEntitySelected->GetPosition();

		switch (pEntitySelected->GetRole()) {
		case 't':
			if (position.y >= 360.f-35.f-17.5) {
				pEntitySelected->SetPosition(position.x, 359-35-17.5);
			}
			break;
		case 'b':
			if (position.y <= 360.f + 35.f + 17.5) {
				pEntitySelected->SetPosition(position.x, 361 + 35 + 17.5);
			}
			break;
		case 'm':
			if (position.y <= 360 / 3 + 35 + 17.5) {
				pEntitySelected->SetPosition(position.x, 360 / 3 + 1 + 35 + 17.5);
			}
			else if (position.y >= 360 + 2 * (360 / 3) - 35 - 17.5) {
				pEntitySelected->SetPosition(position.x,359 + 2*(360 / 3) - 35 - 17.5);
			}
		}

		//Debug::DrawCircle(position.x, position.y, 10, sf::Color::Blue);
	}


}