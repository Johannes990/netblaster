#ifndef DIM3_PLAYER_HPP_H_
#define DIM3_PLAYER_HPP_H_

#include "raylib.h"
#include "raymath.h"


#define LOOK_SENSITIVITY_X      0.001f
#define LOOK_SENSITIVITY_Y      0.001f
#define FORWARD_MOVE_SPEED      25.0f
#define SIDEWAYS_MOVE_SPEED     5.0f
#define ORIENTATION_ALIGN_RATE  8.0f
#define PLAYER_LONG_LENGTH      2.0f
#define PLAYER_SHORT_LENGTH     0.5f

struct Player {
    Vector3 position;
    Vector3 direction;
    Vector3 right;
    Vector3 up;
    float speed;
    float yaw;
    float pitch;
    float visual_yaw;
    float visual_pitch;
    Vector3 size;
    Color color;

    void initialize();
    void update(float dt);
    void draw();
    void move(Vector3 local_input, float dt);
};

#endif  // DIM3_PLAYER_HPP_H_
