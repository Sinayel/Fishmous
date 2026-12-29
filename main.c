#include "include/include.h"

int main(void)
{
    t_game game = init(&game);

    InitWindow(WIDTH, HEIGHT, "Game");
    init_texture(&game);
    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        update_menu(&game.menu, player_is_on(game.player), &game.keys);
        if(game.menu.page == PAGE_NONE)     // Menu open = game paused (a click must not throw the hook)
        {
            update(&game.player, &game.assets, game.keys);
            update_wake(&game.player.wake, game.player);
            update_throw_hook(&game.player, game.keys, game.assets);
            if(game.player.minigame.catch_timer > 0 && game.player.minigame.fish_life > 0)
                minigame(&game.player);
        }
        draw(game.player, &game.assets, &game.menu, game.keys);
    }

    unload_texture(&game);
    CloseWindow();
    
    return 0;
}