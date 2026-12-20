#pragma once
#include "GameObject.h"

#define TAIL_HITBOX_WIDTH 16
#define TAIL_HITBOX_HEIGHT 10

class CMario;

class CTailHitBox : public CGameObject {
protected:
    CMario* owner;

    // check if rectange (l1,t1,r1,b1) overlap with (l2,t2,r2,b2)
    bool CheckAABBOverlap(float l1,float t1,float r1,float b1,
    float l2,float t2,float r2,float b2);
public:
    CTailHitBox(CMario* owner);

    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    void RenderBoundingBox();

    int IsBlocking() override {return 0;}
    int IsCollidable() override {return 0;}
};