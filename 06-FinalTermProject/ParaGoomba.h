#pragma once
#include "Goomba.h"

#define PARAGOOMBA_BBOX_HEIGHT 18

#define ID_ANI_PARAGOOMBA_WALK 5002
#define ID_ANI_PARAGOOMBA_FLY 5003

#define PARAGOOMBA_WALK_TIME 800
#define PARAGOOMBA_HOP_SPEED_Y 0.18f
#define PARAGOOMBA_HIGH_JUMP_SPEED 0.36f
#define PARAGOOMBA_JUMP_TRIGGER_DIST 160.0f

class CParaGoomba : public CGoomba {
protected:
    bool hasWings;
    bool isOnPlatform;
    int hopCount;
    ULONGLONG walkStartTime;
    bool wasMarioNear;
    ULONGLONG wingLossTime;
public:
    CParaGoomba(float x,float y);
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void Render() override;
    void OnActivated() override;
    void OnNoCollision(DWORD dt) override;
    void OnCollisionWith(LPCOLLISIONEVENT e) override;
    void OnStomped() override;
    void OnTailHit(float attackerX) override;
    void ResetForRespawn() override;
};