#include "Coin.h"

CCoin::CCoin(float x,float y,bool isBouncing) : CGameObject(x,y) {
	this->isBouncing=isBouncing;
	this->startY=y;
	this->renderLayer=LAYER_ITEM;
	if(isBouncing) {
		vy = -COIN_BOUNCE_SPEED;
	}
}
void CCoin::Update(DWORD dt,vector<LPGAMEOBJECT>* coObjects) {
	if(!isBouncing) return;

	// falling vertically
	vy += COIN_BOUNCE_GRAVITY*dt;
	y += vy*dt;

	// 
	if(vy>0&&y>=startY-8.0f) {
		Delete();
	}
}
void CCoin::Render()
{
	CAnimations* animations = CAnimations::GetInstance();
	LPANIMATION ani = animations->Get(ID_ANI_COIN);
	if(ani!=NULL) ani->Render(x,y);
	//RenderBoundingBox();
}

void CCoin::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	if(isBouncing) {
		l=t=r=b=0;
		return;
	}
	l = x - COIN_BBOX_WIDTH / 2;
	t = y - COIN_BBOX_HEIGHT / 2;
	r = l + COIN_BBOX_WIDTH;
	b = t + COIN_BBOX_HEIGHT;
}