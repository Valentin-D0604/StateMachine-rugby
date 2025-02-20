#include "PlayerCondition.h"
#include "RugbyScene.h"
#include "Scene.h"
#include "Ball.h"
#include <string>
#include <iostream>

bool PlayerCondition_GetBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	if (!scene->GetBall()->GetHolder())return false;
	if (scene->GetBall()->GetHolder() != owner) return false;
	return true;
}

bool PlayerCondition_EnnemyGetBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	if (!scene->GetBall()->GetHolder())return false;
	if (scene->GetBall()->GetHolder() == owner) return false;
	if (scene->GetBall()->GetHolder()->IsTag(owner->GetTeam())) return false;
	return true;
}

bool PlayerCondition_AllyGetBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	if (!scene->GetBall()->GetHolder())return false;
	if (scene->GetBall()->GetHolder() == owner) return false;
	if (!scene->GetBall()->GetHolder()->IsTag(owner->GetTeam())) return false;
	return true;
}

bool PlayerCondition_LoseBall::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_IsBallFree::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	if (scene->GetBall()->GetHolder() == owner) return false;
	if (scene->GetBall()->GetHolder() == nullptr) return true;
	return false;
}