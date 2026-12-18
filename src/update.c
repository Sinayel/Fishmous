#include "../include/include.h"

void update(t_player *player)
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
    if(IsKeyDown(KEY_D))
        dir.x += 1;

    // Normalize: a diagonal (1, 1) has a length of ~1.41, bring it back to 1
    // so the player goes at the same speed in every direction
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    player->velocity = 0;
    if(len > 0)
    {
        player->pos.x += dir.x / len * player->speed * time;
        player->pos.y += dir.y / len * player->speed * time;
        player->velocity = player->speed;
    }
    if (player->fishing_rod.wait_after_fishing > 0)                 // Cooldown after a catch
        player->fishing_rod.wait_after_fishing -= time;
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && player->fishing_rod.wait_after_fishing <= 0)
        player->fishing_rod.is_throwing += time * THROWING_SPEED;
    else{
        player->fishing_rod.is_throwing -= time * THROWING_SPEED;
    }

    if (player->fishing_rod.is_throwing > 200)
        player->fishing_rod.is_throwing = 200;
    if (player->fishing_rod.is_throwing < 0)
        player->fishing_rod.is_throwing = 0;
    printf("throwing speed : %f\n", player->fishing_rod.is_throwing);
}

void update_throw_hook(t_player *player)
{
    // Waiting for a bite: checked every frame (not only on the frame the mouse is released)
    if(player->fishing_rod.is_fishing && player->fishing_rod.wait_for_fish > 0){
        player->fishing_rod.wait_for_fish -= GetFrameTime();
        if(player->fishing_rod.wait_for_fish <= 0){         // A fish bites: start the mini-game
            player->fishing_rod.catch_timer = CATCH_TIMER;
            player->fishing_rod.fish_life = 100;
        }
    }
    if(player->fishing_rod.wait_after_fishing > 0)                  // Can't throw during the cooldown
        return;
    if(player->fishing_rod.catch_timer > 0 && player->fishing_rod.fish_life > 0)
        return;                                             // Can't throw during the mini-game
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        player->fishing_rod.is_fishing = false;           // Reel in: cancel the wait
        player->fishing_rod.wait_for_fish = 0;
        return;
    }
    if(!IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        return;

    player->fishing_rod.hook_pos.x = player->pos.x;
    player->fishing_rod.wait_for_fish = 0;                  // Short/medium throw: no fish
    if(player->fishing_rod.is_throwing <= 73){
        player->fishing_rod.hook_pos.y = player->pos.y - GetRandomValue(80, 150);
        player->fishing_rod.hook_pos.x = player->pos.x + GetRandomValue(-10, 10);
    }    
    else if(player->fishing_rod.is_throwing <= 146){
        player->fishing_rod.hook_pos.y = player->pos.y - GetRandomValue(150, 200);
        player->fishing_rod.hook_pos.x = player->pos.x + GetRandomValue(-10, 10);
    }
    else{
        player->fishing_rod.hook_pos.y = player->pos.y - GetRandomValue(200, 300);
        player->fishing_rod.hook_pos.x = player->pos.x + GetRandomValue(-10, 10);
        // Wait
        player->fishing_rod.wait_for_fish = 5.0;
    }
    player->fishing_rod.is_fishing = true;                  // Bobber is in the water
}

// "Bot" for the rectangle to aim, it choice a value between -2, 2 and it multiply by his SPEED value
// To choose if it goes up/little/big, down, stay
void update_fish(t_player *player)
{   
    t_fishing_rod *fishing_rod = &player->fishing_rod;
    float dt = GetFrameTime();
    fishing_rod->fish_timer -= dt;
    fishing_rod->fish_life -= dt * LIFE_FISH_SPEED;

    if(hover_rectangle(*player))
        fishing_rod->catch_timer -= dt;
    if(fishing_rod->catch_timer <= 0 || fishing_rod->fish_life <= 0)  // Fish caught or escaped: wait 3sec
    {
        fishing_rod->wait_after_fishing = 3.0;
        fishing_rod->is_fishing = false;
        if(fishing_rod->catch_timer <= 0)
            fishing_rod->is_catch++;
    }
    if (fishing_rod->fish_timer <= 0)
    {
        int old_velocity = fishing_rod->fish_velocity;
        fishing_rod->fish_velocity = GetRandomValue(-2, 2) * FISH_SPEED;   // 5 Possibilité descend, un peu, beaucoup/monte, un peu, beaucoup/attend
        while(fishing_rod->fish_velocity == old_velocity)                           // Reroll if there is a same value of previous velocity
            fishing_rod->fish_velocity = GetRandomValue(-2, 2) * FISH_SPEED;
        fishing_rod->fish_timer = GetRandomValue(2, 6) / 10.0f;           // ~0.3-0.8sec
    }
    fishing_rod->fish_pos += fishing_rod->fish_velocity * dt;   // Apply the velocity to position of rectangle fish
    
    if(fishing_rod->fish_pos < 50)                              // Min Bottom UI
        fishing_rod->fish_pos = 50;
    if(fishing_rod->fish_pos > 200)                             // Max Top UI
        fishing_rod->fish_pos = 200;
}
