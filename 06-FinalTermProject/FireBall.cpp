#include "FireBall.h"
#include "Animations.h"
#include "Game.h"

CFireBall::CFireBall(float x,float y,float vx,float vy) : CGameObject(x,y) {
    this->vx = vx;
    this->vy = vy;
    this->renderLayer = LAYER_EFFECT;
}

void CFireBall::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    x += vx*dt;
    y += vy*dt;
    CGame* game = CGame::GetInstance();
    float cx,cy;
    game->GetCamPos(cx,cy);
    float margin = 64.0f;
    if(x < cx - margin
    ||(x > (cx + game->GetBackBufferWidth() + margin))
    ||y < cy-margin 
    ||(y > (cy + game->GetBackBufferHeight() + margin))) {
        Delete();
    }
}

void CFireBall::Render() {
    LPANIMATION ani = CAnimations::GetInstance()->Get(ID_ANI_FIREBALL);
    if(ani!=NULL) ani->Render(x,y);
}

void CFireBall::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x - FIREBALL_BBOX_SIZE/2.0f;
    t = y - FIREBALL_BBOX_SIZE/2.0f;
    r = l + FIREBALL_BBOX_SIZE;
    b = t + FIREBALL_BBOX_SIZE;
}