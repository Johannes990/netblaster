#include "../include/bullets.hpp"
#include "raylib.h"
#include "raymath.h"


void Bullets::update(int half_room_size) {
    float frameTime = GetFrameTime();
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (this->impact_time_[i] > 0.0) {
            this->impact_time_[i] -= frameTime;
        }

        if (!this->alive_[i]) {
            continue;
        }

        if (collisionWithRoom(this->current_positions_[i], half_room_size)) {
            TraceLog(LOG_INFO, "bullet %d impacted the wall", i);
            this->alive_[i] = false;
            this->impact_time_[i] = this->bullet_properties_.impact_time;
            continue;
        }

        this->previous_positions_[i] = this->current_positions_[i];
        this->current_positions_[i] = Vector3{
            this->current_positions_[i].x + (this->directions_[i].x * this->bullet_properties_.speed),
            this->current_positions_[i].y + (this->directions_[i].y * this->bullet_properties_.speed),
            this->current_positions_[i].z + (this->directions_[i].z * this->bullet_properties_.speed)
        };
    }
}

void Bullets::addBullet(Vector3 location, Vector3 direction) {
    this->alive_idx_ += 1;

    if (alive_idx_ >= MAX_BULLETS) {
        alive_idx_ = 0;
    }

    if (alive_idx_ < 0) {
        return;
    }

    this->alive_[alive_idx_] = true;
    this->current_positions_[alive_idx_] = location;
    float direction_length = Vector3Length(direction);
    Vector3 normalized = Vector3{direction.x / direction_length, direction.y / direction_length, direction.z / direction_length};
    this->directions_[alive_idx_] = normalized;
}

void Bullets::draw() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!this->alive_[i] && this->impact_time_[i] <= 0.0) {
            continue;
        }

        if (this->impact_time_[i] > 0.0) {
            DrawSphere(this->current_positions_[i], 16, this->bullet_properties_.impact_color);
        }

        DrawSphere(this->current_positions_[i], this->bullet_properties_.radius, this->bullet_properties_.bullet_color);
        DrawLine3D(this->current_positions_[i], this->previous_positions_[i], this->bullet_properties_.tracer_color);
    }
}

bool Bullets::collisionWithRoom(Vector3 location, int room_size) {
    return (location.x - this->bullet_properties_.radius) <= -room_size ||
        (location.x + this->bullet_properties_.radius) >= room_size ||
        (location.y - this->bullet_properties_.radius) <= -room_size ||
        (location.y + this->bullet_properties_.radius) >= room_size ||
        (location.z - this->bullet_properties_.radius) <= -room_size ||
        (location.z + this->bullet_properties_.radius) >= room_size;
}
