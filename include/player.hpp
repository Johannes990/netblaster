#ifndef DIM3_PLAYER_HPP_H_
#define DIM3_PLAYER_HPP_H_

#include "raylib.h"
#include "raymath.h"


struct Player {
    Vector3 position;
    Vector3 direction;
    float speed;
    Vector3 size;
    Color color;

    void initialize();
    void update();
    void draw();
    void translate(const Vector3 newPosition, const float dt);
};

#endif  // DIM3_PLAYER_HPP_H_
