#pragma once

#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"

#define ID_ANI_COIN 11000

#define	COIN_WIDTH 10
#define COIN_BBOX_WIDTH 10
#define COIN_BBOX_HEIGHT 16

// physical bouncing from question block index
#define COIN_BOUNCE_SPEED 0.45f
#define COIN_BOUNCE_GRAVITY 0.0018f


class CCoin : public CGameObject {
protected:
	bool isBouncing;
	float startY;
public:
	CCoin(float x, float y,bool isBouncing=false);
	void Render() override;
	void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
	void GetBoundingBox(float& l, float& t, float& r, float& b) override;
	int IsBlocking() override { return 0; }
	int IsCollidable() override {return 0;}
	bool IsBouncing() const {return isBouncing;}
};