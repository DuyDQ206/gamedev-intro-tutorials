#include "RaccoonTail.h"
#include <cmath>

CRaccoonTail::CRaccoonTail(float x,float y) : CGameObject(x,y) {
    this->startX = x;
    this->swayTime = 0.0f;
    this->state = RACCOON_TAIL_STATE_RISE;
    this->vx = 0;
    this->vy= -RACCOON_TAIL_RISE_SPEED;
    this->renderLayer = LAYER_ITEM;
}

void CRaccoonTail::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(state==RACCOON_TAIL_STATE_RISE) {
        // decreasing flying speed, when vy>=0 -> reached peak -> fluctuate
        vy += RACCOON_TAIL_RISE_GRAVITY*dt;
        y += vy*dt;
        if(vy>=0.0f) {
            state = RACCOON_TAIL_STATE_FALL;
            vy = RACCOON_TAIL_FALL_SPEED;
            swayTime = 0.0f;
        }
        return;
    }
    
    // Falling state: slow falling(vertically) and fluctuate(horizontally)
    swayTime +=(float)dt;
    y += vy*dt;

    // sin formula: x = center+bien_do*sin(freq*time)
    float prevX = x;
    x = startX + RACCOON_TAIL_SWAY_AMPLITUDE*sinf(RACCOON_TAIL_SWAY_FREQUENCY*swayTime);
    // direction update:
    nx = (x>=prevX) ? 1 : -1;
}

void CRaccoonTail::Render() {
    LPSPRITE s = CSprites::GetInstance()->Get(ID_SPRITE_RACCOON_TAIL);
    if(s!=NULL) s->Draw(x,y);
    //RenderBoundingBox();
}

void CRaccoonTail::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-RACCOON_TAIL_BBOX_WIDTH/2;
    t = y-RACCOON_TAIL_BBOX_HEIGHT/2;
    r = l+RACCOON_TAIL_BBOX_WIDTH;
    b = t+RACCOON_TAIL_BBOX_HEIGHT;
}