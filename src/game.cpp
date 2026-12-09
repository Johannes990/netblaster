#include <chrono>

#include "raylib.h"
#include "raymath.h"

#include "../include/game.hpp"
#include "./utils.cpp"

void Game::initCamera() {
    camera_ = { 0 };
    camera_.position = { 0.0f, 2.0f, 4.0f };
    camera_.target = { 0.0f, 2.0f, 0.0f };

    camera_.up = { 0.0f, 1.0f, 0.0f };          // camera up vector - rotation towards target
    camera_.fovy = 60.0f;
    camera_.projection = CAMERA_PERSPECTIVE;

    cameraMode_ = CAMERA_FREE;
}

void Game::initColumns() {
    for (int i = 0; i < MAX_COLS; i++) {
        heights_[i] = (float)GetRandomValue(1, 12);
        positions_[i] = { (float)GetRandomValue(-15, 15), heights_[i] / 2.0f, (float)GetRandomValue(-15, 15) };
        colors_[i] = { (unsigned char)GetRandomValue(20, 255), (unsigned char)GetRandomValue(50, 100), 30, 255};
    }
}

void Game::handleKeyboardInput() {
    if (IsKeyPressed(KEY_ONE)) {
        cameraMode_ = CAMERA_FREE;
        camera_.up = { 0.0f, 1.0f, 0.0f };  // reset roll
    }
}

void Game::handleMouseInput() {

    const float MOUSE_WHEEL_TO_FOVY = 1.0f;

    float wheel = GetMouseWheelMove();
    if (wheel == 0.0f) return;

    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {
        camera_.fovy -= wheel * MOUSE_WHEEL_TO_FOVY;
        camera_.fovy = Clamp(camera_.fovy, 15.0f, 90.0f);

        return;
    }

    Vector3 offset = Vector3Subtract(camera_.position, camera_.target);
    float distance = Vector3Length(offset);


    if (distance > 0.005f) {
        float newDistance =
            distance - wheel * CAMERA_SPEED_WHILE_MOUSE_SCROLL;
        newDistance = fmaxf(newDistance, CAMERA_DISTANCE_CLOSE_LIMIT);

        camera_.position = Vector3Add(
            camera_.target,
            Vector3Scale(offset, newDistance / distance)
        );
    }
}

void Game::update() {
    this->handleKeyboardInput();
    this->handleMouseInput();

    UpdateCamera(&camera_, cameraMode_);
}

void Game::drawCubes() {
    for (int i = 0; i < MAX_COLS; i++) {
        DrawCube(positions_[i], 2.0f, heights_[i], 2.0f, colors_[i]);
        DrawCubeWires(positions_[i], 2.0f, heights_[i], 2.0f, MAROON);
    }

    // draw player cube
    DrawCube(camera_.target, 0.5f, 0.5f, 0.5f, PURPLE);
    DrawCubeWires(camera_.target, 0.5f, 0.5f, 0.5f, DARKPURPLE);
}

void Game::drawRoom() {
    DrawCubeWiresV(
        { 0.0f, 0.0f, -ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, 0.0f, -ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { 0.0f, 0.0f, ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, 0.0f, ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { 0.0f, -ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, -ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { 0.0f, ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { -ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { -ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
}

void Game::drawNodes() {
    auto now = std::chrono::system_clock::now();
    if (now - start_time_ > std::chrono::seconds(2)) {
        Vector3 min = Vector3 { 10.0, 10.0, 10.0 };
        Vector3 max = Vector3 { 50.0, 50.0, 50.0 };

        Vector3 start = randBoundedVec3(min, max);
        Vector3 end = randBoundedVec3(min, max);

        DrawLine3D(start, end, WHITE);
    }
}

void Game::draw() {
    this->drawRoom();
    this->drawCubes();
    this->drawNodes();
}
