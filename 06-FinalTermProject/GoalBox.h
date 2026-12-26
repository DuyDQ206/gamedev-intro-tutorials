#pragma once
#include "GameObject.h"

#define GOAL_BOX_BBOX_WIDTH 26
#define GOAL_BOX_BBOX_HEIGHT 26

#define ID_SPRITE_GOAL_FRAME 64006
#define ID_SPRITE_GOAL_MUSHROOM 80021
#define ID_ANI_GOAL_CARD 8100

#define GOAL_CARD_FLY_SPEED 0.12f
#define GOAL_CLEAR_DELAY 600

class CGoalBox : public CGameObject {
protected:
    bool isTriggered;
    float cardY;
    ULONGLONG triggerTime;
public:
    CGoalBox(float x,float y);

    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsBlocking() override {return 0;}
    void Trigger();
};