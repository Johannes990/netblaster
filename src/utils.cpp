#include "raylib.h"

#include "../include/utils.hpp"

Vector3 randBoundedVec3(Vector3 min, Vector3 max) {
    float x = GetRandomValue(min.x, max.x);
    float y = GetRandomValue(min.y, max.y);
    float z = GetRandomValue(min.z, max.z);

    return Vector3 { x, y, z };
}

Vector3 updatePositionWithDirectionAndSpeed(const Vector3 position, const Vector3 direction, const float speed) {
    return Vector3{
        position.x + (direction.x * speed),
        position.y + (direction.y * speed),
        position.z + (direction.z * speed)
    };
}
