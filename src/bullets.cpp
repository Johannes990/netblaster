#include "../include/bullets.hpp"
#include "../include/utils.hpp"

#include "raylib.h"
#include "raymath.h"


void Bullets::initialize() {
    bullet_properties.initialize();
    alive_idx = -1;
    for (int i = 0; i < MAX_BULLETS; i++) {
        alive[i] = false;
        impact_time[i] = 0.0f;
        types[i] = BulletType::NONE;
    }
}

void Bullets::update(int half_room_size, float dt,
                     const Player player) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (this->impact_time[i] > 0.0) {
            this->impact_time[i] -= dt;
        }

        if (!this->alive[i]) {
            continue;
        }

        if (collisionWithRoom(this->current_positions[i], half_room_size)) {
            this->alive[i] = false;
            this->impact_time[i] = this->bullet_properties.impact_time;
            continue;
        }

        BulletType bullet_type = this->types[i];
        float speed;
        switch (bullet_type) {
            case BulletType::NONE:
                speed = 0.0;
                break;
            case BulletType::FRIENDLY:
                speed = PLAYER_BULLET_SPEED;
                break;
            case BulletType::ENEMY:
                speed = ENEMY_BULLET_SPEED;
                break;
        }

        Vector3 next = updatePositionWithDirectionAndSpeed(this->current_positions[i],
                                                           this->directions[i],
                                                           dt * speed);
        if (bullet_type == BulletType::ENEMY &&
                segmentHitsPlayer(this->current_positions[i], next, player)) {
            this->alive[i] = false;
            this->impact_time[i] = this->bullet_properties.impact_time;
            continue;

        }

        this->previous_positions[i] = this->current_positions[i];
        this->current_positions[i] = next;
    }
}

void Bullets::addBullet(Vector3 location, Vector3 direction, BulletType type) {
    this->alive_idx += 1;

    if (alive_idx >= MAX_BULLETS) {
        alive_idx = 0;
    }

    if (alive_idx < 0) {
        return;
    }

    this->alive[alive_idx] = true;
    this->current_positions[alive_idx] = location;
    float direction_length = Vector3Length(direction);
    Vector3 normalized = Vector3{direction.x / direction_length, direction.y / direction_length, direction.z / direction_length};
    this->directions[alive_idx] = normalized;
    this->types[alive_idx] = type;
}

void Bullets::draw() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!this->alive[i] && this->impact_time[i] > 0.0) {
            DrawSphere(this->current_positions[i], 3.0f, this->bullet_properties.impact_color);
            continue;
        }

        if (this->alive[i]) {
            DrawSphere(this->current_positions[i], this->bullet_properties.radius, this->bullet_properties.bullet_color);
            DrawLine3D(this->current_positions[i], this->previous_positions[i], this->bullet_properties.tracer_color);
        }
    }
}

bool Bullets::collisionWithRoom(Vector3 location, int room_size) {
    return (location.x - this->bullet_properties.radius) <= -room_size ||
        (location.x + this->bullet_properties.radius) >= room_size ||
        (location.y - this->bullet_properties.radius) <= -room_size ||
        (location.y + this->bullet_properties.radius) >= room_size ||
        (location.z - this->bullet_properties.radius) <= -room_size ||
        (location.z + this->bullet_properties.radius) >= room_size;
}

bool Bullets::segmentHitsPlayer(Vector3 from, Vector3 to, const Player& player) {
    Vector3 fa = Vector3Subtract(from, player.position);
    Vector3 fb = Vector3Subtract(to, player.position);

    Vector3 a{
        Vector3DotProduct(fa, player.right),
        Vector3DotProduct(fa, player.up),
        Vector3DotProduct(fa, player.direction)
    };
    Vector3 b{
        Vector3DotProduct(fb, player.right),
        Vector3DotProduct(fb, player.up),
        Vector3DotProduct(fb, player.direction)
    };

    float r = this->bullet_properties.radius;
    Vector3 half{
        player.size.x * 0.5f + r,
        player.size.y * 0.5f + r,
        player.size.z * 0.5f + r
    };

    return segmentHitsBox(a, b, half);
}

bool Bullets::segmentHitsBox(Vector3 a, Vector3 b, Vector3 half) {
    Vector3 d = Vector3Subtract(b, a);
    float tMin = 0.0f;
    float tMax = 1.0f;

    auto slab = [&](float origin, float delta, float extent) {
        if (fabsf(delta) < 1e-6f) {
            return origin >= -extent && origin <= extent;
        }

        float t1 = (-extent - origin) / delta;
        float t2 = ( extent - origin) / delta;
        if (t1 > t2) {
            float tmp = t1;
            t1 = t2;
            t2 = tmp;
        }

        tMin = fmaxf(tMin, t1);
        tMax = fminf(tMax, t2);
        return tMin <= tMax;
    };

    return slab(a.x, d.x, half.x) &&
           slab(a.y, d.y, half.y) &&
           slab(a.z, d.z, half.z);
}
