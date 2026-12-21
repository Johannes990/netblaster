#include "raylib.h"

#include "../include/utils.hpp"

Vector3 randBoundedVec3(const Vector3 min, const Vector3 max) {
    float x = GetRandomValue(min.x, max.x);
    float y = GetRandomValue(min.y, max.y);
    float z = GetRandomValue(min.z, max.z);

    return Vector3 { x, y, z };
}

Vector3 updatePositionWithVelocity(const Vector3 position, const Vector3 velocity, const float dt) {
    return Vector3{
        position.x + (velocity.x * dt),
        position.y + (velocity.y * dt),
        position.z + (velocity.z * dt)
    };
}
