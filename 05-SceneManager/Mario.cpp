#include <algorithm>
#include "debug.h"

#include "Mario.h"
#include "Game.h"

#include "Goomba.h"
#include "Coin.h"
#include "Portal.h"
#include "QuestionBlock.h"
#include "Mushroom.h"
#include "FireFlower.h"
#include "Star.h"
#include "Leaf.h"
#include "WarpPipe.h"
#include "PlayScene.h"

#include "Collision.h"

void CMario::Update(DWORD dt, vector<LPGAMEOBJECT> *coObjects)
{
	if (isTransforming)
	{
		UpdateTransform();
		return;
	}

	if (pipe_state != MARIO_PIPE_STATE_NONE)
	{
		UpdatePipe(dt, coObjects);
		return;
	}

	vy += ay * dt;
	vx += ax * dt;

	if (IsFallingSlowly() && vy > MARIO_SLOW_FALL_SPEED) vy = MARIO_SLOW_FALL_SPEED;

	if (abs(vx) > abs(maxVx)) vx = maxVx;

	// reset untouchable timer if untouchable time has passed
	if ( GetTickCount64() - untouchable_start > MARIO_UNTOUCHABLE_TIME) 
	{
		untouchable_start = 0;
		untouchable = 0;
	}

	if (invincible && GetTickCount64() - invincible_start > MARIO_INVINCIBLE_TIME)
	{
		invincible = 0;
	}

	pipe = NULL;	// set again in OnCollisionWithPipe

	CCollision::GetInstance()->Process(this, dt, coObjects);

	TakeOverlappingItems(coObjects);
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
		if (e->ny < 0) isOnPlatform = true;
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
	else if (dynamic_cast<CQuestionBlock*>(e->obj))
		OnCollisionWithQuestionBlock(e);
	else if (dynamic_cast<CItem*>(e->obj))
		OnCollisionWithItem(e);
	else if (dynamic_cast<CWarpPipe*>(e->obj))
		OnCollisionWithPipe(e);
}

void CMario::OnCollisionWithGoomba(LPCOLLISIONEVENT e)
{
	CGoomba* goomba = dynamic_cast<CGoomba*>(e->obj);

	// star: kill from any direction
	if (invincible)
	{
		if (goomba->GetState() != GOOMBA_STATE_DIE)
			goomba->SetState(GOOMBA_STATE_DIE);
		return;
	}

	// jump on top >> kill Goomba and deflect a bit 
	if (e->ny < 0)
	{
		if (goomba->GetState() != GOOMBA_STATE_DIE)
		{
			goomba->SetState(GOOMBA_STATE_DIE);
			vy = -MARIO_JUMP_DEFLECT_SPEED;
		}
	}
	else // hit by Goomba
	{
		if (untouchable == 0)
		{
			if (goomba->GetState() != GOOMBA_STATE_DIE)
			{
				if (level > MARIO_LEVEL_SMALL)
				{
					level = MARIO_LEVEL_SMALL;
					StartUntouchable();
				}
				else
				{
					DebugOut(L">>> Mario DIE >>> \n");
					SetState(MARIO_STATE_DIE);
				}
			}
		}
	}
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

void CMario::OnCollisionWithQuestionBlock(LPCOLLISIONEVENT e)
{
	if (e->ny <= 0) return;		// hit from below only

	CQuestionBlock* block = dynamic_cast<CQuestionBlock*>(e->obj);

	float bx, by;
	block->GetPosition(bx, by);
	block->Hit(bx >= x ? 1 : -1);

	LPGAMEOBJECT item = block->TakeItem();
	if (item == NULL) return;

	if (block->GetItemType() == ITEM_TYPE_COIN) coin++;

	((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->AddObject(item);
}

void CMario::OnCollisionWithItem(LPCOLLISIONEVENT e)
{
	TakeItem(dynamic_cast<CItem*>(e->obj));
}

// Swept AABB misses items that already overlap Mario
void CMario::TakeOverlappingItems(vector<LPGAMEOBJECT>* coObjects)
{
	if (state == MARIO_STATE_DIE) return;

	for (size_t i = 0; i < coObjects->size(); i++)
	{
		CItem* item = dynamic_cast<CItem*>(coObjects->at(i));
		if (item == NULL) continue;

		float ml, mt, mr, mb, l, t, r, b;
		GetBoundingBox(ml, mt, mr, mb);
		item->GetBoundingBox(l, t, r, b);

		if (ml < r && mr > l && mt < b && mb > t) TakeItem(item);
	}
}

void CMario::TakeItem(CItem* item)
{
	if (item->GetState() == ITEM_STATE_EMERGING || item->IsDeleted()) return;

	if (dynamic_cast<CStar*>(item))
	{
		StartInvincible();
	}
	else if (dynamic_cast<CMushroom*>(item))
	{
		if (level == MARIO_LEVEL_SMALL) TransformTo(MARIO_LEVEL_BIG);
	}
	else if (dynamic_cast<CFireFlower*>(item))
	{
		TransformTo(MARIO_LEVEL_FIRE);
	}
	else if (dynamic_cast<CLeaf*>(item))
	{
		TransformTo(MARIO_LEVEL_TAIL);
	}

	item->Delete();
}

void CMario::TransformTo(int l)
{
	if (level == l) return;

	old_level = level;
	isTransforming = true;
	transform_start = GetTickCount64();
	SetLevel(l);
}

void CMario::UpdateTransform()
{
	ULONGLONG t = GetTickCount64() - transform_start;
	if (t < MARIO_TRANSFORM_TIME) return;

	isTransforming = false;

	// paused time is not counted
	if (invincible) invincible_start += t;
	if (untouchable) untouchable_start += t;
}

void CMario::OnCollisionWithPipe(LPCOLLISIONEVENT e)
{
	if (e->ny < 0) pipe = dynamic_cast<CWarpPipe*>(e->obj);
}

bool CMario::EnterPipe()
{
	if (pipe == NULL || state == MARIO_STATE_DIE) return false;

	float px, py;
	pipe->GetPosition(px, py);
	if (abs(x - px) > MARIO_PIPE_ENTER_RANGE) return false;

	SetState(MARIO_STATE_IDLE);
	vy = 0;
	x = px;

	float l, t, r, b;
	GetBoundingBox(l, t, r, b);
	pipe_target_y = y + (b - t) + MARIO_PIPE_HIDE_MARGIN;
	pipe_state = MARIO_PIPE_STATE_ENTERING;
	return true;
}

// Move Mario inside the pipe, no collision
void CMario::UpdatePipe(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	switch (pipe_state)
	{
	case MARIO_PIPE_STATE_ENTERING:
		y += MARIO_PIPE_SPEED * dt;
		if (y < pipe_target_y) break;

		if (pipe->GetWarpType() == PIPE_WARP_TO_SCENE)
		{
			pipe_state = MARIO_PIPE_STATE_LEAVING_SCENE;
			pipe->Warp(this);
			break;
		}

		pipe->Warp(this);
		isOnPlatform = false;

		pipe = FindPipeBelow(coObjects);
		if (pipe == NULL)		// no pipe there, just fall
		{
			pipe_state = MARIO_PIPE_STATE_NONE;
			break;
		}

		// go up from the destination pipe
		float px, py, ml, mt, mr, mb, l, t, r, b;
		pipe->GetPosition(px, py);
		pipe->GetBoundingBox(l, t, r, b);
		GetBoundingBox(ml, mt, mr, mb);

		x = px;
		pipe_target_y = t - (mb - mt) / 2 - 1;
		y = pipe_target_y + (mb - mt) + MARIO_PIPE_HIDE_MARGIN;
		pipe_state = MARIO_PIPE_STATE_EXITING;
		break;

	case MARIO_PIPE_STATE_EXITING:
		y -= MARIO_PIPE_SPEED * dt;
		if (y > pipe_target_y) break;

		y = pipe_target_y;
		vy = 0;
		pipe_state = MARIO_PIPE_STATE_NONE;
		break;
	}
}

CWarpPipe* CMario::FindPipeBelow(vector<LPGAMEOBJECT>* coObjects)
{
	for (size_t i = 0; i < coObjects->size(); i++)
	{
		CWarpPipe* p = dynamic_cast<CWarpPipe*>(coObjects->at(i));
		if (p == NULL) continue;

		float l, t, r, b;
		p->GetBoundingBox(l, t, r, b);
		if (x > l && x < r && y < t && y > t - MARIO_PIPE_ARRIVE_HEIGHT) return p;
	}
	return NULL;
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

//
// Get animation ID for tail Mario
//
int CMario::GetAniIdTail()
{
	if (IsFallingSlowly())
		return nx >= 0 ? ID_ANI_MARIO_TAIL_SLOW_FALL_RIGHT : ID_ANI_MARIO_TAIL_SLOW_FALL_LEFT;

	return GetAniIdBig() + ID_ANI_MARIO_TAIL_OFFSET;
}

// Flashing colors when having a star
D3DXCOLOR CMario::GetRenderColor()
{
	if (invincible)
	{
		switch ((GetTickCount64() - invincible_start) / MARIO_INVINCIBLE_FLASH_TIME % 4)
		{
		case 0: return D3DXCOLOR(1.0f, 1.0f, 0.3f, 1.0f);	// yellow
		case 1: return D3DXCOLOR(0.4f, 1.0f, 0.4f, 1.0f);	// green
		case 2: return D3DXCOLOR(0.4f, 0.8f, 1.0f, 1.0f);	// blue
		}
	}

	return D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
}

int CMario::GetSpriteIdFront()
{
	switch (level)
	{
	case MARIO_LEVEL_FIRE: return ID_SPRITE_MARIO_FIRE_FRONT;
	case MARIO_LEVEL_TAIL: return ID_SPRITE_MARIO_TAIL_FRONT;
	case MARIO_LEVEL_BIG: return ID_SPRITE_MARIO_BIG_FRONT;
	}
	return ID_SPRITE_MARIO_SMALL_FRONT;
}

int CMario::GetAniIdByLevel(int l)
{
	switch (l)
	{
	case MARIO_LEVEL_FIRE: return GetAniIdBig() + ID_ANI_MARIO_FIRE_OFFSET;
	case MARIO_LEVEL_TAIL: return GetAniIdTail();
	case MARIO_LEVEL_BIG: return GetAniIdBig();
	}
	return GetAniIdSmall();
}

// Big, fire: flash between old and new form. Tail: puff of smoke
void CMario::RenderTransform()
{
	CAnimations* animations = CAnimations::GetInstance();
	ULONGLONG t = GetTickCount64() - transform_start;

	if (level == MARIO_LEVEL_TAIL)
	{
		int frame = (int)(t * MARIO_SMOKE_FRAMES / MARIO_TRANSFORM_TIME);
		if (frame >= MARIO_SMOKE_FRAMES) frame = MARIO_SMOKE_FRAMES - 1;

		if (frame >= MARIO_SMOKE_FRAMES / 2)
			animations->Get(GetAniIdByLevel(level))->Render(x, y, GetRenderColor());

		LPSPRITE smoke = CSprites::GetInstance()->Get(ID_SPRITE_MARIO_SMOKE + frame);
		smoke->Draw(x, y - MARIO_SMOKE_OFFSET_Y);
		smoke->Draw(x, y + MARIO_SMOKE_OFFSET_Y);
		return;
	}

	int step = (int)(t / MARIO_TRANSFORM_FLASH_TIME);
	if (step % 2 == 0)
	{
		// keep small Mario on the ground
		float yy = y;
		if (old_level == MARIO_LEVEL_SMALL) yy += (MARIO_BIG_BBOX_HEIGHT - MARIO_SMALL_BBOX_HEIGHT) / 2;
		animations->Get(GetAniIdByLevel(old_level))->Render(x, yy, GetRenderColor());
	}
	else
	{
		D3DXCOLOR color = GetRenderColor();
		if (level == MARIO_LEVEL_FIRE)
			color = step % 4 == 1 ? D3DXCOLOR(1.0f, 0.9f, 0.2f, 1.0f) : D3DXCOLOR(1.0f, 0.5f, 0.3f, 1.0f);	// yellow, orange
		animations->Get(GetAniIdByLevel(level))->Render(x, y, color);
	}
}

// Hide the part inside the pipe (pipe sprite is a bit transparent)
void CMario::RenderInPipe()
{
	if (pipe_state == MARIO_PIPE_STATE_LEAVING_SCENE) return;

	float l, t, r, b;
	pipe->GetBoundingBox(l, t, r, b);
	CSprites::GetInstance()->Get(GetSpriteIdFront())->DrawAbove(x, y, t, GetRenderColor());
}

void CMario::Render()
{
	if (isTransforming)
	{
		RenderTransform();
	}
	else if (pipe_state != MARIO_PIPE_STATE_NONE)
	{
		RenderInPipe();
	}
	else
	{
		int aniId = state == MARIO_STATE_DIE ? ID_ANI_MARIO_DIE : GetAniIdByLevel(level);
		CAnimations::GetInstance()->Get(aniId)->Render(x, y, GetRenderColor());
	}

	//RenderBoundingBox();
	
	DebugOutTitle(invincible ? L"Coins: %d - STAR" : L"Coins: %d", coin);
}

void CMario::SetState(int state)
{
	// DIE is the end state, cannot be changed! 
	if (this->state == MARIO_STATE_DIE) return; 

	switch (state)
	{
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
			if (abs(this->vx) == MARIO_RUNNING_SPEED)
				vy = -MARIO_JUMP_RUN_SPEED_Y;
			else
				vy = -MARIO_JUMP_SPEED_Y;
		}
		break;

	case MARIO_STATE_RELEASE_JUMP:
		if (vy < 0) vy += MARIO_JUMP_SPEED_Y / 2;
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
		vx = 0.0f;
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
	if (level != MARIO_LEVEL_SMALL)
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
	if (this->level == MARIO_LEVEL_SMALL && l != MARIO_LEVEL_SMALL)
	{
		y -= (MARIO_BIG_BBOX_HEIGHT - MARIO_SMALL_BBOX_HEIGHT) / 2;
	}
	level = l;
}

