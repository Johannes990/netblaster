#include "../include/net.hpp"
#include "../include/utils.hpp"
#include "raylib.h"
#include "raymath.h"
#include <cassert>


static void buildNodeMesh(Mesh& out,
                          const Mesh& base,
                          const Vector3* origins,
                          const float* radiuses,
                          const Color* colors,
                          int first_node,
                          int count) {
    const bool indexed = (base.indices != nullptr);

    if (indexed) {
        assert(count * base.vertexCount <= 65535);
    } else {
        assert(base.vertexCount == base.triangleCount * 3);
    }

    const int vc = count * base.vertexCount;


    out = Mesh{};
    out.vertexCount = vc;
    out.triangleCount = count * base.triangleCount;
    out.vertices = (float*)MemAlloc(vc * 3 * sizeof(float));
    out.normals = (float*)MemAlloc(vc * 3 * sizeof(float));
    out.texcoords = (float*)MemAlloc(vc * 2 * sizeof(float));
    out.colors = (unsigned char*)MemAlloc(vc * 4 * sizeof(unsigned char));

    if (indexed) {
        const int ic = count * base.triangleCount * 3;
        out.indices = (unsigned short*)MemAlloc(ic * sizeof(unsigned short));
    }

    for (int n = 0; n < count; n++) {
        const int node = first_node + n;
        const Vector3 origin = origins[node];
        const float radius = radiuses[node];
        const Color color = colors[node];

        for (int v = 0; v < base.vertexCount; v++) {
            const int dst = n * base.vertexCount + v;

            // scale radius=1 sphere and move to origin
            out.vertices[dst * 3 + 0] = origin.x + base.vertices[v * 3 + 0] * radius;
            out.vertices[dst * 3 + 1] = origin.y + base.vertices[v * 3 + 1] * radius;
            out.vertices[dst * 3 + 2] = origin.z + base.vertices[v * 3 + 2] * radius;

            // uniform scale, unchanged normals
            out.normals[dst * 3 + 0] = base.normals[v * 3 + 0];
            out.normals[dst * 3 + 1] = base.normals[v * 3 + 1];
            out.normals[dst * 3 + 2] = base.normals[v * 3 + 2];

            out.texcoords[dst * 2 + 0] = base.texcoords[v * 2 + 0];
            out.texcoords[dst * 2 + 1] = base.texcoords[v * 2 + 1];

            out.colors[dst * 4 + 0] = color.r;
            out.colors[dst * 4 + 1] = color.g;
            out.colors[dst * 4 + 2] = color.b;
            out.colors[dst * 4 + 3] = color.a;
        }

        // const int index_offset = n * base.triangleCount * 3;
        // const int vertex_offset = n * base.vertexCount;
        // for (int k = 0; k < base.triangleCount * 3; k++) {
        //     out.indices[index_offset + k] = (unsigned short)(base.indices[k] + vertex_offset);
        // }
    }

    if (indexed) {
        for (int n = 0; n < count; n++) {
            const int index_offset = n * base.triangleCount * 3;
            const int vertex_offset = n * base.vertexCount;
            for (int k = 0; k < base.triangleCount * 3; k++) {
                out.indices[index_offset + k] = (unsigned short) (base.indices[k] + vertex_offset);
            }
        }
    }

    UploadMesh(&out, false);
}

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

    Mesh base = GenMeshSphere(1.0f, 8, 8);
    assert(base.vertexCount > 0 && base.triangleCount > 0);
    assert(base.indices != nullptr || base.vertexCount == base.triangleCount * 3);

    for (int m = 0; m < NET_MESH_COUNT; m++) {
        int first = m * NET_NODES_PER_MESH;
        int count = NET_NODE_COUNT - first;
        if (count > NET_NODES_PER_MESH) {
            count = NET_NODES_PER_MESH;
        }

        buildNodeMesh(node_meshes[m], base, origins, radiuses, colors, first, count);
    }
    UnloadMesh(base);

    node_material = LoadMaterialDefault();
}

void Net::drawNet() {
    this->drawNodes();
}

void Net::drawNodes() {
    for (int m = 0; m < NET_MESH_COUNT; m++) {
        DrawMesh(this->node_meshes[m], this->node_material, MatrixIdentity());
    }
}

void Net::unload() {
    for (int m = 0; m < NET_MESH_COUNT; m++) {
        UnloadMesh(node_meshes[m]);
    }
    UnloadMaterial(this->node_material);
}
