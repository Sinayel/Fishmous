#include "../include/include.h"

void update(t_player *player, t_assets *assets, t_keys keys)
{
    double time = GetFrameTime();
    if(IsKeyDown(keys.key[ACTION_RUN]))
        player->speed = RUN;
    else
        player->speed = WALK;
    // Direction from the keys (-1, 0 or 1 on each axis)
    Vector2 dir = {0, 0};
    if(IsKeyDown(keys.key[ACTION_UP]))
        dir.y -= 1;
    if(IsKeyDown(keys.key[ACTION_DOWN]))
        dir.y += 1;
    if(IsKeyDown(keys.key[ACTION_LEFT]))
        dir.x -= 1;
    if(IsKeyDown(keys.key[ACTION_RIGHT])){
        dir.x += 1;
    }
    if(IsKeyPressed(KEY_E))
        player->catch_fish.is_catch = !player->catch_fish.is_catch;

    // Normalize: a diagonal (1, 1) has a length of ~1.41, bring it back to 1
    // so the player goes at the same speed in every direction
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    player->velocity = 0;       // Just for speed visual of player on screen 
    if(len > 0)
    {
        Vector2 step;
        step.x = dir.x / len * player->speed * time;
        step.y = dir.y / len * player->speed * time;
        float new_angle = atan2f(step.x, -step.y) * RAD2DEG;
        if(can_turn(player, assets->pond_mask, new_angle))   // Don't turn if the boat would go on the shore
            player->angle = new_angle;
        if(move_in_water(player, assets->pond_mask, step))   // see pond_collision.c
            player->velocity = player->speed;
    }
    if (player->fishing_rod.wait_after_fishing > 0)                 // Cooldown after a catch
        player->fishing_rod.wait_after_fishing -= time;

    // Is the player holding the click (or space)?
    bool held = false;
    if(IsKeyDown(keys.key[ACTION_THROW]))
        held = true;
    if(player->fishing_rod.wait_after_fishing > 0)
        held = false;

    // Is the mini-game running?
    bool mini_game = false;
    if(player->minigame.catch_timer > 0 && player->minigame.fish_life > 0)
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

void update_throw_hook(t_player *player, t_keys keys, t_assets assets)
{
    // Waiting for a bite: checked every frame (not only on the frame the mouse is released)
    if(player->fishing_rod.in_water && player->fishing_rod.wait_for_fish > 0){
        player->fishing_rod.wait_for_fish -= GetFrameTime();    // Timer for waiting a fish
        if(player->fishing_rod.wait_for_fish <= 0){             // A fish bites start the mini-game
            player->minigame.catch_timer = CATCH_TIMER;
            player->minigame.fish_life = 100;
        }
    }
    if(player->fishing_rod.wait_after_fishing > 0)                  // Can't throw during the cooldown
        return;
    if(player->minigame.catch_timer > 0 && player->minigame.fish_life > 0)
        return;                                             // Can't throw when you fishing
    if(IsKeyDown(keys.key[ACTION_THROW])) {
        player->fishing_rod.in_water = false;           // Reel in cancel the wait
        player->fishing_rod.in_fishing_zone = false;
        player->catch_fish.is_catch = false;
        player->fishing_rod.wait_for_fish = 0;
        return;
    }
    else if(!IsKeyReleased(keys.key[ACTION_THROW]))
        return ;
    if(player->fishing_rod.throwing_value < MIN_THROW)        // Quick click too weak, the bobber would land on the boat
        return;

    player->fishing_rod.hook_pos.x = player->pos.x;
    player->fishing_rod.wait_for_fish = 0;
    float rad = player->angle * DEG2RAD;
    float dir_x = sinf(rad);
    float dir_y = -cosf(rad);
    int rd_timer = 0;
    if(player->fishing_rod.throwing_value <= 73){
        player->fishing_rod.hook_pos.y = player->pos.y + dir_y * (player->fishing_rod.throwing_value * 2);
        player->fishing_rod.hook_pos.x = player->pos.x + dir_x * (player->fishing_rod.throwing_value * 2);
        rd_timer = GetRandomValue(1, 3);
        player->minigame.difficulty = 0;
    }    
    else if(player->fishing_rod.throwing_value <= 146){
        player->fishing_rod.hook_pos.y = player->pos.y + dir_y * (player->fishing_rod.throwing_value * 1.5);
        player->fishing_rod.hook_pos.x = player->pos.x + dir_x * (player->fishing_rod.throwing_value * 1.5);
        rd_timer = GetRandomValue(2, 5);
        player->minigame.difficulty = 1;
    }
    else{
        player->fishing_rod.hook_pos.y = player->pos.y + dir_y * (player->fishing_rod.throwing_value * 1.5);
        player->fishing_rod.hook_pos.x = player->pos.x + dir_x * (player->fishing_rod.throwing_value * 1.5);
        rd_timer = GetRandomValue(3, 8);
        player->minigame.difficulty = 2;
    }
    // Test the pond right now, with the NEW hook position (the bobber lands in the pond if its center is inside)
    player->fishing_rod.in_fishing_zone = CheckCollisionPointRec(player->fishing_rod.hook_pos, get_fish_pond_rect());
    if(player->fishing_rod.in_fishing_zone)
        player->fishing_rod.wait_for_fish = rd_timer; // random value btw ~0/5sec
    
    if(is_water(assets.pond_mask, player->fishing_rod.hook_pos.x, player->fishing_rod.hook_pos.y))
        player->fishing_rod.in_water = true;    // Bobber is in the water
}

static float return_difficulty(t_minigame minigame) {
    if(minigame.difficulty == 0)
        return 80.0;
    else if(minigame.difficulty <= 2)
        return 160.0;
    return 200.0;
}

// "Bot" for the rectangle to aim, it choice a value between -2, 2 and it multiply by his SPEED value
// To choose if it goes up/little/big, down, stay
void minigame(t_player *player)
{
    float dt = GetFrameTime();
    float difficulty = return_difficulty(player->minigame);
    player->minigame.fish_timer -= dt;
    player->minigame.fish_life -= dt * LIFE_FISH_SPEED;

    if(hover_rectangle(*player))
        player->minigame.catch_timer -= dt;
    if(player->minigame.catch_timer <= 0 || player->minigame.fish_life <= 0)  // Fish caught or escaped, wait 1sec
    {
        player->fishing_rod.wait_after_fishing = 1.0;
        player->fishing_rod.in_water = false;
        player->catch_fish.is_catch = false;
        if(player->minigame.catch_timer <= 0){
            player->fish_count++;    // Catch fish
            player->catch_fish.is_catch = true;
        }
    }
    if (player->minigame.fish_timer <= 0)
    {
        int old_velocity = player->minigame.fish_velocity;
        player->minigame.fish_velocity = GetRandomValue(-2, 2) * difficulty;   // 5 Possibilité descend, un peu, beaucoup/monte, un peu, beaucoup/attend
        while(player->minigame.fish_velocity == old_velocity)                           // Reroll if there is a same value of previous velocity
            player->minigame.fish_velocity = GetRandomValue(-2, 2) * difficulty;
        player->minigame.fish_timer = GetRandomValue(2, 6) / 10.0f;           // ~0.3-0.8sec
    }
    player->minigame.fish_pos += player->minigame.fish_velocity * dt;   // Apply the velocity to position of rectangle fish
    
    if(player->minigame.fish_pos < 50)                              // Min Bottom UI
        player->minigame.fish_pos = 50;
    if(player->minigame.fish_pos > 200)                             // Max Top UI
        player->minigame.fish_pos = 200;
}
