#ifndef DIM3_OVERLAY_HPP_H_
#define DIM3_OVERLAY_HPP_H_

#include "raylib.h"

struct Overlay {
    int inner_radius;
    int outer_radius;
    float crosshair_height;
    float crosshair_width;
    int crosshair_line_thickness;
    Color inner_color;
    Color outer_color;
    Color crosshair_color;

    void initialize() {
        unsigned char crosshair_gray = 100;
        unsigned char inner_gray = 200;
        unsigned char alpha = 255;
        inner_radius = 3;
        outer_radius = 8;
        crosshair_height = 20.0f;
        crosshair_width = 20.0f;
        crosshair_line_thickness = 2;
        inner_color = Color {inner_gray, inner_gray, inner_gray, alpha};
        outer_color = Color {inner_gray, inner_gray, inner_gray, alpha};
        crosshair_color = Color {crosshair_gray, crosshair_gray, crosshair_gray, alpha};
    }
};

#endif  // DIM3_OVERLAY_HPP_H_
