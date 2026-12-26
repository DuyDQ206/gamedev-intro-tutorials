#include "Pipe.h"
#include "Textures.h"
#include "Game.h"

CPipe::CPipe(
	float x, float y,
	int heightCells,
	int topL, int topR, int bodyL, int bodyR,
	float cellWidth, float cellHeight,
    int warpType,float destX,float destY,
    bool destUnderground) : CGameObject(x, y) 
{
    this->heightCells = (heightCells > 0) ? heightCells : 1;
	this->spriteIdTopLeft = topL;
	this->spriteIdTopRight = topR;
	this->spriteIdBodyLeft = bodyL;
	this->spriteIdBodyRight = bodyR;
	this->cellWidth = cellWidth;
	this->cellHeight = cellHeight;
	this->renderLayer = LAYER_PIPE;
    
    this->warpType = warpType;
    this->destX = destX;
    this->destY = destY;
    this->destUnderground = destUnderground;
}
void CPipe::Render() {
    CSprites* sprites = CSprites::GetInstance();

    for(int row=0;row<heightCells;row++) {
        int leftId = (row==0) ? spriteIdTopLeft : spriteIdBodyLeft;
        int rightId = (row==0) ? spriteIdTopRight : spriteIdBodyRight;

        float yy = y+row*cellHeight;

        LPSPRITE sL = sprites->Get(leftId);
        if(sL!=NULL) sL->Draw(x,yy);
        LPSPRITE sR = sprites->Get(rightId);
        if(sR!=NULL) sR->Draw(x+cellWidth,yy);
    }
    // RenderBoundingBox();
}
void CPipe::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-cellWidth/2;
    t = y-cellHeight/2;
    r = l+2*cellWidth; // pipe width is 2 
    b = t+heightCells*cellHeight;
}
void CPipe::RenderBoundingBox() {
    LPTEXTURE bbox = CTextures::GetInstance()->Get(ID_TEX_BBOX);
    float l,t,r,b;
    GetBoundingBox(l,t,r,b);
    float w = r-l;
    float h = b-t;
    float cx,cy;
    CGame::GetInstance()->GetCamPos(cx,cy);
    CGame::GetInstance()->Draw(
        (l+w/2)-cx,(t+h/2)-cy,bbox,nullptr,BBOX_ALPHA,(int)w-1,(int)h-1
    );
}