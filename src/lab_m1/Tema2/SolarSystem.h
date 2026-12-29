#pragma once

#include <vector>

#include "core/gpu/mesh.h"

namespace tema2{
    // soare, planete, luni
    struct CelestialBody{
        Mesh* mesh;
        glm::mat4 modelMatrix;
        float radius;
    };

    // luna orbiteaza planeta parinte folosind pozitia ei
    struct Moon{
        CelestialBody body;
        float orbitRadius;
        float orbitSpeedDegrees;
        float orbitalAngle;
    };

    // planeta poate contine si inelul A8 si parametrii orbitei
    struct Planet{
        CelestialBody body;
        Mesh* ringMesh;
        float orbitRadius;
        float orbitSpeedDegrees;
        float orbitalAngle;
        std::vector<Moon> moons;
    };

    // creeaza corpurile sistemului solar si le actualizeaza orbitele
    class SolarSystem{
    public:
        void init();
        void reset();
        void update(float deltaTimeSeconds);

        const CelestialBody& getSun() const;
        const std::vector<Planet>& getPlanets() const;

    private:
        CelestialBody sun;
        float sunRotationAngle = 0.0f;
        std::vector<Planet> planets;
    };
}