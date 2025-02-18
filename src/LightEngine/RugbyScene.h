#pragma once
#include "Scene.h"

class Ball;
class Player;
class RugbyScene : public Scene
{
	int scoreTeam1;
	int scoreTeam2;

	Ball* ball;
	Player* pEntitySelected;

	std::vector<Player*> mRugby;

private:
	void TrySetSelectedEntity(Player* pEntity, int x, int y);

public:
	enum Tag
	{
		Team1,
		Team2,
		Ballon
	};
	void ResetPositions();
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
	Ball* GetBall();
	std::vector<Player*> GetRugbyMen();
};

