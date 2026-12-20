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
    }
}

void Bullets::update(int half_room_size) {
    float frameTime = GetFrameTime();
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (this->impact_time[i] > 0.0) {
            this->impact_time[i] -= frameTime;
        }

        if (!this->alive[i]) {
            continue;
        }

        if (collisionWithRoom(this->current_positions[i], half_room_size)) {
            this->alive[i] = false;
            this->impact_time[i] = this->bullet_properties.impact_time;
            continue;
        }

        this->previous_positions[i] = this->current_positions[i];
        this->current_positions[i] = updatePositionWithDirectionAndSpeed(this->current_positions[i],
                                                                         this->directions[i],
                                                                         frameTime * this->bullet_properties.speed);
    }
}

void Bullets::addBullet(Vector3 location, Vector3 direction) {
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
