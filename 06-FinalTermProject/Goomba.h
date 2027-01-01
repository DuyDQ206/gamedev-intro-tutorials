#pragma once
#include "Enemy.h"

#define GOOMBA_GRAVITY 0.001f
#define GOOMBA_WALKING_SPEED 0.05f

#define GOOMBA_KNOCKED_SPEED_X 0.06f
#define GOOMBA_KNOCKED_SPEED_Y 0.25f

#define GOOMBA_BBOX_WIDTH 16
#define GOOMBA_BBOX_HEIGHT 14
#define GOOMBA_BBOX_HEIGHT_DIE 7

#define GOOMBA_DIE_TIMEOUT 500

#define GOOMBA_STATE_WALKING 100
#define GOOMBA_STATE_DIE 200
#define GOOMBA_STATE_KNOCKED 300

#define ID_ANI_GOOMBA_WALKING 5000
#define ID_ANI_GOOMBA_DIE 5001

class CGoomba : public CEnemy
{
protected:
	float ax;				
	float ay; 

	ULONGLONG die_start;
	
	void OnActivated() override;

	virtual void GetBoundingBox(float &left, float &top, float &right, float &bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT> *coObjects);
	virtual void Render();

	virtual int IsCollidable() { return (isActive&&state==GOOMBA_STATE_WALKING) ? 1:0; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public: 	
	CGoomba(float x, float y);
	virtual void SetState(int state);
	bool IsAlive() const override {return state==GOOMBA_STATE_WALKING&&isActive;}
	void OnStomped() override;
	void OnTailHit(float attackerX) override;
	void OnShellHit(float shellX) override;
	void ResetForRespawn() override;
};