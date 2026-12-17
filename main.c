#include "include/include.h"

t_game init(t_game *game)
{
    game->player.speed = 100;
    game->player.pos.x = 500;
    game->player.pos.y = 200;

    game->player.fishing_rod.is_throwing = -0.1;
    game->player.fishing_rod.fish_pos = 120;
    game->player.fishing_rod.fish_velocity = 0;
    game->player.fishing_rod.fish_timer = 0;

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
        update_fish(&game.player.fishing_rod);
        draw(game.player);
    }

    CloseWindow();
    return 0;
}