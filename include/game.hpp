#ifndef DIM3_GAME_HPP_H_
#define DIM3_GAME_HPP_H_

#include <chrono>

#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"


#define MAX_COLS                            20
#define CAMERA_SPEED_WHILE_MOUSE_SCROLL     0.5f
#define CAMERA_DISTANCE_CLOSE_LIMIT         1.0f
#define ROOM_SIDE_LENGTH                    1000.0f // room is a cube
#define ROOM_WALL_COLOR                     BLACK
#define ROOM_WALL_WIRE_COLOR                DARKGRAY

class Game {
public:
    Game(){
        cameraMode_ = CAMERA_FIRST_PERSON;
        start_time_ = std::chrono::system_clock::now();
    };

    void initCamera();
    void initColumns();

    void handleKeyboardInput();
    void handleMouseInput();
    void update();

    void drawCubes();
    void drawRoom();
    void drawNodes();
    void draw();

    Camera getCamera() { return camera_; }

private:
    std::chrono::system_clock::time_point start_time_;
    Camera camera_;
    int cameraMode_;
    float heights_[MAX_COLS] = { 0 };
    Vector3 positions_[MAX_COLS] = { 0 };
    Color colors_[MAX_COLS] = { 0 };
};

#endif  // DIM3_GAME_HPP_H_
