#include "include/include.h"

static t_game init(t_game *game)
{
    game->player.speed = 100;
    game->player.velocity = 0;
    game->player.pos.x = 500;
    game->player.pos.y = 200;

    game->player.fishing_rod.is_throwing = -0.1;
    game->player.fishing_rod.fish_pos = 120;
    game->player.fishing_rod.fish_velocity = 0;
    game->player.fishing_rod.fish_timer = 0;
    game->player.fishing_rod.fish_life = 100.0;
    game->player.fishing_rod.catch_timer = 0;
    game->player.fishing_rod.wait_after_fishing = 0;
    game->player.fishing_rod.wait_for_fish = 0;
    game->player.fishing_rod.is_fishing = false;
    game->player.fishing_rod.is_catch = 0;
    game->player.fishing_rod.hook_pos.x = 50;
    game->player.fishing_rod.hook_pos.y = 50;

    return *game;
}

static void init_texture(t_game *game)
{
    game->assets.background = LoadTexture("assets/background4.png");
    game->assets.player = LoadTexture("assets/player2.png");
    game->assets.catch_bar = LoadTexture("assets/catch_bar.png");
    game->assets.fish = LoadTexture("assets/fish.png");
    game->assets.hook = LoadTexture("assets/hook.png");
    game->assets.bobber = LoadTexture("assets/bobber.png");
    game->assets.water_mask = LoadTexture("assets/water_mask.png");
    game->assets.water = LoadShader(0, "shaders/water.fs");
    game->assets.water_time = GetShaderLocation(game->assets.water, "time");
    game->assets.water_mask_loc = GetShaderLocation(game->assets.water, "mask");
}

int main(void)
{
    t_game game = init(&game);

    InitWindow(WIDTH, HEIGHT, "Game");
    init_texture(&game);
    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        update(&game.player);
        update_throw_hook(&game.player);
        if(game.player.fishing_rod.catch_timer > 0 && game.player.fishing_rod.fish_life > 0)
            update_fish(&game.player);
        draw(game.player, &game.assets);
    }

    UnloadTexture(game.assets.background);
    UnloadTexture(game.assets.player);
    UnloadTexture(game.assets.catch_bar);
    UnloadTexture(game.assets.fish);
    UnloadTexture(game.assets.hook);
    UnloadTexture(game.assets.bobber);
    UnloadTexture(game.assets.water_mask);
    UnloadShader(game.assets.water);
    CloseWindow();
    return 0;
}