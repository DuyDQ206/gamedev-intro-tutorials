#pragma once
#include "GameObject.h"

class CColorBox : public CGameObject
{
protected:
    float width;
    float height;
    D3DXCOLOR color;

    void DrawRect(float rectWidth, float rectHeight,
        const D3DXCOLOR& tint);

public:
    CColorBox(float x, float y, float width, float height,
        D3DXCOLOR color = D3DXCOLOR(0.4f, 0.9f, 0.2f, 1.0f))
        : CGameObject(x, y)
    {
        this->width = width;
        this->height = height;
        this->color = color;
    }

    void Render() override;

    void GetBoundingBox(
        float& l, float& t, float& r, float& b) override;

    int IsBlocking() override { return 1; }

    int IsDirectionColliable(float nx, float ny) override;
};