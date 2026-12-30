#include "Leaf.h"

#include <math.h>

CLeaf::CLeaf(float x, float y) :CItem(x, y)
{
	this->sway_time = 0;
}

void CLeaf::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (state == ITEM_STATE_EMERGING)
	{
		CItem::Update(dt, coObjects);
		return;
	}

	x += vx * dt;
	y += vy * dt;

	vy += ay * dt;
	if (vy > LEAF_FALL_SPEED) vy = LEAF_FALL_SPEED;

	if (vy > 0)
	{
		sway_time += dt;
		vx = LEAF_SWAY_SPEED * (float)cos(2 * 3.14159 * sway_time / LEAF_SWAY_TIME);
	}

	if (y > start_y + LEAF_FALL_DISTANCE) Delete();
}

void CLeaf::Render()
{
	if (IsHidden()) return;

	CAnimations::GetInstance()->Get(ID_ANI_LEAF)->Render(x, y);
	//RenderBoundingBox();
}

void CLeaf::SetState(int state)
{
	CItem::SetState(state);
	switch (state)
	{
	case ITEM_STATE_ACTIVE:
		vy = -LEAF_POP_SPEED;
		ay = LEAF_GRAVITY;
		break;
	}
}
