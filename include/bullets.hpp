#ifndef DIM3_BULLETS_HPP_H_
#define DIM3_BULLETS_HPP_H_

#include "raylib.h"

#define MAX_BULLETS         100
#define BULLET_SPEED        100

struct BulletProperties {
    float speed;
    float impact_time;
    Color tracer_color;
    Color bullet_color;
    Color impact_color;
    float radius;
    int tracer_line_width;

    void initialize() {
        speed = BULLET_SPEED;
        impact_time = 0.25;
        tracer_color = YELLOW;
        bullet_color = ORANGE;
        impact_color = RED;
        radius = 0.1f;
        tracer_line_width = radius;
    };
};

struct Bullets {
    BulletProperties bullet_properties;
    int alive_idx;
    bool alive[MAX_BULLETS];
    Vector3 current_positions[MAX_BULLETS] = {};
    Vector3 previous_positions[MAX_BULLETS] = {};
    Vector3 directions[MAX_BULLETS] = {};
    float impact_time[MAX_BULLETS] = {};

    void initialize();
    void update(int half_room_size, float dt);
    void addBullet(Vector3 location, Vector3 direction);
    void draw();
    bool collisionWithRoom(Vector3 location, int room_size);
};

#endif  // DIM3_BULLETS_HPP_H_
