#include "../include/include.h"

// Fishing rect to aim
Rectangle get_fish_rect(t_player player)
{
    float bottom = player.pos.y + 80;
    return (Rectangle){player.pos.x  - 50, bottom - player.fishing_rod.fish_pos,
                       20, 70};
}

// Fishing hook
Rectangle get_hook_rect(t_player player)
{
    float bottom = player.pos.y + 80;
    return (Rectangle){ player.pos.x - 50, bottom - player.fishing_rod.is_throwing,
                        20, 20 };
}

// Fishing throw
Rectangle get_throw_rect(t_player player)
{
    float bottom = player.pos.y + 100;
    float height = player.fishing_rod.is_throwing;
    return (Rectangle){ player.pos.x - 50, bottom - height,20, height};
}

Rectangle get_throw_shadow_rect(t_player player)
{
    float bottom = player.pos.y + 100;
    float height = player.fishing_rod.is_throwing;
    return (Rectangle){ player.pos.x - 45, bottom - height,3, height};
}

// Return if the fish rect is hover by the hook of the player
bool hover_rectangle(t_player player)
{
    return (CheckCollisionRecs(get_fish_rect(player), get_hook_rect(player)));
}
