#include "QuestionBlock.h"

#include "debug.h"

#include "BlockCoin.h"
#include "Mushroom.h"
#include "FireFlower.h"
#include "Star.h"
#include "Leaf.h"

CQuestionBlock::CQuestionBlock(float x, float y, int item_type) :CGameObject(x, y)
{
	this->item_type = item_type;
	this->item_nx = 1;
	this->hasPendingItem = false;
	this->bounce_start = 0;
	SetState(QUESTION_BLOCK_STATE_IDLE);
}

void CQuestionBlock::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - QUESTION_BLOCK_BBOX_WIDTH / 2;
	top = y - QUESTION_BLOCK_BBOX_HEIGHT / 2;
	right = left + QUESTION_BLOCK_BBOX_WIDTH;
	bottom = top + QUESTION_BLOCK_BBOX_HEIGHT;
}

void CQuestionBlock::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (state == QUESTION_BLOCK_STATE_BOUNCING && GetTickCount64() - bounce_start > QUESTION_BLOCK_BOUNCE_TIME)
	{
		SetState(QUESTION_BLOCK_STATE_USED);
	}
}

void CQuestionBlock::Render()
{
	int aniId = ID_ANI_QUESTION_BLOCK_USED;
	float yy = y;

	if (state == QUESTION_BLOCK_STATE_IDLE)
	{
		aniId = ID_ANI_QUESTION_BLOCK;
	}
	else if (state == QUESTION_BLOCK_STATE_BOUNCING)
	{
		// visual only, bounding box does not move
		float p = (float)(GetTickCount64() - bounce_start) / QUESTION_BLOCK_BOUNCE_TIME;
		if (p < 1.0f) yy -= 4 * QUESTION_BLOCK_BOUNCE_HEIGHT * p * (1.0f - p);
	}

	CAnimations::GetInstance()->Get(aniId)->Render(x, yy);
	//RenderBoundingBox();
}

void CQuestionBlock::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case QUESTION_BLOCK_STATE_BOUNCING:
		bounce_start = GetTickCount64();
		break;
	}
}

void CQuestionBlock::Hit(int nx)
{
	if (state != QUESTION_BLOCK_STATE_IDLE) return;

	item_nx = nx;
	hasPendingItem = true;
	SetState(QUESTION_BLOCK_STATE_BOUNCING);
}

LPGAMEOBJECT CQuestionBlock::TakeItem()
{
	if (!hasPendingItem) return NULL;

	hasPendingItem = false;
	return CreateItem();
}

LPGAMEOBJECT CQuestionBlock::CreateItem()
{
	switch (item_type)
	{
	case ITEM_TYPE_COIN: return new CBlockCoin(x, y - QUESTION_BLOCK_BBOX_HEIGHT);
	case ITEM_TYPE_MUSHROOM: return new CMushroom(x, y, item_nx);
	case ITEM_TYPE_FIRE_FLOWER: return new CFireFlower(x, y);
	case ITEM_TYPE_STAR: return new CStar(x, y, item_nx);
	case ITEM_TYPE_LEAF: return new CLeaf(x, y);
	}

	DebugOut(L"[ERROR] Invalid item type: %d\n", item_type);
	return NULL;
}
