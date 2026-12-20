#include <chrono>
#include <cstdlib>
#include <string>

#include "raylib.h"

#include "../include/game.hpp"
#include "../include/game_camera.hpp"


constexpr int SCREEN_WIDTH = 1500;
constexpr int SCREEN_HEIGHT = 1000;

#if defined(PERF_MEASURE)
#include <array>

#include "raymath.h"

constexpr int HISTORY_SIZE = 300;
constexpr int PERF_BOX_HEIGHT = 300;
constexpr int PERF_BOX_WIDTH = 450;
constexpr int PERF_BOX_O_X = SCREEN_WIDTH - PERF_BOX_WIDTH;
constexpr int PERF_BOX_O_Y = SCREEN_HEIGHT - PERF_BOX_HEIGHT;
constexpr Color PERF_BOX_BORDER_COLOR = DARKGREEN;
constexpr Color PERF_BOX_COLOR = DARKGRAY;
constexpr Color PERF_GRAPH_COLOR = RED;
constexpr int PERF_MEASURE_COUNT = 3;
constexpr int PERF_GRAPH_HEIGHT = PERF_BOX_HEIGHT / PERF_MEASURE_COUNT;

float max_frame_time = 0.00001;
float max_update_time = 0.00001;
float max_draw_time = 0.00001;

bool full_buffer = false;
std::array<float, HISTORY_SIZE> frame_times{};
std::array<float, HISTORY_SIZE> update_times{};
std::array<float, HISTORY_SIZE> draw_times{};

int next_idx = 0;
std::chrono::time_point<std::chrono::system_clock> start;

void drawPerfGraphs() {
    float frame_time_sum = 0.0;
    float update_time_sum = 0.0;
    float draw_time_sum = 0.0;
    constexpr int padding = 3;
    constexpr int label_width = 140;

    DrawRectangle(PERF_BOX_O_X, PERF_BOX_O_Y,
                  PERF_BOX_WIDTH, PERF_BOX_HEIGHT, PERF_BOX_COLOR);
    DrawRectangleLines(PERF_BOX_O_X, PERF_BOX_O_Y,
                       PERF_BOX_WIDTH, PERF_BOX_HEIGHT, PERF_BOX_BORDER_COLOR);

    const std::array<const char*, PERF_MEASURE_COUNT> labels = {
        "Frame", "Update", "Draw"
    };
    const std::array<const std::array<float, HISTORY_SIZE>*, PERF_MEASURE_COUNT> histories = {
        &frame_times, &update_times, &draw_times
    };
    const std::array<float, PERF_MEASURE_COUNT> maxima = {
        max_frame_time, max_update_time, max_draw_time
    };

    for (int i = 0; i < HISTORY_SIZE; i++) {
        frame_time_sum += frame_times[i];
        draw_time_sum += draw_times[i];
        update_time_sum += update_times[i];
    }

    float avg_frame_time = frame_time_sum / (float)next_idx;
    float avg_draw_time = draw_time_sum / (float)next_idx;
    float avg_update_time = update_time_sum / (float)next_idx;
    if (full_buffer) {
        avg_frame_time = frame_time_sum / (float)HISTORY_SIZE;
        avg_draw_time = draw_time_sum / (float)HISTORY_SIZE;
        avg_update_time = update_time_sum / (float)HISTORY_SIZE;
    }

    for (int graph = 0; graph < PERF_MEASURE_COUNT; ++graph) {
        const int graph_top = PERF_BOX_O_Y + graph * PERF_GRAPH_HEIGHT;
        const int graph_bottom = graph_top + PERF_GRAPH_HEIGHT;
        const int plot_top = graph_top + padding;
        const int plot_bottom = graph_bottom - padding;
        const int plot_height = plot_bottom - plot_top;
        const float max_time = maxima[graph] > 0.0f ? maxima[graph] : 0.00001f;

        if (graph > 0) {
            DrawLine(PERF_BOX_O_X, graph_top,
                     PERF_BOX_O_X + PERF_BOX_WIDTH, graph_top,
                     PERF_BOX_BORDER_COLOR);
        }

        DrawText(TextFormat("%s max: %.2f ms", labels[graph], max_time),
                 PERF_BOX_O_X + PERF_BOX_WIDTH - label_width,
                 graph_top + 4, 10, WHITE);


        int previous_x = 0;
        int previous_y = 0;
        int marker_x = 0;
        int marker_y = 0;

        for (int i = 0; i < HISTORY_SIZE; ++i) {
            // next_idx is the next slot to be written, so it is the oldest sample.
            const int sample_idx = (next_idx + i) % HISTORY_SIZE;
            const float value = (*histories[graph])[sample_idx];
            const float fraction = Clamp(value / max_time, 0.0f, 1.0f);

            const int x = PERF_BOX_O_X +
                i * (PERF_BOX_WIDTH - 1) / (HISTORY_SIZE - 1);
            const int y = plot_bottom -
                static_cast<int>(fraction * plot_height);

            if (i > 0) {
                DrawLine(previous_x, previous_y, x, y, PERF_GRAPH_COLOR);
            }

            previous_x = x;
            previous_y = y;
            marker_x = x;
            marker_y = y;
        }

        DrawCircle(marker_x, marker_y, 3, WHITE);
    }

    DrawText(TextFormat("average frame time: %f", avg_frame_time), PERF_BOX_O_X + padding, PERF_BOX_O_Y + padding, 10, WHITE);
    DrawText(TextFormat("average update time: %f", avg_update_time), PERF_BOX_O_X + padding, PERF_BOX_O_Y + padding + PERF_GRAPH_HEIGHT, 10, WHITE);
    DrawText(TextFormat("average draw time: %f", avg_draw_time), PERF_BOX_O_X + padding, PERF_BOX_O_Y + padding + PERF_GRAPH_HEIGHT * 2, 10, WHITE);
}

#endif

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "3d game");
    Game game = Game{};
    game.initialize(SCREEN_WIDTH, SCREEN_HEIGHT);
    GameCamera game_camera = GameCamera{};
    game_camera.initialize();
    DisableCursor();

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        #if defined(PERF_MEASURE)
        float frame_time = GetFrameTime() * 1000.0;
        frame_times[next_idx] = frame_time;
        if (frame_time > max_frame_time) {
            max_frame_time = frame_time;
        }
        start = std::chrono::system_clock::now();
        #endif
        // update
        game.update();
        game_camera.update(game.player.position, game.player.direction, game.player.up);

        #if defined(PERF_MEASURE)
        float update_time = (float)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now() - start).count() / 1000.0f;
        update_times[next_idx] = update_time;
        if (update_time > max_update_time) {
            max_update_time = update_time;
        }
        #endif

        // draw
        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode3D(game_camera.camera);

            #if defined(PERF_MEASURE)
            start = std::chrono::system_clock::now();
            #endif

            game.draw3D();

            #if defined(PERF_MEASURE)
            float draw_time = (float)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now() - start).count() / 1000.0f;
            draw_times[next_idx] = draw_time;
            if (draw_time > max_draw_time) {
                max_draw_time = draw_time;
            }
            #endif

        EndMode3D();

        game.drawOverlay();

        #if defined(PERF_MEASURE)
        if (next_idx == HISTORY_SIZE - 1) {
            full_buffer = true;
        }
        next_idx = (next_idx + 1) % HISTORY_SIZE;
        drawPerfGraphs();
        #endif

        EndDrawing();
    }

    // release resources
    game.unload();

    CloseWindow();

    return 0;
}
