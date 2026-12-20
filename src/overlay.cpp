#include "../include/overlay.hpp"


void Overlay::initialize(Vector2 center_screen) {
    unsigned char crosshair_gray = 100;
    unsigned char inner_gray = 200;
    unsigned char alpha = 255;
    center_screen = center_screen;
    inner_radius = 3;
    outer_radius = 8;
    crosshair_height = 20.0f;
    crosshair_width = 20.0f;
    crosshair_line_thickness = 2;
    inner_color = Color {inner_gray, inner_gray, inner_gray, alpha};
    outer_color = Color {inner_gray, inner_gray, inner_gray, alpha};
    crosshair_color = Color {crosshair_gray, crosshair_gray, crosshair_gray, alpha};
}

void Overlay::draw() {
    this->drawTarget();
}

void Overlay::drawTarget() {
    DrawCircle(this->center_screen.x, this->center_screen.y, this->inner_radius, this->inner_color);
    DrawCircleLines(this->center_screen.x, this->center_screen.y, this->outer_radius, this->outer_color);

    int half_crosshair_height = this->crosshair_height / 2;
    int half_crosshair_width = this->crosshair_width / 2;
    Vector2 horizontal_start = Vector2 {(float)this->center_screen.x, (float)this->center_screen.y - half_crosshair_height};
    Vector2 horizontal_end = Vector2 {(float)this->center_screen.x, (float)this->center_screen.y + half_crosshair_height};
    Vector2 vertical_start = Vector2 {(float)this->center_screen.x - half_crosshair_width, (float)this->center_screen.y};
    Vector2 vertical_end = Vector2 {(float)this->center_screen.x + half_crosshair_width, (float)this->center_screen.y};
    DrawLineEx(horizontal_start, horizontal_end, this->crosshair_line_thickness, this->crosshair_color);
    DrawLineEx(vertical_start, vertical_end, this->crosshair_line_thickness, this->crosshair_color);
}
