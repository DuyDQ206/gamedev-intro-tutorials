#include "Plant.h"
#include "FireBall.h"
#include "Animations.h"
#include "Game.h"
#include "PlayScene.h"
#include "Mario.h"
#include <cmath>


CPlant::CPlant(float x,float y,int plantType) : CEnemy(x,y) {
    this->plantType = plantType;
    this->maxY = y;
    this->minY = y - (PLANT_BBOX_HEIGHT+2);
    this->state = PLANT_STATE_HIDDEN;
    this->stateStartTime = GetTickCount64();
    this->hasFired = false;
    this->renderLayer = LAYER_BEHIND_PIPE;
}

void CPlant::Update(DWORD dt,vector<LPGAMEOBJECT>* coObject) {
    if(!UpdateActiveState()) return;
    ULONGLONG now = GetTickCount64();
    
    float marioX = x - 100.0f;
    float marioY = y;

    CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    if(scene!=NULL&&scene->GetPlayer()!=NULL) {
        scene->GetPlayer()->GetPosition(marioX,marioY);
    } 
    switch(state) {
        case PLANT_STATE_HIDDEN:
            if(now-stateStartTime>=PLANT_WAIT_IN_TIME
                &&fabs(marioX-x)>=PLANT_SAFE_DIST) {
                    state = PLANT_STATE_RISING;
                    vy = -PLANT_SPEED;                    stateStartTime = now;

            }
            break;
        case PLANT_STATE_RISING:
            y += vy*dt;
            if(y<=minY) {
                y = minY;
                vy = 0;
                state = PLANT_STATE_OUT;
                stateStartTime = now;
                hasFired = false;
            }
            break;
        case PLANT_STATE_OUT:
            if(plantType!=PLANT_TYPE_PIRANHA_GREEN&&!hasFired&&(now-stateStartTime)>=PLANT_SHOOT_DELAY) {
                ShootFireBall();
                hasFired = true;
            }
            if(now-stateStartTime>=PLANT_WAIT_OUT_TIME) {
                state = PLANT_STATE_DESCENDING;
                vy = PLANT_SPEED;
            }
            break;
        case PLANT_STATE_DESCENDING:
            y += vy*dt;
            if(y>=maxY) {
                y = maxY;
                vy = 0;
                state = PLANT_STATE_HIDDEN;
                stateStartTime = now;
            }
            break;
    }
}

void CPlant::ShootFireBall() {
    CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    if(scene==NULL||scene->GetPlayer()==NULL) return;

    float marioX,marioY;
    scene->GetPlayer()->GetPosition(marioX,marioY);

    float fireX = x;
    float fireY = y - PLANT_BBOX_HEIGHT/4.0f;

    float dx = marioX - fireX;
    float dy = marioY - fireY;
    float len = sqrtf(dx*dx+dy*dy);
    if(len<1.0f) len=1.0f;

    float fvx = (dx/len)*FIREBALL_SPEED;
    float fvy = (dy/len)*FIREBALL_SPEED;
    
    scene->AddObject(new CFireBall(fireX,fireY,fvx,fvy));
}

void CPlant::Render() {
    if(!isActive||state==PLANT_STATE_HIDDEN) return;
    int aniId = ID_ANI_PIRANHA_GREEN;
    bool flipX = false;

    CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    float marioX = x - 100.0f;
    float marioY = y;
    if(scene!=NULL&&scene->GetPlayer()!=NULL) {
        scene->GetPlayer()->GetPosition(marioX,marioY);
    }

    if(plantType==PLANT_TYPE_VENUS_RED) {
        flipX = (marioX>x);
        aniId = (marioY<y) ? ID_ANI_VENUS_RED_UP : ID_ANI_VENUS_RED_DOWN;
    }
    else if(plantType==PLANT_TYPE_VENUS_GREEN) {
        flipX = marioX>x;
        aniId = ID_ANI_VENUS_GREEN;
    }
    else {
        aniId = ID_ANI_PIRANHA_GREEN;
    }

    LPANIMATION ani = CAnimations::GetInstance()->Get(aniId);
    if(ani!=NULL) ani->Render(x,y,flipX);
}

void CPlant::GetBoundingBox(float& l,float& t,float& r,float& b) {
    if(!IsAlive()) {
        l=t=r=b=0;
        return;
    }
    
    t = y - PLANT_BBOX_HEIGHT/2.0f;
    l= x-PLANT_BBOX_WIDTH/2.0f;
    r = l +PLANT_BBOX_WIDTH;
    b = t+PLANT_BBOX_HEIGHT;

}

void CPlant::OnTailHit(float attackerX) {
    if(IsAlive()) Delete();
}
void CPlant::OnShellHit(float shellX) {
    if(IsAlive()) Delete();
}

void CPlant::ResetForRespawn() {
    x = spawnX;
    y = maxY = spawnY;
    minY = spawnY - (PLANT_BBOX_HEIGHT + 2);
    vx = vy = 0.0f;
    state = PLANT_STATE_HIDDEN;
    stateStartTime = GetTickCount64();
    hasFired = false;
}