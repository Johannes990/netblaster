#ifndef DIM3_OVERLAY_HPP_H_
#define DIM3_OVERLAY_HPP_H_

#include "raylib.h"

struct Overlay {
    Vector2 center_screen;
    int inner_radius;
    int outer_radius;
    float crosshair_height;
    float crosshair_width;
    int crosshair_line_thickness;
    Color inner_color;
    Color outer_color;
    Color crosshair_color;

    void initialize(Vector2 center_screen);
    void draw();
    void drawTarget();
};

#endif  // DIM3_OVERLAY_HPP_H_
