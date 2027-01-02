#pragma once
#include "Enemy.h"

#define KOOPA_GRAVITY 0.0009f
#define KOOPA_WALKING_SPEED 0.045f
#define KOOPA_SHELL_SPEED 0.22f
#define KOOPA_PARAKOOPA_JUMP_SPEED 0.28f
#define KOOPA_KNOCKED_SPEED_X 0.06f
#define KOOPA_KNOCKED_SPEED_Y 0.25f
#define KOOPA_PARAKOOPA_TRIGGER_DIST 200.0f

#define KOOPA_BBOX_WIDTH 16
#define KOOPA_BBOX_HEIGHT 26
#define KOOPA_BBOX_HEIGHT_SHELL 16

#define KOOPA_SHELL_TIMEOUT 6000
#define KOOPA_SHELL_WARN_TIME 3500

#define KOOPA_STATE_WALKING 100
#define KOOPA_STATE_PARAKOOPA 101
#define KOOPA_STATE_SHELL_IDLE 200
#define KOOPA_STATE_SHELL_MOVING 300
#define KOOPA_STATE_KNOCKED 400
#define KOOPA_STATE_SHELL_HELD 250

#define ID_ANI_KOOPA_WALK 6000
#define ID_ANI_KOOPA_PARAKOOPA 6001
#define ID_ANI_KOOPA_SHELL_IDLE 6002
#define ID_ANI_KOOPA_SHELL_SPIN 6003

#define ID_ANI_KOOPA_RED_WALK 6010
#define ID_ANI_KOOPA_RED_SHELL_IDLE 6012
#define ID_ANI_KOOPA_RED_SHELL_SPIN 6013

#define KOOPA_SHELL_DESPAWN_MARGIN 64.0f

class CKoopa : public CEnemy {
protected:
    float ay;
    bool hasWings;
    bool initialHasWings;
    bool isOnPlatform;
    ULONGLONG shellStartTime;
    bool isRed;

    void OnActivated() override;
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void Render() override;
    int IsCollidable() override {return (isActive&&state!=KOOPA_STATE_KNOCKED&&state!=KOOPA_STATE_SHELL_HELD) ? 1:0;}
    void OnNoCollision(DWORD dt) override;
    void OnCollisionWith(LPCOLLISIONEVENT e) override;
public:
    CKoopa(float x,float y,bool hasWings=false,bool isRed=false);
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    void SetState(int state) override;
    bool IsAlive() const override {return isActive&&state!=KOOPA_STATE_KNOCKED;}
    void OnStomped() override;
    void OnTailHit(float attackerX) override;
    void OnShellHit(float shellX) override;
    void Kick(float kickerX);
    void Hold();
    void KickDirection(int dir);
    void ResetForRespawn() override;
    bool CanDespawnOutOfView() const override {return state!=KOOPA_STATE_SHELL_HELD;}
    bool CanRespawn() const override {return true;}
};