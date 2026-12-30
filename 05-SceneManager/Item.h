#pragma once
#include "GameObject.h"

#define ITEM_BBOX_WIDTH 16
#define ITEM_BBOX_HEIGHT 16

#define ITEM_EMERGE_SPEED 0.03f
#define ITEM_EMERGE_HEIGHT 16
#define ITEM_EMERGE_DELAY 200		// wait for the block to stop bouncing

#define ITEM_STATE_EMERGING 100
#define ITEM_STATE_ACTIVE 200

// Base class of items: rises from the block (EMERGING), then does its own thing (ACTIVE)
class CItem : public CGameObject
{
protected:
	float ax;
	float ay;

	float start_y;
	int emerge_delay;		// hidden during this time

	bool IsHidden() { return emerge_delay > 0; }

public:
	CItem(float x, float y);

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void SetState(int state);

	virtual int IsCollidable() { return state == ITEM_STATE_ACTIVE; }
	virtual int IsBlocking() { return 0; }

	virtual void OnNoCollision(DWORD dt);
};
