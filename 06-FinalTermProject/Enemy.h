#pragma once
#include "GameObject.h"

// distance for enemy to spawn when mario enter area
#define ENEMY_ACTIVE_MARGIN 48.0f

// limited y for enemy to exist
#define ENEMY_DESPAWN_Y 500.0f 

class CEnemy : public CGameObject {
protected:
    bool isActive;
    bool UpdateActiveState();
    virtual void OnActivated();
public:
    CEnemy(float x,float y);
    int IsBlocking() override {return 0;}
    int IsCollidable() override {return isActive ? 1 : 0;}
    virtual bool IsAlive() const {return true;}
    virtual void OnStomped() {}
    virtual void OnTailhit(float attackerX) {}
    virtual void OnShellHit(float shellX) {}
};