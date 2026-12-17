#ifndef INCLUDE_H
# define INCLUDE_H
# define WIDTH 1280
# define HEIGHT 720

# define MAX_THROWING 100
# define THROWING_SPEED 200.0
# define PLAYER_SPEED 100.0
# define MAX_PLAYER_SPEED 200.0

#include "../raylib/src/raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct s_fishing_rod {
    float   is_throwing;
    int     x;      // Largeur
    int     y;      // Longueur
}           t_fishing_rod;

typedef struct s_player {
    float speed;
    Vector2 pos;                // pos of player
    t_fishing_rod fishing_rod;  // fishing rod for fishing fish
}           t_player;

typedef struct s_game {
    t_player player;    // instance of player
}           t_game;

#endif