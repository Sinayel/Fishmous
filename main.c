#include "include/include.h"
#include "raylib/src/raylib.h"

t_game init(t_game *game)
{
    game->player.speed = 100;
    game->player.pos.x = 500;
    game->player.pos.y = 200;

    game->player.fishing_rod.x = 20;     // Longueur
    game->player.fishing_rod.y = 0;    // Largeur
    game->player.fishing_rod.is_throwing = 0.0;

    return *game;
}

void update_movement(t_player *player)
{
    double time = GetFrameTime();
    if(IsKeyDown(KEY_W))
        player->pos.y -= time * player->speed;
    if(IsKeyDown(KEY_S))
        player->pos.y += time * player->speed;
    if(IsKeyDown(KEY_A))
        player->pos.x -= time * player->speed;
    if(IsKeyDown(KEY_D))
        player->pos.x += time * player->speed;
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        if(player->fishing_rod.is_throwing <= 200)  // Size of progress fishing bar
            player->fishing_rod.is_throwing += time * THROWING_SPEED;
        player->speed = MAX_PLAYER_SPEED;
        // printf("throwing speed : %f\n", player->fishing_rod.is_throwing);
    }
    else {
        if(player->fishing_rod.is_throwing >= 0)  // Size of deprogress fishing bar
            player->fishing_rod.is_throwing -= time * THROWING_SPEED;
        player->speed = 100.0;
    }
}

void draw_player(t_player player)
{
    DrawCircleV(player.pos, 20, GREEN);
}

void draw_progress_fishing_bar(t_fishing_rod fishing_rod, t_player player)
{
    int height = (int)fishing_rod.is_throwing;
    int bottom = player.pos.y + 20;

    DrawRectangle(player.pos.x - 50, bottom - height, fishing_rod.x, height, BLUE);
}

int main(void)
{
    t_game game = init(&game);

    InitWindow(WIDTH, HEIGHT, "Game");
    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        update_movement(&game.player);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_player(game.player);
        draw_progress_fishing_bar(game.player.fishing_rod, game.player);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}