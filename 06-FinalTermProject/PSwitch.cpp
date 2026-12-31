#include "PSwitch.h"
#include "Sprites.h"
#include "Game.h"
#include "PlayScene.h"

void CPSwitch::Press() {
    if(state!=PSWITCH_STATE_IDLE) return;
    state = PSWITCH_STATE_PRESSED;
    pressStartTime = GetTickCount64();
    y += (PSWITCH_BBOX_HEIGHT-PSWITCH_BBOX_HEIGHT_PRESSED)/2.0f;

    CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    if(scene!=NULL) scene->SetGoldBrickCoinMode(true);
}

void CPSwitch::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {
    if(state==PSWITCH_STATE_PRESSED&&GetTickCount64()-pressStartTime>=PSWITCH_DURATION) {
        CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
        if(scene!=NULL) scene->SetGoldBrickCoinMode(false);
        Delete();
    }
}

void CPSwitch::Render() {
    int spriteId = state==PSWITCH_STATE_IDLE ? ID_SPRITE_SWITCH_IDLE : ID_SPRITE_SWITCH_PRESSED;
    LPSPRITE s = CSprites::GetInstance()->Get(spriteId);
    if(s!=NULL) s->Draw(x,y);
}

void CPSwitch::GetBoundingBox(float& l,float& t,float& r,float& b) {
    float h = (float)(state==PSWITCH_STATE_IDLE ? PSWITCH_BBOX_HEIGHT : PSWITCH_BBOX_HEIGHT_PRESSED);
    l = x-PSWITCH_BBOX_WIDTH/2.0f;
    t = y-h/2.0f;
    r = l+PSWITCH_BBOX_WIDTH;
    b = t+h;
}