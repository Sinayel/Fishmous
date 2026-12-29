#include "../include/include.h"

t_game init(t_game *game)
{
    // Player
    game->player.speed = 100;
    game->player.velocity = 0;
    game->player.pos.x = 600;
    game->player.pos.y = 500;
    game->player.angle = -45.0;
    game->player.fish_count = 0;
    init_wake(&game->player.wake);

    // Minigame
    game->player.minigame.fish_pos = 120;
    game->player.minigame.fish_velocity = 0;
    game->player.minigame.fish_timer = 0;
    game->player.minigame.fish_life = 100.0;
    game->player.minigame.catch_timer = 0;
    game->player.minigame.difficulty = 0;

    // Fishing rod
    game->player.fishing_rod.throwing_value = -0.1;
    game->player.fishing_rod.wait_after_fishing = 0;
    game->player.fishing_rod.wait_for_fish = 0;
    game->player.fishing_rod.in_water = false;
    game->player.fishing_rod.in_fishing_zone = false;
    game->player.fishing_rod.hook_pos.x = 50;
    game->player.fishing_rod.hook_pos.y = 50;
    game->player.fishing_rod.throwing_time = 0.0;

    game->menu = InitGuiMenu();
    game->keys = init_keys();

    return *game;
}

void init_texture(t_game *game)
{
    game->assets.background = LoadTexture("assets/background.png");
    game->assets.player = LoadTexture("assets/player.png");
    game->assets.catch_bar = LoadTexture("assets/catch_bar.png");
    game->assets.fish = LoadTexture("assets/fish.png");
    game->assets.hook = LoadTexture("assets/hook.png");
    game->assets.bobber = LoadTexture("assets/bobber.png");
    game->assets.water_mask = LoadTexture("assets/water_mask.png");
    game->assets.fish_img = LoadTexture("assets/spritesheetFish.png");
    game->assets.pond_mask = LoadImage("assets/pond_mask.png");
    game->assets.water = LoadShader(0, "shaders/water.fs");
    game->assets.water_time = GetShaderLocation(game->assets.water, "time");
    game->assets.water_mask_loc = GetShaderLocation(game->assets.water, "mask");
    init_menu_style();      // raygui loads its font: needs the window
}

void unload_texture(t_game *game)
{
    UnloadTexture(game->assets.background);
    UnloadTexture(game->assets.player);
    UnloadTexture(game->assets.catch_bar);
    UnloadTexture(game->assets.fish);
    UnloadTexture(game->assets.hook);
    UnloadTexture(game->assets.bobber);
    UnloadTexture(game->assets.water_mask);
    UnloadImage(game->assets.pond_mask);
    UnloadShader(game->assets.water);
}
