#include "BrickDebris.h"

CBrickDebris::CBrickDebris(float x,float y,float vx,float vy) : CGameObject(x,y) {
    this->vx=vx;
    this->vy=vy;
    this->spawnTime = GetTickCount64();
    this->renderLayer = LAYER_EFFECT;
}

void CBrickDebris::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    vy += DEBRIS_GRAVITY*dt;
    x += vx*dt;
    y += vy*dt;
    if(GetTickCount64()-spawnTime>=DEBRIS_LIFETIME) {
        Delete();
    }
}

void CBrickDebris::Render() {
    LPSPRITE s = CSprites::GetInstance()->Get(ID_SPRITE_BRICK_DEBRIS);
    if(s!=NULL) s->Draw(x,y);
}

void CBrickDebris::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l=t=r=b=0;
}