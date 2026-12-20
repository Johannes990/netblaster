#ifndef DIM3_BULLETS_HPP_H_
#define DIM3_BULLETS_HPP_H_

#include "raylib.h"
#include "player.hpp"

#define MAX_BULLETS             100
#define PLAYER_BULLET_SPEED     100
#define ENEMY_BULLET_SPEED      250


enum BulletType {
    FRIENDLY = 0,
    ENEMY,
    NONE,
};

struct BulletProperties {
    float impact_time;
    Color tracer_color;
    Color bullet_color;
    Color impact_color;
    float radius;
    int tracer_line_width;

    void initialize() {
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
    BulletType types[MAX_BULLETS] = {};

    void initialize();
    void update(int half_room_size, float dt, const Player player);
    void addBullet(Vector3 location, Vector3 direction, BulletType type);
    void draw();
    bool collisionWithRoom(Vector3 location, int room_size);
    bool segmentHitsPlayer(Vector3 from, Vector3 to, const Player& player);
    bool segmentHitsBox(Vector3 a, Vector3 b, Vector3 size);
};

#endif  // DIM3_BULLETS_HPP_H_
