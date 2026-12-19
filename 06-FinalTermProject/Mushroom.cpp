#include "Mushroom.h"

CMushroom::CMushroom(float x,float y,int type,int dir) : CGameObject(x,y) {
    this->mushRoomType=type;
    this->startY=y;
    this->nx=(dir>=0) ? 1 : -1; // initial sliding direction
    this->state=MUSHROOM_STATE_EMERGE;
    this->vx=0;
    this->vy=-MUSHROOM_EMERGE_SPEED;
    this->renderLayer=LAYER_BLOCK-5;
}

void CMushroom::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(state==MUSHROOM_STATE_EMERGE) {
        y +=vy*dt;
        // start horizontal sliding
        if(y<=startY-MUSHROOM_BBOX_HEIGHT) {
            y = startY-MUSHROOM_BBOX_HEIGHT;
            state = MUSHROOM_STATE_SLIDE;
            vy =0;
            vx = nx*MUSHROOM_SLIDE_SPEED;
            renderLayer = LAYER_ITEM;
        }
        return;
    }
    vy += MUSHROOM_GRAVITY*dt;
    CCollision::GetInstance()->Process(this,dt,coObjects);
}

void CMushroom::OnNoCollision(DWORD dt) {
    x += vx*dt;
    y += vy*dt;
}

void CMushroom::OnCollisionWith(LPCOLLISIONEVENT e) {
    // if it hits something(surface,ceiling,...) vertically
    if(e->ny!=0&&e->obj->IsBlocking()) {
        vy = 0;
    }
    // if it hits something(pipe,wall,brick,...) horizontally -> reverse direction
    else if(e->nx!=0&&e->obj->IsBlocking()) {
        nx = -nx;
        vx = nx*MUSHROOM_SLIDE_SPEED;
    }
}

void CMushroom::Render() {
    int spriteId = (mushRoomType==MUSHROOM_TYPE_RED) ? ID_SPRITE_MUSHROOM_RED : ID_SPRITE_MUSHROOM_GREEN;
    LPSPRITE s = CSprites::GetInstance()->Get(spriteId);
    if(s!=NULL) s->Draw(x,y);
    //RenderBoundingBox();
}

void CMushroom::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-MUSHROOM_BBOX_WIDTH/2;
    t = y-MUSHROOM_BBOX_HEIGHT/2;
    r = l+MUSHROOM_BBOX_WIDTH;
    b = t+MUSHROOM_BBOX_HEIGHT;
}