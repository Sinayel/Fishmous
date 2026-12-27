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

// Throw bar: only visible while charging. It grows from the bottom and its color
// shows the range: green (short) -> yellow (medium) -> red (long)
static void draw_throw_fishing_bar(t_player player)
{
    int   x = player.pos.x - 55;
    int   top = player.pos.y - 120;                          // Same place as the mini-game bar
    int   bottom = player.pos.y + 100;
    int   full = bottom - top;                               //  220 px
    float height = player.fishing_rod.throwing_value / 200.0f * full;   // 0..200 power -> 0..220 px

    if (height <= 0)
        return;

    // Gradient fixed on the whole height, but only the filled part is shown
    BeginScissorMode(x, bottom - height, 30, height + 1);
        DrawRectangle(x, bottom - 40, 30, 40, GREEN);
        DrawRectangleGradientV(x, bottom - 121, 30, 81, YELLOW, GREEN);
        DrawRectangleGradientV(x, bottom - 190, 30, 69, RED, YELLOW);
        DrawRectangle(x, top, 30, 30, RED);

        // Glossy "tube" look: soft light on the left, shadow on the right
        DrawRectangleGradientH(x + 2, top, 10, full, Fade(WHITE, 0.55f), Fade(WHITE, 0.0f));
        DrawRectangle(x + 4, top, 2, full, Fade(WHITE, 0.45f));
        DrawRectangleGradientH(x + 18, top, 12, full, Fade(BLACK, 0.0f), Fade(BLACK, 0.3f));
    EndScissorMode();

    DrawRectangleLines(x, bottom - height, 30, height, Fade(BLACK, 0.5f));          // Outline
    DrawRectangle(x, bottom - height, 30, 2, Fade(WHITE, 0.8f));            // Bright top edge
}

static void draw_player(t_player player, Texture2D sprite)
{
    float rollc = cosf(GetTime() * 2) * 2.5;
    float roll = sinf(GetTime() * 2) * 2.5;
    Rectangle source;
    Rectangle dest;
    Vector2 origin;

    source = (Rectangle){0, 0, sprite.width, sprite.height};
    dest = (Rectangle){player.pos.x + roll, player.pos.y + rollc, sprite.width, sprite.height};
    origin = (Vector2){sprite.width / 2.0f, sprite.height / 2.0f};
    DrawTexturePro(sprite, source, dest, origin, player.angle, WHITE);
}

// [Bobber] hook player
static void draw_hook(t_fishing_rod rod, Texture2D bobber)
{
    float bob = sinf(GetTime() * 3) * 1.5;                   // sinf() transforme le temps de GetTime() en une valeur qui oscille en douceur entre -1 et 1, sans a-coups
    DrawTexture(bobber, rod.hook_pos.x - bobber.width / 2, rod.hook_pos.y - bobber.height / 2 + bob, WHITE);
} 

// Background with the water shader: only the pond ripples (see shaders/water.fs)
static void draw_background(t_assets *assets)
{
    float time = GetTime();

    SetShaderValue(assets->water, assets->water_time, &time, SHADER_UNIFORM_FLOAT);
    BeginShaderMode(assets->water);
        SetShaderValueTexture(assets->water, assets->water_mask_loc, assets->water_mask);
        DrawTexture(assets->background, 0, 0, WHITE);
    EndShaderMode();
}

static void draw_fish_pond(void)
{
    DrawRectangle(420,210, 200.0, 100.0, Fade(BLUE, 0.45f));
}

void draw(t_player player, t_assets *assets)
{
    BeginDrawing();
        draw_background(assets);
        draw_player(player, assets->player);
        draw_throw_fishing_bar(player); 
        draw_fish_pond();
        Color in_water = RED;
        Color in_pond = RED;
        if(player.fishing_rod.in_water)
        {
            if(player.fishing_rod.in_fishing_zone)
                in_pond = GREEN;
            in_water = GREEN;
        }
        if(player.fishing_rod.catch_timer > 0 && player.fishing_rod.fish_life > 0)
            draw_progress_fishing_bar(player, assets);
        else if(player.fishing_rod.in_water)  // Fishing fish
            draw_hook(player.fishing_rod, assets->bobber);

        DrawText(TextFormat("diff: %d", player.fishing_rod.difficulty), 900, 10, 20, BLACK);
        DrawText(TextFormat("speed: %.0f", player.velocity), 1060, 10, 20, BLACK);
        DrawText(TextFormat("fps: %d", GetFPS()), 1200, 10, 20, BLACK);
        
        DrawText(TextFormat("timer: %.2f", player.fishing_rod.fish_timer), 10, 10, 20, BLACK);
        DrawText(TextFormat("catch: %.2f", player.fishing_rod.catch_timer), 10, 30, 20, BLACK);
        DrawText(TextFormat("nb fish: %d", player.fishing_rod.is_catch), 10, 50, 20, BLACK);
        DrawText(TextFormat("wait for fish: %.2f", player.fishing_rod.wait_for_fish), 110, 50, 20, BLACK);
        DrawText(TextFormat("fish life: %.2f", player.fishing_rod.fish_life), 125, 10, 20, BLACK);
        DrawText(TextFormat("wait: %.2f", player.fishing_rod.wait_after_fishing), 130, 30, 20, BLACK);
        DrawText(TextFormat("hook in water: %d", player.fishing_rod.in_water), 130, 70, 20, in_water);
        DrawText(TextFormat("in pond: %d", player.fishing_rod.in_fishing_zone), 20, 70, 20, in_pond);
    EndDrawing();
}
