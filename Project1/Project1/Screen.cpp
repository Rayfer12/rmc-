#include "Screen.h"
#include "raylib.h"

int game_play(float dt, Player& player, Boss& boss)
{
    boss.Update(dt, player);
    player.Update(dt, boss.pos);

    boss.Draw();
    player.Draw();

    if (player.health <= 0) return 1;
    if (boss.health <= 0) return 2;

    return 0;
}

int game_over(Player& player, Boss& boss)
{
    DrawText("GAME OVER - CLICK", 400, 300, 30, RED);
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        player.health = 6;
        boss.health = 10;
        return 0;
    }
    return 1;
}

int game_win(Player& player, Boss& boss)
{
    DrawText("YOU WIN - CLICK", 400, 300, 30, GREEN);
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return 0;
    return 2;
}
