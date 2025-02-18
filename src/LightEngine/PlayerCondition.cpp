#include "PlayerCondition.h"

bool PlayerCondition_GetBall::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_EnnemyGetBall::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_AllyGetBall::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_LoseBall::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_IsBallFree::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_AllyDoingApass::OnTest(Player* owner)
{
	return false;
}

bool PlayerCondition_EnnemyDoingApass::OnTest(Player* owner)
{
	return false;
}
