#include "../include/include.h"

void update(t_player *player, t_assets *assets)
{
    double time = GetFrameTime();
    if(IsKeyDown(KEY_LEFT_SHIFT))
        player->speed = RUN;
    else
        player->speed = WALK;
    // Direction from the keys (-1, 0 or 1 on each axis)
    Vector2 dir = {0, 0};
    if(IsKeyDown(KEY_W))
        dir.y -= 1;
    if(IsKeyDown(KEY_S))
        dir.y += 1;
    if(IsKeyDown(KEY_A))
        dir.x -= 1;
    if(IsKeyDown(KEY_D)){
        dir.x += 1;
    }

    // Normalize: a diagonal (1, 1) has a length of ~1.41, bring it back to 1
    // so the player goes at the same speed in every direction
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    player->velocity = 0;       // Just for speed visual of player on screen 
    if(len > 0)
    {
        Vector2 step;
        step.x = dir.x / len * player->speed * time;
        step.y = dir.y / len * player->speed * time;
        player->angle = atan2f(step.x, -step.y) * RAD2DEG;
        if(move_in_water(player, assets->pond_mask, step))   // see pond_collision.c
            player->velocity = player->speed;
    }
    if (player->fishing_rod.wait_after_fishing > 0)                 // Cooldown after a catch
        player->fishing_rod.wait_after_fishing -= time;

    // Is the player holding the click (or space)?
    bool held = false;
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsKeyDown(KEY_SPACE))
        held = true;
    if(player->fishing_rod.wait_after_fishing > 0)
        held = false;

    // Is the mini-game running?
    bool mini_game = false;
    if(player->fishing_rod.catch_timer > 0 && player->fishing_rod.fish_life > 0)
        mini_game = true;

    if(mini_game){
        // Mini-game box goes up while held, drops when released (no ping-pong here)
        if(held)
            player->fishing_rod.throwing_value += time * THROWING_SPEED_MINIGAME;
        else
            player->fishing_rod.throwing_value -= time * THROWING_SPEED_MINIGAME;
        player->fishing_rod.throwing_time = 0;
    }
    else if(held){
        // Charging a throw ping-pong 0, 200, 0, 200...
        player->fishing_rod.throwing_time += time * THROWING_SPEED;
        float cycle = fmodf(player->fishing_rod.throwing_time, 400.0f);    // 0, 400, then again from 0
        if(cycle <= 200)
            player->fishing_rod.throwing_value = cycle;                    // Going up   0, 200
        else
            player->fishing_rod.throwing_value = 400 - cycle;              // Going down 200, 0
    }
    else{
        // When released the next charge start again from 0
        player->fishing_rod.throwing_value -= time * THROWING_SPEED;
        player->fishing_rod.throwing_time = 0;
    }

    if(player->fishing_rod.throwing_value > 200)
        player->fishing_rod.throwing_value = 200;
    if(player->fishing_rod.throwing_value < 0)
        player->fishing_rod.throwing_value = 0;
}

void update_throw_hook(t_player *player)
{
    // Waiting for a bite: checked every frame (not only on the frame the mouse is released)
    if(player->fishing_rod.in_water && player->fishing_rod.wait_for_fish > 0){
        player->fishing_rod.wait_for_fish -= GetFrameTime();    // Timer for waiting a fish
        if(player->fishing_rod.wait_for_fish <= 0){             // A fish bites start the mini-game
            player->fishing_rod.catch_timer = CATCH_TIMER;
            player->fishing_rod.fish_life = 100;
        }
    }
    if(player->fishing_rod.wait_after_fishing > 0)                  // Can't throw during the cooldown
        return;
    if(player->fishing_rod.catch_timer > 0 && player->fishing_rod.fish_life > 0)
        return;                                             // Can't throw when you fishing
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsKeyDown(KEY_SPACE)) {
        player->fishing_rod.in_water = false;           // Reel in cancel the wait
        player->fishing_rod.in_fishing_zone = false;
        player->fishing_rod.wait_for_fish = 0;
        return;
    }
    else if(!(IsMouseButtonReleased(MOUSE_BUTTON_LEFT) || IsKeyReleased(KEY_SPACE)))
        return ;
    if(player->fishing_rod.throwing_value < MIN_THROW)        // Quick click too weak, the bobber would land on the boat
        return;

    player->fishing_rod.hook_pos.x = player->pos.x;
    player->fishing_rod.wait_for_fish = 0;
    float rad = player->angle * DEG2RAD;
    float dir_x = sinf(rad);
    float dir_y = -cosf(rad);
    if(player->fishing_rod.throwing_value <= 73){
        player->fishing_rod.hook_pos.y = player->pos.y + dir_y * (player->fishing_rod.throwing_value * 2);
        player->fishing_rod.hook_pos.x = player->pos.x + dir_x * (player->fishing_rod.throwing_value * 2);
        player->fishing_rod.rand_timer = GetRandomValue(1, 3);
        player->fishing_rod.difficulty = 0;
    }    
    else if(player->fishing_rod.throwing_value <= 146){
        player->fishing_rod.hook_pos.y = player->pos.y + dir_y * (player->fishing_rod.throwing_value * 1.5);
        player->fishing_rod.hook_pos.x = player->pos.x + dir_x * (player->fishing_rod.throwing_value * 1.5);
        player->fishing_rod.rand_timer = GetRandomValue(2, 5);
        player->fishing_rod.difficulty = 1;
    }
    else{
        player->fishing_rod.hook_pos.y = player->pos.y + dir_y * (player->fishing_rod.throwing_value * 1.5);
        player->fishing_rod.hook_pos.x = player->pos.x + dir_x * (player->fishing_rod.throwing_value * 1.5);
        player->fishing_rod.rand_timer = GetRandomValue(3, 8);
        player->fishing_rod.difficulty = 2;
    }
    // Test the pond right now, with the NEW hook position (the bobber lands in the pond if its center is inside)
    player->fishing_rod.in_fishing_zone = CheckCollisionPointRec(player->fishing_rod.hook_pos, get_fish_pond_rect());
    if(player->fishing_rod.in_fishing_zone)
        player->fishing_rod.wait_for_fish = player->fishing_rod.rand_timer; // random value btw ~0/5sec
    
    player->fishing_rod.in_water = true;    // Bobber is in the water
}

static float return_difficulty(t_fishing_rod rod) {
    if(rod.difficulty == 0){
        return 80.0;
    }
    else if(rod.difficulty <= 2){
        return 160.0;
    }
    return 200.0;
}

// "Bot" for the rectangle to aim, it choice a value between -2, 2 and it multiply by his SPEED value
// To choose if it goes up/little/big, down, stay
void update_fish(t_player *player)
{   
    t_fishing_rod *fishing_rod = &player->fishing_rod;
    float dt = GetFrameTime();
    float difficulty = return_difficulty(player->fishing_rod);
    fishing_rod->fish_timer -= dt;
    player->fishing_rod.fish_life -= dt * LIFE_FISH_SPEED;

    if(hover_rectangle(*player))
        fishing_rod->catch_timer -= dt;
    if(fishing_rod->catch_timer <= 0 || player->fishing_rod.fish_life <= 0)  // Fish caught or escaped, wait 1sec
    {
        fishing_rod->wait_after_fishing = 1.0;
        fishing_rod->in_water = false;
        if(fishing_rod->catch_timer <= 0)
            fishing_rod->is_catch++;
    }
    if (fishing_rod->fish_timer <= 0)
    {
        int old_velocity = fishing_rod->fish_velocity;
        fishing_rod->fish_velocity = GetRandomValue(-2, 2) * difficulty;   // 5 Possibilité descend, un peu, beaucoup/monte, un peu, beaucoup/attend
        while(fishing_rod->fish_velocity == old_velocity)                           // Reroll if there is a same value of previous velocity
            fishing_rod->fish_velocity = GetRandomValue(-2, 2) * difficulty;
        fishing_rod->fish_timer = GetRandomValue(2, 6) / 10.0f;           // ~0.3-0.8sec
    }
    fishing_rod->fish_pos += fishing_rod->fish_velocity * dt;   // Apply the velocity to position of rectangle fish
    
    if(fishing_rod->fish_pos < 50)                              // Min Bottom UI
        fishing_rod->fish_pos = 50;
    if(fishing_rod->fish_pos > 200)                             // Max Top UI
        fishing_rod->fish_pos = 200;
}
