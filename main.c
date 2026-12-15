#include "raylib.h"

int main(void) {
    InitWindow(600, 700, "Tetris C - Test");
    SetTargetFPS(60);

    // WindowShouldClose() zwraca true po kliknięciu X albo wciśnięciu ESC
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){ 18, 18, 24, 255 });
        DrawText("Dziala! Wcisnij ESC lub kliknij X", 80, 320, 22, WHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}