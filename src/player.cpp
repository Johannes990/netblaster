#include "../include/player.hpp"
#include "../include/utils.hpp"
#include "raylib.h"
#include "raymath.h"

void Player::initialize() {
    this->direction = Vector3{ 0.0f, 0.0f, -1.0f };
    this->position = Vector3{ 0.0f, 0.0f, 0.0f };
    this->speed = 1.0;
    this->yaw = 0.0;
    this->pitch = 0.0;
    this->size = Vector3{ 0.5f, 0.5f, 0.5f };
    this->color = Color{200, 255, 155, 255};
}

void Player::update() {
    Vector2 md = GetMouseDelta();
    this->yaw += md.x * LOOK_SENSITIVITY_X;
    this->pitch -= md.y * LOOK_SENSITIVITY_Y;
    Clamp(this->pitch, -89.0, 89.0);
    this->direction = Vector3{
        (float) sin(this->yaw) * (float) cos(this->pitch),
        (float) sin(this->pitch),
        (float) -cos(this->yaw) * (float) cos(this->pitch)
    };
}

void Player::move(Vector3 local_input, float dt) {
    Vector3 forward = direction;
    Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, {0.0, 1.0, 0.0}));
    Vector3 up = {0.0, 1.0, 0.0};
    Vector3 delta = {right.x * local_input.x, up.y * local_input.y, forward.z * local_input.z};
    if (Vector3Length(delta) > 1.0) {
        delta = Vector3Normalize(delta);
    }
    this->position += Vector3Scale(delta, dt * MOVE_SPEED);
}

void Player::draw() {
    DrawCubeV(this->position, this->size, this->color);
}

void Player::translate(const Vector3 newPosition, const float dt) {
    float velocity = dt * this->speed;
    this->position = Vector3Add(this->position, newPosition);
}
