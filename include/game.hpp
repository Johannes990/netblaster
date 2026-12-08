#include "raylib.h"
#include "raymath.h""
#include "rcamera.h"


#define MAX_COLS                            20
#define CAMERA_SPEED_WHILE_MOUSE_SCROLL     0.5f
#define CAMERA_DISTANCE_CLOSE_LIMIT         1.0f
#define ROOM_SIDE_LENGTH                    1000.0f // room is a cube

class Game {
public:
    Game(){
        cameraMode_ = CAMERA_FIRST_PERSON;
    };

    void initCamera();
    void initColumns();

    void handleKeyboardInput();
    void handleMouseInput();
    void update();

    void drawCubes();
    void drawRoom();
    void draw();

    Camera getCamera() { return camera_; }

private:
    Camera camera_;
    int cameraMode_;
    float heights_[MAX_COLS] = { 0 };
    Vector3 positions_[MAX_COLS] = { 0 };
    Color colors_[MAX_COLS] = { 0 };
};
