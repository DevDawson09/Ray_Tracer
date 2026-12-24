//
// Created by kaicd on 16/11/2026.
//

#ifndef RAY_TRACER_SPHERE_H
#define RAY_TRACER_SPHERE_H
#include "Vector3D.h"

struct Sphere {
    double radius {};
    Vector3D Centre {};
};

struct HitRecord {
    Sphere closestObject {};
    Vector3D normal {};
    Vector3D intersectionPoint {};
    double intersectionDistance {};
};

struct PointLight {
    int intensity {};
    Vector3D position {};
};
#endif //RAY_TRACER_SPHERE_H
