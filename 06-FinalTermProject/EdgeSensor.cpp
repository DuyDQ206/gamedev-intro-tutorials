#include "EdgeSensor.h"
#include "Textures.h"
#include "Game.h"

CEdgeSensor::CEdgeSensor(float x,float y,float width,float height) : CGameObject(x,y) {
    this->width=width;
    this->height=height;
    this->hitWall=false;
}

void CEdgeSensor::Respawn(float newX,float newY,float newVx) {
    this->x=newX;
    this->y=newY;
    this->vx=newVx;
    this->vy=0.0f;
    this->hitWall=false;
}

void CEdgeSensor::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    hitWall=false;
    vy += SENSOR_GRAVITY*dt;
    CCollision::GetInstance()->Process(this,dt,coObjects);
}

void CEdgeSensor::OnNoCollision(DWORD dt) {
    x += vx*dt;
    y += vy*dt;
}

void CEdgeSensor::OnCollisionWith(LPCOLLISIONEVENT e) {
    if(!e->obj->IsBlocking()) return;
    if(e->ny!=0) {
        vy = 0.0f;
    }
    else if(e->nx!=0) {
        hitWall = true;
    }
}

bool CEdgeSensor::ShouldTurnAround(float enemyY) const {
    return hitWall||(y>enemyY+SENSOR_DROP_THRESHOLD);
}

void CEdgeSensor::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-width/2.0f;
    t = y-height/2.0f;
    r = l+width;
    b = t+height;
}

void CEdgeSensor::RenderBoundingBox() {
    LPTEXTURE bbox = CTextures::GetInstance()->Get(ID_TEX_BBOX);
    float l,t,r,b;
    GetBoundingBox(l,t,r,b);
    float cx,cy;
    CGame::GetInstance()->GetCamPos(cx,cy);
    CGame::GetInstance()->Draw(x-cx,y-cy,bbox,nullptr,BBOX_ALPHA,(int)width-1,(int)height-1);
}