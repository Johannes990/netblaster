#include "../include/player.hpp"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"


static void inline applyAxisThrust(float& v, float input, float max_speed, float accel, float dt) {
    if (input == 0.0f) {
        return;
    }

    // pushing further in a direction while already at cap does nothing
    if (v * input > 0.0f && fabs(v) >= max_speed) return;

    float new_v = v + input * accel * dt;

    // cap speed at maximum
    if (new_v * input > max_speed) {
        new_v = input * max_speed;
    }

    v = new_v;
}

void Player::initialize() {
    this->mesh_model = LoadModel("assets/test.glb");
    this->direction = Vector3{ 0.0f, 0.0f, -1.0f };
    this->position = Vector3{ 0.0f, 0.0f, 0.0f };
    this->right = Vector3{ 1.0f, 0.0f, 0.0f };
    this->up = Vector3{ 0.0f, 1.0f, 0.0f };
    this->velocity = Vector3{ 0.0f, 0.0f, 0.0f};
    this->yaw = 0.0;
    this->pitch = 0.0;
    this->visual_yaw = this->yaw;
    this->visual_pitch = this->pitch;
    this->size = Vector3{ PLAYER_SHORT_LENGTH, PLAYER_SHORT_LENGTH, PLAYER_LONG_LENGTH };
    this->color = Color{200, 255, 155, 255};
}

void Player::clean() {
    UnloadModel(this->mesh_model);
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
    float vf = Vector3DotProduct(this->velocity, this->direction);
    float vr = Vector3DotProduct(this->velocity, this->right);
    float vu = Vector3DotProduct(this->velocity, this->up);

    float nf = vf, nr = vr, nu = vu;
    applyAxisThrust(nf, input.z, MAX_AXIS_MOVEMENT_SPEED, FORWARD_ACCELERATION, dt);
    applyAxisThrust(nr, input.x, MAX_AXIS_MOVEMENT_SPEED, LATERAL_ACCELERATION, dt);
    applyAxisThrust(nu, input.y, MAX_AXIS_MOVEMENT_SPEED, LATERAL_ACCELERATION, dt);
    this->velocity = Vector3Add(
        this->velocity,
        Vector3Add(
            Vector3Add(
                Vector3Scale(this->right, nr - vr),
                Vector3Scale(this->up, nu - vu)),
            Vector3Scale(this->direction, nf - vf)
        )
    );
    this->position = Vector3Add(this->position, Vector3Scale(this->velocity, dt));
}

void Player::draw() {
    rlPushMatrix();
    rlTranslatef(this->position.x, this->position.y, this->position.z);
    rlRotatef(-this->visual_yaw * RAD2DEG, 0.0f, 1.0f, 0.0f);   // yaw around world Y
    rlRotatef(this->visual_pitch * RAD2DEG, 1.0, 0.0f, 0.0f);   // pitch around local X
    // DrawCubeV(Vector3{ 0.0f, 0.0f, 0.0f }, this->size, this->color);
    DrawModel(this->mesh_model, Vector3{0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
    rlPopMatrix();
}
