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
