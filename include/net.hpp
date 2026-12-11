#ifndef DIM3_NET_HPP_H_
#define DIM3_NET_HPP_H_

#include "raylib.h"

#define NET_NODE_COUNT          1000
#define NET_EDGE_COUNT          1000
#define NET_MIN_INNER_RADIUS    25
#define NET_MAX_OUTER_RADIUS    450
#define NET_NODE_SIZE           6

class Net {
public:
    Net(int max_side): max_side_(max_side) {}

    void initialize();
    void drawNet();
private:
    void drawNodes();

    int max_side_;
    Vector3 origins_[NET_NODE_COUNT];
    Color colors_[NET_NODE_COUNT];
    float radiuses_[NET_NODE_COUNT];
    Vector3 edge_starts_[NET_EDGE_COUNT];
    Vector3 edge_ends_[NET_EDGE_COUNT];
};

#endif  // DIM3_NET_HPP_H_
