#pragma once

#include "core/gpu/mesh.h"
#include "lab_m1/Tema2/SolarSystem.h"

#include <vector>

namespace tema2
{
    // pastram valorile initiale pentru R
    struct Asteroid{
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

    class AsteroidField{
    public:
        void init(const SolarSystem& solarSystem, const glm::vec3& playerSpawnPosition);
        void reset();
        void update(float deltaTimeSeconds, const SolarSystem& solarSystem);
        const std::vector<Asteroid>& getAsteroids() const;
        std::vector<Asteroid>& getAsteroids();
        void beginDestruction(Asteroid& asteroid);

    private:
        std::vector<Asteroid> asteroids;

        void ResolveBoundaryCollision(Asteroid& asteroid);
        void ResolveStaticCollision(Asteroid& asteroid, const glm::vec3& position, float radius);
        void ResolveAsteroidCollision(Asteroid& first, Asteroid& second);
    };
}
