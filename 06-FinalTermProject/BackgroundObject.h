#pragma once
#include "GameObject.h"

class CBackgroundObject : public CGameObject {
    protected:
        int spriteID;
        int aniID;
        int repeatX; // times that repeats image horizontally
        int repeatY; // times that repeats image vertically
        float cellWidth;
        float cellHeight;
    public:
        CBackgroundObject(
		float x, float y,
		int spriteId, int aniId = -1,
		int repeatX = 1, int repeatY = 1,
		float cellWidth = 16.0f, float cellHeight = 16.0f
	    );
        virtual void Render() override;
        virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects=NULL) override;
        virtual void GetBoundingBox(float& l, float& t, float& r, float& b) override;
        virtual int IsBlocking() override { return 0; }
        virtual int IsDirectionColliable(float nx,float ny) override { return 0;}     
};