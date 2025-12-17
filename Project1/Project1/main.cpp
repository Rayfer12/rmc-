#include "raylib.h"
#include "Entity.h"
#include "Screen.h"

int main()
{
    InitWindow(1200, 645, "Game");
    SetTargetFPS(999999);

    Player player({ 1000, 500 });
    Boss boss({ 600, 300 });

    int screen = 0;

    // FPS tracking (per-second average)
    float fpsTimer = 0.0f;
    int fpsFrames = 0;
    int avgFPS = 0;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Update FPS counters
        fpsTimer += dt;
        fpsFrames++;

        if (fpsTimer >= 1.0f)
        {
            avgFPS = fpsFrames;
            fpsFrames = 0;
            fpsTimer = 0.0f;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        // FPS display (top-right)
        int screenWidth = GetScreenWidth();

        DrawText(TextFormat("FPS: %d", GetFPS()),
            screenWidth - 120, 10, 20, GREEN);

        DrawText(TextFormat("AVG: %d", avgFPS),
            screenWidth - 120, 35, 20, YELLOW);

        // Game screens
        if (screen == 0)
            screen = game_play(dt, player, boss);
        else if (screen == 1)
            screen = game_over(player, boss);
        else if (screen == 2)
            screen = game_win(player, boss);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
