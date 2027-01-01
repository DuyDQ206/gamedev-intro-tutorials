#include <algorithm>
#include "debug.h"

#include "Mario.h"
#include "Game.h"

#include "Goomba.h"
#include "Coin.h"
#include "Portal.h"
#include "QuestionBlock.h"
#include "Mushroom.h"
#include "RaccoonTail.h"
#include "Collision.h"
#include "TailHitBox.h"
#include "GoldBrick.h"
#include "Koopa.h"

#include "Plant.h"
#include "FireBall.h"
#include "Pipe.h"
#include "PlayScene.h"
#include "GoalBox.h"
#include "PSwitch.h"

void CMario::Update(DWORD dt, vector<LPGAMEOBJECT> *coObjects)
{
	if(isPipeWarping) {
		ULONGLONG now = GetTickCount64();
		y += pipeWarpDir*MARIO_PIPE_WARP_SPEED*dt;
		if(now-pipeWarpStart>=MARIO_PIPE_WARP_DURATION) {
			if(pipeWarpPhase==1&&targetWarpPipe!=NULL) {
				x = targetWarpPipe->GetDestX();
				y = targetWarpPipe->GetDestY();
				CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
				if(scene!=NULL) scene->SetUnderground(targetWarpPipe->IsDestUnderGround());
				pipeWarpPhase = 2;
				pipeWarpStart = now;
			}
			else {
				isPipeWarping = false;
				pipeWarpPhase = 0;
				targetWarpPipe = NULL;
				renderLayer = LAYER_PLAYER;
				vy = 0.0f;
			}
		}
		return;
	}
	vy += ay * dt;
	vx += ax * dt;

	if (abs(vx) > abs(maxVx)) vx = maxVx;
	UpdateRaccoon(dt);

	CCollision::GetInstance()->Process(this, dt, coObjects);
	if(isHoldingRun&&heldKoopa==NULL&&!isSitting&&state!=MARIO_STATE_DIE&&coObjects!=NULL) {
		for(size_t i=0;i<coObjects->size();i++) {
			CKoopa* k = dynamic_cast<CKoopa*>(coObjects->at(i));
			if(k==NULL||k->GetState()!=KOOPA_STATE_SHELL_IDLE) continue;
			float kx,ky;
			k->GetPosition(kx,ky);
			if(abs(kx-x)<=20.0f&&abs(ky-y)<=14.0f) {
				heldKoopa = k;
				k->Hold();
				break;
			}
		}
	}
	if(heldKoopa!=NULL) {
		float heldY = y + (level==MARIO_LEVEL_SMALL ? -3.0f : 3.0f);
		if(heldKoopa->IsDeleted()||heldKoopa->GetState()!=KOOPA_STATE_SHELL_HELD) {
			heldKoopa = NULL;
		}
		else if(!isHoldingRun||state==MARIO_STATE_DIE||isPipeWarping) {
			heldKoopa->SetPosition(x+nx*13.0f,heldY);
			heldKoopa->KickDirection(nx);
			lastKickedKoopa = heldKoopa;
			kickIgnoreEndTime = GetTickCount64() + 150;
			heldKoopa = NULL;
		}
		else {
			heldKoopa->SetPosition(x+nx*13.0f,heldY);
			if(coObjects!=NULL) {
				float kL,kT,kR,kB;
				heldKoopa->GetBoundingBox(kL,kT,kR,kB);
				for(size_t i=0;i<coObjects->size();i++) {
					CEnemy* enemy = dynamic_cast<CEnemy*>(coObjects->at(i));
					if(enemy==NULL||enemy==heldKoopa||!enemy->IsAlive()) continue;
					float eL,eT,eR,eB;
					enemy->GetBoundingBox(eL,eT,eR,eB);
					if(!(kR<eL||kL>eR||kB<eT||kT>eB)) enemy->OnShellHit(x);
				}
			}
		}
	}
	if(isTailWhipping) {
		ULONGLONG now = GetTickCount64();
		if(now>=tailWhipEndTime) {
			isTailWhipping = false;
		}
		else {
			if(tailHitBox==NULL) tailHitBox = new CTailHitBox(this);
			tailHitBox->SetPosition(x+nx*12.0f,y+4.0f);
			tailHitBox->Update(dt,coObjects);
		}
	}

	if(!isManualUntouchable&&GetTickCount64()-untouchable_start>MARIO_UNTOUCHABLE_TIME) {
		untouchable_start = 0;
		untouchable = 0;
	}
}

void CMario::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
	isOnPlatform = false;
}

void CMario::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (e->ny != 0 && e->obj->IsBlocking())
	{
		vy = 0;
		if (e->ny < 0)  {
			isOnPlatform = true;
			isFlying = false;
			tailWagEndTime = 0;
		}
	}
	else 
	if (e->nx != 0 && e->obj->IsBlocking())
	{
		vx = 0;
	}

	if (dynamic_cast<CGoomba*>(e->obj))
		OnCollisionWithGoomba(e);
	else if (dynamic_cast<CCoin*>(e->obj))
		OnCollisionWithCoin(e);
	else if (dynamic_cast<CPortal*>(e->obj))
		OnCollisionWithPortal(e);
	else if(dynamic_cast<CQuestionBlock*>(e->obj))
		OnCollisionWithQuestionBlock(e);
	else if(dynamic_cast<CMushroom*>(e->obj))
		OnCollisionWithMushroom(e);
	else if(dynamic_cast<CRaccoonTail*>(e->obj))
		OnCollisionWithRaccoonTail(e);
	else if(dynamic_cast<CGoldBrick*>(e->obj))
		OnCollisionWithGoldBrick(e);
	else if(dynamic_cast<CKoopa*>(e->obj))
		OnCollisionWithKoopa(e);
	else if(CPlant* plant = dynamic_cast<CPlant*>(e->obj)) {
		if(plant->IsAlive()) TakeDamage();
	}
	else if(dynamic_cast<CFireBall*>(e->obj)) {
		TakeDamage();
	}
	else if(CGoalBox* goalBox = dynamic_cast<CGoalBox*>(e->obj)) {
		goalBox->Trigger();
		vx = 0.0f;
		ax = 0.0f;
	}
	else if(CPSwitch* pSwitch = dynamic_cast<CPSwitch*>(e->obj)) {
		if(e->ny<0) pSwitch->Press();
	}
}

void CMario::OnCollisionWithGoomba(LPCOLLISIONEVENT e)
{
	CGoomba* goomba = dynamic_cast<CGoomba*>(e->obj);
	if(!goomba->IsAlive()) return;
	

	// jump on top >> kill Goomba and deflect a bit 
	if (e->ny < 0)
	{
		goomba->OnStomped();
		vy = -MARIO_JUMP_DEFLECT_SPEED;
	}
	else // hit by Goomba
	{
		if (untouchable == 0)
		{
			if(level==MARIO_LEVEL_RACCOON) {
				level = MARIO_LEVEL_BIG;
				isFlying = false;
				isTailWhipping = false;
				StartUntouchable();
			}
			else if(level==MARIO_LEVEL_BIG) {
				level = MARIO_LEVEL_SMALL;
				StartUntouchable();
			}
			else {
				DebugOut(L">>> MARIO DIED >>> \n ");
				SetState(MARIO_STATE_DIE);
			}
		}
	}
}

void CMario::TakeDamage() {
	if(untouchable!=0) return;
	if(heldKoopa!=NULL) {
		heldKoopa->SetState(KOOPA_STATE_SHELL_IDLE);
		heldKoopa = NULL;
	}
	if(level==MARIO_LEVEL_RACCOON) {
		level = MARIO_LEVEL_BIG;
		isFlying = false;
		isTailWhipping = false;
		StartUntouchable();
	}
	else if(level==MARIO_LEVEL_BIG) {
		level = MARIO_LEVEL_SMALL;
		StartUntouchable();
 	}
	else {
		DebugOut(L">>> MARIO DIED <<< \n");
		SetState(MARIO_STATE_DIE);
	}
}

void CMario::OnCollisionWithKoopa(LPCOLLISIONEVENT e) {
	CKoopa* koopa = dynamic_cast<CKoopa*>(e->obj);
	if(!koopa->IsAlive()) return;
	if(koopa==heldKoopa) return;

	if(koopa==lastKickedKoopa&&GetTickCount64()<kickIgnoreEndTime) return;
	if(koopa->GetState()==KOOPA_STATE_SHELL_IDLE) {
		if(isHoldingRun&&heldKoopa==NULL&&!isSitting) {
			heldKoopa = koopa;
			koopa->Hold();
			return;
		}
		koopa->Kick(x);
		if(e->ny<0) vy = -MARIO_JUMP_DEFLECT_SPEED;
		return;
	}
	if(e->ny<0) {
		koopa->OnStomped();
		vy = -MARIO_JUMP_DEFLECT_SPEED;
	}
	else TakeDamage();
}

void CMario::OnCollisionWithCoin(LPCOLLISIONEVENT e)
{
	e->obj->Delete();
	coin++;
}

void CMario::OnCollisionWithPortal(LPCOLLISIONEVENT e)
{
	CPortal* p = (CPortal*)e->obj;
	CGame::GetInstance()->InitiateSwitchScene(p->GetSceneId());
}

//
// Get animation ID for small Mario
//
int CMario::GetAniIdSmall()
{
	int aniId = -1;
	if (!isOnPlatform)
	{
		if (abs(ax) == MARIO_ACCEL_RUN_X)
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_SMALL_JUMP_RUN_RIGHT;
			else
				aniId = ID_ANI_MARIO_SMALL_JUMP_RUN_LEFT;
		}
		else
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_SMALL_JUMP_WALK_RIGHT;
			else
				aniId = ID_ANI_MARIO_SMALL_JUMP_WALK_LEFT;
		}
	}
	else
		if (isSitting)
		{
			if (nx > 0)
				aniId = ID_ANI_MARIO_SIT_RIGHT;
			else
				aniId = ID_ANI_MARIO_SIT_LEFT;
		}
		else
			if (vx == 0)
			{
				if (nx > 0) aniId = ID_ANI_MARIO_SMALL_IDLE_RIGHT;
				else aniId = ID_ANI_MARIO_SMALL_IDLE_LEFT;
			}
			else if (vx > 0)
			{
				if (ax < 0)
					aniId = ID_ANI_MARIO_SMALL_BRACE_RIGHT;
				else if (ax == MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_SMALL_RUNNING_RIGHT;
				else if (ax == MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_SMALL_WALKING_RIGHT;
			}
			else // vx < 0
			{
				if (ax > 0)
					aniId = ID_ANI_MARIO_SMALL_BRACE_LEFT;
				else if (ax == -MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_SMALL_RUNNING_LEFT;
				else if (ax == -MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_SMALL_WALKING_LEFT;
			}

	if (aniId == -1) aniId = ID_ANI_MARIO_SMALL_IDLE_RIGHT;

	return aniId;
}

void CMario::OnCollisionWithQuestionBlock(LPCOLLISIONEVENT e) {
	CQuestionBlock* qb = dynamic_cast<CQuestionBlock*>(e->obj);

	// in SweptAABB: e->ny>0 means phap tuyen huong xuong(mario jump from beneath and hit his head to block)
	if(e->ny>0) {
		if(qb->GetState()==QBLOCK_STATE_IDLE) {
			if(qb->GetItemType()==QBLOCK_ITEM_COIN) coin++;
			qb->Trigger();
		}
	}
}

void CMario::OnCollisionWithGoldBrick(LPCOLLISIONEVENT e) {
	CGoldBrick* gb = dynamic_cast<CGoldBrick*>(e->obj);
	if(gb->GetState()==GOLDBRICK_STATE_COIN) {
		gb->Delete();
		coin++;
		return;
	}
	// mario hit from beneath
	if(e->ny>0) {
		bool canBreak = (level!=MARIO_LEVEL_SMALL);
		gb->Hit(canBreak);
	}
}

void CMario::OnCollisionWithMushroom(LPCOLLISIONEVENT e) {
	CMushroom* mushroom = dynamic_cast<CMushroom*>(e->obj);
	mushroom->Delete();
	if(mushroom->GetMushroomType()==MUSHROOM_TYPE_RED) {
		if(level==MARIO_LEVEL_SMALL) SetLevel(MARIO_LEVEL_BIG);
	}
	else if(mushroom->GetMushroomType()==MUSHROOM_TYPE_GREEN) {
		AddLife(1);
	}
}

void CMario::OnCollisionWithRaccoonTail(LPCOLLISIONEVENT e) {
	e->obj->Delete();
	SetLevel(MARIO_LEVEL_RACCOON);
}

//
// Get animdation ID for big Mario
//
int CMario::GetAniIdBig()
{
	int aniId = -1;
	if (!isOnPlatform)
	{
		if (abs(ax) == MARIO_ACCEL_RUN_X)
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_JUMP_RUN_RIGHT;
			else
				aniId = ID_ANI_MARIO_JUMP_RUN_LEFT;
		}
		else
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_JUMP_WALK_RIGHT;
			else
				aniId = ID_ANI_MARIO_JUMP_WALK_LEFT;
		}
	}
	else
		if (isSitting)
		{
			if (nx > 0)
				aniId = ID_ANI_MARIO_SIT_RIGHT;
			else
				aniId = ID_ANI_MARIO_SIT_LEFT;
		}
		else
			if (vx == 0)
			{
				if (nx > 0) aniId = ID_ANI_MARIO_IDLE_RIGHT;
				else aniId = ID_ANI_MARIO_IDLE_LEFT;
			}
			else if (vx > 0)
			{
				if (ax < 0)
					aniId = ID_ANI_MARIO_BRACE_RIGHT;
				else if (ax == MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_RUNNING_RIGHT;
				else if (ax == MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_WALKING_RIGHT;
			}
			else // vx < 0
			{
				if (ax > 0)
					aniId = ID_ANI_MARIO_BRACE_LEFT;
				else if (ax == -MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_RUNNING_LEFT;
				else if (ax == -MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_WALKING_LEFT;
			}

	if (aniId == -1) aniId = ID_ANI_MARIO_IDLE_RIGHT;

	return aniId;
}

void CMario::UpdateRaccoon(DWORD dt) {
	if(level!=MARIO_LEVEL_RACCOON) {
		pMeter = 0.0f;
		isFlying = false;
		tailWagEndTime = 0;
		isTailWhipping = false;
		return;
	}
	
	ULONGLONG now = GetTickCount64();

	// charge P-Meter when mario stand on surface and run with max speed
	if(isOnPlatform&&abs(vx)>=MARIO_RUNNING_SPEED*0.95f) {
		pMeter += RACCOON_PMETER_CHARGE_RATE*dt;
		if(pMeter>=1.0f) {
			pMeter = 1.0f;
			pMeterFullEndTime = now+RACCOON_PMETER_HOLD_TIME;
		}
	}
	else if(!isFlying&&now>=pMeterFullEndTime) {
		// not enough speed(and not depart) -> decrease P-Meter
		pMeter -= RACCOON_PMETER_DECAY_RATE*dt;
		if(pMeter<0.0f) pMeter = 0.0f;
	}
	if(isFlying&&(now-flyStartTime>RACCOON_FLY_TIME)) {
		isFlying = false;
		pMeter = 0.0f;
		pMeterFullEndTime = 0;
	}
	if(isFlying&&isHoldingJump&&vy>0&&now>=tailWagEndTime) {
		vy = -RACCOON_FLY_SPEED;
		tailWagEndTime = now + RACCOON_WAG_DURATION;
	}
	bool isSlowFalling = !isOnPlatform&&((isHoldingJump&&vy>0)||now<tailWagEndTime);
	if(isSlowFalling&&vy>RACCOON_SLOW_FALL_SPEED) {
		vy = RACCOON_SLOW_FALL_SPEED;
	}
}

int CMario::GetAniIdRaccoon() {
	int aniId = -1;
	if (isTailWhipping) return (nx >= 0) ? ID_ANI_MARIO_RACCOON_WHIP_RIGHT : ID_ANI_MARIO_RACCOON_WHIP_LEFT;
	if(!isOnPlatform) {
		if(isFlying||GetTickCount64()<tailWagEndTime||(isHoldingJump&&vy>0)) {
			aniId = (nx>=0) ? ID_ANI_MARIO_RACCOON_FLY_RIGHT : ID_ANI_MARIO_RACCOON_FLY_LEFT;
		}
		else if(abs(ax)==MARIO_ACCEL_RUN_X) {
			aniId = (nx>=0) ? ID_ANI_MARIO_RACCOON_JUMP_RUN_RIGHT : ID_ANI_MARIO_RACCOON_JUMP_RUN_LEFT;
		}
		else {
			aniId = (nx>=0) ? ID_ANI_MARIO_RACCOON_JUMP_WALK_RIGHT : ID_ANI_MARIO_RACCOON_JUMP_WALK_LEFT;
		}
	}
	else if(isSitting) {
		aniId = (nx>0) ? ID_ANI_MARIO_RACCOON_SIT_RIGHT : ID_ANI_MARIO_RACCOON_SIT_LEFT;
	}
	else if(vx==0) {
		aniId = (nx>0) ? ID_ANI_MARIO_RACCOON_IDLE_RIGHT : ID_ANI_MARIO_RACCOON_IDLE_LEFT;
	}
	else if(vx>0) {
		if(ax<0) aniId = ID_ANI_MARIO_RACCOON_BRACE_RIGHT;
		else if(ax==MARIO_ACCEL_RUN_X) aniId = ID_ANI_MARIO_RACCOON_RUNNING_RIGHT;
		else if(ax==MARIO_ACCEL_WALK_X) aniId = ID_ANI_MARIO_RACCOON_WALKING_RIGHT;
	}
	else { // moving left
		if(ax>0) aniId = ID_ANI_MARIO_RACCOON_BRACE_LEFT;
		else if(ax==-MARIO_ACCEL_RUN_X) aniId = ID_ANI_MARIO_RACCOON_RUNNING_LEFT;
		else if(ax==-MARIO_ACCEL_WALK_X) aniId = ID_ANI_MARIO_RACCOON_WALKING_LEFT;
	}
	if(aniId==-1) aniId = ID_ANI_MARIO_RACCOON_IDLE_RIGHT;
	return aniId;
}

void CMario::Render()
{
	CAnimations* animations = CAnimations::GetInstance();
	int aniId = -1;

	if (state == MARIO_STATE_DIE)
		aniId = ID_ANI_MARIO_DIE;
	else if (level == MARIO_LEVEL_BIG)
		aniId = GetAniIdBig();
	else if(level==MARIO_LEVEL_RACCOON)
		aniId = GetAniIdRaccoon();
	else if (level == MARIO_LEVEL_SMALL)
		aniId = GetAniIdSmall();

	if(untouchable==1&&(GetTickCount64()/80)%2==0) return;

	animations->Get(aniId)->Render(x, y);
	if (isTailWhipping && tailHitBox != NULL) tailHitBox->Render();
	//RenderBoundingBox();
	DebugOutTitle(L"Coins: %d	|	Level: %d	|	P: %d%%		| Lives: %d"	, coin, level, (int)(pMeter*100),GetLives());
}

void CMario::SetState(int state)
{
	// DIE is the end state, cannot be changed! 
	if (this->state == MARIO_STATE_DIE) return; 

	switch (state)
	{
	case MARIO_STATE_TAIL_WHIP:
		if(level==MARIO_LEVEL_RACCOON&&!isSitting&&!isTailWhipping&&heldKoopa==NULL) {
			isTailWhipping = true;
			tailWhipEndTime = GetTickCount64() + RACCOON_WHIP_DURATION;
			int whipAniId = (nx>=0) ? ID_ANI_MARIO_RACCOON_WHIP_RIGHT : ID_ANI_MARIO_RACCOON_WHIP_LEFT;
			LPANIMATION whipAni = CAnimations::GetInstance()->Get(whipAniId);
			if(whipAni!=NULL) whipAni->Reset();
		}
		break;
	case MARIO_STATE_RUNNING_RIGHT:
		if (isSitting) break;
		maxVx = MARIO_RUNNING_SPEED;
		ax = MARIO_ACCEL_RUN_X;
		nx = 1;
		break;
	case MARIO_STATE_RUNNING_LEFT:
		if (isSitting) break;
		maxVx = -MARIO_RUNNING_SPEED;
		ax = -MARIO_ACCEL_RUN_X;
		nx = -1;
		break;
	case MARIO_STATE_WALKING_RIGHT:
		if (isSitting) break;
		maxVx = MARIO_WALKING_SPEED;
		ax = MARIO_ACCEL_WALK_X;
		nx = 1;
		break;
	case MARIO_STATE_WALKING_LEFT:
		if (isSitting) break;
		maxVx = -MARIO_WALKING_SPEED;
		ax = -MARIO_ACCEL_WALK_X;
		nx = -1;
		break;
	case MARIO_STATE_JUMP:
		if (isSitting) break;
		if (isOnPlatform)
		{
			if (abs(this->vx) >= MARIO_RUNNING_SPEED*0.95f)
				vy = -MARIO_JUMP_RUN_SPEED_Y;
			else
				vy = -MARIO_JUMP_SPEED_Y;

			if(level==MARIO_LEVEL_RACCOON&&pMeter>=1.0f) {
				isFlying = true;
				flyStartTime = GetTickCount64();
				tailWagEndTime = flyStartTime + RACCOON_WAG_DURATION;
			}
		}
		else if(level==MARIO_LEVEL_RACCOON) {
			if(isFlying) {
				vy = -RACCOON_FLY_SPEED;
				tailWagEndTime = GetTickCount64() + RACCOON_WAG_DURATION;
			}
			else if(vy>0) {
				vy = RACCOON_SLOW_FALL_SPEED;
				tailWagEndTime = GetTickCount64() + RACCOON_WAG_DURATION;
			}
		}
		break;

	case MARIO_STATE_RELEASE_JUMP:
		if (!isFlying&&vy < 0) vy += MARIO_JUMP_SPEED_Y / 2;
		break;

	case MARIO_STATE_SIT:
		if (isOnPlatform && level != MARIO_LEVEL_SMALL)
		{
			state = MARIO_STATE_IDLE;
			isSitting = true;
			vx = 0; vy = 0.0f;
			y +=MARIO_SIT_HEIGHT_ADJUST;
		}
		break;

	case MARIO_STATE_SIT_RELEASE:
		if (isSitting)
		{
			isSitting = false;
			state = MARIO_STATE_IDLE;
			y -= MARIO_SIT_HEIGHT_ADJUST;
		}
		break;

	case MARIO_STATE_IDLE:
		ax = 0.0f;
		if(isOnPlatform) vx = 0.0f;
		break;

	case MARIO_STATE_DIE:
		vy = -MARIO_JUMP_DEFLECT_SPEED;
		vx = 0;
		ax = 0;
		break;
	}

	CGameObject::SetState(state);
}

void CMario::GetBoundingBox(float &left, float &top, float &right, float &bottom)
{
	if (level==MARIO_LEVEL_BIG||level==MARIO_LEVEL_RACCOON)
	{
		if (isSitting)
		{
			left = x - MARIO_BIG_SITTING_BBOX_WIDTH / 2;
			top = y - MARIO_BIG_SITTING_BBOX_HEIGHT / 2;
			right = left + MARIO_BIG_SITTING_BBOX_WIDTH;
			bottom = top + MARIO_BIG_SITTING_BBOX_HEIGHT;
		}
		else 
		{
			left = x - MARIO_BIG_BBOX_WIDTH/2;
			top = y - MARIO_BIG_BBOX_HEIGHT/2;
			right = left + MARIO_BIG_BBOX_WIDTH;
			bottom = top + MARIO_BIG_BBOX_HEIGHT;
		}
	}
	else
	{
		left = x - MARIO_SMALL_BBOX_WIDTH/2;
		top = y - MARIO_SMALL_BBOX_HEIGHT/2;
		right = left + MARIO_SMALL_BBOX_WIDTH;
		bottom = top + MARIO_SMALL_BBOX_HEIGHT;
	}
}

void CMario::SetLevel(int l)
{
	// Adjust position to avoid falling off platform
	if (this->level == MARIO_LEVEL_SMALL)
	{
		y -= (MARIO_BIG_BBOX_HEIGHT - MARIO_SMALL_BBOX_HEIGHT) / 2;
	}
	level = l;
}

void CMario::StartPipeWarp(CPipe* pipe) {
	if(pipe==NULL||isPipeWarping) return;
	isPipeWarping = true;
	pipeWarpPhase = 1;
	pipeWarpStart = GetTickCount64();
	targetWarpPipe = pipe;
	
	pipeWarpDir = (pipe->GetWarpType()==PIPE_WARP_DOWN) ? 1 : -1;
	x = pipe->GetCenterX();
	vx = 0.0f;
	vy = 0.0f;
	ax = 0.0f;
	isSitting = false;
	isFlying = false;
	renderLayer = LAYER_BEHIND_PIPE;
}
void CMario::ToggleUntouchable() {
	isManualUntouchable = !isManualUntouchable;
	untouchable = isManualUntouchable ? 1 : 0;
	untouchable_start = GetTickCount64();
}

int CMario::GetLives() const {
	return CGame::GetInstance()->GetLives();
}

void CMario::AddLife(int amount) {
	CGame::GetInstance()->AddLife(amount);
}