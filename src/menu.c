// raygui is a single header library: its code is compiled here and only here
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "../include/include.h"

GuiMenuState InitGuiMenu(void)
{
    GuiMenuState state;

    state.page = PAGE_NONE;
    state.was_inside = false;
    state.anchor.x = (WIDTH - MENU_W) / 2.0f;
    state.anchor.y = (HEIGHT - MENU_H) / 2.0f;
    state.shop_pressed = false;
    state.settings_pressed = false;
    state.close_pressed = false;
    state.back_pressed = false;
    state.default_pressed = false;
    state.key_pressed = -1;
    state.waiting_action = -1;

    return state;
}

void init_menu_style(void)
{
    Color background;

    // Default raygui font is 10px, too small on a 1280x720 window
    GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
    GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);

    // Panel background a bit transparent: we still see the lake behind
    background = GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR));
    background = Fade(background, 0.55f);
    GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(background));
}

// Rectangle placed from the top left corner of the menu
static Rectangle menu_rect(GuiMenuState *state, float x, float y, float width, float height)
{
    Rectangle rect;

    rect.x = state->anchor.x + x;
    rect.y = state->anchor.y + y;
    rect.width = width;
    rect.height = height;

    return rect;
}

// A click must be used only once
static void reset_buttons(GuiMenuState *state)
{
    state->shop_pressed = false;
    state->settings_pressed = false;
    state->close_pressed = false;
    state->back_pressed = false;
    state->default_pressed = false;
    state->key_pressed = -1;
}

static void open_menu(GuiMenuState *state)
{
    state->page = PAGE_HOME;
    state->waiting_action = -1;
    reset_buttons(state);
    SetExitKey(KEY_NULL);       // Escape closes the menu instead of the game
}

static void close_menu(GuiMenuState *state)
{
    state->page = PAGE_NONE;
    state->waiting_action = -1;
    reset_buttons(state);
    SetExitKey(KEY_ESCAPE);     // Escape closes the game again
}

// Give the new key to the action. If another action already had this key,
// it takes the old key of our action (swap): two actions never share a key
static void set_key(t_keys *keys, int action, int new_key)
{
    int old_key;
    int i;

    old_key = keys->key[action];
    i = 0;
    while(i < ACTION_COUNT)
    {
        if(i != action && keys->key[i] == new_key)
            keys->key[i] = old_key;
        i++;
    }
    keys->key[action] = new_key;
}

// Settings: a key button was clicked, we wait for the next key pressed
// Escape cancels. Every other key (menu key, I...) is not used as a menu shortcut here
static void update_waiting_key(GuiMenuState *state, t_keys *keys)
{
    int key;

    key = GetKeyPressed();          // 0 when no key was pressed this frame
    if(key == KEY_ESCAPE)
        state->waiting_action = -1;
    else if(key != 0)
    {
        set_key(keys, state->waiting_action, key);
        state->waiting_action = -1;
    }
    reset_buttons(state);           // Clicks while waiting are ignored
}

void update_menu(GuiMenuState *state, bool player_inside, t_keys *keys)
{
    bool menu_key;

    if(state->waiting_action >= 0)
    {
        update_waiting_key(state, keys);
        return;
    }

    menu_key = IsKeyPressed(keys->key[ACTION_MENU]);

    // Open only when the player enters the zone, not every frame he stays in it
    // (after "Fermer" he is still in the zone: the menu must not open again)
    if((player_inside && !state->was_inside) || (menu_key && state->page == PAGE_NONE))
        open_menu(state);
    else if(menu_key && state->page == PAGE_HOME){
        close_menu(state);
        return ;
    }
    else if(menu_key && (state->page == PAGE_SETTINGS || state->page == PAGE_SHOP))
        state->page = PAGE_HOME;

    state->was_inside = player_inside;

    if(IsKeyPressed(KEY_ESCAPE) || state->close_pressed)
        close_menu(state);
    else if(state->shop_pressed)
        state->page = PAGE_SHOP;
    else if(state->settings_pressed)
        state->page = PAGE_SETTINGS;
    else if(state->back_pressed)
        state->page = PAGE_HOME;
    else if(state->default_pressed)
        *keys = init_keys();
    else if(state->key_pressed >= 0)
        state->waiting_action = state->key_pressed;

    reset_buttons(state);
}

static void draw_home(GuiMenuState *state)
{
    GuiPanel(menu_rect(state, 0, 0, MENU_W, MENU_H), "Menu");
    state->shop_pressed = GuiButton(menu_rect(state, 102, 70, BUTTON_W, BUTTON_H), "Boutique");
    state->settings_pressed = GuiButton(menu_rect(state, 262, 70, BUTTON_W, BUTTON_H), "Settings");
    state->close_pressed = GuiButton(menu_rect(state, 182, 170, BUTTON_W, BUTTON_H), "Fermer");
}

static void draw_shop(GuiMenuState *state)
{
    GuiPanel(menu_rect(state, 0, 0, MENU_W, MENU_H), "Boutique");
    GuiLabel(menu_rect(state, 32, 80, MENU_W - 64, 40), "Bientot disponible");
    state->back_pressed = GuiButton(menu_rect(state, 182, 170, BUTTON_W, BUTTON_H), "Retour");
}

// One line per action: its name on the left, a button with its key on the right
// Click the button, then press the new key
static void draw_settings(GuiMenuState *state, t_keys keys)
{
    float top;
    float y;
    int i;
    const char *key_text;

    // The page is taller than the other ones, but stays centered on the screen
    top = (MENU_H - SETTINGS_H) / 2.0f;
    GuiPanel(menu_rect(state, 0, top, MENU_W, SETTINGS_H), "Settings - Touches");

    GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
    i = 0;
    while(i < ACTION_COUNT)
    {
        y = top + 44 + i * 42;
        GuiLabel(menu_rect(state, 60, y, 200, 34), get_action_name(i));
        if(state->waiting_action == i)
            key_text = "...";
        else
            key_text = get_key_name(keys.key[i]);
        if(GuiButton(menu_rect(state, 284, y, 160, 34), key_text))
            state->key_pressed = i;
        i++;
    }
    GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);

    if(state->waiting_action >= 0)
        GuiLabel(menu_rect(state, 32, top + 340, MENU_W - 64, 30), "Appuie sur une touche (Echap = annuler)");
    else
        GuiLabel(menu_rect(state, 32, top + 340, MENU_W - 64, 30), "Clique sur une touche pour la changer");

    state->default_pressed = GuiButton(menu_rect(state, 92, top + 390, BUTTON_W, BUTTON_H), "Par defaut");
    state->back_pressed = GuiButton(menu_rect(state, 272, top + 390, BUTTON_W, BUTTON_H), "Retour");
}

void GuiMenu(GuiMenuState *state, t_keys keys)
{
    if(state->page == PAGE_NONE)
        return;

    DrawRectangle(0, 0, WIDTH, HEIGHT, Fade(BLACK, 0.6f));     // Darken the game behind the menu
    if(state->page == PAGE_HOME)
        draw_home(state);
    else if(state->page == PAGE_SHOP)
        draw_shop(state);
    else if(state->page == PAGE_SETTINGS)
        draw_settings(state, keys);
}
