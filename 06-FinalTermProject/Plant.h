#pragma once
#include "Enemy.h"

#define PLANT_BBOX_HEIGHT 24
#define PLANT_BBOX_WIDTH 16
#define PLANT_SPEED 0.04f
#define PLANT_WAIT_IN_TIME 1500
#define PLANT_WAIT_OUT_TIME 1800
#define PLANT_SHOOT_DELAY 900
#define PLANT_SAFE_DIST 24.0f

#define PLANT_TYPE_VENUS_RED 0
#define PLANT_TYPE_VENUS_GREEN 1
#define PLANT_TYPE_PIRANHA_GREEN 2

#define PLANT_STATE_HIDDEN 0
#define PLANT_STATE_RISING 1
#define PLANT_STATE_OUT 2
#define PLANT_STATE_DESCENDING 3

#define ID_ANI_VENUS_RED_DOWN 6500
#define ID_ANI_VENUS_RED_UP 6501
#define ID_ANI_VENUS_GREEN 6502
#define ID_ANI_PIRANHA_RED 6503
#define ID_ANI_PIRANHA_GREEN 6504


class CPlant : public CEnemy {
protected:
    int plantType;
    float minY,maxY; // y position when plant reach peak or hide in pipe
    ULONGLONG stateStartTime;
    bool hasFired;
    void ShootFireBall();
    void ResetForRespawn() override;
public:
    CPlant(float x,float y,int plantType=PLANT_TYPE_VENUS_RED);
    void Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects=NULL) override;
    void Render() override;
    void GetBoundingBox(float& l,float& t,float& r,float& b) override;
    int IsCollidable() override {return (isActive&&state!=PLANT_STATE_HIDDEN) ? 1:0;}
    bool IsAlive() const override {return isActive&&state!=PLANT_STATE_HIDDEN&&y<maxY-2.0f;}
    void OnTailHit(float attackerX) override;
    void OnShellHit(float shellX) override;
};