#include "Item.h"

CItem::CItem(float x, float y) :CGameObject(x, y)
{
	this->ax = 0;
	this->ay = 0;
	this->start_y = y;
	this->emerge_delay = ITEM_EMERGE_DELAY;
	SetState(ITEM_STATE_EMERGING);
}

void CItem::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - ITEM_BBOX_WIDTH / 2;
	top = y - ITEM_BBOX_HEIGHT / 2;
	right = left + ITEM_BBOX_WIDTH;
	bottom = top + ITEM_BBOX_HEIGHT;
}

void CItem::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
}

void CItem::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (state == ITEM_STATE_EMERGING)
	{
		if (IsHidden())
		{
			emerge_delay -= dt;
			return;
		}

		y += vy * dt;
		if (y <= start_y - ITEM_EMERGE_HEIGHT)
		{
			y = start_y - ITEM_EMERGE_HEIGHT;
			SetState(ITEM_STATE_ACTIVE);
		}
		return;
	}

	vy += ay * dt;
	vx += ax * dt;

	CCollision::GetInstance()->Process(this, dt, coObjects);
}

void CItem::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case ITEM_STATE_EMERGING:
		vx = 0;
		vy = -ITEM_EMERGE_SPEED;
		break;
	case ITEM_STATE_ACTIVE:
		vx = 0;
		vy = 0;
		break;
	}
}
