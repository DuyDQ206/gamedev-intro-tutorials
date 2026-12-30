#pragma once
#include "GameObject.h"

#define QUESTION_BLOCK_BBOX_WIDTH 16
#define QUESTION_BLOCK_BBOX_HEIGHT 16

#define QUESTION_BLOCK_BOUNCE_HEIGHT 8
#define QUESTION_BLOCK_BOUNCE_TIME 200

#define QUESTION_BLOCK_STATE_IDLE 100
#define QUESTION_BLOCK_STATE_BOUNCING 200
#define QUESTION_BLOCK_STATE_USED 300

#define ID_ANI_QUESTION_BLOCK 12000
#define ID_ANI_QUESTION_BLOCK_USED 12001

// What is inside the block
#define ITEM_TYPE_COIN 0
#define ITEM_TYPE_MUSHROOM 1
#define ITEM_TYPE_FIRE_FLOWER 2
#define ITEM_TYPE_STAR 3
#define ITEM_TYPE_LEAF 4

// Question block: gives one item, then becomes a used block
class CQuestionBlock : public CGameObject
{
	int item_type;
	int item_nx;
	bool hasPendingItem;		// item not taken yet

	ULONGLONG bounce_start;

	LPGAMEOBJECT CreateItem();

public:
	CQuestionBlock(float x, float y, int item_type);

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();
	virtual void SetState(int state);

	// nx: direction of the item, 1 = right, -1 = left
	void Hit(int nx = 1);

	// Return the item of the last hit, NULL if none
	LPGAMEOBJECT TakeItem();

	int GetItemType() { return item_type; }
};
