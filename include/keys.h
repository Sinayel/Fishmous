#ifndef KEYS_H
# define KEYS_H

#include "raylib.h"

// Every action the player can rebind in Settings
typedef enum e_action {
    ACTION_UP,
    ACTION_DOWN,
    ACTION_LEFT,
    ACTION_RIGHT,
    ACTION_RUN,
    ACTION_THROW,       // Charge / throw / reel in the hook (and the mini-game)
    ACTION_MENU,        // Open / close the menu
    ACTION_COUNT        // Always last: number of actions
}           t_action;

typedef struct s_keys {
    int     key[ACTION_COUNT];      // key[ACTION_UP] = KEY_W ...
}           t_keys;

t_keys      init_keys(void);                // Default keys
const char  *get_action_name(int action);   // "Avancer", "Courir"...
const char  *get_key_name(int key);         // "W", "SPACE", "L-SHIFT"...

#endif // KEYS_H
