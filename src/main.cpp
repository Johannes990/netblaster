#include "../include/game.hpp"
#include "raylib.h"


int main(void) {
    const int SCREEN_WIDTH = 600;
    const int SCREEN_HEIGHT = 400;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raylib first window");
    Game game = Game();
    game.initCamera();
    game.initColumns();
    DisableCursor();

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // update
        game.update();

        // draw
        BeginDrawing();
        BeginMode3D(game.getCamera());
            game.draw();
            ClearBackground(RAYWHITE);
        EndMode3D();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
