#include <cstdint>
#include <fstream>
#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>

#include "Ray.h"
#include "Objects.h"
#include "Vector3D.h"
#define PASS
#define NullVector Vector3D{0,0,0}


static HitRecord constructHitRecord(const Ray& ray, const std::vector<Sphere>& Scene) {

    HitRecord hitRecord {};

    double t {0};
    Vector3D closestIntersection {ray.at(t)};
    Sphere closestSphere = {};
    bool foundIntersection = false;
    for (const Sphere& Object : Scene) {
        Vector3D rayDirection = ray.getDirection();
        Vector3D sphereVector = ray.getOrigin() - Object.Centre;
        double temp_t;


        //Calculate Coefficients
        double a = rayDirection.dotProduct(rayDirection);
        double b = sphereVector.dotProduct(rayDirection);
        double c = sphereVector.dotProduct(sphereVector)-(Object.radius*Object.radius);

        //Determine the number of intersections
        double Discriminant = b*b - a*c;

        if (Discriminant < 0) {
            continue; //Skip as there is no intersection
        }
        if (Discriminant > 0) {
            foundIntersection = true;
            double t1 = (-b+sqrt(Discriminant))/a; //First Solution
            double t2 = (-b-sqrt(Discriminant))/a; //Second Solution
            if ((t1 > t2) && t2 > 0) {
                temp_t = t2;
            } else if (t1 > 0){
                temp_t = t1;
            } else {
                continue; //No Valid Intersection
            }
        }
        else {
            double t1 = -b/a; //Return the only t value the ray hits
            temp_t = t1;
            foundIntersection = true;
        }

        closestIntersection = ray.at(t);
        if ((t > temp_t && foundIntersection) || !closestIntersection) {
            t = temp_t;
            closestSphere = Object;
        }

    }

    closestIntersection = ray.at(t);
    if (t != 0) {
        Vector3D normalVector {(ray.at(t) - closestSphere.Centre).normalisation()};
        hitRecord = {
            .closestObject = closestSphere,
            .normal = normalVector,
            .intersectionPoint = closestIntersection,
            .intersectionDistance = t,
            .validIntersection = true
        };
    }

    
    return hitRecord;

}

static void calculateSurface(const HitRecord& hitRecord, std::ofstream& output, const std::vector<PointLight>& lights) {
    const int red {static_cast<int>(std::max(0.0,hitRecord.normal.dotProduct((lights[0].position - hitRecord.intersectionPoint).normalisation())) * hitRecord.closestObject.colour.red ) };
    const int green {static_cast<int>(std::max(0.0,hitRecord.normal.dotProduct((lights[0].position - hitRecord.intersectionPoint).normalisation())) * hitRecord.closestObject.colour.green)};
    const int blue {static_cast<int>(std::max(0.0,hitRecord.normal.dotProduct((lights[0].position - hitRecord.intersectionPoint).normalisation())) * hitRecord.closestObject.colour.blue)};

    output << red << " " << green << " " << blue << "\n";
}

int main() {
    #ifndef NDEBUG
        std::ofstream outputFile {"../Output.ppm"};
    #else
        std::ofstream outputFile {"Output.ppm"};
    #endif


    constexpr int SCREEN_WIDTH {400};
    constexpr int SCREEN_HEIGHT {225};
    const Vector3D Camera {0,0,0};
    const std::vector<PointLight> lights {
        {.intensity = 3, .position = Vector3D {0,1,-2}}
    };
    const std::vector<Sphere> Scene {
        {.radius = 2, .Centre = Vector3D{-3,3,-4}, .colour = {255, 0,0}},
        {.radius = 1, .Centre = Vector3D{3, 0, -2}, .colour = {255, 0,0}},
        {.radius = 2, .Centre = Vector3D{0,-2, -6}, .colour = {255, 0,0}}
    };


    outputFile << "P3" << '\n';
    outputFile << SCREEN_WIDTH << ' ' << SCREEN_HEIGHT << "\n255\n";



    for (int row {0}; row < SCREEN_HEIGHT; row++) {
        for (int column {0}; column < SCREEN_WIDTH; column++) {

            //Calculates the position of each pixel assuming it is 1 unit away from the camera
            Vector3D pixel {((2*(column+0.5f)-SCREEN_WIDTH)/9)/25,((2*(row+0.5f)-SCREEN_HEIGHT)/9)/-25,-1}; // NOLINT(*-narrowing-conversions)

            //Generates a ray for each pixel, fired out from the camera
            Ray ray {Camera,(pixel - Camera).normalisation()};

            //hitRecord is an out Parameter
            HitRecord hitRecord {constructHitRecord(ray, Scene)};

            if (hitRecord.validIntersection != true) {
                outputFile << 0 << " " << 0 << " "  << 0 << '\n';
            } else {
                calculateSurface(hitRecord, outputFile, lights);
            }

        }
    }
    outputFile.close();


    return 0;
}
