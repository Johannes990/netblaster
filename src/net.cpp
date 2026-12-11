#include "../include/net.hpp"
#include "../include/utils.hpp"
#include "raylib.h"
#include <cassert>


void Net::initialize() {
    int half_side = this->max_side_ / 2;
    assert(half_side >= NET_MIN_INNER_RADIUS);
    assert(half_side >= NET_MAX_OUTER_RADIUS);

    for (int i = 0; i < NET_NODE_COUNT; i++) {
        Vector3 min = Vector3 { -NET_MAX_OUTER_RADIUS, -NET_MAX_OUTER_RADIUS, -NET_MAX_OUTER_RADIUS };
        Vector3 max = Vector3 { NET_MAX_OUTER_RADIUS, NET_MAX_OUTER_RADIUS, NET_MAX_OUTER_RADIUS };

        origins_[i] = randBoundedVec3(min, max);

        float radius = GetRandomValue(2, NET_NODE_SIZE);
        unsigned char red = GetRandomValue(50, 200);
        unsigned char green = GetRandomValue(160, 255);
        unsigned char blue = GetRandomValue(0, 100);
        radiuses_[i] = radius;
        colors_[i] = Color {red, green, blue, 255};
    }

    for (int i = 0; i < NET_EDGE_COUNT; i++) {
        Vector3 start = Vector3 { 0.0, 0.0, 0.0 };
        Vector3 end = Vector3 { 1.0, 1.0, 1.0 };
        edge_starts_[i] = start;
        edge_ends_[i] = end;
    }
}

void Net::drawNet() {
    this->drawNodes();
}

void Net::drawNodes() {
    for (int i = 0; i < NET_NODE_COUNT; i++) {
        DrawSphereEx(origins_[i], radiuses_[i], 8, 8, colors_[i]);
    }
}
