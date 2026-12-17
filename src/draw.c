#include "../include/include.h"

void draw_progress_fishing_bar(t_player player)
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

void draw_player(t_player player)
{
    DrawCircleV(player.pos, 20, GREEN);
}

void draw(t_player player)
{
    BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_player(player);
        draw_progress_fishing_bar(player);
        DrawText(TextFormat("timer: %.2f", player.fishing_rod.fish_timer), 10, 10, 20, BLACK);
    EndDrawing();
}
