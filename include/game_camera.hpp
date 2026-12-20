#ifndef DIM3_GAME_CAMERA_HPP_H_
#define DIM3_GAME_CAMERA_HPP_H_

#include "raylib.h"
#include "rcamera.h"


struct CameraProperties {
    float distance;
    float height_offset;
    float target_forward_offset;
    float target_up_offset;

    void initialize() {
        distance = 8.0;
        height_offset = -0.9;
        target_forward_offset = 10.0;
        target_up_offset = 1.1;
    }
};

struct GameCamera {
    CameraProperties camera_properties;
    CameraMode mode;
    Camera camera;

    void initialize();
    void update(Vector3 player_pos, Vector3 player_forward, Vector3 player_up);
};

#endif  // DIM3_GAME_CAMERA_HPP_H_
