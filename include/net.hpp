#ifndef DIM3_NET_HPP_H_
#define DIM3_NET_HPP_H_

#include "raylib.h"
#include "raymath.h"


#define NET_NODE_COUNT          1000
#define NET_NODES_PER_MESH      800
#define NET_MESH_COUNT          ((NET_NODE_COUNT + NET_NODES_PER_MESH - 1) / NET_NODES_PER_MESH)
#define NET_EDGE_COUNT          1000
#define NET_MIN_INNER_RADIUS    25
#define NET_MAX_OUTER_RADIUS    450
#define NET_NODE_SIZE           6

struct Net {
    int max_side;
    Vector3 origins[NET_NODE_COUNT];
    Color colors[NET_NODE_COUNT];
    float radiuses[NET_NODE_COUNT];
    Vector3 edge_starts[NET_EDGE_COUNT];
    Vector3 edge_ends[NET_EDGE_COUNT];
    Mesh node_meshes[NET_MESH_COUNT];
    Material node_material;

    void initialize(int max_side);
    void drawNet();
    void drawNodes();
    void unload();
};

#endif  // DIM3_NET_HPP_H_
