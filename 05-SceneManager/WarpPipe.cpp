#include "WarpPipe.h"

#include "Game.h"
#include "Sprites.h"

CWarpPipe::CWarpPipe(float x, float y, int length, float dest_x, float dest_y) :CGameObject(x, y)
{
	this->length = length;
	this->warp_type = PIPE_WARP_TO_POSITION;
	this->dest_x = dest_x;
	this->dest_y = dest_y;
	this->scene_id = -1;
}

CWarpPipe::CWarpPipe(float x, float y, int length, int scene_id) :CGameObject(x, y)
{
	this->length = length;
	this->warp_type = PIPE_WARP_TO_SCENE;
	this->dest_x = 0;
	this->dest_y = 0;
	this->scene_id = scene_id;
}

void CWarpPipe::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - PIPE_WIDTH / 2;
	top = y - PIPE_CELL_HEIGHT / 2;
	right = left + PIPE_WIDTH;
	bottom = top + PIPE_CELL_HEIGHT * length;
}

void CWarpPipe::Render()
{
	if (length <= 0) return;

	CSprites* s = CSprites::GetInstance();

	s->Get(ID_SPRITE_PIPE_MOUTH)->Draw(x, y);
	for (int i = 1; i < length; i++)
		s->Get(ID_SPRITE_PIPE_BODY)->Draw(x, y + i * PIPE_CELL_HEIGHT);

	//RenderBoundingBox();
}

void CWarpPipe::Warp(LPGAMEOBJECT obj)
{
	if (warp_type == PIPE_WARP_TO_SCENE)
	{
		CGame::GetInstance()->InitiateSwitchScene(scene_id);
		return;
	}

	obj->SetPosition(dest_x, dest_y);
	obj->SetSpeed(0, 0);
}
