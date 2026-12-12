#ifndef DIM3_BULLETS_HPP_H_
#define DIM3_BULLETS_HPP_H_

#include "raylib.h"

#define MAX_BULLETS         100

struct BulletProperties {
    float speed;
    float impact_time;
    Color tracer_color;
    Color bullet_color;
    Color impact_color;
    int radius;
    int tracer_line_width;

    void initialize() {
        speed = 4.0;
        impact_time = 0.25;
        tracer_color = YELLOW;
        bullet_color = ORANGE;
        impact_color = RED;
        radius = 3.0;
        tracer_line_width = radius * 2;
    };
};

class Bullets {
public:
    Bullets(): bullet_properties_() {
       bullet_properties_.initialize();
       alive_idx_ = -1;
       for (int i = 0; i < MAX_BULLETS; i++) {
           alive_[i] = false;
           impact_time_[i] = 0.0f;
       }
   }

   void update(int half_room_size);
   void addBullet(Vector3 location, Vector3 direction);
   void draw();

private:
    bool collisionWithRoom(Vector3 location, int room_size);
    BulletProperties bullet_properties_;
    int alive_idx_;
    bool alive_[MAX_BULLETS];
    Vector3 current_positions_[MAX_BULLETS] = {};
    Vector3 previous_positions_[MAX_BULLETS] = {};
    Vector3 directions_[MAX_BULLETS] = {};
    float impact_time_[MAX_BULLETS] = {};
};

#endif  // DIM3_BULLETS_HPP_H_
