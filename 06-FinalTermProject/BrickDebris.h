#pragma once
#include "GameObject.h"

#define ID_SPRITE_BRICK_DEBRIS 70015
#define DEBRIS_GRAVITY 0.0012f
#define DEBRIS_LIFETIME 800

class CBrickDebris : public CGameObject {
protected:
    ULONGLONG spawnTime;
public:
    CBrickDebris(float x,float y,float vx,float vy);
    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsBlocking() override {return 0;}
    int IsCollidable() override {return 0;}
};