#include "raylib.h"

#include "../include/utils.hpp"

Vector3 randBoundedVec3(Vector3 min, Vector3 max) {
    float x = GetRandomValue(min.x, max.x);
    float y = GetRandomValue(min.y, max.y);
    float z = GetRandomValue(min.z, max.z);

    return Vector3 { x, y, z };
}
