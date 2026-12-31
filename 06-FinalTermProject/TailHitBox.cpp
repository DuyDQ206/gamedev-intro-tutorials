#include "TailHitbox.h"
#include "Mario.h"
#include "QuestionBlock.h"
#include "Textures.h"
#include "Game.h"
#include "GoldBrick.h"
#include "Enemy.h"

CTailHitBox::CTailHitBox(CMario* owner) : CGameObject(0,0) {
    this->owner = owner;
    this->renderLayer = LAYER_EFFECT;
}

bool CTailHitBox::CheckAABBOverlap(
    float l1,float t1,float r1,float b1,
    float l2,float t2,float r2,float b2
) {
    return !(r1<l2||l1>r2||b1<t2||t1>b2);
}

void CTailHitBox::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(coObjects==NULL) return;
    float l,t,r,b;
    GetBoundingBox(l,t,r,b);

    for(size_t i=0;i<coObjects->size();i++) {
        LPGAMEOBJECT obj = coObjects->at(i);
        if(obj==NULL||obj->IsDeleted()) continue;
        float oL,oT,oR,oB;
        obj->GetBoundingBox(oL,oT,oR,oB);
        if(!CheckAABBOverlap(l,t,r,b,oL,oT,oR,oB)) continue;
        if(CQuestionBlock* qb=dynamic_cast<CQuestionBlock*>(obj)) {
            if(qb->GetState()==QBLOCK_STATE_IDLE) {
                if(qb->GetItemType()==QBLOCK_ITEM_COIN&&owner!=NULL) {
                    owner->AddCoin();
                }
                qb->Trigger();
            }
        }
        else if(CGoldBrick* gb = dynamic_cast<CGoldBrick*>(obj)) {
            gb->Hit(true);
        }
        else if(CEnemy* enemy = dynamic_cast<CEnemy*>(obj)) {
            if(enemy->IsAlive()) {
                float ownerX = x;
                if(owner!=NULL) {
                    float Oy;
                    owner->GetPosition(ownerX,Oy);
                }
                enemy->OnTailHit(ownerX);
            }
        }
    }
}

void CTailHitBox::Render() {
    // RenderBoundingBox();
}

void CTailHitBox::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-TAIL_HITBOX_WIDTH/2.0f;
    t = y-TAIL_HITBOX_HEIGHT/2.0f;
    r = l+TAIL_HITBOX_WIDTH;
    b = t+TAIL_HITBOX_HEIGHT;
}

void CTailHitBox::RenderBoundingBox() {
    LPTEXTURE bbox = CTextures::GetInstance()->Get(ID_TEX_BBOX);
    float l,t,r,b;
    GetBoundingBox(l,t,r,b);
    float w = r-l;
    float h = b-t;
    float cx,cy;
    CGame::GetInstance()->GetCamPos(cx,cy);
    CGame::GetInstance()->Draw(x-cx,y-cy,bbox,nullptr,BBOX_ALPHA,(int)w-1,(int)h-1);
}