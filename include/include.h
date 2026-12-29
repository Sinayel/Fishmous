#ifndef INCLUDE_H
# define INCLUDE_H
#include "../raylib/src/raylib.h"
#include "../raylib/src/raymath.h"
# include "gui_menu.h"
#include <stdio.h>

// Screen size
# define WIDTH 1280
# define HEIGHT 720

// Fishing
# define THROWING_SPEED 120.0           // Speed of throwing hook to catch a fish for the value btw 0, 200, 0, 200...
# define THROWING_SPEED_MINIGAME 200.0  // Speed of hook during the "minigame" foa catching a fish
# define MIN_THROW 16.0           // Below this charge the bobber would land on the player
# define LIFE_FISH_SPEED 18.0   // Speed of fish life spending
# define CATCH_TIMER 3.0    // Time to catch a fish

// Player
# define WALK 50.0
# define RUN 80.0

// Wake (trail of circles behind the boat, see src/wake.c)
# define WAKE_MAX 128           // Max circles alive at the same time
# define WAKE_LIFE 2.0          // Time a circle lives, in sec (= length of the trail)
# define WAKE_STEP 2.0          // Distance between two circles, in px (small = continuous line)
# define WAKE_BACK 32.0         // Distance from the boat center to where the trail starts (back of the boat)
# define WAKE_FOLLOW 10.0        // How fast the trail start follows the back of the boat when it turns
# define WAKE_RADIUS_START 4.0  // Radius of a new circle, in px
# define WAKE_RADIUS_END 10.0   // Radius at the end of its life
# define WAKE_ALPHA 0.1         // Opacity of a new circle (low: the circles overlap and add up)

typedef struct s_catch {
    int             rarity;       // 0 = basic, 1 = normal, 2 = epic, 3 = legendary, 6 = god
    float           size;         // Size of the fish, The bigger it is, the more expensive it is
    bool            is_catch;     // If the fish is catch
}               t_catch;

typedef struct s_minigame {
    float           fish_pos;           // Position of yellow rectangle (fish)
    float           fish_velocity;      // Velocity of fish
    float           fish_timer;         // How long each choice goes(up, down, stay)
    float           catch_timer;        // Time to catch a fish
    float           fish_life;          // Time before the fish leave (3sec)
    int             difficulty;         // Difficulty of the fish
}               t_minigame;

typedef struct s_fishing_rod {
    float           throwing_value;     // Value of catching fish with holding left click
    float           throwing_time;      // Value of catching fish with holding left click
    float           wait_for_fish;      // Cooldown for catching a fish
    float           wait_after_fishing; // Cooldown after a fish is caught
    Vector2         hook_pos;           // Position of the hook in the water
    bool            in_water;           // If the hook of the player is in the water
    bool            in_fishing_zone;
}               t_fishing_rod;

typedef struct s_wake_point {
    Vector2         pos;
    float           life;               // Time left, 0 = dead
}               t_wake_point;

typedef struct s_wake {
    t_wake_point    point[WAKE_MAX];
    int             next;               // Next circle of the array to use
    Vector2         tail;               // Where the next circle goes: slides to the back of the boat
    Vector2         last;               // Position of the last circle put
    bool            was_moving;         // Boat was moving last frame
}               t_wake;

typedef struct s_player {
    float           speed;
    float           velocity;           // Real speed this frame in px/s (0 when standing still)
    Vector2         pos;                // pos of player
    float           angle;
    int             fish_count;         // How many fish the player actually catch
    t_fishing_rod   fishing_rod;        // fishing rod for fishing fish
    t_catch         catch_fish;
    t_minigame      minigame;
    t_wake          wake;               // Trail of circles behind the boat
}               t_player;

typedef struct s_assets {
    Texture2D       background;
    Texture2D       player;         // Player sprite
    Texture2D       catch_bar;      // Mini-game bar (wood + water)
    Texture2D       fish;           // Fish to aim in the mini-game
    Texture2D       hook;           // Player box in the mini-game (white, tinted green/red)
    Texture2D       bobber;         // Hook floating in the water
    Texture2D       water_mask;     // White = water that ripples
    Texture2D       fish_img;       // Image of fish
    Image           pond_mask;      // White = water that make the pond for the player
    Shader          water;          // Water ripple shader
    int             water_time;     // Location of "time" in the shader
    int             water_mask_loc; // Location of "mask" in the shader
}               t_assets;

typedef struct s_game {
    t_player        player;    // instance of player
    t_assets        assets;    // textures
    GuiMenuState    menu;      // Dock menu (see src/menu.c)
    t_keys          keys;      // Keys of every action, can be changed in Settings (see src/keys.c)
}               t_game;

// --- Rect ---
bool            hover_rectangle(t_player player);   // Return is the rectangle hook collide with the fish rect
bool            player_is_on(t_player player);      // Tcheck is the player is on the park area for open the GUI
Rectangle       get_hook_rect(t_player player);     // Hook in the GUI mini-game
Rectangle       get_fish_rect(t_player player);     // Fish in the GUI mini-game
Rectangle       get_fish_pond_rect();               // Pond where fish at
Rectangle       get_bobber_rect(t_player player, Texture2D bobber); // Bobber of the rod player for fishing fish

// --- Minigame ---
void            minigame(t_player *player);                 // Mechanic for fishing, update timer
void            update(t_player *player, t_assets *assets, t_keys keys);    // Update movement, timer, action
void            update_throw_hook(t_player *player, t_keys keys, t_assets assets);           // Throw hook

// --- Pond collision (src/pond_collision.c) ---
bool            move_in_water(t_player *player, Image mask, Vector2 step);   // Move the boat only on the white part of the mask
bool            can_turn(t_player *player, Image mask, float angle);         // Can the boat turn here without touching the shore
bool            is_water(Image mask, float x, float y);

// --- Wake (src/wake.c) ---
void            init_wake(t_wake *wake);
void            update_wake(t_wake *wake, t_player player); // Add circles behind the boat when it moves
void            draw_wake(t_wake wake);

// --- Draw ---
void            draw(t_player player, t_assets *assets, GuiMenuState *menu, t_keys keys);    // Draw Player, UI, Timer...

// Init/Unload
t_game          init(t_game *game);
void            init_texture(t_game *game);
void            unload_texture(t_game *game);

#endif