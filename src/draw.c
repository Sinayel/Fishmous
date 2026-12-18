#include "../include/include.h"

// Draw a whole texture stretched into a rectangle
static void draw_texture_rec(Texture2D tex, Rectangle dest, Color tint)
{
    Rectangle src = {0, 0, tex.width, tex.height};
    DrawTexturePro(tex, src, dest, (Vector2){0, 0}, 0, tint);
}

static void draw_progress_fishing_bar(t_player player, t_assets *assets)
{
    Color hook_color;

    if(hover_rectangle(player))
        hook_color = (Color){90, 255, 120, 255};             // Green: on the fish
    else
        hook_color = (Color){255, 90, 90, 210};              // Red: missed

    draw_texture_rec(assets->catch_bar, (Rectangle){player.pos.x - 55, player.pos.y - 120, 30, 220}, WHITE);    // UI Fishing
    draw_texture_rec(assets->fish, get_fish_rect(player), WHITE);                                                 // Case to aim (fish)
    draw_texture_rec(assets->hook, get_hook_rect(player), hook_color);                                            // Player fishing hook
}

static void draw_throw_fishing_bar(t_player player)
{
    int x = player.pos.x - 55;
    int top = player.pos.y - 120;

    // UI Fishing: red (top) -> yellow (middle) -> green (bottom), smooth gradient
    DrawRectangle(x, top, 30, 37, RED);
    DrawRectangleGradientV(x, top + 37, 30, 73, RED, YELLOW);
    DrawRectangleGradientV(x, top + 110, 30, 73, YELLOW, GREEN);
    DrawRectangle(x, top + 183, 30, 37, GREEN);
    // Glossy "tube" look: soft light on the left, shadow on the right
    DrawRectangleGradientH(x + 2, top, 10, 220, Fade(WHITE, 0.55f), Fade(WHITE, 0.0f));    // Light reflection
    DrawRectangle(x + 4, top + 2, 2, 216, Fade(WHITE, 0.45f));                             // Sharp shine line
    DrawRectangleGradientH(x + 18, top, 12, 220, Fade(BLACK, 0.0f), Fade(BLACK, 0.3f));    // Shadow side
    DrawRectangleLines(x, top, 30, 220, Fade(BLACK, 0.5f));                                // Outline

    DrawRectangleRec(get_throw_rect(player), Fade(LIGHTGRAY, 0.8f));                                        // Player fishing hook
    DrawRectangleRec(get_throw_shadow_rect(player), Fade(WHITE, 0.3f));                                        // Player fishing hook

}

static void draw_player(t_player player)
{
    DrawCircleV(player.pos, 20, GREEN);
}

static void draw_hook(t_fishing_rod rod, Texture2D bobber)
{
    float bob = sinf(GetTime() * 3) * 1.5;                   // Floats gently on the water
    DrawTexture(bobber, rod.hook_pos.x - bobber.width / 2, rod.hook_pos.y - bobber.height / 2 + bob, WHITE);
}

void draw(t_player player, t_assets *assets)
{
    BeginDrawing();
        DrawTexture(assets->background, 0, 0, WHITE);
        draw_player(player);
        draw_throw_fishing_bar(player);
        if(player.fishing_rod.catch_timer > 0 && player.fishing_rod.fish_life > 0)
            draw_progress_fishing_bar(player, assets);
        else if(player.fishing_rod.is_fishing)
            draw_hook(player.fishing_rod, assets->bobber);

        DrawText(TextFormat("timer: %.2f", player.fishing_rod.fish_timer), 10, 10, 20, BLACK);
        DrawText(TextFormat("catch: %.2f", player.fishing_rod.catch_timer), 10, 30, 20, BLACK);
        DrawText(TextFormat("catch: %d", player.fishing_rod.is_catch), 10, 50, 20, BLACK);
        DrawText(TextFormat("fish life: %.2f", player.fishing_rod.fish_life), 125, 10, 20, BLACK);
        DrawText(TextFormat("wait: %.2f", player.fishing_rod.wait_timer), 125, 30, 20, BLACK);
    EndDrawing();
}
