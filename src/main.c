#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int main(void)
{
    InitWindow(1280, 720, "Bad Jam 2");

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(GRAY);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
