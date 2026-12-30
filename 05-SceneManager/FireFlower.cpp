#include "FireFlower.h"

void CFireFlower::Render()
{
	if (IsHidden()) return;

	CAnimations::GetInstance()->Get(ID_ANI_FIRE_FLOWER)->Render(x, y);
	//RenderBoundingBox();
}
