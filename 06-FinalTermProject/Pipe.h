#pragma once
#include "GameObject.h"

class CPipe : public CGameObject {
    protected:
        int heightCells;
        float cellWidth;
        float cellHeight;

        int spriteIdTopLeft;
        int spriteIdTopRight;
        int spriteIdBodyLeft;
        int spriteIdBodyRight;
    public:
        CPipe(
            float x,float y,
            int heightCells,
            int topL, int topR, int bodyL, int bodyR,
            float cellWidth=16.0f, float cellHeight=16.0f
        );
        virtual void Render() override;
        virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects=NULL) override {}
        virtual void GetBoundingBox(float& l,float& t,float& r,float& b) override;
        void RenderBoundingBox();
};