#include "ParaGoomba.h"
#include "PlayScene.h"

CParaGoomba::CParaGoomba(float x, float y) :CGoomba(x, y)
{
	hasWings = true;
	ay = PARAGOOMBA_GRAVITY;
	isOnPlatform = false;
	walk_time = 0;
	hop_count = 0;
}

void CParaGoomba::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (hasWings && isOnPlatform && IsAlive()) UpdateJump(dt);

	CGoomba::Update(dt, coObjects);
}

void CParaGoomba::UpdateJump(DWORD dt)
{
	walk_time += dt;
	if (walk_time < PARAGOOMBA_WALK_TIME) return;

	if (hop_count == 0) FaceMario();

	if (hop_count < PARAGOOMBA_HOPS)
	{
		vy = -PARAGOOMBA_HOP_SPEED_Y;
		hop_count++;
	}
	else
	{
		vy = -PARAGOOMBA_HIGH_JUMP_SPEED_Y;
		hop_count = 0;
		walk_time = 0;
	}
	isOnPlatform = false;
}

void CParaGoomba::FaceMario()
{
	LPGAMEOBJECT mario = ((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer();
	if (mario == NULL) return;

	float mx, my;
	mario->GetPosition(mx, my);
	vx = mx >= x ? GOOMBA_WALKING_SPEED : -GOOMBA_WALKING_SPEED;
}

void CParaGoomba::OnNoCollision(DWORD dt)
{
	CGoomba::OnNoCollision(dt);
	isOnPlatform = false;
}

void CParaGoomba::OnCollisionWith(LPCOLLISIONEVENT e)
{
	CGoomba::OnCollisionWith(e);
	if (e->ny < 0 && e->obj->IsBlocking()) isOnPlatform = true;
}

void CParaGoomba::Stomp()
{
	if (!hasWings)
	{
		CGoomba::Stomp();
		return;
	}

	if (!IsAlive()) return;
	hasWings = false;
	ay = GOOMBA_GRAVITY;
	vy = 0;
}

void CParaGoomba::Render()
{
	if (!hasWings)
	{
		CGoomba::Render();
		return;
	}

	CAnimations* animations = CAnimations::GetInstance();

	if (state == GOOMBA_STATE_KNOCKED)
		animations->Get(ID_ANI_PARAGOOMBA_KNOCKED)->Render(x, y + PARAGOOMBA_SPRITE_OFFSET_Y, D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f), true);
	else
		animations->Get(isOnPlatform ? ID_ANI_PARAGOOMBA_WALKING : ID_ANI_PARAGOOMBA_JUMPING)->Render(x, y - PARAGOOMBA_SPRITE_OFFSET_Y);

	//RenderBoundingBox();
}
