#include "../include/game_camera.hpp"
#include "raylib.h"
#include "raymath.h"


void GameCamera::initialize() {
    this->camera_properties.initialize();
    this->mode = CAMERA_FREE;
    this->camera = { 0 };
    this->camera.position = { 0.0f, 0.0f, 0.0f };
    this->camera.target = { 0.0f, 1.0f, 0.0f };

    this->camera.up = { 0.0f, 1.0f, 0.0f };          // camera up vector - rotation towards target
    this->camera.fovy = 63.0f;
    this->camera.projection = CAMERA_PERSPECTIVE;
}

void GameCamera::update(Vector3 player_pos, Vector3 player_forward, Vector3 player_up) {
    this->camera.position = Vector3Subtract(
        player_pos,
        Vector3Add(
            Vector3Scale(player_forward, this->camera_properties.distance),
            Vector3Scale(player_up, this->camera_properties.height_offset)
        )
    );
    this->camera.target = Vector3Add(
        player_pos,
        Vector3Add(
            Vector3Scale(player_forward, this->camera_properties.target_forward_offset),
            Vector3Scale(player_up, this->camera_properties.target_up_offset)
        )
    );
    this->camera.up = player_up;
}
