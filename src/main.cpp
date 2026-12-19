#include <cstdint>
#include <fstream>
#include <iostream>
#include <math.h>
#include <vector>
#include <array>

#include "Ray.h"
#include "Sphere.h"
#include "Vector3D.h"
#define PASS

static int checkIntersections(const Ray& ray, const std::vector<Sphere>& Scene) {

    Vector3D closestIntersection {};
    for (const Sphere& Object : Scene) {
        Vector3D Intersection {};
        Vector3D rayDirection = ray.getDirection();
        Vector3D sphereVector = ray.getOrigin() - Object.Centre;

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
            double pt = (-b+sqrt(Discriminant))/a; //First Solution
            double nt = (-b-sqrt(Discriminant))/a; //Second Solution
            if ((pt > nt) && nt > 0) {
                Intersection = ray.at(nt);
            } else if (pt > 0){
                Intersection = ray.at(pt);
            } else {
                continue; //No Valid Intersection
            }
        }
        else {
            double t = -b/(2*a); //Return the only t value the ray hits
            Intersection = ray.at(t);
        }

        if (Intersection.getLength() < closestIntersection.getLength() || closestIntersection == Vector3D {0,0,0}) {
            closestIntersection = Intersection;
        }

    }
    if (!closestIntersection) {
        return 0;
    }
    return 1;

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
    const std::vector<Sphere> Scene {
        {.radius = 1, .Centre = Vector3D{0,0,-5}},
        {.radius = 2, .Centre = Vector3D{3, 1, -2}},
        {.radius = 2, .Centre = Vector3D{-3,-1, -4}}
    };


    std::array<int, 3> RGB {0,0,0};

    outputFile << "P3" << '\n';
    outputFile << SCREEN_WIDTH << ' ' << SCREEN_HEIGHT << "\n255\n";



    for (int row {0}; row < SCREEN_HEIGHT; row++) {
        for (int column {0}; column < SCREEN_WIDTH; column++) {
            //Calculates the position of each pixel assuming it is 1 unit away from the camera
            Vector3D pixel {((2*(column+0.5f)-SCREEN_WIDTH)/9)/25,((2*(row+0.5f)-SCREEN_HEIGHT)/9)/-25,-1}; // NOLINT(*-narrowing-conversions)

            //Generates a ray for each pixel, fired out from the camera
            Ray ray {Camera,(pixel - Camera).normalisation()};

            int Intersection {checkIntersections(ray, Scene)};

            if (Intersection > 0) {
                RGB = {255, 0, 0};
                outputFile << 255 - (round(static_cast<float>(row)/SCREEN_HEIGHT * 128) + round(static_cast<float>(column)/SCREEN_WIDTH * 128)) << ' ' << 0 << ' ' << round(static_cast<float>(column)/SCREEN_WIDTH * 128) + round(static_cast<float>(row)/SCREEN_HEIGHT * 128) << '\n';
            } else {
                RGB = {0,0,0};
                outputFile << RGB[0] << ' ' << RGB[1] << ' ' << RGB[2] << '\n';
            }

            //outputFile << round((ray.getDirection().get_xpos() + 1.0f)/2 * 255)<< ' ' << round((ray.getDirection().get_ypos() + 1)/2 * 255) << ' ' << round((ray.getDirection().get_zpos() + 1.0f) / 2.0f * 255) << '\n';
            //Tinker with any 255 and 128 values to change results.
        }
    }
    outputFile.close();


    return 0;
}
