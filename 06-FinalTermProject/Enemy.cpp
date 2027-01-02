#include "Enemy.h"
#include "Game.h"
#include "EdgeSensor.h"

CEnemy::CEnemy(float x,float y) : CGameObject(x,y) {
    this->isActive = false;
    this->renderLayer = LAYER_ENEMY;
    this->turnAtEdge = false;
    this->sensor = NULL;
    this->spawnX = x;
    this->spawnY = y;
    this->isRespawning = false;
    this->needExitZone = false;
}
void CEnemy::Delete() {
    if(!CanRespawn()) {
        CGameObject::Delete();
        return;
    }
    isActive = false;
    isRespawning = true;
    needExitZone = true;
    vx = vy = 0.0f;
}

void CEnemy::UpdateEdgeSensor(DWORD dt,vector<LPGAMEOBJECT>* coObjects,float enemyWidth,float enemyHeight) {
    if(!turnAtEdge) return;
    float offsetX = enemyWidth/2.0f+2.0f;
    int dir = vx>=0 ? 1 : -1;
    if(sensor==NULL) {
        sensor = new CEdgeSensor(x+dir*offsetX,y,4.0f,enemyHeight);
    }
    if(vy!=0.0f) {
        sensor->Respawn(x+dir*offsetX,y,vx);
        return;
    }
    float sx,sy;
    sensor->GetPosition(sx,sy);
    sensor->SetPosition(x+dir*offsetX,sy);
    sensor->SetSpeed(vx,0.0f);
    sensor->Update(dt,coObjects);
    if(sensor->ShouldTurnAround(y)) {
        vx = -vx;
        nx = -dir;
        sensor->Respawn(x+nx*offsetX,y,vx);
    }
}

bool CEnemy::UpdateActiveState() {
    CGame* game = CGame::GetInstance();
    float camX,camY;
    game->GetCamPos(camX,camY);
    float screenW = (float)game->GetBackBufferWidth();
    float activeMinX = camX-ENEMY_ACTIVE_MARGIN;
    float activeMaxX = camX+screenW+ENEMY_ACTIVE_MARGIN;
    float leaveMinX = camX-ENEMY_RESPAWN_MARGIN;
    float leaveMaxX = camX+screenW+ENEMY_RESPAWN_MARGIN;
    bool inUndergroundCam = camY>400.0f;
    if(isActive&&y>ENEMY_DESPAWN_Y) {
        Delete();
        return false;
    }
    if(isActive) {
        if(CanRespawn()) {
            bool objOut = x < leaveMinX || x > leaveMaxX;
            bool spawnOut = spawnX < leaveMinX||spawnX>leaveMaxX;
            if(objOut&&spawnOut&&CanDespawnOutOfView()) {
                isActive = false;
                isRespawning = true;
                needExitZone = false;
                vx = vy = 0.0f;
                return false;
            }
        }
        return true;
    }
    
    if(inUndergroundCam) return false;
    if(needExitZone) {
        if(spawnX<leaveMinX||spawnX>leaveMaxX) {
            needExitZone = false;
        }
        else return false;
    }
    if(spawnX>=activeMinX&&spawnX<=activeMaxX) {
        if(isRespawning) {
            ResetForRespawn();
            isRespawning = false;
        }
        isActive = true;
        OnActivated();
    }
    return isActive;
}