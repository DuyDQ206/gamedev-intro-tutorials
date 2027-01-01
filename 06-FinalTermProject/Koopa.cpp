#include "Koopa.h"
#include "Animations.h"
#include "QuestionBlock.h"
#include "GoldBrick.h"
#include "Game.h"
#include "PlayScene.h"
#include "Mario.h"
#include <cmath>

CKoopa::CKoopa(float x,float y,bool hasWings,bool isRed) : CEnemy(x,y) {
    this->hasWings = hasWings;
    this->ay = KOOPA_GRAVITY;
    this->isOnPlatform = false;
    this->shellStartTime = 0;
    this->turnAtEdge = isRed;
    SetState(hasWings ? KOOPA_STATE_PARAKOOPA : KOOPA_STATE_WALKING);
    this->vx=0;
    this->isRed=isRed;
    this->initialHasWings = hasWings;
}

void CKoopa::OnActivated() {
    if(state==KOOPA_STATE_WALKING||state==KOOPA_STATE_PARAKOOPA) {
        vx = -KOOPA_WALKING_SPEED;
    }
}

void CKoopa::GetBoundingBox(float& l,float& t,float& r,float& b) {
    bool isShell = (state==KOOPA_STATE_SHELL_IDLE
                    ||state==KOOPA_STATE_SHELL_MOVING
                    ||state==KOOPA_STATE_KNOCKED);
    float h = isShell ? KOOPA_BBOX_HEIGHT_SHELL : KOOPA_BBOX_HEIGHT;
    l = x-KOOPA_BBOX_WIDTH/2.0f;
    t = y-h/2.0f;
    r = l+KOOPA_BBOX_WIDTH;
    b = t+h;
}

void CKoopa::SetState(int state) {
    int prevState = this->state;
    CGameObject::SetState(state);
    bool wasShell = (prevState==KOOPA_STATE_SHELL_IDLE
                    ||prevState==KOOPA_STATE_SHELL_HELD
                    ||prevState==KOOPA_STATE_SHELL_MOVING
                    ||prevState==KOOPA_STATE_KNOCKED);
    bool isShell = (state==KOOPA_STATE_SHELL_IDLE
                    ||state==KOOPA_STATE_SHELL_HELD
                    ||state==KOOPA_STATE_SHELL_MOVING
                    ||state==KOOPA_STATE_KNOCKED);
    float dyOffset = (KOOPA_BBOX_HEIGHT-KOOPA_BBOX_HEIGHT_SHELL)/2.0f;
    if(!wasShell&&isShell) y += dyOffset;
    else if(wasShell&&!isShell) y -= dyOffset;

    switch(state) {
        case KOOPA_STATE_PARAKOOPA:
        case KOOPA_STATE_WALKING:
            ay = KOOPA_GRAVITY;
            renderLayer = LAYER_ENEMY;
            vx = (vx>0) ? KOOPA_WALKING_SPEED : -KOOPA_WALKING_SPEED;
            break;
        case KOOPA_STATE_SHELL_IDLE:
            vx = vy = 0;
            ay = KOOPA_GRAVITY;
            renderLayer = LAYER_ENEMY;
            shellStartTime = GetTickCount64();
            break;
        case KOOPA_STATE_SHELL_HELD:
            vx = vy = 0;
            ay = 0;
            renderLayer = LAYER_PLAYER + 1;
            break;
        case KOOPA_STATE_SHELL_MOVING:
            ay = KOOPA_GRAVITY;
            renderLayer = LAYER_ENEMY;
            break;
        case KOOPA_STATE_KNOCKED:
            vy = -KOOPA_KNOCKED_SPEED_Y;
            ay = KOOPA_GRAVITY;
            break;
    }
}

void CKoopa::OnNoCollision(DWORD dt) {
    x += vx*dt;
    y += vy*dt;
    isOnPlatform = false;
}

void CKoopa::OnCollisionWith(LPCOLLISIONEVENT e) {
    if(state==KOOPA_STATE_SHELL_MOVING) {
        if(CEnemy* enemy = dynamic_cast<CEnemy*>(e->obj)) {
            if(enemy!=this&&enemy->IsAlive()) {
                enemy->OnShellHit(this->x);
                return;
            }
        }
        if(e->nx!=0) {
            if(CQuestionBlock* qb = dynamic_cast<CQuestionBlock*>(e->obj)) {
                if(qb->GetState()==QBLOCK_STATE_IDLE) {
                    if(qb->GetItemType()==QBLOCK_ITEM_COIN) {
                        CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
                        if(scene!=NULL) {
                            CMario* mario = dynamic_cast<CMario*>(scene->GetPlayer());
                            if(mario!=NULL) mario->AddCoin();
                        }
                    }
                    qb->Trigger();
                }
            }
            else if(CGoldBrick* gb = dynamic_cast<CGoldBrick*>(e->obj)) {
                gb->Break();
            }
        }
    }
    if(!e->obj->IsBlocking()) return;
    if(dynamic_cast<CEnemy*>(e->obj)) return;
    if(e->ny!=0) {
        vy = 0;
        if(e->ny<0) isOnPlatform = true;
    }
    else if(e->nx!=0) {
        vx = -vx;
    }
}

void CKoopa::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
    if(!UpdateActiveState()) return;

    if(state==KOOPA_STATE_PARAKOOPA&&isOnPlatform) {
        CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
        if(scene!=NULL&&scene->GetPlayer()!=NULL) {
            float marioX,marioY;
            scene->GetPlayer()->GetPosition(marioX,marioY);
            if(fabsf(marioX-x)<=KOOPA_PARAKOOPA_TRIGGER_DIST) {
                vy = -KOOPA_PARAKOOPA_JUMP_SPEED;
                isOnPlatform = false;
            }
        }
    }
    if(state==KOOPA_STATE_SHELL_IDLE||state==KOOPA_STATE_SHELL_HELD) {
        if(GetTickCount64()-shellStartTime>=KOOPA_SHELL_TIMEOUT) {
            SetState(KOOPA_STATE_WALKING);
        }
        if(state==KOOPA_STATE_SHELL_HELD) return;
    }

    vy += ay*dt;
    CCollision::GetInstance()->Process(this,dt,coObjects);
    if(state==KOOPA_STATE_SHELL_MOVING) {
        float camX,camY;
        CGame* game = CGame::GetInstance();
        game->GetCamPos(camX,camY);
        float screenW = (float)game->GetBackBufferWidth();
        if(x<camX-KOOPA_SHELL_DESPAWN_MARGIN||x>camX+screenW+KOOPA_SHELL_DESPAWN_MARGIN) {
            Delete();
            return;
        } 
    }
    if(state==KOOPA_STATE_WALKING) UpdateEdgeSensor(dt,coObjects,KOOPA_BBOX_WIDTH,KOOPA_BBOX_HEIGHT);
}

void CKoopa::Render() {
    if(!isActive) return;
    int aniId = isRed ? ID_ANI_KOOPA_RED_WALK : ID_ANI_KOOPA_WALK;
    int aniShellIdle = isRed ? ID_ANI_KOOPA_RED_SHELL_IDLE : ID_ANI_KOOPA_SHELL_IDLE;
    int aniShellSpin = isRed ? ID_ANI_KOOPA_RED_SHELL_SPIN : ID_ANI_KOOPA_SHELL_SPIN;
    if(state==KOOPA_STATE_PARAKOOPA) aniId = ID_ANI_KOOPA_PARAKOOPA;
    else if(state==KOOPA_STATE_SHELL_IDLE||state==KOOPA_STATE_SHELL_HELD) {
        ULONGLONG elapsed = GetTickCount64() - shellStartTime;
        aniId = (elapsed>=KOOPA_SHELL_WARN_TIME) ? aniShellSpin : aniShellIdle;
    }
    else if(state==KOOPA_STATE_SHELL_MOVING||state==KOOPA_STATE_KNOCKED) aniId = aniShellSpin;
    
    bool flipX = (vx>0)&&(state==KOOPA_STATE_WALKING||state==KOOPA_STATE_PARAKOOPA);
    
    LPANIMATION ani = CAnimations::GetInstance()->Get(aniId);
    if(ani!=NULL) ani->Render(x,y,flipX);
}

void CKoopa::OnStomped() {
    if(!IsAlive()) return;

    if(state==KOOPA_STATE_PARAKOOPA) {
        hasWings = false;
        vy = 0;
        SetState(KOOPA_STATE_WALKING);
    }
    else if(state==KOOPA_STATE_WALKING||state==KOOPA_STATE_SHELL_MOVING) {
        hasWings = false;
        vy = 0;
        SetState(KOOPA_STATE_SHELL_IDLE);
    }
}

void CKoopa::Kick(float kickerX) {
    if(state!=KOOPA_STATE_SHELL_IDLE) return;
    vx = (x>=kickerX) ? KOOPA_SHELL_SPEED : -KOOPA_SHELL_SPEED;
    SetState(KOOPA_STATE_SHELL_MOVING);
}

void CKoopa::OnTailHit(float attackerX) {
    if(!IsAlive()) return;
    hasWings = false;
    vy = -0.22f;
    vx = (x>=attackerX) ? 0.04f : -0.04f;
    if(state!=KOOPA_STATE_SHELL_IDLE) SetState(KOOPA_STATE_SHELL_IDLE);
    else shellStartTime = GetTickCount64();
}

void CKoopa::OnShellHit(float shellX) {
    if(!IsAlive()) return;
    vx = (x>=shellX) ? KOOPA_KNOCKED_SPEED_X : -KOOPA_KNOCKED_SPEED_X;
    SetState(KOOPA_STATE_KNOCKED);
}

void CKoopa::Hold() {
    if(state!=KOOPA_STATE_SHELL_IDLE) return;
    SetState(KOOPA_STATE_SHELL_HELD);
}

void CKoopa::KickDirection(int dir) {
    if(state!=KOOPA_STATE_SHELL_IDLE&&state!=KOOPA_STATE_SHELL_HELD) return;
    vx = (dir>=0) ? KOOPA_SHELL_SPEED : -KOOPA_SHELL_SPEED;
    SetState(KOOPA_STATE_SHELL_MOVING);
}

void CKoopa::ResetForRespawn() {
    hasWings = initialHasWings;
    isOnPlatform = false;
    shellStartTime = 0;
    turnAtEdge = isRed;
    state = -1;
    SetState(hasWings ? KOOPA_STATE_PARAKOOPA : KOOPA_STATE_WALKING);
    x = spawnX;
    y = spawnY;
    vx = vy = 0;
}