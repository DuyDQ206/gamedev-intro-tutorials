#pragma once
#include "GameObject.h"

class CColorBox : public CGameObject {
    protected:
        int widthCells;
        int heightCells;
        float cellWidth;
        float cellHeight;
        // [0] Top left     [1] Top mid     [2] Top right
        // [3n Celter Left  [4] Center mid  [5] Center right
        // [6] Bot left     [7] Bot mid     [8] Bot right
        int spriteIDs[9];
    public:
        CColorBox(
            float x, float y,
            float cellWidth, float cellHeight,
            int widthCells, int heightCells,
            const int spriteIDs[9]
        );
        virtual void Render() override;
        virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects=NULL) override;
        virtual void RenderBoundingBox() override;
        virtual void GetBoundingBox(float& l, float& t, float& r, float& b) override;
        virtual int IsBlocking() override { return 1; }
        virtual int IsDirectionColliable(float nx, float ny) override;  
};