#ifndef DIM3_PLAYER_HPP_H_
#define DIM3_PLAYER_HPP_H_

#include "raylib.h"
#include "raymath.h"


class Player {
public:
    Player() {}
    void initialize();
    void update();
    void draw();
    void translate(const Vector3 newPosition, const float dt);
    const Vector3 getPosition() const { return position; }
private:
    Vector3 position;
    Vector3 direction;
    float speed;
    Vector3 size;
    Color color;
};

#endif  // DIM3_PLAYER_HPP_H_
