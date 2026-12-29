#pragma once
#include "GameObject.h"

#define QBLOCK_BBOX_WIDTH 16
#define QBLOCK_BBOX_HEIGHT 16

#define ID_ANI_QBLOCK_IDLE 12000
#define ID_SPRITE_QBLOCK_EMPTY 70005

// question block state
#define QBLOCK_STATE_IDLE 0 // normal
#define QBLOCK_STATE_BOUNCE 1 // just got hit
#define QBLOCK_STATE_EMPTY 2 

// Item type
#define QBLOCK_ITEM_COIN 0
#define QBLOCK_ITEM_MUSHROOM 1
#define QBLOCK_ITEM_RACCOON_TAIL 2
#define QBLOCK_ITEM_1UP 3

// physical bouncing index
#define QBLOCK_BOUNCE_SPEED 0.18f
#define QBLOCK_BOUNCE_GRAVITY 0.0012f 

class CQuestionBlock : public CGameObject {
    protected:
        float startY;
        int itemType;
        int spawnItemType;
    public:
        CQuestionBlock(float x,float y,int itemType=QBLOCK_ITEM_COIN);
        void Render() override;
        void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
        void GetBoundingBox(float& l,float& t,float& r,float& b) override;
        void Trigger(); // when mario hit Question block
        int GetItemType() {return itemType;}
};