#include "ParaGoomba.h"
#include "Game.h"
#include "PlayScene.h"
#include <cmath>

CParaGoomba::CParaGoomba(float x,float y) : CGoomba(x,y) {
    this->hasWings = true;
    this->isOnPlatform = false;
    this->hopCount = 0;
    this->walkStartTime = 0;
    this->turnAtEdge = false;
    this->wasMarioNear = false;
    this->wingLossTime = 0;
}
void CParaGoomba::GetBoundingBox(float& l,float& t,float& r,float& b) {
    if(!hasWings) {
        CGoomba::GetBoundingBox(l,t,r,b);
        return;
    }
    l = x-GOOMBA_BBOX_WIDTH/2.0f;
    t = y-GOOMBA_BBOX_HEIGHT/2.0f;
    r = l+GOOMBA_BBOX_WIDTH;
    b = t+GOOMBA_BBOX_HEIGHT;
}
void CParaGoomba::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(!UpdateActiveState()) return;
    if(hasWings&&IsAlive()) {
        bool isMarioNear = false;
        float marioX = x;
        ULONGLONG now = GetTickCount64();
        CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
        if(scene!=NULL&&scene->GetPlayer()!=NULL) {
            float marioY;
            scene->GetPlayer()->GetPosition(marioX,marioY);
            isMarioNear = (fabsf(marioX-x)<=PARAGOOMBA_JUMP_TRIGGER_DIST);
        }
        if(isMarioNear&&isOnPlatform) {
            if(!wasMarioNear) {
                vx = marioX>=x ? GOOMBA_WALKING_SPEED : -GOOMBA_WALKING_SPEED;
                vy = -PARAGOOMBA_HIGH_JUMP_SPEED;
                hopCount = 0;
                walkStartTime = now;
                isOnPlatform = false;
            }
            else if(hopCount>=4) {
                hopCount = 0;
                walkStartTime = now;
            }
            else if(hopCount==3) {
                vy = -PARAGOOMBA_HIGH_JUMP_SPEED;
                hopCount++;
                isOnPlatform = false;
            }
            else if(hopCount>0||(now-walkStartTime>=PARAGOOMBA_WALK_TIME)) {
                if(hopCount==0) vx = (marioX>=x) ? GOOMBA_WALKING_SPEED : -GOOMBA_WALKING_SPEED;
                vy = -PARAGOOMBA_HOP_SPEED_Y;
                hopCount++;
                isOnPlatform = false;
            }
            wasMarioNear = isMarioNear;
        }
    }
    CGoomba::Update(dt,coObjects);
}
void CParaGoomba::Render() {
    if(!isActive) return;
    if(!hasWings) {
        CGoomba::Render();
        return;
    }
    int aniId = isOnPlatform ? ID_ANI_PARAGOOMBA_WALK : ID_ANI_PARAGOOMBA_FLY;
    LPANIMATION ani = CAnimations::GetInstance()->Get(aniId);
    if(ani!=NULL) ani->Render(x,y);
}
void CParaGoomba::OnActivated() {
    CGoomba::OnActivated();
    walkStartTime = GetTickCount64();
}
void CParaGoomba::OnNoCollision(DWORD dt) {
    CGoomba::OnNoCollision(dt);
    isOnPlatform = false;
}

void CParaGoomba::OnCollisionWith(LPCOLLISIONEVENT e) {
    CGoomba::OnCollisionWith(e);
    if(e->obj->IsBlocking()&&e->ny<0) {
        isOnPlatform = true;
    }
}
void CParaGoomba::OnStomped(){
    if(!IsAlive()) return;
    if(hasWings) {
        y += (PARAGOOMBA_BBOX_HEIGHT-GOOMBA_BBOX_HEIGHT)/2.0f;
        vy = 0.0f;
        hasWings = false;
        wingLossTime = GetTickCount64();
        return;
    }
    if(GetTickCount64()-wingLossTime<200) return;
    CGoomba::OnStomped();
}
void CParaGoomba::OnTailHit(float attackerX) {
    hasWings = false;
    CGoomba::OnTailHit(attackerX);
}

void CParaGoomba::ResetForRespawn() {
    CGoomba::ResetForRespawn();
    hasWings = true;
    isOnPlatform = false;
    hopCount = 0;
    walkStartTime = 0;
    wasMarioNear = false;
    wingLossTime = 0;
}