//
// Created by kaicd on 16/11/2026.
//

#ifndef RAY_TRACER_SPHERE_H
#define RAY_TRACER_SPHERE_H
#include "Vector3D.h"

struct Colour {
    uint8_t red {};
    uint8_t green {};
    uint8_t blue {};
};

struct Sphere {
    double radius {};
    Vector3D Centre {};
    Colour colour {};
};

struct HitRecord {
    Sphere closestObject {};
    Vector3D normal {};
    Vector3D intersectionPoint {};
    double intersectionDistance {};
    bool validIntersection {false};
};

struct PointLight {
    int intensity {1};
    Vector3D position {};
};
#endif //RAY_TRACER_SPHERE_H
