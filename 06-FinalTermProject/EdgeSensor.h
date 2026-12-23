#pragma once
#include "GameObject.h"

#define SENSOR_GRAVITY 0.0015f
#define SENSOR_DROP_THRESHOLD 4.0f // limited y 

class CEdgeSensor : public CGameObject {
protected:
    float width;
    float height;
    bool hitWall;
public:
    CEdgeSensor(float x,float y,float width=4.0f,float height=14.0f);
    void Render() override {}
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    void RenderBoundingBox();
    int IsBlocking() override {return 0;}
    int IsCollidable() override {return 1;}
    void OnNoCollision(DWORD dt) override;
    void OnCollisionWith(LPCOLLISIONEVENT e) override;

    void Respawn(float newX,float newY,float newVx);
    bool ShouldTurnAround(float enemyY) const;
};