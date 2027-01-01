#pragma once
#include "Game.h"
#include "Textures.h"
#include "Scene.h"
#include "GameObject.h"
#include "Brick.h"
#include "Mario.h"
#include "Goomba.h"
// #include "Koopas.h"
#include "Pipe.h"


class CPlayScene: public CScene
{
protected: 
	// A play scene has to have player, right? 
	LPGAMEOBJECT player;					

	vector<LPGAMEOBJECT> objects;
	vector<LPGAMEOBJECT> pendingObjects;
	float mapWidth = 2816.0f;
	float mapHeight = 432.0f;
	float groundCamY = 192.0f;
	void _ParseSection_SPRITES(string line);
	void _ParseSection_ANIMATIONS(string line);

	void _ParseSection_ASSETS(string line);
	void _ParseSection_OBJECTS(string line);

	void LoadAssets(LPCWSTR assetFile);
	
	ULONGLONG stageStartTime = 0;
	bool isSummaryShown = false;
	bool isDeathHandled = false;

	bool isInUnderground = false;
	float undergroundMinX = 2048.0f;
	float undergroundMaxX = 2464.0f;
	float undergroundCamY = 514.0f;

	
public: 
	CPlayScene(int id, LPCWSTR filePath);

	virtual void Load();
	virtual void Update(DWORD dt);
	virtual void Render();
	virtual void Unload();
	void AddObject(LPGAMEOBJECT pendingObjects);
	LPGAMEOBJECT GetPlayer() { return player; }

	void Clear();
	void PurgeDeletedObjects();

	static bool IsGameObjectDeleted(const LPGAMEOBJECT& o);

	void ShowStageSummary(bool isClear);
	void SetUnderground(bool isInUnderground) {this->isInUnderground=isInUnderground;}
	bool IsInUnderground() const {return isInUnderground;} 
	CPipe* FindWarpPipeForMario(int requiredWarpType);

	void SetGoldBrickCoinMode(bool toCoin);
	void HandleMarioDeath();
};

typedef CPlayScene* LPPLAYSCENE;

