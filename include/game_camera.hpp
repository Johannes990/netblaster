#ifndef DIM3_GAME_CAMERA_HPP_H_
#define DIM3_GAME_CAMERA_HPP_H_

#include "raylib.h"
#include "rcamera.h"


struct CameraProperties {
    float camera_move_speed;
    float camera_rotation_speed;
    float camera_orbital_speed;
    float camera_pan_speed;
    float camera_mouse_sensitivity;

    void initialize() {
        camera_move_speed = 14.0;
        camera_rotation_speed = 1.0;
        camera_orbital_speed = 1.0;
        camera_pan_speed = 0.1;
        camera_mouse_sensitivity = 0.00333;
    }
};

class GameCamera {
public:
    GameCamera(): camera_properties_() {
        camera_properties_.initialize();
        mode_ = CAMERA_FREE;
    }

    Camera camera;

    void initialize();
    void update();
    // Camera getCamera() { return camera_; }
private:
    CameraProperties camera_properties_;
    CameraMode mode_;
};

#endif  // DIM3_GAME_CAMERA_HPP_H_
