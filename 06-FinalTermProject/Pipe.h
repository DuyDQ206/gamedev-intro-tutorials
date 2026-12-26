#pragma once
#include "GameObject.h"

#define PIPE_WARP_NONE 0
#define PIPE_WARP_DOWN 1
#define PIPE_WARP_UP 2

class CPipe : public CGameObject {
    protected:
        int heightCells;
        float cellWidth;
        float cellHeight;

        int spriteIdTopLeft;
        int spriteIdTopRight;
        int spriteIdBodyLeft;
        int spriteIdBodyRight;

        int warpType;
        float destX;
        float destY;
        bool destUnderground;

    public:
        CPipe(
            float x,float y,
            int heightCells,
            int topL, int topR, int bodyL, int bodyR,
            float cellWidth=16.0f, float cellHeight=16.0f,
            int warpType=PIPE_WARP_NONE,
            float destX = 0.0f,float destY=0.0f,
            bool destUnderground = false
        );
        virtual void Render() override;
        virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects=NULL) override {}
        virtual void GetBoundingBox(float& l,float& t,float& r,float& b) override;
        void RenderBoundingBox();

        int GetWarpType() const {return this->warpType;}
        float GetDestX() const {return this->destX;}
        float GetDestY() const {return this->destY;}
        bool IsDestUnderGround() const {return this->destUnderground;}
        float GetCenterX() const {return x+cellWidth/2.0f;}
};