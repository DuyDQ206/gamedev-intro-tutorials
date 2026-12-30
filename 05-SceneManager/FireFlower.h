#pragma once
#include "Item.h"

#define ID_ANI_FIRE_FLOWER 14000

// Fire flower: stands still on top of the block
class CFireFlower : public CItem
{
public:
	CFireFlower(float x, float y) :CItem(x, y) {}

	virtual void Render();
};
