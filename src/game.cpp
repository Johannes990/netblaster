#include "raylib.h"
#include "raymath.h"

#include "../include/game.hpp"

// void Game::initCamera() {
//     camera_ = { 0 };
//     camera_.position = { 0.0f, 2.0f, 4.0f };
//     camera_.target = { 0.0f, 2.0f, 0.0f };
//
//     camera_.up = { 0.0f, 1.0f, 0.0f };          // camera up vector - rotation towards target
//     camera_.fovy = 60.0f;
//     camera_.projection = CAMERA_PERSPECTIVE;
//
//     cameraMode_ = CAMERA_FREE;
// }

void Game::handleKeyboardInput() {
    // if (IsKeyPressed(KEY_ONE)) {
    //     cameraMode_ = CAMERA_FREE;
    //     camera_.up = { 0.0f, 1.0f, 0.0f };  // reset roll
    // }
}

void Game::handleMouseInput() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector3 direction = Vector3Subtract(camera.camera.target, camera.camera.position);
        this->bullets_.addBullet(camera.camera.position, direction);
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

    // UpdateCamera(&camera_, cameraMode_);
    this->camera.update();
    this->bullets_.update(ROOM_SIDE_LENGTH / 2);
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
    net_.drawNet();
    this->bullets_.draw();
}

void Game::drawPlayerTarget(int centerX, int centerY) {
    DrawCircle(centerX, centerY, this->overlay_.inner_radius, this->overlay_.inner_color);
    DrawCircleLines(centerX, centerY, this->overlay_.outer_radius, this->overlay_.outer_color);

    int half_crosshair_height = this->overlay_.crosshair_height / 2;
    int half_crosshair_width = this->overlay_.crosshair_width / 2;
    Vector2 horizontal_start = Vector2 {(float)centerX, (float)centerY - half_crosshair_height};
    Vector2 horizontal_end = Vector2 {(float)centerX, (float)centerY + half_crosshair_height};
    Vector2 vertical_start = Vector2 {(float)centerX - half_crosshair_width, (float)centerY};
    Vector2 vertical_end = Vector2 {(float)centerX + half_crosshair_width, (float)centerY};
    DrawLineEx(horizontal_start, horizontal_end, this->overlay_.crosshair_line_thickness, this->overlay_.crosshair_color);
    DrawLineEx(vertical_start, vertical_end, this->overlay_.crosshair_line_thickness, this->overlay_.crosshair_color);
}

void Game::drawOverlay(int centerX, int centerY) {
    this->drawPlayerTarget(centerX, centerY);
}
//
// // from raylib source code, we will change this to our specific camera
// void UpdateCamera(Camera *camera, int mode)
// {
//     Vector2 mousePositionDelta = GetMouseDelta();
//
//     bool moveInWorldPlane = ((mode == CAMERA_FIRST_PERSON) || (mode == CAMERA_THIRD_PERSON));
//     bool rotateAroundTarget = ((mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL));
//     bool lockView = ((mode == CAMERA_FREE) || (mode == CAMERA_FIRST_PERSON) || (mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL));
//     bool rotateUp = false;
//
//     // Camera speeds based on frame time
//     float cameraMoveSpeed = CAMERA_MOVE_SPEED*GetFrameTime();
//     float cameraRotationSpeed = CAMERA_ROTATION_SPEED*GetFrameTime();
//     float cameraPanSpeed = CAMERA_PAN_SPEED*GetFrameTime();
//     float cameraOrbitalSpeed = CAMERA_ORBITAL_SPEED*GetFrameTime();
//
//     if (mode == CAMERA_CUSTOM) {}
//     else if (mode == CAMERA_ORBITAL)
//     {
//         Matrix rotation = MatrixRotate(GetCameraUp(camera), cameraOrbitalSpeed);
//         Vector3 view = Vector3Subtract(camera->position, camera->target);
//         view = Vector3Transform(view, rotation);
//         camera->position = Vector3Add(camera->target, view);
//     }
//     else
//     {
//         // Camera rotation
//         if (IsKeyDown(KEY_DOWN)) CameraPitch(camera, -cameraRotationSpeed, lockView, rotateAroundTarget, rotateUp);
//         if (IsKeyDown(KEY_UP)) CameraPitch(camera, cameraRotationSpeed, lockView, rotateAroundTarget, rotateUp);
//         if (IsKeyDown(KEY_RIGHT)) CameraYaw(camera, -cameraRotationSpeed, rotateAroundTarget);
//         if (IsKeyDown(KEY_LEFT)) CameraYaw(camera, cameraRotationSpeed, rotateAroundTarget);
//         if (IsKeyDown(KEY_Q)) CameraRoll(camera, -cameraRotationSpeed);
//         if (IsKeyDown(KEY_E)) CameraRoll(camera, cameraRotationSpeed);
//
//         // Camera movement
//         // Camera pan (for CAMERA_FREE)
//         if ((mode == CAMERA_FREE) && (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)))
//         {
//             const Vector2 mouseDelta = GetMouseDelta();
//             if (mouseDelta.x > 0.0f) CameraMoveRight(camera, cameraPanSpeed, moveInWorldPlane);
//             if (mouseDelta.x < 0.0f) CameraMoveRight(camera, -cameraPanSpeed, moveInWorldPlane);
//             if (mouseDelta.y > 0.0f) CameraMoveUp(camera, -cameraPanSpeed);
//             if (mouseDelta.y < 0.0f) CameraMoveUp(camera, cameraPanSpeed);
//         }
//         else
//         {
//             // Mouse support
//             CameraYaw(camera, -mousePositionDelta.x*CAMERA_MOUSE_MOVE_SENSITIVITY, rotateAroundTarget);
//             CameraPitch(camera, -mousePositionDelta.y*CAMERA_MOUSE_MOVE_SENSITIVITY, lockView, rotateAroundTarget, rotateUp);
//         }
//
//         // Keyboard support
//         if (IsKeyDown(KEY_W)) CameraMoveForward(camera, cameraMoveSpeed, moveInWorldPlane);
//         if (IsKeyDown(KEY_A)) CameraMoveRight(camera, -cameraMoveSpeed, moveInWorldPlane);
//         if (IsKeyDown(KEY_S)) CameraMoveForward(camera, -cameraMoveSpeed, moveInWorldPlane);
//         if (IsKeyDown(KEY_D)) CameraMoveRight(camera, cameraMoveSpeed, moveInWorldPlane);
//
//         // Gamepad movement
//         if (IsGamepadAvailable(0))
//         {
//             // Gamepad controller support
//             CameraYaw(camera, -(GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X)*2)*CAMERA_MOUSE_MOVE_SENSITIVITY, rotateAroundTarget);
//             CameraPitch(camera, -(GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y)*2)*CAMERA_MOUSE_MOVE_SENSITIVITY, lockView, rotateAroundTarget, rotateUp);
//
//             if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) <= -0.25f) CameraMoveForward(camera, cameraMoveSpeed, moveInWorldPlane);
//             if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) <= -0.25f) CameraMoveRight(camera, -cameraMoveSpeed, moveInWorldPlane);
//             if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) >= 0.25f) CameraMoveForward(camera, -cameraMoveSpeed, moveInWorldPlane);
//             if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) >= 0.25f) CameraMoveRight(camera, cameraMoveSpeed, moveInWorldPlane);
//         }
//
//         if (mode == CAMERA_FREE)
//         {
//             if (IsKeyDown(KEY_SPACE)) CameraMoveUp(camera, cameraMoveSpeed);
//             if (IsKeyDown(KEY_LEFT_CONTROL)) CameraMoveUp(camera, -cameraMoveSpeed);
//         }
//     }
//
//     if ((mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL) || (mode == CAMERA_FREE))
//     {
//         // Zoom target distance
//         CameraMoveToTarget(camera, -GetMouseWheelMove());
//         if (IsKeyPressed(KEY_KP_SUBTRACT)) CameraMoveToTarget(camera, 2.0f);
//         if (IsKeyPressed(KEY_KP_ADD)) CameraMoveToTarget(camera, -2.0f);
//     }
// }
