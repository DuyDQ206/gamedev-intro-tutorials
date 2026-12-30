#include "BlockCoin.h"
#include "Coin.h"

CBlockCoin::CBlockCoin(float x, float y) :CGameObject(x, y)
{
	this->start_y = y;
	vy = -BLOCK_COIN_JUMP_SPEED;
}

void CBlockCoin::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - BLOCK_COIN_BBOX_WIDTH / 2;
	top = y - BLOCK_COIN_BBOX_HEIGHT / 2;
	right = left + BLOCK_COIN_BBOX_WIDTH;
	bottom = top + BLOCK_COIN_BBOX_HEIGHT;
}

void CBlockCoin::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	vy += BLOCK_COIN_GRAVITY * dt;
	y += vy * dt;

	if (vy > 0 && y >= start_y)
	{
		y = start_y;
		isDeleted = true;
	}
}

void CBlockCoin::Render()
{
	CAnimations::GetInstance()->Get(ID_ANI_COIN)->Render(x, y);
	//RenderBoundingBox();
}
