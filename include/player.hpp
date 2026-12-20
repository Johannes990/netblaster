#ifndef DIM3_PLAYER_HPP_H_
#define DIM3_PLAYER_HPP_H_

#include "raylib.h"
#include "raymath.h"


#define LOOK_SENSITIVITY_X      0.001f
#define LOOK_SENSITIVITY_Y      0.001f
#define MOVE_SPEED              5.0

struct Player {
    Vector3 position;
    Vector3 direction;
    Vector3 right;
    Vector3 up;
    float speed;
    float yaw;
    float pitch;
    Vector3 size;
    Color color;

    void initialize();
    void update();
    void draw();
    void move(Vector3 local_input, float dt);
    void translate(const Vector3 newPosition, const float dt);
};

#endif  // DIM3_PLAYER_HPP_H_
