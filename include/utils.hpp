#ifndef DIM3_UTILS_HPP_H_
#define DIM3_UTILS_HPP_H_

#include "raylib.h"

Vector3 randBoundedVec3(Vector3 min, Vector3 max);
Vector3 updatePositionWithVelocity(const Vector3 position, const Vector3 velocity, const float dt);

#endif      // DIM3_UTILS_HPP_H_
