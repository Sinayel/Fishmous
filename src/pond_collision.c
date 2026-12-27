#include "../include/include.h"

// Half size of the boat hitbox (a bit smaller than the 60x88 sprite so it can touch the shore)
#define BOAT_HALF_W 25
#define BOAT_HALF_H 33

// Step 1: is this screen point water? (white in the mask)
static bool is_water(Image mask, float x, float y)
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

// Step 2: can the boat (centered on x, y) be here? Every test point must be in the water
static bool can_be_at(Image mask, float x, float y)
{
    if(!is_water(mask, x, y))                                   // Center
        return false;
    if(!is_water(mask, x - BOAT_HALF_W, y - BOAT_HALF_H))       // Top left
        return false;
    if(!is_water(mask, x + BOAT_HALF_W, y - BOAT_HALF_H))       // Top right
        return false;
    if(!is_water(mask, x - BOAT_HALF_W, y + BOAT_HALF_H))       // Bottom left
        return false;
    if(!is_water(mask, x + BOAT_HALF_W, y + BOAT_HALF_H))       // Bottom right
        return false;
    return true;
}

// Try one move: apply it only if the boat can be there
static bool try_move(t_player *player, Image mask, float dx, float dy)
{
    if(!can_be_at(mask, player->pos.x + dx, player->pos.y + dy))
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
