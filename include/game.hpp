#ifndef DIM3_GAME_HPP_H_
#define DIM3_GAME_HPP_H_

#include <chrono>

#include "bullets.hpp"
#include "overlay.hpp"
#include "player.hpp"
#include "raylib.h"
#include "net.hpp"


#define MAX_COLS                            20
#define CAMERA_SPEED_WHILE_MOUSE_SCROLL     0.5f
#define CAMERA_DISTANCE_CLOSE_LIMIT         1.0f
#define ROOM_SIDE_LENGTH                    1000.0f // room is a cube
#define ROOM_WALL_COLOR                     BLACK
#define ROOM_WALL_WIRE_COLOR                DARKGRAY
#define LINE_DRAW_INTERVAL                  3
#define TURRET_SHOOT_INTERVAL_MS            250

struct Game {
    void initialize(int screen_width, int screen_height);

    void handleKeyboardInput(float dt);
    void handleMouseInput();
    void update_turrets();
    void update();

    void drawPlayerTarget(int centerX, int centerY);
    void drawRoom();
    void drawNodes();
    void draw3D();
    void drawOverlay();

    void unload();

    std::chrono::system_clock::time_point turret_shoot_time;
    std::chrono::system_clock::time_point last_line_draw_time;

    Vector3 min = Vector3 { 10.0, 10.0, 10.0 };
    Vector3 max = Vector3 { 50.0, 50.0, 50.0 };
    Vector3 start = min;
    Vector3 end = max;
    Vector3 turret_position;

    Net net;
    Overlay overlay;
    Bullets bullets;
    Player player;
};

#endif  // DIM3_GAME_HPP_H_
