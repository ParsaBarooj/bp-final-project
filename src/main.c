#include "raylib.h"
#include "map.h"
#include "player.h"
#include "raycaster.h"
#include <stdio.h>
typedef enum
{
    VIEW_2D,
    VIEW_3D,
} ViewModes;

typedef enum
{
    PLAY,
    EDIT,
} GameState;
int main(void)
{
    InitWindow(600, 600, "game project");

    ViewModes currentView = VIEW_2D;
    GameState currentState = PLAY;

    SetTargetFPS(60);

    Player player1;
    InitPlayer(&player1);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_M))
        {
            currentView = (currentView == VIEW_2D) ? VIEW_3D : VIEW_2D;
        }
        if (IsKeyPressed(KEY_U))
        {
            currentState = (currentState == PLAY) ? EDIT : PLAY;
        }
        if (IsKeyPressed(KEY_T))
        {
            SaveMapBinary("map.bin");
        }
        if (IsKeyPressed(KEY_L))
        {
            LoadMapBinary("map.bin");
        }

        UpdatePlayer(&player1);
        BeginDrawing();

        ClearBackground(BLACK);

        if (currentState == PLAY)
        {

            if (currentView == VIEW_2D)
            {

                DrawSimpleMap();

                DrawPlayer(&player1);
            }
            else
            {
                Render3DView(&player1);
                DrawMinimap(&player1);
            }
        }
        else
        {
            DrawEditMap();
            HandleMapEditing();
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}