#include "../include/player.hpp"
#include "../include/utils.hpp"
#include "raylib.h"
#include "raymath.h"

void Player::initialize() {
    this->direction = Vector3{ 0.0f, 2.0f, 0.0f };
    this->position = Vector3{ 0.0f, 2.0f, 4.0f };
    this->speed = 1.0;
    this->size = Vector3{ 0.5f, 0.5f, 0.5f };
    this->color = Color{200, 255, 155, 255};
}

void Player::update() {
    Vector2 mouse_sensitivity = { 0.001f, 0.001f };
    Vector2 mouseDelta = GetMouseDelta();
    Vector3 addition = { mouseDelta.x * mouse_sensitivity.x, mouseDelta.y * mouse_sensitivity.y, 0.0f };
    this->direction = Vector3Add(this->direction, addition);
    // float dt = GetFrameTime();
    // Vector3 new_position = updatePositionWithDirectionAndSpeed(this->position, this->direction, this->speed);
}

void Player::draw() {
    DrawCubeV(this->position, this->size, this->color);
}

void Player::translate(const Vector3 newPosition, const float dt) {
    float velocity = dt * this->speed;
    this->position = Vector3Add(this->position, newPosition);
}
