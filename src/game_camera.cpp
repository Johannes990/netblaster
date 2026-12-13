#include "../include/game_camera.hpp"


void GameCamera::initialize() {
    this->camera = { 0 };
    this->camera.position = { 0.0f, 2.0f, 4.0f };
    this->camera.target = { 0.0f, 2.0f, 0.0f };

    this->camera.up = { 0.0f, 1.0f, 0.0f };          // camera up vector - rotation towards target
    this->camera.fovy = 60.0f;
    this->camera.projection = CAMERA_PERSPECTIVE;
}

// from raylib source code, we will change this to our specific camera
void GameCamera::update()
{
    Vector2 mousePositionDelta = GetMouseDelta();

    bool moveInWorldPlane = ((mode_ == CAMERA_FIRST_PERSON) || (mode_ == CAMERA_THIRD_PERSON));
    bool rotateAroundTarget = ((mode_ == CAMERA_THIRD_PERSON) || (mode_ == CAMERA_ORBITAL));
    bool lockView = ((mode_ == CAMERA_FREE) || (mode_ == CAMERA_FIRST_PERSON) || (mode_ == CAMERA_THIRD_PERSON) || (mode_ == CAMERA_ORBITAL));
    bool rotateUp = false;

    float cameraMoveSpeed = camera_properties_.camera_move_speed * GetFrameTime();
    float cameraRotationSpeed = camera_properties_.camera_rotation_speed * GetFrameTime();
    float cameraPanSpeed = camera_properties_.camera_pan_speed * GetFrameTime();
    float cameraOrbitalSpeed = camera_properties_.camera_orbital_speed * GetFrameTime();

    // Camera rotation
    if (IsKeyDown(KEY_DOWN)) CameraPitch(&camera, -cameraRotationSpeed, lockView, rotateAroundTarget, rotateUp);
    if (IsKeyDown(KEY_UP)) CameraPitch(&camera, cameraRotationSpeed, lockView, rotateAroundTarget, rotateUp);
    if (IsKeyDown(KEY_RIGHT)) CameraYaw(&camera, -cameraRotationSpeed, rotateAroundTarget);
    if (IsKeyDown(KEY_LEFT)) CameraYaw(&camera, cameraRotationSpeed, rotateAroundTarget);
    if (IsKeyDown(KEY_Q)) CameraRoll(&camera, -cameraRotationSpeed);
    if (IsKeyDown(KEY_E)) CameraRoll(&camera, cameraRotationSpeed);

    // Camera movement
    CameraYaw(&camera, -mousePositionDelta.x*camera_properties_.camera_mouse_sensitivity, rotateAroundTarget);
    CameraPitch(&camera, -mousePositionDelta.y*camera_properties_.camera_mouse_sensitivity, lockView, rotateAroundTarget, rotateUp);

    // Keyboard support
    if (IsKeyDown(KEY_W)) CameraMoveForward(&camera, cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_A)) CameraMoveRight(&camera, -cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_S)) CameraMoveForward(&camera, -cameraMoveSpeed, moveInWorldPlane);
    if (IsKeyDown(KEY_D)) CameraMoveRight(&camera, cameraMoveSpeed, moveInWorldPlane);

    if (mode_ == CAMERA_FREE)
    {
        if (IsKeyDown(KEY_SPACE)) CameraMoveUp(&camera, cameraMoveSpeed);
        if (IsKeyDown(KEY_LEFT_CONTROL)) CameraMoveUp(&camera, -cameraMoveSpeed);
    }


    if ((mode_ == CAMERA_THIRD_PERSON) || (mode_ == CAMERA_ORBITAL) || (mode_ == CAMERA_FREE))
    {
        // Zoom target distance
        CameraMoveToTarget(&camera, -GetMouseWheelMove());
        if (IsKeyPressed(KEY_KP_SUBTRACT)) CameraMoveToTarget(&camera, 2.0f);
        if (IsKeyPressed(KEY_KP_ADD)) CameraMoveToTarget(&camera, -2.0f);
    }
}
