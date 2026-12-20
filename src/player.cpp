#include "../include/player.hpp"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"


void Player::initialize() {
    this->direction = Vector3{ 0.0f, 0.0f, -1.0f };
    this->position = Vector3{ 0.0f, 0.0f, 0.0f };
    this->right = Vector3{ 1.0f, 0.0f, 0.0f };
    this->up = Vector3{ 0.0f, 1.0f, 0.0f };
    this->speed = 1.0;
    this->yaw = 0.0;
    this->pitch = 0.0;
    this->visual_yaw = this->yaw;
    this->visual_pitch = this->pitch;
    this->size = Vector3{ PLAYER_SHORT_LENGTH, PLAYER_SHORT_LENGTH, PLAYER_LONG_LENGTH };
    this->color = Color{200, 255, 155, 255};
}

void Player::update(float dt) {
    Vector2 md = GetMouseDelta();
    this->yaw += md.x * LOOK_SENSITIVITY_X;
    this->pitch -= md.y * LOOK_SENSITIVITY_Y;
    float clamp_amount = 89.0 * DEG2RAD;
    this->pitch = Clamp(this->pitch, -clamp_amount, clamp_amount);
    this->direction = Vector3{
        sinf(this->yaw) * cosf(this->pitch),
        sinf(this->pitch),
        -cosf(this->yaw) * cosf(this->pitch)
    };
    this->right = { cosf(this->yaw), 0.0f, sinf(this->yaw) };
    this->up = Vector3Normalize(Vector3CrossProduct(this->right, this->direction));
    float alpha = 1.0f - expf(-ORIENTATION_ALIGN_RATE * dt);
    this->visual_yaw += (this->yaw - this->visual_yaw) * alpha;
    this->visual_pitch += (this->pitch - this->visual_pitch) * alpha;
}

void Player::move(Vector3 input, float dt) {
    Vector3 delta = Vector3Add(
        Vector3Add(Vector3Scale(this->right, input.x), Vector3Scale(this->up, input.y)),
        Vector3Scale(this->direction, input.z)
    );
    if (Vector3Length(delta) > 1.0) {
        delta = Vector3Normalize(delta);
    }
    this->position = Vector3Add(this->position, Vector3Scale(delta, dt * MOVE_SPEED));
}

void Player::draw() {
    // DrawCubeV(this->position, this->size, this->color);
    // DrawCylinderEx(
    //     Vector3Subtract(this->position, this->size),
    //     Vector3Add(this->position, this->size),
    //     this->size.x,
    //     this->size.x,
    //     6,
    //     this->color
    // );
    rlPushMatrix();
    rlTranslatef(this->position.x, this->position.y, this->position.z);
    rlRotatef(-this->visual_yaw * RAD2DEG, 0.0f, 1.0f, 0.0f);   // yaw around world Y
    rlRotatef(this->visual_pitch * RAD2DEG, 1.0, 0.0f, 0.0f);   // pitch around local X
    DrawCubeV(Vector3{ 0.0f, 0.0f, 0.0f }, this->size, this->color);
    rlPopMatrix();
}

void Player::translate(const Vector3 newPosition, const float dt) {
    float velocity = dt * this->speed;
    this->position = Vector3Add(this->position, newPosition);
}
