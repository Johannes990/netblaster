#ifndef DIM3_GAME_HPP_H_
#define DIM3_GAME_HPP_H_

#include <chrono>

#include "bullets.hpp"
#include "game_camera.hpp"
#include "overlay.hpp"
#include "raylib.h"
#include "rcamera.h"
#include "net.hpp"


#define MAX_COLS                            20
#define CAMERA_SPEED_WHILE_MOUSE_SCROLL     0.5f
#define CAMERA_DISTANCE_CLOSE_LIMIT         1.0f
#define ROOM_SIDE_LENGTH                    1000.0f // room is a cube
#define ROOM_WALL_COLOR                     BLACK
#define ROOM_WALL_WIRE_COLOR                DARKGRAY
#define LINE_DRAW_INTERVAL                  3

class Game {
public:
    Game(): net_(ROOM_SIDE_LENGTH), bullets_(), camera() {
        // cameraMode_ = CAMERA_FIRST_PERSON;
        start_time_ = std::chrono::system_clock::now();
        last_line_draw_time_ = std::chrono::system_clock::now();
        net_.initialize();
        overlay_.initialize();
        camera.initialize();
    };

    // void initCamera();

    void handleKeyboardInput();
    void handleMouseInput();
    void update();

    void drawPlayerTarget(int centerX, int centerY);
    void drawRoom();
    void drawNodes();
    void draw3D();
    void drawOverlay(int centerX, int centerY);

    GameCamera camera;

private:
    std::chrono::system_clock::time_point start_time_;
    std::chrono::system_clock::time_point last_line_draw_time_;
    // Camera camera_;
    // int cameraMode_;


    Vector3 min_ = Vector3 { 10.0, 10.0, 10.0 };
    Vector3 max_ = Vector3 { 50.0, 50.0, 50.0 };
    Vector3 start_ = min_;
    Vector3 end_ = max_;

    Net net_;
    Overlay overlay_;
    Bullets bullets_;
};

#endif  // DIM3_GAME_HPP_H_
