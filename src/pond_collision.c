#include "../include/include.h"

// Half size of the boat hitbox (an oval, a bit smaller than the 60x88 sprite so it can touch the shore)
#define BOAT_HALF_W 20
#define BOAT_HALF_H 30
// Distance between two tested points of the hitbox, in px.
// Must be smaller than the thinnest obstacle (the finger pier is 14 px), otherwise it slips between two points
#define SAMPLE_STEP 6

// Step 1: is this screen point water? (white in the mask)
bool is_water(Image mask, float x, float y)
{
    int mask_x;
    int mask_y;
    Color color;

    // The mask is smaller than the screen (640x360 for 1280x720): convert screen -> mask
    mask_x = floorf(x * mask.width / WIDTH);
    mask_y = floorf(y * mask.height / HEIGHT);

    // Outside the image GetImageColor returns black, so outside = not water
    color = GetImageColor(mask, mask_x, mask_y);
    if(color.r >= 255)
        return true;
    return false;
}

// Is one point of the boat in the water?
// (lx, ly) is the point when the boat points up; it is turned with the boat angle
// (same rotation as DrawTexturePro, so the hitbox follows the sprite)
static bool is_point_in_water(Image mask, float x, float y, float angle, float lx, float ly)
{
    float rad;
    float point_x;
    float point_y;

    rad = angle * DEG2RAD;
    point_x = x + lx * cosf(rad) - ly * sinf(rad);
    point_y = y + lx * sinf(rad) + ly * cosf(rad);
    return is_water(mask, point_x, point_y);
}

// Step 2: can the boat (centered on x, y, turned by angle) be here?
// We test points every SAMPLE_STEP px on the outline and inside the oval of the boat:
// testing only the 4 corners let thin parts of the dock pass between them
static bool can_be_at(Image mask, float x, float y, float angle)
{
    int   count_x;
    int   count_y;
    int   i;
    int   j;
    float lx;
    float ly;
    float oval;

    // 1. Points all around the outline of the oval (that's where the boat touches things first)
    count_x = ceilf(2 * PI * BOAT_HALF_H / SAMPLE_STEP);        // Enough points to be SAMPLE_STEP px apart
    i = 0;
    while(i < count_x)
    {
        lx = BOAT_HALF_W * cosf(2 * PI * i / count_x);
        ly = BOAT_HALF_H * sinf(2 * PI * i / count_x);
        if(!is_point_in_water(mask, x, y, angle, lx, ly))
            return false;
        i++;
    }

    // 2. A grid of points inside the oval
    count_x = ceilf(2 * BOAT_HALF_W / (float)SAMPLE_STEP);
    count_y = ceilf(2 * BOAT_HALF_H / (float)SAMPLE_STEP);
    i = 0;
    while(i <= count_y)
    {
        ly = -BOAT_HALF_H + 2.0f * BOAT_HALF_H * i / count_y;
        j = 0;
        while(j <= count_x)
        {
            lx = -BOAT_HALF_W + 2.0f * BOAT_HALF_W * j / count_x;
            // Only the points inside the oval shape of the boat
            oval = (lx / BOAT_HALF_W) * (lx / BOAT_HALF_W) + (ly / BOAT_HALF_H) * (ly / BOAT_HALF_H);
            if(oval <= 1.0f){
                if(!is_point_in_water(mask, x, y, angle, lx, ly))
                    return false;
            }
            j++;
        }
        i++;
    }
    return true;
}

// Can the boat turn to this angle without its corners going on the shore?
bool can_turn(t_player *player, Image mask, float angle)
{
    return can_be_at(mask, player->pos.x, player->pos.y, angle);
}

// Try one move: apply it only if the boat can be there
static bool try_move(t_player *player, Image mask, float dx, float dy)
{
    if(!can_be_at(mask, player->pos.x + dx, player->pos.y + dy, player->angle))
        return false;
    player->pos.x += dx;
    player->pos.y += dy;
    return true;
}

// Try a move along one axis; if the shore blocks it, also try it with a small push
// on the other axis (1, 2 then 3 steps, both sides). That small push is what makes the
// boat follow a curved or bumpy shore. On a flat shore every try is blocked: the boat stops.
static bool try_slide(t_player *player, Image mask, float dx, float dy, float push_x, float push_y)
{
    int k;

    if(try_move(player, mask, dx, dy))
        return true;
    k = 1;
    while(k <= 3)
    {
        if(try_move(player, mask, dx + push_x * k, dy + push_y * k))     // Push on one side
            return true;
        if(try_move(player, mask, dx - push_x * k, dy - push_y * k))     // Push on the other side
            return true;
        k++;
    }
    return false;
}

// Step 3: move the boat, and when the shore blocks it, slide along the shore instead of stopping
// Returns true if the boat moved
bool move_in_water(t_player *player, Image mask, Vector2 step)
{
    float len;

    len = sqrtf(step.x * step.x + step.y * step.y);     // Size of one step this frame

    // 0. Already stuck in something (should not happen, but never trap the player): move freely to get out
    if(!can_be_at(mask, player->pos.x, player->pos.y, player->angle)){
        player->pos.x += step.x;
        player->pos.y += step.y;
        return true;
    }

    // 1. Free water: normal move
    if(try_move(player, mask, step.x, step.y))
        return true;

    // 2. Blocked: keep only the X part of the move (with a small push up/down if needed)
    if(step.x != 0){
        if(try_slide(player, mask, step.x, 0, 0, len))
            return true;
    }

    // 3. Or only the Y part (with a small push left/right if needed)
    if(step.y != 0){
        if(try_slide(player, mask, 0, step.y, len, 0))
            return true;
    }
    return false;
}
