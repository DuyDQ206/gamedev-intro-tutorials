#pragma once
#include "GameObject.h"

#define RACCOON_TAIL_BBOX_WIDTH 16
#define RACCOON_TAIL_BBOX_HEIGHT 14

#define ID_SPRITE_RACCOON_TAIL 80010

// 2 flying stages of raccoon tail
#define RACCOON_TAIL_STATE_RISE 0 // directly vertical flying
#define RACCOON_TAIL_STATE_FALL 1 // reached peak and fluctuate sin line and slow falling

// physical index
#define RACCOON_TAIL_RISE_SPEED 0.22f
#define RACCOON_TAIL_RISE_GRAVITY 0.0008f
#define RACCOON_TAIL_FALL_SPEED 0.035f
#define RACCOON_TAIL_SWAY_AMPLITUDE 18.0f // bien do lac sang trai/phai quanh tam
#define RACCOON_TAIL_SWAY_FREQUENCY 0.005f

class CRaccoonTail : public CGameObject {
protected:
    float startX;
    float swayTime;
public:
    CRaccoonTail(float x,float y);
    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsBlocking() override {return 0;}
    int IsCollidable() override {return 0;}
};