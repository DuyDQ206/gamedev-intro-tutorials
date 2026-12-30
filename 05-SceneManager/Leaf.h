#pragma once
#include "Item.h"

#define LEAF_POP_SPEED 0.15f
#define LEAF_GRAVITY 0.0005f
#define LEAF_FALL_SPEED 0.04f

#define LEAF_SWAY_SPEED 0.08f
#define LEAF_SWAY_TIME 1600			// time of one full sway

#define LEAF_FALL_DISTANCE 300

#define ID_ANI_LEAF 16000

// Leaf: falls slowly while swaying, goes through everything
class CLeaf : public CItem
{
	DWORD sway_time;

public:
	CLeaf(float x, float y);

	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();
	virtual void SetState(int state);
};
