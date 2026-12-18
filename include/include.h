#ifndef INCLUDE_H
# define INCLUDE_H
#include "../raylib/src/raylib.h"
#include <stdio.h>
#include <math.h>

// Screen size
# define WIDTH 1280
# define HEIGHT 720

// Fishing
# define MAX_THROWING 100
# define THROWING_SPEED 200.0
# define FISH_SPEED 80.0
# define LIFE_FISH_SPEED 18.0
# define CATCH_TIMER 3.0

// Player
# define WALK 100.0
# define RUN 200.0

typedef struct s_fishing_rod {
    float     is_throwing;      // Value of catching fish with holding left click
    float     fish_pos;         // Position of yellow rectangle (fish)
    float     fish_velocity;    // Velocity of fish
    float     fish_timer;       // How long each choice goes(up, down, stay)
    float     catch_timer;      // Time to catch a fish
    float     fish_life;
    float     wait_timer;       // Cooldown after a fish is caught
    Vector2   hook_pos;
    bool      is_fishing;
    int      is_catch;
}           t_fishing_rod;

typedef struct s_player {
    float speed;
    Vector2 pos;                // pos of player
    t_fishing_rod fishing_rod;  // fishing rod for fishing fish
}           t_player;

typedef struct s_assets {
    Texture2D background;
    Texture2D catch_bar;    // Mini-game bar (wood + water)
    Texture2D fish;         // Fish to aim in the mini-game
    Texture2D hook;         // Player box in the mini-game (white, tinted green/red)
    Texture2D bobber;       // Hook floating in the water
}           t_assets;

typedef struct s_game {
    t_player player;    // instance of player
    t_assets assets;    // textures
}           t_game;

// --- Rect ---
bool hover_rectangle(t_player player);              // Return is the rectangle hook collide with the fish rect
Rectangle get_hook_rect(t_player player);
Rectangle get_fish_rect(t_player player);
Rectangle get_throw_rect(t_player player);
Rectangle get_throw_shadow_rect(t_player player);

// Update
void update_fish(t_player *player);                 // Mechanic for fishing, update timer
void update(t_player *player);                      // Update movement, timer, action
void update_throw_hook(t_player *player);           // Throw hook

// Draw
void draw(t_player player, t_assets *assets);                         // Draw Player, UI, Timer...

// Utils
t_player *get_player(void);

#endif