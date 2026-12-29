#include "../include/include.h"

// [Fish] Fishing rect to aim
Rectangle get_fish_rect(t_player player)
{
    float bottom = player.pos.y + 80;
    return (Rectangle){player.pos.x  - 50, bottom - player.minigame.fish_pos,
                       20, 70};
}

// [Hook for aim the fish] Fishing hook of player not the throwing one
Rectangle get_hook_rect(t_player player)
{
    float bottom = player.pos.y + 80;
    return (Rectangle){ player.pos.x - 50, bottom - player.fishing_rod.throwing_value,
                        20, 20 };
}

// [Bobber] 
Rectangle get_bobber_rect(t_player player, Texture2D bobber)
{
    return (Rectangle){ player.fishing_rod.hook_pos.x - bobber.width / 2, player.fishing_rod.hook_pos.y - bobber.height / 2,
                        bobber.width, bobber.height};
}

// [Pond fish] Rectangle of pond
Rectangle get_fish_pond_rect()
{
    return (Rectangle){420, 210, 200, 100};
}

// Return if the fish rect is hover by the hook of the player
bool hover_rectangle(t_player player)
{
    return (CheckCollisionRecs(get_fish_rect(player), get_hook_rect(player)));
}

bool player_is_on(t_player player)
{
    return (CheckCollisionCircleRec(player.pos, 5.0, (Rectangle){ 800, 470, 20, 20 }));
}
