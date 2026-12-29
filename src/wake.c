#include "../include/include.h"

// Wake = trail of circles behind the boat.
// While the boat moves, a circle is put every WAKE_STEP px at the back of the boat.
// The circles are very close and a bit transparent, so together they look like one soft line.
// Each circle grows and fades until its life is 0.
// The circles are in a fixed array used as a ring: when it is full, the oldest one is reused.

void init_wake(t_wake *wake)
{
    int i;

    i = 0;
    while(i < WAKE_MAX){
        wake->point[i].life = 0;
        i++;
    }
    wake->next = 0;
    wake->was_moving = false;
}

// Back of the boat: WAKE_BACK px behind the center, turned with the boat
static Vector2 get_stern(t_player player)
{
    float rad;
    Vector2 stern;

    rad = player.angle * DEG2RAD;
    stern.x = player.pos.x - sinf(rad) * WAKE_BACK;
    stern.y = player.pos.y + cosf(rad) * WAKE_BACK;
    return stern;
}

// Put one circle at the tail
static void spawn_point(t_wake *wake)
{
    wake->point[wake->next].pos = wake->tail;
    wake->point[wake->next].life = WAKE_LIFE;
    wake->last = wake->tail;

    wake->next++;
    if(wake->next >= WAKE_MAX)
        wake->next = 0;
}

void update_wake(t_wake *wake, t_player player)
{
    Vector2 stern;
    float follow;
    float dt;
    int i;

    dt = GetFrameTime();

    if(player.velocity > 0){
        stern = get_stern(player);
        if(!wake->was_moving){
            wake->tail = stern;                     // Boat starts moving: right at the back of the boat
            spawn_point(wake);
        }
        else{
            // The boat turns in one frame, so the stern jumps: the tail slides to it instead,
            // so the trail makes a curve and not a corner
            follow = WAKE_FOLLOW * dt;
            if(follow > 1)
                follow = 1;
            wake->tail = Vector2Lerp(wake->tail, stern, follow);
            if(Vector2Distance(wake->last, wake->tail) >= WAKE_STEP)    // Each WAKE_STEP px spawn a circle
                spawn_point(wake);
        }
        wake->was_moving = true;
    }
    else
        wake->was_moving = false;

    // Old circles keep living even when the boat stops
    i = 0;
    while(i < WAKE_MAX){
        if(wake->point[i].life > 0)
            wake->point[i].life -= dt;
        i++;
    }
}

void draw_wake(t_wake wake)
{
    float ratio;
    float radius;
    float alpha;
    int i;

    i = 0;
    while(i < WAKE_MAX){
        if(wake.point[i].life > 0){
            ratio = wake.point[i].life / WAKE_LIFE;     // 1 = just put, 0 = dead
            radius = WAKE_RADIUS_END + ratio * (WAKE_RADIUS_START - WAKE_RADIUS_END); // Grow from radio start to radius end
            alpha = ratio * WAKE_ALPHA;                 // Fade from WAKE_ALPHA(new circle) to 0 (dead)
            DrawCircleV(wake.point[i].pos, radius, Fade(WHITE, alpha));
        }
        i++;
    }
}
