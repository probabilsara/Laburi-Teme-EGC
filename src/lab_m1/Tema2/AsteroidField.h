#pragma once

#include <vector>

#include "core/gpu/mesh.h"
#include "lab_m1/Tema2/SolarSystem.h"

namespace tema2
{
    struct Asteroid
    {
        Mesh* mesh;
        glm::vec3 position;
        glm::vec3 velocity;
        float radius;
        float deformationAmplitude;
        float deformationFrequency;
        glm::vec3 deformationOffset;
        glm::vec3 initialPosition;
        glm::vec3 initialVelocity;
        float initialRadius;
        float destructionTimeRemaining;
        bool isDying;
        bool isDestroyed;
    };

    class AsteroidField
    {
    public:
        void Init(const SolarSystem& solarSystem);
        void Reset();
        void Update(float deltaTimeSeconds, const SolarSystem& solarSystem);
        const std::vector<Asteroid>& GetAsteroids() const;
        std::vector<Asteroid>& GetAsteroids();
        void BeginDestruction(Asteroid& asteroid);

    private:
        std::vector<Asteroid> asteroids;

        void ResolveBoundaryCollision(Asteroid& asteroid);
        void ResolveStaticCollision(Asteroid& asteroid, const glm::vec3& position, float radius);
        void ResolveAsteroidCollision(Asteroid& first, Asteroid& second);
    };
}
