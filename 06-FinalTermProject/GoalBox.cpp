#include "GoalBox.h"
#include "Sprites.h"
#include "Animations.h"
#include "Game.h"
#include "PlayScene.h"

CGoalBox::CGoalBox(float x,float y) : CGameObject(x,y) {
    this->cardY = y;
    this->isTriggered = false;
    triggerTime = 0;
    this->renderLayer = LAYER_ITEM;
}

void CGoalBox::Trigger() {
    if(isTriggered) return;
    isTriggered = true;
    triggerTime = GetTickCount64();
}

void CGoalBox::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(!isTriggered) return;
    cardY -= GOAL_CARD_FLY_SPEED*dt;
    if(GetTickCount64()-triggerTime>=GOAL_CLEAR_DELAY) {
        CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
        if(scene!=NULL) scene->ShowStageSummary(true);
    }
}

void CGoalBox::Render() {
    LPSPRITE frame = CSprites::GetInstance()->Get(ID_SPRITE_GOAL_FRAME);
    if(frame!=NULL) frame->Draw(x,y);

    if(!isTriggered) {
        LPANIMATION ani = CAnimations::GetInstance()->Get(ID_ANI_GOAL_CARD);
        if(ani!=NULL) ani->Render(x,cardY);
    }
    else {
        LPSPRITE card = CSprites::GetInstance()->Get(ID_SPRITE_GOAL_MUSHROOM);
        if(card!=NULL) card->Draw(x,cardY);
    }
}

void CGoalBox::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-GOAL_BOX_BBOX_WIDTH/2.0f;
    t = y-GOAL_BOX_BBOX_HEIGHT/2.0f;
    r = l+GOAL_BOX_BBOX_WIDTH;
    b = t+GOAL_BOX_BBOX_HEIGHT;
}