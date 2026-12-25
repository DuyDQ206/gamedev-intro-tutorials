#pragma once
#include "GameObject.h"

#define FIREBALL_SPEED 0.065f
#define FIREBALL_BBOX_SIZE 8
#define ID_ANI_FIREBALL 6505

class CFireBall : public CGameObject {
public:
    CFireBall(float x,float y,float vx,float vy);
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void Render() override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsBlocking() override {return 0;}
    int IsCollidable() override {return 0;}
};