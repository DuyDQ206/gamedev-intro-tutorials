#include "ColorBox.h"
#include "Textures.h"
#include "Game.h"

CColorBox::CColorBox(
    float x, float y,
    float cellWidth, float cellHeight,
    int widthCells, int heightCells,
    const int spriteIDs[9]
) : CGameObject(x,y) {
    this->cellWidth = cellWidth;
    this->cellHeight = cellHeight;
    this->widthCells = widthCells > 0 ? widthCells : 1;
    this->heightCells = heightCells > 0 ? heightCells : 1;
    for(int i=0;i<9;i++) {
        this->spriteIDs[i] = spriteIDs[i];
    }
    this->renderLayer = LAYER_COLORBOX;
}

void CColorBox::Render() {
    CSprites* sprites = CSprites::GetInstance();
    for(int row=0;row<heightCells;row++) {
        int rIdx = (row == 0) ? 0 : (row==heightCells - 1 ? 2 : 1);
        for(int col=0;col<widthCells;col++) {
            int cIdx = (col == 0) ? 0 : (col==widthCells-1 ? 2 : 1);
            int sId = spriteIDs[rIdx*3+cIdx];
            LPSPRITE s = sprites->Get(sId);
            if(s!=NULL) {
                s->Draw(x+col*cellWidth,y+row*cellHeight);
            }
        }
    }

    // if there is a confict between red debug, please remove comment sign
    // RenderBoundingBox();
}
void CColorBox::GetBoundingBox(float& l,float& t,float& r,float& b) {
    l = x-cellWidth/2;
    t = y-cellHeight/2;
    r = l+widthCells*cellWidth;
    b = t+cellHeight*heightCells;
}
int CColorBox::IsDirectionColliable(float nx,float ny) {
    // in SweptAABB: ny=-1 means orthogonal vector with above direction
    return (nx==0&&ny==-1) ? 1 : 0;
}
void CColorBox::RenderBoundingBox() {
    LPTEXTURE bbox = CTextures::GetInstance()->Get(ID_TEX_BBOX);
    float l,t,r,b;
    GetBoundingBox(l,t,r,b);

    float w = r - l;
    float h = b - t;
    float cx,cy; // position of top left camera in game
    
    CGame::GetInstance()->GetCamPos(cx,cy);

    // Draw takes center position to draw 
    CGame::GetInstance()->Draw(
        (l+w/2)-cx,(t+h/2)-cy,bbox,nullptr,BBOX_ALPHA,(int)w-1,(int)h-1
    );
}