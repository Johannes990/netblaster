#include "../include/game.hpp"
#include "raylib.h"
#include <chrono>
#include <string>


int main(void) {
    const int SCREEN_WIDTH = 1500;
    const int SCREEN_HEIGHT = 1000;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "3d game");
    Game game = Game();
    game.initCamera();
    auto previous_t = std::chrono::system_clock::now();
    DisableCursor();

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // update
        game.update();

        // draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(game.getCamera());
            game.draw3D();
            auto draw_t = std::chrono::system_clock::now();
            auto duration = draw_t - previous_t;

            auto frame_ms =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    draw_t - previous_t
                ).count();

            previous_t = draw_t;

            std::string frame_time_banner = "frame duration: " + std::to_string(frame_ms) + " ms";

        EndMode3D();

        game.drawOverlay(SCREEN_WIDTH / 2 ,SCREEN_HEIGHT / 2);

        DrawText(frame_time_banner.c_str(), 20, 20, 25, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
