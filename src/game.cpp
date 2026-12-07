#include "../include/game.hpp"
#include "raylib.h"

void Game::initCamera() {
    camera_ = { 0 };
    camera_.position = { 0.0f, 2.0f, 4.0f };
    camera_.target = { 0.0f, 2.0f, 0.0f };

    camera_.up = { 0.0f, 1.0f, 0.0f };          // camera up vector - rotation towards target
    camera_.fovy = 60.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
}

void Game::initColumns() {
    for (int i = 0; i < MAX_COLS; i++) {
        heights_[i] = (float)GetRandomValue(1, 12);
        positions_[i] = { (float)GetRandomValue(-15, 15), heights_[i] / 2.0f, (float)GetRandomValue(-15, 15) };
        colors_[i] = { (unsigned char)GetRandomValue(20, 255), (unsigned char)GetRandomValue(50, 100), 30, 255};
    }
}

void Game::getKeyboardInput() {
    if (IsKeyPressed(KEY_ONE)) {
        cameraMode_ = CAMERA_FREE;
        camera_.up = { 0.0f, 1.0f, 0.0f };  // reset roll
    }

    if (IsKeyPressed(KEY_TWO)) {
        cameraMode_ = CAMERA_FIRST_PERSON;
        camera_.up = { 0.0f, 1.0f, 0.0f };  // reset roll
    }

    if (IsKeyPressed(KEY_THREE)) {
        cameraMode_ = CAMERA_THIRD_PERSON;
        camera_.up = { 0.0f, 1.0f, 0.0f };  // reset roll
    }

    if (IsKeyPressed(KEY_FOUR)) {
        cameraMode_ = CAMERA_ORBITAL;
        camera_.up = { 0.0f, 1.0f, 0.0f };  // reset roll
    }

    if (IsKeyPressed(KEY_P)) {
        if (camera_.projection == CAMERA_PERSPECTIVE) {
            // Create isometric view
            cameraMode_ = CAMERA_THIRD_PERSON;
            // target distance is related to render distance in the ortographic projection
            camera_.position = { 0.0f, 2.0f, -100.0f };
            camera_.target = { 0.0f, 2.0f, 0.0f };
            camera_.up = { 0.0f, 1.0f, 0.0f };
            camera_.projection = CAMERA_ORTHOGRAPHIC;
            camera_.fovy = 20.0;    // near plane width in camera ortographic
            CameraYaw(&camera_, -135*DEG2RAD, true);
            CameraPitch(&camera_, -45*DEG2RAD, true, true, false);
        } else if (camera_.projection == CAMERA_ORTHOGRAPHIC) {
            cameraMode_ = CAMERA_THIRD_PERSON;
            camera_.position = { 0.0f, 2.0f, 10.0f };
            camera_.target = { 0.0f, 2.0f, 0.0f };
            camera_.up = { 0.0f, 1.0f, 0.0f };
            camera_.projection = CAMERA_PERSPECTIVE;
            camera_.fovy = 60.0;
        }
    }
}

void Game::getMouseInput() {
    const float MOUSE_WHEEL_TO_FOVY = 1.0;
    float wheel = GetMouseWheelMove();
    camera_.fovy += wheel * MOUSE_WHEEL_TO_FOVY;
}

void Game::update() {
    this->getKeyboardInput();
    this->getMouseInput();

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
    DrawPlane({ 0.0f, 0.0f, 0.0f }, { 32.0f, 32.0f }, LIGHTGRAY);
    DrawCube({ -16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, BLUE);
    DrawCube({ 16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, LIME);
    DrawCube({ 0.0f, 2.5f, 16.0f }, 32.0f, 5.0f ,1.0f, GOLD);
}

void Game::draw() {
    this->drawRoom();
    this->drawCubes();
}
