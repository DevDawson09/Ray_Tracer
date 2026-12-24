#include <cstdint>
#include <fstream>
#include <iostream>
#include <cmath>
#include <vector>
#include <array>

#include "Ray.h"
#include "Objects.h"
#include "Vector3D.h"
#define PASS
#define NullVector Vector3D{0,0,0}


static Vector3D constructHitRecord(const Ray& ray, const std::vector<Sphere>& Scene, HitRecord& hitRecord) {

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
        double Discriminant = 4*b*b - 4*a*c;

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
                foundIntersection = false;
                continue; //No Valid Intersection
            }
        }
        else {
            double t1 = -b/a; //Return the only t value the ray hits
            temp_t = t1;
        }

        if ((t < temp_t && foundIntersection) || !closestIntersection) {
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
            .intersectionDistance = t
        };
        return normalVector;
    }

    
    return NullVector;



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
        {.intensity = 3, .position = Vector3D {0,0,0}}
    };
    const std::vector<Sphere> Scene {
        {.radius = 2, .Centre = Vector3D{0,1,-5}},
        {.radius = 1, .Centre = Vector3D{3, 0, -2}},
        {.radius = 1, .Centre = Vector3D{-3,0, -2}}
    };


    std::array<int, 3> RGB {};

    outputFile << "P3" << '\n';
    outputFile << SCREEN_WIDTH << ' ' << SCREEN_HEIGHT << "\n255\n";



    for (int row {0}; row < SCREEN_HEIGHT; row++) {
        for (int column {0}; column < SCREEN_WIDTH; column++) {

            HitRecord hitRecord {};

            if (row == 112 && column == 0) {
                std::cout << "count " << '\n';
            }

            //Calculates the position of each pixel assuming it is 1 unit away from the camera
            Vector3D pixel {((2*(column+0.5f)-SCREEN_WIDTH)/9)/25,((2*(row+0.5f)-SCREEN_HEIGHT)/9)/-25,-1}; // NOLINT(*-narrowing-conversions)

            //Generates a ray for each pixel, fired out from the camera
            Ray ray {Camera,(pixel - Camera).normalisation()};

            //hitRecord is an out Parameter
            Vector3D normalVector {constructHitRecord(ray, Scene, hitRecord)};

            if (!normalVector) {
                outputFile << 0 << " " << 0 << " "  << 0 << '\n';
            } else {
                RGB[0] = round((normalVector.get_xpos() + 1.0f)/2 * 255);
                RGB[1] = round((normalVector.get_ypos() + 1.0f)/2 * 255);
                RGB[2] = round((normalVector.get_zpos() + 1.0f)/2 * 255);

                outputFile << RGB[0] << " " << RGB[1] << " "  << RGB[2] << '\n';
            }

        }
    }
    outputFile.close();


    return 0;
}
