#include "../include/game_camera.hpp"
#include "raylib.h"


void GameCamera::initialize() {
    this->camera_properties.initialize();
    this->mode = CAMERA_FREE;
    this->camera = { 0 };
    this->camera.position = { 0.0f, 2.0f, 4.0f };
    this->camera.target = { 0.0f, 2.0f, 0.0f };

    this->camera.up = { 0.0f, 1.0f, 0.0f };          // camera up vector - rotation towards target
    this->camera.fovy = 60.0f;
    this->camera.projection = CAMERA_PERSPECTIVE;
}

void GameCamera::update(Vector3 player_pos, Vector3 player_dir) {
    Vector3 newCameraPos = Vector3{ player_pos.x, player_pos.y, player_pos.z - 2.0f};
    this->camera.position = newCameraPos;
    this->camera.target = player_dir;
}
