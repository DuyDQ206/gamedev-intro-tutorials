#include "Goomba.h"
#include "EdgeSensor.h"
CGoomba::CGoomba(float x, float y): CEnemy(x, y)
{
	this->ax = 0;
	this->ay = GOOMBA_GRAVITY;
	die_start = -1;
	SetState(GOOMBA_STATE_WALKING);
	this->vx=0;
	this->turnAtEdge = false;
}

void CGoomba::OnActivated() {
	if(state==GOOMBA_STATE_WALKING) {
		vx = -GOOMBA_WALKING_SPEED;
	}
}

void CGoomba::GetBoundingBox(float &left, float &top, float &right, float &bottom)
{
	if (state == GOOMBA_STATE_DIE)
	{
		left = x - GOOMBA_BBOX_WIDTH/2;
		top = y - GOOMBA_BBOX_HEIGHT_DIE/2;
		right = left + GOOMBA_BBOX_WIDTH;
		bottom = top + GOOMBA_BBOX_HEIGHT_DIE;
	}
	else
	{ 
		left = x - GOOMBA_BBOX_WIDTH/2;
		top = y - GOOMBA_BBOX_HEIGHT/2;
		right = left + GOOMBA_BBOX_WIDTH;
		bottom = top + GOOMBA_BBOX_HEIGHT;
	}
}

void CGoomba::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CGoomba::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (!e->obj->IsBlocking()) return; 
	if (dynamic_cast<CEnemy*>(e->obj)) return; 

	if (e->ny != 0 )
	{
		vy = 0;
	}
	else if (e->nx != 0)
	{
		vx = -vx;
	}
}

void CGoomba::Update(DWORD dt, vector<LPGAMEOBJECT> *coObjects)
{
	if(!UpdateActiveState()) return;
	if(state==GOOMBA_STATE_DIE&&(GetTickCount64()-die_start)>GOOMBA_DIE_TIMEOUT) {
		Delete();
		return;
	}
	vy += ay * dt;
	vx += ax * dt;

	CCollision::GetInstance()->Process(this,dt,coObjects);
	if(state==GOOMBA_STATE_WALKING) UpdateEdgeSensor(dt,coObjects,GOOMBA_BBOX_WIDTH,GOOMBA_BBOX_HEIGHT);
}


void CGoomba::Render()
{
	if(!isActive) return;
	int aniId = state==GOOMBA_STATE_DIE ? ID_ANI_GOOMBA_DIE : ID_ANI_GOOMBA_WALKING;
	LPANIMATION ani = CAnimations::GetInstance()->Get(aniId);
	if(ani!=NULL) ani->Render(x,y);
	// if(sensor!=NULL&&IsAlive()) sensor->RenderBoundingBox();
}

void CGoomba::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
		case GOOMBA_STATE_DIE:
			die_start = GetTickCount64();
			y += (GOOMBA_BBOX_HEIGHT - GOOMBA_BBOX_HEIGHT_DIE)/2;
			vx = 0;
			vy = 0;
			ay = 0; 
			break;
		case GOOMBA_STATE_WALKING: 
			vx = -GOOMBA_WALKING_SPEED;
			ay = GOOMBA_GRAVITY;
			break;
		case GOOMBA_STATE_KNOCKED:
			vy = -GOOMBA_KNOCKED_SPEED_Y;
			ay = GOOMBA_GRAVITY;
			break;
	}
}

void CGoomba::OnStomped() {
	if(IsAlive()) SetState(GOOMBA_STATE_DIE);
}

void CGoomba::OnTailHit(float attackerX) {
	if(!IsAlive()) return;
	SetState(GOOMBA_STATE_KNOCKED);
	vx=(x>=attackerX) ? GOOMBA_KNOCKED_SPEED_X : -GOOMBA_KNOCKED_SPEED_X;
}

void CGoomba::OnShellHit(float shellX) {
	OnTailHit(shellX);
}

void CGoomba::ResetForRespawn() {
	x = spawnX;
	y = spawnY;
	ax = 0;
	die_start = -1;
	SetState(GOOMBA_STATE_WALKING);
	vx = 0;
}