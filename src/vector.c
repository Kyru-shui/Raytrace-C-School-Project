#include "vector.h"
#include <math.h>

Vec3 add(Vec3 v1, Vec3 v2) {
    Vec3 newVector = {
        .x = v1.x + v2.x,
        .y = v1.y + v2.y,
        .z = v1.z + v2.z
    };

    return newVector;
}

Vec3 subtract(Vec3 v1, Vec3 v2) {
    Vec3 newVector = {
        .x = v1.x - v2.x,
        .y = v1.y - v2.y,
        .z = v1.z - v2.z
    };

    return newVector;
}

Vec3 scalarMultiply(float s, Vec3 v) {
    Vec3 newVector = {
        .x = v.x * s ,
        .y = v.y * s,
        .z = v.z * s
    };

    return newVector;
}

Vec3 scalarDivide(Vec3 v, float d) {
    d = 1 / d;
    return scalarMultiply(d, v);
}

Vec3 normalize(Vec3 v) {
    return scalarDivide(v, length(v));
}

float dot(Vec3 v1, Vec3 v2) {
    float dotResult = (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);

    return dotResult;
}

float length2(Vec3 v) {
    float calculatedLength = (v.x * v.x) + (v.y * v.y) + (v.z * v.z);

    return calculatedLength;
}

float length(Vec3 v) {
    float calculatedLength = sqrt(length2(v));

    return calculatedLength;
}

float distance2(Vec3 v1, Vec3 v2) {
    Vec3 distanceVector = subtract(v1, v2);
    float calculatedDistance = length2(distanceVector);

    return calculatedDistance;
}

float distance(Vec3 v1, Vec3 v2) {
    Vec3 distanceVector = subtract(v1, v2);
    float calculatedDistance = length(distanceVector);

    return calculatedDistance;
}