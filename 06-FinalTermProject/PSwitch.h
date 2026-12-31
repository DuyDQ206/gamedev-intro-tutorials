#pragma once
#include "GameObject.h"

#define PSWITCH_BBOX_WIDTH 16
#define PSWITCH_BBOX_HEIGHT 16
#define PSWITCH_BBOX_HEIGHT_PRESSED 8

#define ID_SPRITE_SWITCH_IDLE 70020
#define ID_SPRITE_SWITCH_PRESSED 70021

#define PSWITCH_STATE_IDLE 0
#define PSWITCH_STATE_PRESSED 1

#define PSWITCH_DURATION 10000

class CPSwitch : public CGameObject {
protected:
    ULONGLONG pressStartTime;
public:
    CPSwitch(float x,float y) : CGameObject(x,y) {
        this->pressStartTime = 0;
        this->state = PSWITCH_STATE_IDLE;
        this->renderLayer = LAYER_ITEM;
    }
    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsBlocking() override {return state==PSWITCH_STATE_IDLE ? 1 : 0;}
    void Press();
};