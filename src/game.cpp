#include "raylib.h"
#include "raymath.h"

#include "../include/game.hpp"


void Game::initialize() {
    this->net = Net{};
    this->net.initialize(ROOM_SIDE_LENGTH);
    this->bullets = Bullets{};
    this->bullets.initialize();
    this->player = Player{};
    this->player.initialize();
    this->overlay = Overlay{};
    this->overlay.initialize();
}

void Game::handleKeyboardInput() {
    Vector3 direction{0};
    float frameTime = GetFrameTime();
    if (IsKeyPressed(KEY_W)) {
        direction.y = 1.0;
    }
    if (IsKeyPressed(KEY_S)) {
        direction.y = -1.0;
    }
    if (IsKeyPressed(KEY_A)) {
        direction.x = 1.0;
    }
    if (IsKeyPressed(KEY_D)) {
        direction.x = -1.0;
    }
    this->player.translate(direction, frameTime);
}

void Game::handleMouseInput() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector3 direction = Vector3Subtract(camera.camera.target, camera.camera.position);
        this->bullets.addBullet(camera.camera.position, direction);
    }

    const float MOUSE_WHEEL_TO_FOVY = 1.0f;

    float wheel = GetMouseWheelMove();
    if (wheel == 0.0f) return;

    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {
        camera.camera.fovy -= wheel * MOUSE_WHEEL_TO_FOVY;
        camera.camera.fovy = Clamp(camera.camera.fovy, 15.0f, 90.0f);

        return;
    }

    Vector3 offset = Vector3Subtract(camera.camera.position, camera.camera.target);
    float distance = Vector3Length(offset);

    if (distance > 0.005f) {
        float newDistance =
            distance - wheel * CAMERA_SPEED_WHILE_MOUSE_SCROLL;
        newDistance = fmaxf(newDistance, CAMERA_DISTANCE_CLOSE_LIMIT);

        camera.camera.position = Vector3Add(
            camera.camera.target,
            Vector3Scale(offset, newDistance / distance)
        );
    }
}

void Game::update() {
    this->handleKeyboardInput();
    this->handleMouseInput();
    // this->camera.update();
    Vector3 player_pos = player.position;
    Vector3 newCameraPos = Vector3{ player_pos.x, player_pos.y, player_pos.z - 2.0f};
    this->camera.camera.position = newCameraPos;
    this->bullets.update(ROOM_SIDE_LENGTH / 2);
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

void Game::drawPlayerTarget(int centerX, int centerY) {
    DrawCircle(centerX, centerY, this->overlay.inner_radius, this->overlay.inner_color);
    DrawCircleLines(centerX, centerY, this->overlay.outer_radius, this->overlay.outer_color);

    int half_crosshair_height = this->overlay.crosshair_height / 2;
    int half_crosshair_width = this->overlay.crosshair_width / 2;
    Vector2 horizontal_start = Vector2 {(float)centerX, (float)centerY - half_crosshair_height};
    Vector2 horizontal_end = Vector2 {(float)centerX, (float)centerY + half_crosshair_height};
    Vector2 vertical_start = Vector2 {(float)centerX - half_crosshair_width, (float)centerY};
    Vector2 vertical_end = Vector2 {(float)centerX + half_crosshair_width, (float)centerY};
    DrawLineEx(horizontal_start, horizontal_end, this->overlay.crosshair_line_thickness, this->overlay.crosshair_color);
    DrawLineEx(vertical_start, vertical_end, this->overlay.crosshair_line_thickness, this->overlay.crosshair_color);
}

void Game::drawOverlay(int centerX, int centerY) {
    this->drawPlayerTarget(centerX, centerY);
}
