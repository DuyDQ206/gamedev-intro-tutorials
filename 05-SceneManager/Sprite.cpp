#include "Sprite.h"

#include "Game.h"

CSprite::CSprite(int id, int left, int top, int right, int bottom, LPTEXTURE tex)
{
	this->id = id;
	this->left = left;
	this->top = top;
	this->right = right;
	this->bottom = bottom;
	this->texture = tex;

	float texWidth = (float)tex->getWidth();
	float texHeight = (float)tex->getHeight();

	// Set the sprite’s shader resource view
	sprite.pTexture = tex->getShaderResourceView();

	sprite.TexCoord.x = this->left / texWidth;
	sprite.TexCoord.y = this->top / texHeight;

	int spriteWidth = (this->right - this->left + 1);
	int spriteHeight = (this->bottom - this->top + 1);

	sprite.TexSize.x = spriteWidth / texWidth;
	sprite.TexSize.y = spriteHeight / texHeight;

	sprite.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	sprite.TextureIndex = 0;

	D3DXMatrixScaling(&this->matScaling, (FLOAT)spriteWidth, (FLOAT)spriteHeight, 1.0f);
}

void CSprite::Draw(float x, float y, D3DXCOLOR color, bool flipY)
{
	CGame* g = CGame::GetInstance();
	float cx, cy;
	g->GetCamPos(cx, cy);

	cx = (FLOAT)floor(cx);
	cy = (FLOAT)floor(cy);

	D3DXMATRIX matTranslation;
	
	x = (FLOAT)floor(x);
	y = (FLOAT)floor(y);

	D3DXMatrixTranslation(&matTranslation, x - cx, g->GetBackBufferHeight() - y + cy, 0.1f);

	this->sprite.matWorld = (this->matScaling * matTranslation);
	this->sprite.ColorModulate = color;

	D3DX10_SPRITE drawn = this->sprite;
	if (flipY)
	{
		drawn.TexCoord.y += drawn.TexSize.y;
		drawn.TexSize.y = -drawn.TexSize.y;
	}

	g->GetSpriteHandler()->DrawSpritesImmediate(&drawn, 1, 0, 0);
}

void CSprite::DrawAbove(float x, float y, float clip_y, D3DXCOLOR color)
{
	int spriteWidth = this->right - this->left + 1;
	int spriteHeight = this->bottom - this->top + 1;

	x = (FLOAT)floor(x);
	float top_y = (FLOAT)floor(y) - spriteHeight / 2.0f;

	float height = (FLOAT)floor(clip_y - top_y);		// visible height
	if (height <= 0) return;
	if (height >= spriteHeight)
	{
		Draw(x, y, color);
		return;
	}

	CGame* g = CGame::GetInstance();
	float cx, cy;
	g->GetCamPos(cx, cy);

	cx = (FLOAT)floor(cx);
	cy = (FLOAT)floor(cy);

	D3DXMATRIX matScaling, matTranslation;
	D3DXMatrixScaling(&matScaling, (FLOAT)spriteWidth, height, 1.0f);
	D3DXMatrixTranslation(&matTranslation, x - cx, g->GetBackBufferHeight() - (top_y + height / 2) + cy, 0.1f);

	D3DX10_SPRITE clipped = this->sprite;
	clipped.TexSize.y *= height / spriteHeight;
	clipped.matWorld = matScaling * matTranslation;
	clipped.ColorModulate = color;

	g->GetSpriteHandler()->DrawSpritesImmediate(&clipped, 1, 0, 0);
}
