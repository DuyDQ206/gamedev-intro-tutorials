#include "Enemy.h"
#include "Game.h"

CEnemy::CEnemy(float x,float y) : CGameObject(x,y) {
    this->isActive = false;
    this->renderLayer = LAYER_ENEMY;
}

bool CEnemy::UpdateActiveState() {
    if(y>ENEMY_DESPAWN_Y) {
        Delete();
        return false;
    }
    if(isActive) return true;
    float camX,camY;
    CGame* game = CGame::GetInstance();
    game->GetCamPos(camX,camY);
    float screenW = (float)game->GetBackBufferWidth();

    if(x>=camX-ENEMY_ACTIVE_MARGIN&&x<=camX+screenW+ENEMY_ACTIVE_MARGIN) {
        isActive = true;
        OnActivated();
    }

    return isActive;
}