#include <chrono>

#include "raylib.h"
#include "raymath.h"

#include "../include/game.hpp"
#include "../include/utils.hpp"


void Game::initialize(int screen_width, int screen_height) {
    this->turret_shoot_time = std::chrono::system_clock::now();
    this->last_line_draw_time = std::chrono::system_clock::now();
    this->turret_position = randBoundedVec3(this->min, this->max);

    this->net = Net{};
    this->net.initialize(ROOM_SIDE_LENGTH);
    this->bullets = Bullets{};
    this->bullets.initialize();
    this->player = Player{};
    this->player.initialize();
    this->overlay = Overlay{};
    this->overlay.initialize(Vector2{ (float)screen_width / 2, (float)screen_height / 2});
}

void Game::handleKeyboardInput(float dt) {
    Vector3 input{0};
    if (IsKeyDown(KEY_W)) {
        input.z = 1.0;
    }
    if (IsKeyDown(KEY_S)) {
        input.z = -1.0;
    }
    if (IsKeyDown(KEY_D)) {
        input.x = 1.0;
    }
    if (IsKeyDown(KEY_A)) {
        input.x = -1.0;
    }
    if (IsKeyDown(KEY_SPACE)) {
        input.y = 1.0;
    }
    if (IsKeyDown(KEY_LEFT_SHIFT)) {
        input.y = -1.0;
    }
    this->player.move(input, dt);
}

void Game::handleMouseInput() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        float muzzle = this->player.size.z * 0.5f + this->bullets.bullet_properties.radius;
        Vector3 start = Vector3Add(this->player.position, Vector3Scale(this->player.direction, muzzle));
        this->bullets.addBullet(start, player.direction, BulletType::FRIENDLY);
    }
}

void Game::update_turrets() {
    auto now = std::chrono::system_clock::now();

    if (now - turret_shoot_time > std::chrono::milliseconds(TURRET_SHOOT_INTERVAL_MS)) {
        turret_shoot_time = now;
        const float distance = Vector3Length(Vector3Subtract(this->player.position, this->turret_position));
        const float dt = distance / 350.0f;   // 350 - enemy bullet speed
        const float scale = 1.001;
        Vector3 new_location = Vector3Add(Vector3Scale(this->player.velocity, dt * scale), this->player.position);
        Vector3 direction = Vector3Subtract(new_location, this->turret_position);
        // Vector3 direction = Vector3Subtract(this->player.position, this->turret_position);
        this->bullets.addBullet(this->turret_position, direction, BulletType::ENEMY);
    }
}

void Game::update() {
    float dt = GetFrameTime();
    this->player.update(dt);  // called before handleKeyboardInput to get current orientation
    this->handleKeyboardInput(dt);
    this->handleMouseInput();
    this->update_turrets();

    this->bullets.update(ROOM_SIDE_LENGTH / 2, dt, this->player);
}

void Game::drawRoom() {
    DrawCubeWiresV(
        { 0.0f, 0.0f, -ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, 0.0f, -ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { 0.0f, 0.0f, ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, 0.0f, ROOM_SIDE_LENGTH / 2.0f },
        { ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH, 1.0f },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { 0.0f, -ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, -ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { 0.0f, ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { 0.0f, ROOM_SIDE_LENGTH / 2.0f, 0.0f },
        { ROOM_SIDE_LENGTH, 1.0f, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { -ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { -ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
    DrawCubeWiresV(
        { ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_WIRE_COLOR
    );
    DrawCubeV(
        { ROOM_SIDE_LENGTH / 2.0f, 0.0f, 0.0f },
        { 1.0f , ROOM_SIDE_LENGTH, ROOM_SIDE_LENGTH },
        ROOM_WALL_COLOR
    );
}

void Game::drawNodes() {
//     auto now = std::chrono::system_clock::now();
//
//     if (now - last_line_draw_time_ > std::chrono::seconds(LINE_DRAW_INTERVAL)) {
//         start_ = randBoundedVec3(min_, max_);
//         end_ = randBoundedVec3(min_, max_);
//         last_line_draw_time_ = now;
//     }
//
//     DrawLine3D(start_, end_, WHITE);
}

void Game::draw3D() {
    this->drawRoom();
    // this->drawNodes();
    net.drawNet();
    this->bullets.draw();
    this->player.draw();
}

void Game::drawOverlay() {
    this->overlay.draw();
}

void Game::unload() {
    this->net.unload();
}
