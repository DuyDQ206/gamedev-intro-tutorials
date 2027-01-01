#include "SampleKeyEventHandler.h"

#include "debug.h"
#include "Game.h"

#include "Mario.h"
#include "PlayScene.h"
#include "Pipe.h"

void CSampleKeyHandler::OnKeyDown(int KeyCode)
{
	//DebugOut(L"[INFO] KeyDown: %d\n", KeyCode);
	CMario* mario = (CMario *)((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer(); 

	switch (KeyCode)
	{
	case DIK_DOWN:{
		if(mario->IsPipeWarping()) break;
		LPPLAYSCENE scene = dynamic_cast<LPPLAYSCENE>(CGame::GetInstance()->GetCurrentScene());
		CPipe* pipe = (scene!=NULL) ? scene->FindWarpPipeForMario(PIPE_WARP_DOWN) : NULL;
		if(pipe!=NULL) mario->StartPipeWarp(pipe);
		else mario->SetState(MARIO_STATE_SIT);
		break;
	}
	case DIK_UP: {
		if(mario->IsPipeWarping()) break;
		LPPLAYSCENE scene = dynamic_cast<LPPLAYSCENE>(CGame::GetInstance()->GetCurrentScene());
		CPipe* pipe = (scene!=NULL) ? scene->FindWarpPipeForMario(PIPE_WARP_UP) : NULL;
		if(pipe!=NULL) mario->StartPipeWarp(pipe);
		break;
	}
	case DIK_S:
		mario->SetState(MARIO_STATE_JUMP);
		break;
	case DIK_1:
		mario->SetLevel(MARIO_LEVEL_SMALL);
		break;
	case DIK_2:
		mario->SetLevel(MARIO_LEVEL_BIG);
		break;
	case DIK_0:
		mario->SetState(MARIO_STATE_DIE);
		break;
	case DIK_3:
		mario->SetLevel(MARIO_LEVEL_RACCOON);
		break;
	case DIK_A:
		mario->SetState(MARIO_STATE_TAIL_WHIP);
		break;
	case DIK_C:
		((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->ShowStageSummary(true);
		break;
	case DIK_I:
		// Kích hoạt trạng thái bất tử tạm thời (MARIO_UNTOUCHABLE_TIME = 2500ms)
		mario->ToggleUntouchable();
		break;
	case DIK_R:
		CGame::GetInstance()->ResetLives();
		CGame::GetInstance()->ReloadCurrentScene();
		break;
	}
}

void CSampleKeyHandler::OnKeyUp(int KeyCode)
{
	//DebugOut(L"[INFO] KeyUp: %d\n", KeyCode);

	CMario* mario = (CMario*)((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer();
	switch (KeyCode)
	{
	case DIK_S:
		mario->SetState(MARIO_STATE_RELEASE_JUMP);
		break;
	case DIK_DOWN:
		mario->SetState(MARIO_STATE_SIT_RELEASE);
		break;
	}
}

void CSampleKeyHandler::KeyState(BYTE *states)
{
	LPGAME game = CGame::GetInstance();
	CMario* mario = (CMario*)((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer();
	
	if(mario->IsPipeWarping()) {
		mario->SetHoldingJump(false);
		mario->SetHoldingRun(false);
		return;
	}
	
	mario->SetHoldingJump(game->IsKeyDown(DIK_S)!=0);
	mario->SetHoldingRun(game->IsKeyDown(DIK_F)!=0);

	if (game->IsKeyDown(DIK_RIGHT))
	{
		if (game->IsKeyDown(DIK_A))
			mario->SetState(MARIO_STATE_RUNNING_RIGHT);
		else
			mario->SetState(MARIO_STATE_WALKING_RIGHT);
	}
	else if (game->IsKeyDown(DIK_LEFT))
	{
		if (game->IsKeyDown(DIK_A))
			mario->SetState(MARIO_STATE_RUNNING_LEFT);
		else
			mario->SetState(MARIO_STATE_WALKING_LEFT);
	}
	else
		mario->SetState(MARIO_STATE_IDLE);
}