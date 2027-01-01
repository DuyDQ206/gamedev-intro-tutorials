#include "GoldBrick.h"
#include "BrickDebris.h"
#include "Game.h"
#include "PlayScene.h"
#include "PSwitch.h"

CGoldBrick::CGoldBrick(float x,float y,int contentType) : CGameObject(x,y) {
    this->contentType = contentType;
    this->startY = y;
    this->state = GOLDBRICK_STATE_IDLE;
    this->renderLayer = LAYER_BLOCK; 
}

void CGoldBrick::Hit(bool canBreak) {
    if(state!=GOLDBRICK_STATE_IDLE) return;
    if(contentType==GOLDBRICK_CONTENT_PSWITCH) {
        state = GOLDBRICK_STATE_EMPTY;
        CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
        if(scene!=NULL) scene->AddObject(new CPSwitch(x,startY-GOLDBRICK_BBOX_HEIGHT));
        return;
    }
    if(canBreak) Break();
    else {
        state = GOLDBRICK_STATE_BOUNCE;
        vy = -GOLDBRICK_BOUNCE_SPEED;
    }
}

void CGoldBrick::Break() {
    if(state==GOLDBRICK_STATE_COIN||IsDeleted()) return;
    if(contentType==GOLDBRICK_CONTENT_PSWITCH) { Hit(false); return; }
    CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    if(scene!=NULL) {
        // generate 4 piece of brick exploding, 2 fly higher(-0.28) and 2 fly lower(-0.18)
        scene->AddObject(new CBrickDebris(x-4.0f,y-4.0f,-0.07f,-0.028f));
        scene->AddObject(new CBrickDebris(x+4.0f,y-4.0f,0.07f,-0.028f));
        scene->AddObject(new CBrickDebris(x-4.0f,y+4.0f,-0.05f,-0.018f));
        scene->AddObject(new CBrickDebris(x+4.0f,y+4.0f,0.05f,-0.018f));
    }
    Delete();
}

void CGoldBrick::TransformToCoin() {
    if(state==GOLDBRICK_STATE_IDLE) {
        state = GOLDBRICK_STATE_COIN;
        renderLayer = LAYER_ITEM;
    }
}

void CGoldBrick::RevertFromCoin() {
    if(state==GOLDBRICK_STATE_COIN) {
        state = GOLDBRICK_STATE_IDLE;
        renderLayer = LAYER_BLOCK;
    }
}

void CGoldBrick::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(state==GOLDBRICK_STATE_BOUNCE) {
        vy += GOLDBRICK_BOUNCE_GRAVITY*dt;
        y += vy*dt;
        if(y>=startY) {
            y = startY;
            vy = 0;
            state = GOLDBRICK_STATE_IDLE;
        }
    }
}

void CGoldBrick::Render() {
    if(state==GOLDBRICK_STATE_EMPTY) {
        LPSPRITE s = CSprites::GetInstance()->Get(ID_SPRITE_GOLDBRICK_EMPTY);
        if(s!=NULL) s->Draw(x,y);
        return;
    }
    int aniId = state==GOLDBRICK_STATE_COIN ? ID_ANI_COIN : ID_ANI_GOLDBRICK;
    LPANIMATION ani = CAnimations::GetInstance()->Get(aniId);
    if(ani!=NULL) ani->Render(x,y);
    //RenderBoundingBox();
}

void CGoldBrick::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-GOLDBRICK_BBOX_WIDTH/2.0f;
    t = y-GOLDBRICK_BBOX_HEIGHT/2.0f;
    r = l+GOLDBRICK_BBOX_WIDTH;
    b = t+GOLDBRICK_BBOX_HEIGHT;
}