#ifndef GUI_MENU_H
# define GUI_MENU_H

#include "raylib.h"

// raygui code is compiled only once, in src/menu.c (RAYGUI_IMPLEMENTATION)
// Here we only want the declarations (GuiButton, GuiPanel...)
#undef RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "keys.h"

// Menu size (the menu is centered on the screen)
# define MENU_W 504
# define MENU_H 248
# define SETTINGS_H 450     // The Settings page is taller (one line per key)
// Size of button
# define BUTTON_W 140
# define BUTTON_H 40

typedef enum e_page {
    PAGE_NONE,          // Menu closed, the game runs
    PAGE_HOME,          // First page: Boutique, Settings, Fermer
    PAGE_SHOP,
    PAGE_SETTINGS
}           t_page;

typedef struct {
    t_page  page;               // Page shown, PAGE_NONE = menu closed
    bool    was_inside;         // Player was in the menu zone last frame (open only when he enters)
    Vector2 anchor;             // Top left corner of the menu, every button is placed from it

    // Filled by GuiMenu() (draw), read and reset by update_menu() (update)
    bool    shop_pressed;
    bool    settings_pressed;
    bool    close_pressed;
    bool    back_pressed;
    bool    default_pressed;    // Settings: put back the default keys
    int     key_pressed;        // Settings: action whose key button was clicked (-1 = none)

    int     waiting_action;     // Settings: action waiting for a new key (-1 = none)
}           GuiMenuState;

GuiMenuState InitGuiMenu(void);                                             // Menu closed, centered on the screen
void init_menu_style(void);                                                 // Text size, transparency... (after InitWindow)
void update_menu(GuiMenuState *state, bool player_inside, t_keys *keys);    // Open/close the menu, change page, rebind keys
void GuiMenu(GuiMenuState *state, t_keys keys);                             // Draw the page (between BeginDrawing/EndDrawing)

#endif // GUI_MENU_H
