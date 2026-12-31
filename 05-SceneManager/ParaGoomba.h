#pragma once
#include "Goomba.h"

#define PARAGOOMBA_WALK_TIME 800			// walk before each series of jumps
#define PARAGOOMBA_HOPS 3				// small jumps before the high one
#define PARAGOOMBA_GRAVITY 0.0012f			// lighter than a normal Goomba, to jump slowly
#define PARAGOOMBA_HOP_SPEED_Y 0.18f
#define PARAGOOMBA_HIGH_JUMP_SPEED_Y 0.34f

#define PARAGOOMBA_SPRITE_OFFSET_Y 4		// wings make the sprite taller than the body

#define ID_ANI_PARAGOOMBA_WALKING 5002
#define ID_ANI_PARAGOOMBA_JUMPING 5003
#define ID_ANI_PARAGOOMBA_KNOCKED 5005

// Goomba with wings: walks, hops 3 times then jumps high. Becomes a normal Goomba when stomped
class CParaGoomba : public CGoomba
{
	bool hasWings;
	bool isOnPlatform;
	int walk_time;
	int hop_count;

	void UpdateJump(DWORD dt);
	void FaceMario();

	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();
	virtual void OnNoCollision(DWORD dt);
	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public:
	CParaGoomba(float x, float y);
	virtual void Stomp();
};
