#pragma once
#include "GameObject.h"

#define PIPE_WIDTH 32
#define PIPE_CELL_HEIGHT 16

#define ID_SPRITE_PIPE_MOUTH 65001
#define ID_SPRITE_PIPE_BODY 65002

#define PIPE_WARP_TO_POSITION 1
#define PIPE_WARP_TO_SCENE 2

// Pipe to another position or scene. (x,y) = center of the mouth, length in 16px cells
class CWarpPipe : public CGameObject
{
	int length;

	int warp_type;
	float dest_x;
	float dest_y;
	int scene_id;

public:
	CWarpPipe(float x, float y, int length, float dest_x, float dest_y);

	CWarpPipe(float x, float y, int length, int scene_id);

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Render();

	int GetWarpType() { return warp_type; }

	void Warp(LPGAMEOBJECT obj);
};
