#ifndef INCLUDE_H
# define INCLUDE_H
#include "../raylib/src/raylib.h"
#include <stdio.h>

// Screen size
# define WIDTH 1280
# define HEIGHT 720

// Fishing
# define MAX_THROWING 100
# define THROWING_SPEED 200.0
# define FISH_SPEED 80.0

// Player
# define WALK 100.0
# define RUN 200.0

typedef struct s_fishing_rod {
    float     is_throwing;      // Value of catching fish with holding left click
    float     fish_pos;         // Position of yellow rectangle (fish)
    float     fish_velocity;    // Velocity of fish
    float     fish_timer;       // Time of each choice(up, down, stay)
}           t_fishing_rod;

typedef struct s_player {
    float speed;
    Vector2 pos;                // pos of player
    t_fishing_rod fishing_rod;  // fishing rod for fishing fish
}           t_player;

typedef struct s_game {
    t_player player;    // instance of player
}           t_game;

// --- Rect ---
bool hover_rectangle(t_player player);
Rectangle get_hook_rect(t_player player);
Rectangle get_fish_rect(t_player player);

// Update
void update_fish(t_fishing_rod *fishing_rod);
void update(t_player *player);

// Draw
void draw(t_player player);
void draw_player(t_player player);
void draw_progress_fishing_bar(t_player player);

#endif