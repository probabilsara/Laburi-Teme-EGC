#pragma once

#include <vector>

#include "core/gpu/mesh.h"

namespace tema2
{
    struct CelestialBody
    {
        Mesh* mesh;
        glm::mat4 modelMatrix;
        float radius;
    };

    struct Moon
    {
        CelestialBody body;
        float orbitRadius;
        float orbitSpeedDegrees;
        float orbitalAngle;
    };

    struct Planet
    {
        CelestialBody body;
        Mesh* ringMesh;
        float orbitRadius;
        float orbitSpeedDegrees;
        float orbitalAngle;
        std::vector<Moon> moons;
    };

    class SolarSystem
    {
    public:
        void Init();
        void Reset();
        void Update(float deltaTimeSeconds);

        const CelestialBody& GetSun() const;
        const std::vector<Planet>& GetPlanets() const;

    private:
        CelestialBody sun;
        float sunRotationAngle = 0.0f;
        std::vector<Planet> planets;
    };
}