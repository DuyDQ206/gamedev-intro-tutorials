#include "Mushroom.h"

CMushroom::CMushroom(float x, float y, int nx) :CItem(x, y)
{
	this->nx = nx;
}

void CMushroom::Render()
{
	if (IsHidden()) return;

	CAnimations::GetInstance()->Get(ID_ANI_MUSHROOM)->Render(x, y);
	//RenderBoundingBox();
}

void CMushroom::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (!e->obj->IsBlocking()) return;

	if (e->ny != 0)
	{
		vy = 0;
	}
	else if (e->nx != 0)
	{
		nx = -nx;
		vx = -vx;
	}
}

void CMushroom::SetState(int state)
{
	CItem::SetState(state);
	switch (state)
	{
	case ITEM_STATE_ACTIVE:
		vx = nx * MUSHROOM_WALKING_SPEED;
		ay = MUSHROOM_GRAVITY;
		break;
	}
}
