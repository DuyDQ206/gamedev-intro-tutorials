#include "Star.h"

CStar::CStar(float x, float y, int nx) :CItem(x, y)
{
	this->nx = nx;
}

void CStar::Render()
{
	if (IsHidden()) return;

	CAnimations::GetInstance()->Get(ID_ANI_STAR)->Render(x, y);
	//RenderBoundingBox();
}

void CStar::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (!e->obj->IsBlocking()) return;

	if (e->ny < 0)			// bounce
	{
		vy = -STAR_BOUNCE_SPEED;
	}
	else if (e->ny > 0)
	{
		vy = 0;
	}
	else if (e->nx != 0)
	{
		nx = -nx;
		vx = -vx;
	}
}

void CStar::SetState(int state)
{
	CItem::SetState(state);
	switch (state)
	{
	case ITEM_STATE_ACTIVE:
		vx = nx * STAR_WALKING_SPEED;
		vy = -STAR_BOUNCE_SPEED;
		ay = STAR_GRAVITY;
		break;
	}
}
