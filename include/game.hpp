#include "raylib.h"
#include "rcamera.h"


#define MAX_COLS    20

class Game {
public:
    Game(){
        cameraMode_ = CAMERA_FIRST_PERSON;
    };

    void initCamera();
    void initColumns();

    void getKeyboardInput();
    void getMouseInput();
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
