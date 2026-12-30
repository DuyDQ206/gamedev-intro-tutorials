#pragma once
#include "Item.h"

#define STAR_GRAVITY 0.001f
#define STAR_WALKING_SPEED 0.06f
#define STAR_BOUNCE_SPEED 0.3f

#define ID_ANI_STAR 15000

// Star: keeps bouncing, turns around when hitting an obstacle
class CStar : public CItem
{
public:
	// nx: 1 = right, -1 = left
	CStar(float x, float y, int nx = 1);

	virtual void Render();
	virtual void SetState(int state);
	virtual void OnCollisionWith(LPCOLLISIONEVENT e);
};
