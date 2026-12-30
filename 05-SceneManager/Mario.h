#pragma once
#include "GameObject.h"

#include "Animation.h"
#include "Animations.h"

#include "debug.h"

class CWarpPipe;
class CItem;

#define MARIO_WALKING_SPEED		0.1f
#define MARIO_RUNNING_SPEED		0.2f

#define MARIO_ACCEL_WALK_X	0.0005f
#define MARIO_ACCEL_RUN_X	0.0007f

#define MARIO_JUMP_SPEED_Y		0.5f
#define MARIO_JUMP_RUN_SPEED_Y	0.6f

#define MARIO_GRAVITY			0.002f

#define MARIO_JUMP_DEFLECT_SPEED  0.4f

#define MARIO_SLOW_FALL_SPEED	0.05f	// tail Mario, holding jump key

#define MARIO_STATE_DIE				-10
#define MARIO_STATE_IDLE			0
#define MARIO_STATE_WALKING_RIGHT	100
#define MARIO_STATE_WALKING_LEFT	200

#define MARIO_STATE_JUMP			300
#define MARIO_STATE_RELEASE_JUMP    301

#define MARIO_STATE_RUNNING_RIGHT	400
#define MARIO_STATE_RUNNING_LEFT	500

#define MARIO_STATE_SIT				600
#define MARIO_STATE_SIT_RELEASE		601


#pragma region ANIMATION_ID

#define ID_ANI_MARIO_IDLE_RIGHT 400
#define ID_ANI_MARIO_IDLE_LEFT 401

#define ID_ANI_MARIO_WALKING_RIGHT 500
#define ID_ANI_MARIO_WALKING_LEFT 501

#define ID_ANI_MARIO_RUNNING_RIGHT 600
#define ID_ANI_MARIO_RUNNING_LEFT 601

#define ID_ANI_MARIO_JUMP_WALK_RIGHT 700
#define ID_ANI_MARIO_JUMP_WALK_LEFT 701

#define ID_ANI_MARIO_JUMP_RUN_RIGHT 800
#define ID_ANI_MARIO_JUMP_RUN_LEFT 801

#define ID_ANI_MARIO_SIT_RIGHT 900
#define ID_ANI_MARIO_SIT_LEFT 901

#define ID_ANI_MARIO_BRACE_RIGHT 1000
#define ID_ANI_MARIO_BRACE_LEFT 1001

#define ID_ANI_MARIO_DIE 999

// SMALL MARIO
#define ID_ANI_MARIO_SMALL_IDLE_RIGHT 1100
#define ID_ANI_MARIO_SMALL_IDLE_LEFT 1102

#define ID_ANI_MARIO_SMALL_WALKING_RIGHT 1200
#define ID_ANI_MARIO_SMALL_WALKING_LEFT 1201

#define ID_ANI_MARIO_SMALL_RUNNING_RIGHT 1300
#define ID_ANI_MARIO_SMALL_RUNNING_LEFT 1301

#define ID_ANI_MARIO_SMALL_BRACE_RIGHT 1400
#define ID_ANI_MARIO_SMALL_BRACE_LEFT 1401

#define ID_ANI_MARIO_SMALL_JUMP_WALK_RIGHT 1500
#define ID_ANI_MARIO_SMALL_JUMP_WALK_LEFT 1501

#define ID_ANI_MARIO_SMALL_JUMP_RUN_RIGHT 1600
#define ID_ANI_MARIO_SMALL_JUMP_RUN_LEFT 1601

// Front view, used in pipes
#define ID_SPRITE_MARIO_SMALL_FRONT 12131
#define ID_SPRITE_MARIO_BIG_FRONT 11131
#define ID_SPRITE_MARIO_FIRE_FRONT 14131
#define ID_SPRITE_MARIO_TAIL_FRONT 17131

// FIRE, TAIL: animation id = id of big Mario + offset
#define ID_ANI_MARIO_FIRE_OFFSET 2000

#define ID_ANI_MARIO_TAIL_OFFSET 6000

#define ID_ANI_MARIO_TAIL_SLOW_FALL_RIGHT 7100
#define ID_ANI_MARIO_TAIL_SLOW_FALL_LEFT 7101

#pragma endregion

#define GROUND_Y 160.0f




#define	MARIO_LEVEL_SMALL	1
#define	MARIO_LEVEL_BIG		2
#define	MARIO_LEVEL_FIRE	3
#define	MARIO_LEVEL_TAIL	4

#define MARIO_BIG_BBOX_WIDTH  14
#define MARIO_BIG_BBOX_HEIGHT 24
#define MARIO_BIG_SITTING_BBOX_WIDTH  14
#define MARIO_BIG_SITTING_BBOX_HEIGHT 16

#define MARIO_SIT_HEIGHT_ADJUST ((MARIO_BIG_BBOX_HEIGHT-MARIO_BIG_SITTING_BBOX_HEIGHT)/2)

#define MARIO_SMALL_BBOX_WIDTH  13
#define MARIO_SMALL_BBOX_HEIGHT 12


#define MARIO_UNTOUCHABLE_TIME 2500
#define MARIO_INVINCIBLE_TIME 8000
#define MARIO_INVINCIBLE_FLASH_TIME 60

#define MARIO_PIPE_SPEED 0.05f
#define MARIO_PIPE_HIDE_MARGIN 4			// sprite is taller than bbox
#define MARIO_PIPE_ARRIVE_HEIGHT 32		// max height of dest above a pipe to go out from it

#define MARIO_PIPE_STATE_NONE 0
#define MARIO_PIPE_STATE_ENTERING 1
#define MARIO_PIPE_STATE_EXITING 2
#define MARIO_PIPE_STATE_LEAVING_SCENE 3

#define MARIO_TRANSFORM_TIME 640			// scene is paused
#define MARIO_TRANSFORM_FLASH_TIME 80

#define ID_SPRITE_MARIO_SMOKE 66001		// first of 4 frames
#define MARIO_SMOKE_FRAMES 4
#define MARIO_SMOKE_OFFSET_Y 7

#define MARIO_PIPE_ENTER_RANGE 8		// max distance to the pipe center

class CMario : public CGameObject
{
	BOOLEAN isSitting;
	float maxVx;
	float ax;				// acceleration on x 
	float ay;				// acceleration on y 

	int level; 
	int untouchable; 
	ULONGLONG untouchable_start;
	BOOLEAN isOnPlatform;
	int coin; 

	int invincible;				// star power
	ULONGLONG invincible_start;

	int pipe_state;
	float pipe_target_y;

	bool isTransforming;
	int old_level;
	ULONGLONG transform_start;

	bool isJumpKeyHeld;

	CWarpPipe* pipe;			// pipe under Mario, NULL if none

	void OnCollisionWithGoomba(LPCOLLISIONEVENT e);
	void OnCollisionWithCoin(LPCOLLISIONEVENT e);
	void OnCollisionWithPortal(LPCOLLISIONEVENT e);
	void OnCollisionWithQuestionBlock(LPCOLLISIONEVENT e);
	void OnCollisionWithItem(LPCOLLISIONEVENT e);
	void OnCollisionWithPipe(LPCOLLISIONEVENT e);

	void TakeItem(CItem* item);
	void TransformTo(int l);		// change level with effect
	void UpdateTransform();
	void RenderInPipe();
	void UpdatePipe(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	CWarpPipe* FindPipeBelow(vector<LPGAMEOBJECT>* coObjects);
	void RenderTransform();
	void TakeOverlappingItems(vector<LPGAMEOBJECT>* coObjects);

	bool IsFallingSlowly() { return level == MARIO_LEVEL_TAIL && isJumpKeyHeld && !isOnPlatform && vy > 0 && state != MARIO_STATE_DIE; }

	int GetAniIdBig();
	int GetAniIdSmall();
	int GetAniIdTail();
	int GetAniIdByLevel(int l);
	int GetSpriteIdFront();

	D3DXCOLOR GetRenderColor();

public:
	CMario(float x, float y) : CGameObject(x, y)
	{
		isSitting = false;
		maxVx = 0.0f;
		ax = 0.0f;
		ay = MARIO_GRAVITY; 

		level = MARIO_LEVEL_SMALL;
		untouchable = 0;
		untouchable_start = -1;
		isOnPlatform = false;
		coin = 0;
		invincible = 0;
		invincible_start = 0;
		pipe = NULL;
		isJumpKeyHeld = false;
		pipe_state = MARIO_PIPE_STATE_NONE;
		pipe_target_y = 0;
		isTransforming = false;
		old_level = level;
		transform_start = 0;
	}
	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	void Render();
	void SetState(int state);

	int IsCollidable()
	{ 
		return (state != MARIO_STATE_DIE); 
	}

	int IsBlocking() { return (state != MARIO_STATE_DIE && untouchable==0); }

	void OnNoCollision(DWORD dt);
	void OnCollisionWith(LPCOLLISIONEVENT e);

	void SetLevel(int l);
	void SetJumpKeyHeld(bool held) { isJumpKeyHeld = held; }
	void StartUntouchable() { untouchable = 1; untouchable_start = GetTickCount64(); }
	void StartInvincible() { invincible = 1; invincible_start = GetTickCount64(); }

	bool IsTransforming() { return isTransforming; }

	bool IsControllable() { return !isTransforming && pipe_state == MARIO_PIPE_STATE_NONE; }

	// Return false if there is no pipe to enter
	bool EnterPipe();

	void GetBoundingBox(float& left, float& top, float& right, float& bottom);
};