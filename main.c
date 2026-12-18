#include "include/include.h"

static t_game init(t_game *game)
{
    game->player.speed = 100;
    game->player.pos.x = 500;
    game->player.pos.y = 200;

    game->player.fishing_rod.is_throwing = -0.1;
    game->player.fishing_rod.fish_pos = 120;
    game->player.fishing_rod.fish_velocity = 0;
    game->player.fishing_rod.fish_timer = 0;
    game->player.fishing_rod.fish_life = 100.0;
    game->player.fishing_rod.catch_timer = 0;
    game->player.fishing_rod.wait_timer = 0;
    game->player.fishing_rod.is_fishing = false;
    game->player.fishing_rod.hook_pos.x = 50;
    game->player.fishing_rod.hook_pos.y = 50;

    return *game;
}

int main(void)
{
    t_game game = init(&game);

    InitWindow(WIDTH, HEIGHT, "Game");
    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        update(&game.player);
        update_throw_hook(&game.player);
        if(game.player.fishing_rod.catch_timer > 0 && game.player.fishing_rod.fish_life > 0)
            update_fish(&game.player);
        draw(game.player);
    }

    CloseWindow();
    return 0;
}