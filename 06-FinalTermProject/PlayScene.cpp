#include <iostream>
#include <algorithm>
#include <fstream>
#include "AssetIDs.h"

#include "PlayScene.h"
#include "Utils.h"
#include "Textures.h"
#include "Sprites.h"
#include "Portal.h"
#include "Coin.h"
#include "Platform.h"
#include "QuestionBlock.h"
#include "BackgroundObject.h"
#include "ColorBox.h"
#include "Pipe.h"
#include "GoldBrick.h"
#include "SampleKeyEventHandler.h"
#include "ParaGoomba.h"
#include "Koopa.h"
#include "Plant.h"
#include "GoalBox.h"

using namespace std;

CPlayScene::CPlayScene(int id, LPCWSTR filePath):
	CScene(id, filePath)
{
	player = NULL;
	key_handler = new CSampleKeyHandler(this);
}


#define SCENE_SECTION_UNKNOWN -1
#define SCENE_SECTION_ASSETS	1
#define SCENE_SECTION_OBJECTS	2

#define ASSETS_SECTION_UNKNOWN -1
#define ASSETS_SECTION_SPRITES 1
#define ASSETS_SECTION_ANIMATIONS 2

#define MAX_SCENE_LINE 1024

void CPlayScene::_ParseSection_SPRITES(string line)
{
	vector<string> tokens = split(line);

	if (tokens.size() < 6) return; // skip invalid lines

	int ID = atoi(tokens[0].c_str());
	int l = atoi(tokens[1].c_str());
	int t = atoi(tokens[2].c_str());
	int r = atoi(tokens[3].c_str());
	int b = atoi(tokens[4].c_str());
	int texID = atoi(tokens[5].c_str());

	LPTEXTURE tex = CTextures::GetInstance()->Get(texID);
	if (tex == NULL)
	{
		DebugOut(L"[ERROR] Texture ID %d not found!\n", texID);
		return; 
	}

	CSprites::GetInstance()->Add(ID, l, t, r, b, tex);
}

void CPlayScene::_ParseSection_ASSETS(string line)
{
	vector<string> tokens = split(line);

	if (tokens.size() < 1) return;

	wstring path = ToWSTR(tokens[0]);
	
	LoadAssets(path.c_str());
}

void CPlayScene::_ParseSection_ANIMATIONS(string line)
{
	vector<string> tokens = split(line);

	if (tokens.size() < 3) return; // skip invalid lines - an animation must at least has 1 frame and 1 frame time

	//DebugOut(L"--> %s\n",ToWSTR(line).c_str());

	LPANIMATION ani = new CAnimation();

	int ani_id = atoi(tokens[0].c_str());
	for (int i = 1; i < tokens.size(); i += 2)	// why i+=2 ?  sprite_id | frame_time  
	{
		int sprite_id = atoi(tokens[i].c_str());
		int frame_time = atoi(tokens[i+1].c_str());
		ani->Add(sprite_id, frame_time);
	}

	CAnimations::GetInstance()->Add(ani_id, ani);
}

/*
	Parse a line in section [OBJECTS] 
*/
void CPlayScene::_ParseSection_OBJECTS(string line)
{
	vector<string> tokens = split(line);

	// skip invalid lines - an object set must have at least id, x, y
	if (tokens.size() < 2) return;

	int object_type = atoi(tokens[0].c_str());
	float x = (float)atof(tokens[1].c_str());
	float y = (float)atof(tokens[2].c_str());

	CGameObject *obj = NULL;

	switch (object_type)
	{
	case OBJECT_TYPE_MARIO:
		if (player!=NULL) 
		{
			DebugOut(L"[ERROR] MARIO object was created before!\n");
			return;
		}
		obj = new CMario(x,y); 
		player = (CMario*)obj;  

		DebugOut(L"[INFO] Player object has been created!\n");
		break;

	case OBJECT_TYPE_KOOPAS: {
		bool isRed = (tokens.size()>=4) ? (atoi(tokens[3].c_str())!=0) : false;
		obj = new CKoopa(x,y,false,isRed);
		break;
	}
	case OBJECT_TYPE_PARAKOOPA: {
		obj = new CKoopa(x,y,true);
		break;
	}
	case OBJECT_TYPE_GOOMBA: obj = new CGoomba(x,y); break;
	case OBJECT_TYPE_BRICK: obj = new CBrick(x,y); break;
	case OBJECT_TYPE_COIN: obj = new CCoin(x, y); break;
	case OBJECT_TYPE_PLANT: {
		int plantType = (tokens.size()>=4) ? atoi(tokens[3].c_str()) : 0;
		obj = new CPlant(x,y,plantType);
		break;
	}
	case OBJECT_TYPE_GOAL_BOX:
		obj = new CGoalBox(x,y);
		break;
	case OBJECT_TYPE_PLATFORM:
	{

		float cell_width = (float)atof(tokens[3].c_str());
		float cell_height = (float)atof(tokens[4].c_str());
		int length = atoi(tokens[5].c_str());
		int sprite_begin = atoi(tokens[6].c_str());
		int sprite_middle = atoi(tokens[7].c_str());
		int sprite_end = atoi(tokens[8].c_str());

		int is_one_way = (tokens.size() >= 10) ? atoi(tokens[9].c_str()) : 1;

		obj = new CPlatform(
			x, y,
			cell_width, cell_height, length,
			sprite_begin, sprite_middle, sprite_end,
			is_one_way
		);

		break;
	}
	case OBJECT_TYPE_BACKGROUND: {
		if(tokens.size()<4) return;
		int spriteId = atoi(tokens[3].c_str());

		int aniId = (tokens.size()>=5) ? atoi(tokens[4].c_str()) : -1;
		int repeatX = (tokens.size()>=6) ? atoi(tokens[5].c_str()) : 1;
		int repeatY = (tokens.size()>=7) ? atoi(tokens[6].c_str()) : 1;
		float cellW = (tokens.size()>=8) ? (float)atof(tokens[7].c_str()) : 16.0f;
		float cellH = (tokens.size()>=9) ? (float)atof(tokens[8].c_str()) : 16.0f;
		obj = new CBackgroundObject(x,y,spriteId,aniId,repeatX,repeatY,cellW,cellH);
		break;
	}

	case OBJECT_TYPE_COLORBOX: {
		if(tokens.size()<16) return;
		float cellW = (float)atof(tokens[3].c_str());
		float cellH = (float)atof(tokens[4].c_str());
		int wCells = atoi(tokens[5].c_str());
		int hCells = atoi(tokens[6].c_str());

		int sIds[9];
		for(int i=0;i<9;i++) {
			sIds[i] = atoi(tokens[7+i].c_str());
		}
		
		obj = new CColorBox(x,y,cellW,cellH,wCells,hCells,sIds);

		break;
	}

	case OBJECT_TYPE_PIPE: {
		if(tokens.size()<8) return;
		int heightCells = atoi(tokens[3].c_str());
		int topL = atoi(tokens[4].c_str());
		int topR = atoi(tokens[5].c_str());
		int bodyL = atoi(tokens[6].c_str());
		int bodyR = atoi(tokens[7].c_str());
		float cellW = (tokens.size()>=9) ? (float)atof(tokens[8].c_str()) : 16.0f;
		float cellH = (tokens.size()>=10) ? (float)atof(tokens[9].c_str()) : 16.0f;

		int warpType = (tokens.size()>=11) ? atoi(tokens[10].c_str()) : 0;
		float destX = (tokens.size()>=12) ? (float)atof(tokens[11].c_str()) : 0.0f;
		float destY = (tokens.size()>=13) ? (float)atof(tokens[12].c_str()) : 0.0f;
		bool destUnderground = (tokens.size()>=14) ? (atoi(tokens[13].c_str())!=0) : false;
		obj = new CPipe(x,y,heightCells,topL,topR,bodyL,bodyR,cellW,cellH,
						warpType,destX,destY,destUnderground);
		break;
	}
	case OBJECT_TYPE_QUESTION_BLOCK: {
		int itemType = (tokens.size()>=4) ? atoi(tokens[3].c_str()) : QBLOCK_ITEM_COIN;
		obj = new CQuestionBlock(x,y,itemType);
		break;
	}
	case OBJECT_TYPE_GOLD_BRICK: {
		int contentType = (tokens.size()>=4) ? atoi(tokens[3].c_str()) : 0;
		obj = new CGoldBrick(x,y,contentType);
		break;
	}
	case OBJECT_TYPE_PARAGOOMBA: {
		obj = new CParaGoomba(x,y);
		break;
	}
	case OBJECT_TYPE_PORTAL:
	{
		float r = (float)atof(tokens[3].c_str());
		float b = (float)atof(tokens[4].c_str());
		int scene_id = atoi(tokens[5].c_str());
		obj = new CPortal(x, y, r, b, scene_id);
	}
	break;


	default:
		DebugOut(L"[ERROR] Invalid object type: %d\n", object_type);
		return;
	}

	// General object setup
	obj->SetPosition(x, y);


	objects.push_back(obj);
}

void CPlayScene::LoadAssets(LPCWSTR assetFile)
{
	DebugOut(L"[INFO] Start loading assets from : %s \n", assetFile);

	ifstream f;
	f.open(assetFile);

	int section = ASSETS_SECTION_UNKNOWN;

	char str[MAX_SCENE_LINE];
	while (f.getline(str, MAX_SCENE_LINE))
	{
		string line(str);

		if (line[0] == '#') continue;	// skip comment lines	

		if (line == "[SPRITES]") { section = ASSETS_SECTION_SPRITES; continue; };
		if (line == "[ANIMATIONS]") { section = ASSETS_SECTION_ANIMATIONS; continue; };
		if (line[0] == '[') { section = SCENE_SECTION_UNKNOWN; continue; }

		//
		// data section
		//
		switch (section)
		{
		case ASSETS_SECTION_SPRITES: _ParseSection_SPRITES(line); break;
		case ASSETS_SECTION_ANIMATIONS: _ParseSection_ANIMATIONS(line); break;
		}
	}

	f.close();

	DebugOut(L"[INFO] Done loading assets from %s\n", assetFile);
}

void CPlayScene::Load()
{
	DebugOut(L"[INFO] Start loading scene from : %s \n", sceneFilePath);

	stageStartTime = GetTickCount64();
	isSummaryShown = false;
	isDeathHandled = false;
	isInUnderground = false;
		
	ifstream f;
	f.open(sceneFilePath);

	// current resource section flag
	int section = SCENE_SECTION_UNKNOWN;					

	char str[MAX_SCENE_LINE];
	while (f.getline(str, MAX_SCENE_LINE))
	{
		string line(str);

		if (line[0] == '#') continue;	// skip comment lines	
		if (line == "[ASSETS]") { section = SCENE_SECTION_ASSETS; continue; };
		if (line == "[OBJECTS]") { section = SCENE_SECTION_OBJECTS; continue; };
		if (line[0] == '[') { section = SCENE_SECTION_UNKNOWN; continue; }	

		//
		// data section
		//
		switch (section)
		{ 
			case SCENE_SECTION_ASSETS: _ParseSection_ASSETS(line); break;
			case SCENE_SECTION_OBJECTS: _ParseSection_OBJECTS(line); break;
		}
	}

	f.close();

	CGame::GetInstance()->SetCamPos(0.0f,groundCamY);

	DebugOut(L"[INFO] Done loading scene  %s\n", sceneFilePath);
}

void CPlayScene::Update(DWORD dt)
{
	// We know that Mario is the first object in the list hence we won't add him into the colliable object list
	// TO-DO: This is a "dirty" way, need a more organized way 

	vector<LPGAMEOBJECT> coObjects;
	for (size_t i = 0; i < objects.size(); i++)
	{
		if(objects[i]==player) continue;
		if(objects[i]->GetRenderLayer()==LAYER_BACKGROUND) continue;
		coObjects.push_back(objects[i]);
	}

	for (size_t i = 0; i < objects.size(); i++)
	{
		objects[i]->Update(dt, &coObjects);
	}

	if(!pendingObjects.empty()) {
		objects.insert(objects.end(),pendingObjects.begin(),pendingObjects.end());
		pendingObjects.clear();
	}

	// skip the rest if scene was already unloaded (Mario::Update might trigger PlayScene::Unload)
	if (player == NULL) return; 

	// Update camera to follow mario
	float cx, cy;
	player->GetPosition(cx, cy);
	if(cx<8.0f) cx = 8.0f;
	if(cx>mapWidth-8.0f) cx = mapWidth-8.0f;
	player->SetPosition(cx,cy);

	float marioY = cy;
	bool fellOutSurface= (!isInUnderground&&marioY>mapHeight+32.0f);
	bool diedInUnderground = (isInUnderground&&marioY>undergroundCamY+280.0f);
	if(!isDeathHandled&&!isSummaryShown&&(fellOutSurface||diedInUnderground)) {
		HandleMarioDeath();
		return;
	}

	CGame *game = CGame::GetInstance();
	if(isInUnderground) {
		cx -= game->GetBackBufferWidth()/2.0f;
		float maxUdergCamX = undergroundMaxX-(float)game->GetBackBufferWidth();
		if(cx<undergroundMinX) cx = undergroundMinX;
		if(cx>maxUdergCamX) cx = maxUdergCamX;
		cy = undergroundCamY;
	}
	else {
		cx -= game->GetBackBufferWidth() / 2.0f;
		float maxCamX = mapWidth - (float)game->GetBackBufferWidth();
		if(maxCamX<0.0f) maxCamX = 0.0f;
		if(cx<0.0f) cx = 0.0f;
		if(cx>maxCamX) cx = maxCamX;

		cy -= game->GetBackBufferHeight()/2.0f;
		if(cy>groundCamY) cy = groundCamY;
		if(cy<0.0f) cy = 0.0f;
	}
	
	game->SetCamPos(cx,cy);
	PurgeDeletedObjects();
}

CPipe* CPlayScene::FindWarpPipeForMario(int requiredWarpType) {
	if(player==NULL) return NULL;
	float mL,mT,mR,mB; // mario hitbox
	player->GetBoundingBox(mL,mT,mR,mB);
	float mCenterX = (mL+mR)/2.0f;

	for(size_t i=0;i<objects.size();i++) {
		CPipe* pipe = dynamic_cast<CPipe*>(objects[i]);
		if(pipe==NULL||pipe->GetWarpType()!=requiredWarpType) continue;

		float pL,pT,pR,pB;
		pipe->GetBoundingBox(pL,pT,pR,pB);

		bool withinPipeX = (mCenterX>=pL+2.0f&&mCenterX<=pR-2.0f);
		if(!withinPipeX) continue;

		if(requiredWarpType==PIPE_WARP_DOWN&&abs(mB-pT)<=4.0f) return pipe;
		if(requiredWarpType==PIPE_WARP_UP&&mT>=pB-4.0f&&mT<=pB+12.0f) return pipe;
	}
	return NULL;
}

void CPlayScene::AddObject(LPGAMEOBJECT obj) {
	// push into queue for not change vector objects size while Update loop
	if(obj!=NULL) pendingObjects.push_back(obj);
}
void CPlayScene::HandleMarioDeath() {
	if(isDeathHandled) return;
	isDeathHandled = true;
	CGame* game = CGame::GetInstance();
	game->AddLife(-1);
	if(game->GetLives()>0) {
		game->ReloadCurrentScene();
	}
	else {
		ShowStageSummary(false);
	}
}
void CPlayScene::ShowStageSummary(bool isClear) {
	if(isSummaryShown) return;
	isSummaryShown = true;
	CMario* mario = dynamic_cast<CMario*>(player);
	int coins = (mario!=NULL) ? mario->GetCoin() : 0;
	int level = (mario!=NULL) ? mario->GetLevel() : MARIO_LEVEL_SMALL;

	const wchar_t* levelName = (level==MARIO_LEVEL_RACCOON) ? L"Raccoon Mario" 
	: (level==MARIO_LEVEL_BIG ? L"Big MARIO" : L"Small Mario");

	DWORD elapsedSec = (DWORD)((GetTickCount64()-stageStartTime)/1000);

	wchar_t msg[512];
	swprintf_s(msg,
	L"%s\n\n"
	L"- Coins: %d\n"
	L"- Level: %s\n"
	L"- Played Time: %lu seconds\n\n"
	L"- Do you want to play this scene again?",
	isClear ? L"Congratulation! You cleared this scene"
	: L"You failed", coins, levelName, elapsedSec);

	const wchar_t* title = isClear ? L"SCENCE CLEAR" : L"GAME OVER";

	int choice = MessageBoxW(
		CGame::GetInstance()->GetHWND(), msg, title,
		MB_YESNO | (isClear ? MB_ICONINFORMATION: MB_ICONWARNING) 
	);
	if(choice==IDYES) {
		CGame::GetInstance()->ResetLives();
		CGame::GetInstance()->ReloadCurrentScene();
	}
	else PostQuitMessage(0);
 }

void CPlayScene::Render()
{
	vector<LPGAMEOBJECT> renderList = objects;
	std::stable_sort(renderList.begin(),renderList.end(),
	[](const LPGAMEOBJECT& a,const LPGAMEOBJECT& b) {
		return a->GetRenderLayer() < b->GetRenderLayer();
	});
	for(size_t i=0;i<renderList.size();i++) {
		renderList[i]->Render();
	}
}

/*
*	Clear all objects from this scene
*/
void CPlayScene::Clear()
{
	vector<LPGAMEOBJECT>::iterator it;
	for (it = objects.begin(); it != objects.end(); it++)
	{
		delete (*it);
	}
	objects.clear();
	for(size_t i=0;i<pendingObjects.size();i++) {
		delete pendingObjects[i];
	}
	pendingObjects.clear();
}

/*
	Unload scene

	TODO: Beside objects, we need to clean up sprites, animations and textures as well 

*/
void CPlayScene::Unload()
{
	for (int i = 0; i < objects.size(); i++)
		delete objects[i];

	objects.clear();
	for(size_t i=0;i<pendingObjects.size();i++) {
		delete pendingObjects[i];
	}
	pendingObjects.clear();
	player = NULL;

	DebugOut(L"[INFO] Scene %d unloaded! \n", id);
}

bool CPlayScene::IsGameObjectDeleted(const LPGAMEOBJECT& o) { return o == NULL; }

void CPlayScene::PurgeDeletedObjects()
{
	vector<LPGAMEOBJECT>::iterator it;
	for (it = objects.begin(); it != objects.end(); it++)
	{
		LPGAMEOBJECT o = *it;
		if (o->IsDeleted())
		{
			delete o;
			*it = NULL;
		}
	}

	// NOTE: remove_if will swap all deleted items to the end of the vector
	// then simply trim the vector, this is much more efficient than deleting individual items
	objects.erase(
		std::remove_if(objects.begin(), objects.end(), CPlayScene::IsGameObjectDeleted),
		objects.end());
}

void CPlayScene::SetGoldBrickCoinMode(bool toCoin) {
	for(size_t i=0;i<objects.size();i++) {
		CGoldBrick* gb = dynamic_cast<CGoldBrick*>(objects[i]);
		if(gb==NULL||gb->IsDeleted()) continue;
		if(toCoin) gb->TransformToCoin();
		else gb->RevertFromCoin();
	}
}