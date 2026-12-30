#pragma once
#include "Item.h"

#define MUSHROOM_GRAVITY 0.002f
#define MUSHROOM_WALKING_SPEED 0.05f

#define ID_ANI_MUSHROOM 13000

// Mushroom: walks, turns around when hitting an obstacle
class CMushroom : public CItem
{
public:
	// nx: 1 = right, -1 = left
	CMushroom(float x, float y, int nx = 1);

	virtual void Render();
	virtual void SetState(int state);
	virtual void OnCollisionWith(LPCOLLISIONEVENT e);
};
