#include "Turtle.h"
#include "Mario.h"
CTurtle::CTurtle(float x, float y) : CGameObject(x, y)
{
    ax = 0.0f;
    ay = 0.0f;
    vx = 0.0f;
    vy = 0.0f;
    die_start = 0;

    SetState(TURTLE_STATE_JUMPING);
}

void CTurtle::GetBoundingBox(
    float& left, float& top,
    float& right, float& bottom)
{
    left = x - TURTLE_BBOX_WIDTH / 2.0f;
    top = y - TURTLE_BBOX_HEIGHT / 2.0f;
    right = left + TURTLE_BBOX_WIDTH;
    bottom = top + TURTLE_BBOX_HEIGHT;
}

void CTurtle::Update(
    DWORD dt,
    vector<LPGAMEOBJECT>* coObjects)
{
    vy += ay * dt;
    vx += ax * dt;
    CGameObject::Update(dt, coObjects);

    vector<LPGAMEOBJECT> terrain;

    for (LPGAMEOBJECT obj : *coObjects)
    {
        if (obj == this ||
            obj->IsDeleted() ||
            !obj->IsBlocking())
            continue;

        if (dynamic_cast<CMario*>(obj))
            continue;

        terrain.push_back(obj);
    }

    CCollision::GetInstance()->Process(this, dt, &terrain);
}

void CTurtle::OnNoCollision(DWORD dt)
{
    x += vx * dt;
    y += vy * dt;
}

void CTurtle::OnCollisionWith(LPCOLLISIONEVENT e)
{
    if (!e->obj->IsBlocking()) return;

    if (e->ny != 0)
    {
        vy = 0;

        if (e->ny < 0 && state == TURTLE_STATE_JUMPING)
        {
            vy = -TURTLE_JUMP_SPEED;
        }
    }
    else if (e->nx != 0)
    {
        vx = -vx;
    }
}

void CTurtle::Render()
{
    int aniId = ID_ANI_TURTLE_WALKING;
    if (state == TURTLE_STATE_JUMPING)
        aniId = ID_ANI_TURTLE_JUMPING;
    CAnimations::GetInstance()
        ->Get(aniId)
        ->Render(x, y, vx > 0);
}

void CTurtle::SetState(int state)
{
    CGameObject::SetState(state);
    if (state == TURTLE_STATE_WALKING ||
        state == TURTLE_STATE_JUMPING)
    {
        vx = -TURTLE_WALKING_SPEED;
        ay = TURTLE_GRAVITY;
    }
}