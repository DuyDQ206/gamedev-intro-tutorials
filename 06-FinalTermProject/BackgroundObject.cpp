#include "BackgroundObject.h"

CBackgroundObject::CBackgroundObject(
    float x,float y,
    int spriteID, int aniID,
    int repeatX, int repeatY,
    float cellWidth, float cellHeight
) : CGameObject(x,y) {this->spriteID = spriteID;
    this->aniID = aniID;
    this->repeatX = repeatX > 0 ? repeatX : 1;
    this->repeatY = repeatY > 0 ? repeatY : 1;
    this->cellWidth = cellWidth;
    this->cellHeight = cellHeight;
    this->renderLayer = LAYER_BACKGROUND;
}

void CBackgroundObject::Render() {
    CSprites* sprites = CSprites::GetInstance();
    CAnimations* animations = CAnimations::GetInstance();
    
    for(int row=0;row<repeatY;row++) {
        for(int col=0;col<repeatX;col++) {
            float xx = x + col*cellWidth;
            float yy = y + row*cellHeight;

            if(aniID>=0) {
                LPANIMATION ani = animations->Get(aniID);
                if(ani!=NULL) ani->Render(xx,yy);
            }
            else if(spriteID >=0) {
                LPSPRITE sprite = sprites->Get(spriteID);
                if(sprite!=NULL) sprite->Draw(xx,yy);
            }
        }
    }
}

void CBackgroundObject::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {
}


void CBackgroundObject::GetBoundingBox(float& l, float& t, float& r, float& b) {
    l = t = r = b = 0;
}