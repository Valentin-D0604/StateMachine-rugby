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

	Entity* pEntitySelected;

private:
	void TrySetSelectedEntity(Entity* pEntity, int x, int y);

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

