#include "PlayerCondition.h"
#include "RugbyScene.h"
#include "Scene.h"
#include "Ball.h"
#include <string>

bool PlayerCondition_GetBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	if (scene->GetBall()->GetHolder() != owner) return false;
		return true;
}

bool PlayerCondition_EnnemyGetBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		if (Teamate[i]->IsTag(owner->mTag)) continue;
		if (scene->GetBall()->GetHolder() != Teamate[i]) continue;
		if (Teamate[i]->mBoostTime) return true;
	}
	return false;
}

bool PlayerCondition_AllyGetBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		if (!Teamate[i]->IsTag(owner->mTag)) continue;
		if (scene->GetBall()->GetHolder() != Teamate[i]) continue;
		if (Teamate[i]->mBoostTime) return true;
	}
	return false;
}

bool PlayerCondition_LoseBall::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	if (scene->GetBall()->GetHolder() != owner) return true;
	return false;
}

bool PlayerCondition_IsBallFree::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		if (scene->GetBall()->GetHolder() == Teamate[i]) continue;
		return false;
	}
	return true;
}

bool PlayerCondition_AllyDoingApass::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		if (!Teamate[i]->IsTag(owner->mTag)) continue;
		if (scene->GetBall()->GetHolder() != Teamate[i]) continue;
		if (!Teamate[i]->mIsDoingPass) return false;
		return true;
	}
	return false;
}

bool PlayerCondition_EnnemyDoingApass::OnTest(Player* owner)
{
	RugbyScene* scene = dynamic_cast<RugbyScene*>(owner->GetScene());
	std::vector<Player*> Teamate = scene->GetRugbyMen();
	for (int i = 0; i < scene->GetRugbyMen().size();i++) {
		if (Teamate[i]->IsTag(owner->mTag)) continue;
		if (scene->GetBall()->GetHolder() != Teamate[i]) continue;
		if (!Teamate[i]->mIsDoingPass) return false;
		return true;
	}
	return false;
}
