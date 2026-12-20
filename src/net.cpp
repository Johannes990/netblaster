#include "../include/net.hpp"
#include "../include/utils.hpp"
#include "raylib.h"
#include <cassert>


void Net::initialize(int max_side) {
    this->max_side = max_side;
    int half_side = this->max_side / 2;
    assert(half_side >= NET_MIN_INNER_RADIUS);
    assert(half_side >= NET_MAX_OUTER_RADIUS);

    for (int i = 0; i < NET_NODE_COUNT; i++) {
        Vector3 min = Vector3 { -NET_MAX_OUTER_RADIUS, -NET_MAX_OUTER_RADIUS, -NET_MAX_OUTER_RADIUS };
        Vector3 max = Vector3 { NET_MAX_OUTER_RADIUS, NET_MAX_OUTER_RADIUS, NET_MAX_OUTER_RADIUS };

        origins[i] = randBoundedVec3(min, max);

        float radius = GetRandomValue(2, NET_NODE_SIZE);
        unsigned char red = GetRandomValue(50, 255);
        unsigned char green = GetRandomValue(50, 255);
        unsigned char blue = GetRandomValue(0, 200);
        radiuses[i] = radius;
        colors[i] = Color {red, green, blue, 255};
    }

    for (int i = 0; i < NET_EDGE_COUNT; i++) {
        Vector3 start = Vector3 { 0.0, 0.0, 0.0 };
        Vector3 end = Vector3 { 1.0, 1.0, 1.0 };
        edge_starts[i] = start;
        edge_ends[i] = end;
    }
}

void Net::drawNet() {
    this->drawNodes();
}

void Net::drawNodes() {
    for (int i = 0; i < NET_NODE_COUNT; i++) {
        DrawSphereEx(origins[i], radiuses[i], 8, 8, colors[i]);
    }
}
