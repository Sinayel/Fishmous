#include "../include/include.h"

static void draw_progress_fishing_bar(t_player player)
{
    Color fish_color = RED;

    if(hover_rectangle(player))
        fish_color = Fade(GREEN, 1.0);
    else
        fish_color = Fade(RED, 0.7);

    DrawRectangle(player.pos.x - 55, player.pos.y - 120, 30, 220, GRAY);    // UI Fishing
    DrawRectangleRec(get_fish_rect(player), YELLOW);                                            // Case to aim (fish)
    DrawRectangleRec(get_hook_rect(player), fish_color);                                        // Player fishing hook
}

static void draw_throw_fishing_bar(t_player player)
{
    DrawRectangle(player.pos.x - 55, player.pos.y - 120, 30, 220, GREEN);    // UI Fishing
    DrawRectangle(player.pos.x - 55, player.pos.y - 120, 30, 146, YELLOW);
    DrawRectangle(player.pos.x - 55, player.pos.y - 120, 30, 73, RED);
    DrawRectangleRec(get_throw_rect(player), PINK);                                        // Player fishing hook
}

static void draw_player(t_player player)
{
    DrawCircleV(player.pos, 20, GREEN);
}

static void draw_hook(t_fishing_rod rod)
{
    DrawCircleV(rod.hook_pos, 10, PURPLE);
}

void draw(t_player player)
{
    BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_player(player);
        draw_throw_fishing_bar(player);
        if(player.fishing_rod.catch_timer > 0 && player.fishing_rod.fish_life > 0)
            draw_progress_fishing_bar(player);
        else if(player.fishing_rod.is_fishing)
            draw_hook(player.fishing_rod);
        
        DrawText(TextFormat("timer: %.2f", player.fishing_rod.fish_timer), 10, 10, 20, BLACK);
        DrawText(TextFormat("catch: %.2f", player.fishing_rod.catch_timer), 10, 30, 20, BLACK);
        DrawText(TextFormat("fish life: %.2f", player.fishing_rod.fish_life), 125, 10, 20, BLACK);
        DrawText(TextFormat("wait: %.2f", player.fishing_rod.wait_timer), 125, 30, 20, BLACK);
    EndDrawing();
}
