#include "QuestionBlock.h"
#include "Game.h"
#include "PlayScene.h"
#include "Coin.h"
#include "Mushroom.h"
#include "RaccoonTail.h"
#include "Mario.h"

CQuestionBlock::CQuestionBlock(float x,float y,int itemType) :
CGameObject(x,y) {
    this->startY=y;
    this->itemType=itemType;
    this->spawnItemType=itemType;
    this->state=QBLOCK_STATE_IDLE;
    this->renderLayer=LAYER_BLOCK;
}

void CQuestionBlock::Trigger() {
    if(state!=QBLOCK_STATE_IDLE) return;
    state = QBLOCK_STATE_BOUNCE;
    vy = -QBLOCK_BOUNCE_SPEED;

    // safe casting from CScene* to CPlayScene*
    // if current scence is PlayScene then return valid pointer else return NULL;
    CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    if(scene==NULL) return;
    if(itemType==QBLOCK_ITEM_MUSHROOM||itemType==QBLOCK_ITEM_RACCOON_TAIL) {
        CMario* mario = dynamic_cast<CMario*>(scene->GetPlayer());
        if(mario!=NULL) {
            int marioLevel = mario->GetLevel();
            if(marioLevel==MARIO_LEVEL_SMALL) spawnItemType = QBLOCK_ITEM_MUSHROOM;
            else if(marioLevel==MARIO_LEVEL_BIG) spawnItemType = QBLOCK_ITEM_RACCOON_TAIL;
            else spawnItemType = QBLOCK_ITEM_1UP;
        }
    }
    if(spawnItemType==QBLOCK_ITEM_COIN) {
        scene->AddObject(new CCoin(x,startY-QBLOCK_BBOX_HEIGHT,true));
    }
    else if(spawnItemType==QBLOCK_ITEM_RACCOON_TAIL) {
        scene->AddObject(new CRaccoonTail(x,startY-QBLOCK_BBOX_HEIGHT));
    }
}

void CQuestionBlock::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(state==QBLOCK_STATE_BOUNCE) {
        vy +=QBLOCK_BOUNCE_GRAVITY*dt;
        y +=vy*dt;

        if(y>=startY) {
            y =startY;
            vy=0;
            state = QBLOCK_STATE_EMPTY;

            if(spawnItemType==QBLOCK_ITEM_MUSHROOM||spawnItemType==QBLOCK_ITEM_1UP) {
                CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
                if(scene==NULL) return;
                int dir = -1;
                if(scene->GetPlayer()!=NULL) {
                    float marioX,marioY;
                    scene->GetPlayer()->GetPosition(marioX,marioY);
                    dir = (marioX<x) ? 1 : -1;
                }
                int mushroomType = (spawnItemType==QBLOCK_ITEM_1UP) ? MUSHROOM_TYPE_GREEN : MUSHROOM_TYPE_RED;
                scene->AddObject(new CMushroom(x,startY,mushroomType,dir));
            }
        }
    }
}

void CQuestionBlock::Render() {
    if(state==QBLOCK_STATE_IDLE) {
        LPANIMATION ani = CAnimations::GetInstance()->Get(ID_ANI_QBLOCK_IDLE);
        if(ani!=NULL) ani->Render(x,y);
    }
    else {
        LPSPRITE s = CSprites::GetInstance()->Get(ID_SPRITE_QBLOCK_EMPTY);
        if(s!=NULL) s->Draw(x,y);
    }

    //RenderBoundingBox();
}

void CQuestionBlock::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-QBLOCK_BBOX_WIDTH/2;
    t = y-QBLOCK_BBOX_HEIGHT/2;
    r = l+QBLOCK_BBOX_WIDTH;
    b = t+QBLOCK_BBOX_HEIGHT;
}