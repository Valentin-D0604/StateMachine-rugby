#pragma once
#include "Scene.h"

class Player;
class RugbyScene : public Scene
{
	int scoreTeam1;
	int scoreTeam2;

	Player* pEntity1;
	Player* pEntity2;
	Player* rugbymen;
	Player* rugbymen1;
	Player* pEntitySelected;

private:
	void TrySetSelectedEntity(Player* pEntity, int x, int y);

public:
	enum Tag
	{
		Team1,
		Team2,
		Ball
	};
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
};

