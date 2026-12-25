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

	// Set the sprite�s shader resource view
	sprite.pTexture = tex->getShaderResourceView();

	int spriteWidth = (this->right - this->left + 1);
	int spriteHeight = (this->bottom - this->top + 1);

	this->origTexCoordX = this->left/texWidth;
	sprite.TexCoord.x = this->origTexCoordX;
	sprite.TexCoord.y = this->top/texHeight;

	this->origTexSizeX = spriteWidth/texWidth;
	sprite.TexSize.x = this->origTexSizeX;
	sprite.TexSize.y = spriteHeight/texHeight;

	sprite.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	sprite.TextureIndex = 0;

	D3DXMatrixScaling(&this->matScaling, (FLOAT)spriteWidth, (FLOAT)spriteHeight, 1.0f);
}

void CSprite::Draw(float x, float y,bool flipX)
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

	if(flipX) {
		sprite.TexCoord.x = origTexCoordX+origTexSizeX;
		sprite.TexSize.x = -origTexSizeX;
	}
	else {
		sprite.TexCoord.x = origTexCoordX;
		sprite.TexSize.x = origTexSizeX;
	}

	g->GetSpriteHandler()->DrawSpritesImmediate(&sprite, 1, 0, 0);
}

