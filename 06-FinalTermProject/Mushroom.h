#pragma once
#include "GameObject.h"

#define MUSHROOM_BBOX_WIDTH 16
#define MUSHROOM_BBOX_HEIGHT 16

#define ID_SPRITE_MUSHROOM_RED 80001
#define ID_SPRITE_MUSHROOM_GREEN 80002

#define MUSHROOM_TYPE_RED 0
#define MUSHROOM_TYPE_GREEN 1

#define MUSHROOM_STATE_EMERGE 0
#define MUSHROOM_STATE_SLIDE 1

#define MUSHROOM_EMERGE_SPEED 0.03f
#define MUSHROOM_SLIDE_SPEED 0.055f
#define MUSHROOM_GRAVITY 0.0015f

class CMushroom : public CGameObject {
protected:
    float startY;
    int mushRoomType;
public:
    CMushroom(float x,float y, int type=MUSHROOM_TYPE_RED,int dir=1);
    void Render() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void GetBoundingBox(float& l,float &t,float& r,float& b) override;
    int IsBlocking() override {return 0;}
    int IsCollidable() override {return state==MUSHROOM_STATE_SLIDE ? 1 : 0;}
    void OnNoCollision(DWORD dt) override;
    void OnCollisionWith(LPCOLLISIONEVENT e) override;
    int GetMushroomType() const {return mushRoomType;}
};