#include "include/include.h"

int main(void)
{
    t_game game = init(&game);

    InitWindow(WIDTH, HEIGHT, "Game");
    init_texture(&game);
    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        update(&game.player, &game.assets);
        update_throw_hook(&game.player);
        if(game.player.fishing_rod.catch_timer > 0 && game.player.fishing_rod.fish_life > 0)
            update_fish(&game.player);
        draw(game.player, &game.assets);
    }

    unload_texture(&game);
    CloseWindow();
    
    return 0;
}