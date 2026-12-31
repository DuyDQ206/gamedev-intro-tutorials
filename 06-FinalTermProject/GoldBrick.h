#pragma once
#include "GameObject.h"

#define GOLDBRICK_BBOX_WIDTH 16
#define GOLDBRICK_BBOX_HEIGHT 16

#define ID_ANI_GOLDBRICK 12001
#define ID_ANI_COIN 11000
#define ID_SPRITE_GOLDBRICK_EMPTY 70005

#define GOLDBRICK_STATE_IDLE 0
#define GOLDBRICK_STATE_BOUNCE 1
#define GOLDBRICK_STATE_COIN 2
#define GOLDBRICK_STATE_EMPTY 3

#define GOLDBRICK_CONTENT_NONE 0
#define GOLDBRICK_CONTENT_PSWITCH 1

#define GOLDBRICK_BOUNCE_SPEED 0.15f
#define GOLDBRICK_BOUNCE_GRAVITY 0.0012f

class CGoldBrick : public CGameObject {
protected:
    float startY;
    int contentType;
public:
    CGoldBrick(float x,float y,int contentType=0);
    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsBlocking() override { return state==GOLDBRICK_STATE_COIN ? 0 : 1;}
    void Hit(bool canBreak);
    void Break();
    void TransformToCoin();
    void RevertFromCoin();
};
