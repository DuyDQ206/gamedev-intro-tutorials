#include "ColorBox.h"
#include "Game.h"
#include "Textures.h"
#include "AssetIDs.h"

void CColorBox::DrawRect(float rectWidth, float rectHeight,
    const D3DXCOLOR& tint)
{
    CGame* g = CGame::GetInstance();
    LPTEXTURE tex = CTextures::GetInstance()->Get(ID_TEX_MISC);
    if (tex == NULL || rectWidth <= 0 || rectHeight <= 0) return;

    float cx, cy;
    g->GetCamPos(cx, cy);

    D3DX10_SPRITE s = {};
    s.pTexture = tex->getShaderResourceView();
    s.TexCoord = D3DXVECTOR2(
        415.5f / tex->getWidth(), 124.5f / tex->getHeight());
    s.TexSize = D3DXVECTOR2(0.0f, 0.0f);
    s.ColorModulate = tint;

    D3DXMATRIX scale, translation;
    D3DXMatrixScaling(&scale, rectWidth, rectHeight, 1.0f);

    float drawX = (float)floor(x) - (float)floor(cx);
    float drawY = g->GetBackBufferHeight()
        - (float)floor(y) + (float)floor(cy);

    D3DXMatrixTranslation(&translation, drawX, drawY, 0.1f);
    s.matWorld = scale * translation;

    g->GetSpriteHandler()->DrawSpritesImmediate(&s, 1, 0, 0);
}

void CColorBox::Render()
{
    DrawRect(width, height, D3DXCOLOR(0, 0, 0, 1));
    DrawRect(width - 2, height - 2, color);
}

void CColorBox::GetBoundingBox(
    float& l, float& t, float& r, float& b)
{
    l = x - width / 2.0f;
    t = y - height / 2.0f;
    r = l + width;
    b = t + height;
}

int CColorBox::IsDirectionColliable(float nx, float ny)
{
    return nx == 0 && ny < 0;
}