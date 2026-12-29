#include "../include/include.h"

t_keys init_keys(void)
{
    t_keys keys;

    keys.key[ACTION_UP] = KEY_W;
    keys.key[ACTION_DOWN] = KEY_S;
    keys.key[ACTION_LEFT] = KEY_A;
    keys.key[ACTION_RIGHT] = KEY_D;
    keys.key[ACTION_RUN] = KEY_LEFT_SHIFT;
    keys.key[ACTION_THROW] = KEY_SPACE;
    keys.key[ACTION_MENU] = KEY_I;

    return keys;
}

const char *get_action_name(int action)
{
    if(action == ACTION_UP)
        return "Avancer";
    if(action == ACTION_DOWN)
        return "Reculer";
    if(action == ACTION_LEFT)
        return "Gauche";
    if(action == ACTION_RIGHT)
        return "Droite";
    if(action == ACTION_RUN)
        return "Courir";
    if(action == ACTION_THROW)
        return "Lancer";
    if(action == ACTION_MENU)
        return "Menu";
    return "?";
}

// raylib has no function to get the name of a key, so we write it
// Note: raylib names the keys like a QWERTY keyboard (the W key is the Z key on AZERTY)
const char *get_key_name(int key)
{
    if(key >= KEY_A && key <= KEY_Z)            // Letters: the key code is the ASCII code
        return TextFormat("%c", key);
    if(key >= KEY_ZERO && key <= KEY_NINE)      // Same for the numbers
        return TextFormat("%c", key);
    if(key == KEY_SPACE)
        return "SPACE";
    if(key == KEY_LEFT_SHIFT)
        return "L-SHIFT";
    if(key == KEY_RIGHT_SHIFT)
        return "R-SHIFT";
    if(key == KEY_LEFT_CONTROL)
        return "L-CTRL";
    if(key == KEY_RIGHT_CONTROL)
        return "R-CTRL";
    if(key == KEY_LEFT_ALT)
        return "L-ALT";
    if(key == KEY_TAB)
        return "TAB";
    if(key == KEY_ENTER)
        return "ENTER";
    if(key == KEY_BACKSPACE)
        return "BACKSPACE";
    if(key == KEY_UP)
        return "UP";
    if(key == KEY_DOWN)
        return "DOWN";
    if(key == KEY_LEFT)
        return "LEFT";
    if(key == KEY_RIGHT)
        return "RIGHT";
    return TextFormat("KEY %d", key);           // Any other key: show its code
}
