#pragma once
#include "GameObject.h"

#define BLOCK_COIN_GRAVITY 0.002f
#define BLOCK_COIN_JUMP_SPEED 0.4f

#define BLOCK_COIN_BBOX_WIDTH 10
#define BLOCK_COIN_BBOX_HEIGHT 16

// Coin popping out of a question block (visual effect only)
class CBlockCoin : public CGameObject
{
	float start_y;

public:
	CBlockCoin(float x, float y);

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsBlocking() { return 0; }

	virtual int IsDirectionColliable(float nx, float ny) { return 0; }
};
