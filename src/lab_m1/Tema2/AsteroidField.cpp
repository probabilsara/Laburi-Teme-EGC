#include "lab_m1/Tema2/AsteroidField.h"

#include <cmath>
#include <random>
#include <string>

#include "lab_m1/Tema2/meshes.h"

namespace
{
    const float mapMinimum = -100.0f;
    const float mapMaximum = 100.0f;
    const unsigned int asteroidCount = 150;
    const float destructionDuration = 0.5f;
    const glm::vec3 playerSpawn(0.0f, 0.0f, 14.0f);
}

namespace tema2
{
    void AsteroidField::Init(const SolarSystem& solarSystem){
        asteroids.clear();

        std::mt19937 generator(1337);
        std::uniform_real_distribution<float> positionDistribution(mapMinimum, mapMaximum);
        std::uniform_real_distribution<float> radiusDistribution(0.55f, 1.35f);
        std::uniform_real_distribution<float> velocityComponentDistribution(-1.0f, 1.0f);
        std::uniform_real_distribution<float> speedDistribution(1.0f, 4.0f);
        std::uniform_real_distribution<float> colorDistribution(0.36f, 0.62f);
        std::uniform_real_distribution<float> colorTintDistribution(0.9f, 1.05f);

        const CelestialBody& sun = solarSystem.GetSun();
        const glm::vec3 sunPosition(sun.modelMatrix[3]);
        const std::vector<Planet>& planets = solarSystem.GetPlanets();

        struct AsteroidShape
        {
            float amplitude;
            float frequency;
            glm::vec3 offset;
        };
        const AsteroidShape shapeConfigs[] =
        {
            {0.24f, 3.5f, glm::vec3(0.0f, 0.0f, 0.0f)},
            {0.32f, 5.0f, glm::vec3(7.0f, 2.0f, -3.0f)},
            {0.40f, 6.5f, glm::vec3(-4.0f, 5.0f, 8.0f)}
        };
        const size_t shapeConfigCount = sizeof(shapeConfigs) / sizeof(shapeConfigs[0]);

        for (unsigned int i = 0; i < asteroidCount; ++i){
            Asteroid asteroid;
            asteroid.radius = radiusDistribution(generator);
            const AsteroidShape& shape = shapeConfigs[i % shapeConfigCount];
            asteroid.deformationAmplitude = shape.amplitude;
            asteroid.deformationFrequency = shape.frequency;
            asteroid.deformationOffset = shape.offset;
            bool clearPosition = false;

            while (!clearPosition){
                asteroid.position = glm::vec3(
                    positionDistribution(generator),
                    positionDistribution(generator),
                    positionDistribution(generator)
                );
                clearPosition = glm::length(asteroid.position - sunPosition) >= asteroid.radius + sun.radius + 1.0f;
                clearPosition = clearPosition && glm::length(asteroid.position - playerSpawn) >= asteroid.radius + 3.0f;

                for (const Planet& planet : planets){
                    const glm::vec3 planetPosition(planet.body.modelMatrix[3]);
                    if (glm::length(asteroid.position - planetPosition) < asteroid.radius + planet.body.radius + 1.0f){
                        clearPosition = false;
                        break;
                    }

                    for (const Moon& moon : planet.moons){
                        const glm::vec3 moonPosition(moon.body.modelMatrix[3]);
                        if (glm::length(asteroid.position - moonPosition) < asteroid.radius + moon.body.radius + 1.0f){
                            clearPosition = false;
                            break;
                        }
                    }
                    if (!clearPosition){
                        break;
                    }
                }

                for (const Asteroid& other : asteroids){
                    if (glm::length(asteroid.position - other.position) < asteroid.radius + other.radius + 1.0f){
                        clearPosition = false;
                        break;
                    }
                }
            }

            glm::vec3 velocity(
                velocityComponentDistribution(generator),
                velocityComponentDistribution(generator),
                velocityComponentDistribution(generator)
            );
            if (glm::length(velocity) < 0.01f){
                velocity = glm::vec3(1.0f, 0.0f, 0.0f);
            }
            asteroid.velocity = glm::normalize(velocity) * speedDistribution(generator);
            asteroid.initialPosition = asteroid.position;
            asteroid.initialVelocity = asteroid.velocity;
            asteroid.initialRadius = asteroid.radius;
            asteroid.destructionTimeRemaining = 0.0f;
            asteroid.isDying = false;
            asteroid.isDestroyed = false;

            const float color = colorDistribution(generator);
            const glm::vec3 asteroidColor(
                color,
                color * colorTintDistribution(generator),
                color * colorTintDistribution(generator)
            );
            asteroid.mesh = ::tema2Meshes::CreateSphere("asteroid_" + std::to_string(i), 1.0f, asteroidColor, 2);
            asteroids.push_back(asteroid);
        }
    }

    void AsteroidField::Reset(){
        for (Asteroid& asteroid : asteroids){
            asteroid.position = asteroid.initialPosition;
            asteroid.velocity = asteroid.initialVelocity;
            asteroid.radius = asteroid.initialRadius;
            asteroid.destructionTimeRemaining = 0.0f;
            asteroid.isDying = false;
            asteroid.isDestroyed = false;
        }
    }

    void AsteroidField::Update(float deltaTimeSeconds, const SolarSystem& solarSystem){
        for (Asteroid& asteroid : asteroids){
            if (asteroid.isDestroyed){
                continue;
            }
            if (asteroid.isDying){
                asteroid.destructionTimeRemaining -= deltaTimeSeconds;
                asteroid.radius = asteroid.initialRadius * glm::max(asteroid.destructionTimeRemaining / destructionDuration, 0.0f);
                if (asteroid.destructionTimeRemaining <= 0.0f){
                    asteroid.isDestroyed = true;
                }
                continue;
            }

            asteroid.position += asteroid.velocity * deltaTimeSeconds;
            ResolveBoundaryCollision(asteroid);

            const CelestialBody& sun = solarSystem.GetSun();
            ResolveStaticCollision(asteroid, glm::vec3(sun.modelMatrix[3]), sun.radius);

            for (const Planet& planet : solarSystem.GetPlanets()){
                ResolveStaticCollision(asteroid, glm::vec3(planet.body.modelMatrix[3]), planet.body.radius);
                for (const Moon& moon : planet.moons){
                    ResolveStaticCollision(asteroid, glm::vec3(moon.body.modelMatrix[3]), moon.body.radius);
                }
            }
        }

        for (size_t i = 0; i < asteroids.size(); ++i){
            if (asteroids[i].isDying || asteroids[i].isDestroyed){
                continue;
            }
            for (size_t j = i + 1; j < asteroids.size(); ++j){
                if (asteroids[j].isDying || asteroids[j].isDestroyed){
                    continue;
                }
                ResolveAsteroidCollision(asteroids[i], asteroids[j]);
            }
        }

        for (Asteroid& asteroid : asteroids){
            if (!asteroid.isDying && !asteroid.isDestroyed){
                ResolveBoundaryCollision(asteroid);
            }
        }
    }

    const std::vector<Asteroid>& AsteroidField::GetAsteroids() const{
        return asteroids;
    }

    std::vector<Asteroid>& AsteroidField::GetAsteroids(){
        return asteroids;
    }

    void AsteroidField::BeginDestruction(Asteroid& asteroid){
        if (asteroid.isDying || asteroid.isDestroyed){
            return;
        }
        asteroid.isDying = true;
        asteroid.destructionTimeRemaining = destructionDuration;
    }

    void AsteroidField::ResolveBoundaryCollision(Asteroid& asteroid){
        const float minimum = mapMinimum + asteroid.radius;
        const float maximum = mapMaximum - asteroid.radius;

        for (int axis = 0; axis < 3; ++axis){
            if (asteroid.position[axis] < minimum){
                asteroid.position[axis] = minimum;
                asteroid.velocity[axis] = std::abs(asteroid.velocity[axis]);
            } else if (asteroid.position[axis] > maximum){
                asteroid.position[axis] = maximum;
                asteroid.velocity[axis] = -std::abs(asteroid.velocity[axis]);
            }
        }
    }

    void AsteroidField::ResolveStaticCollision(Asteroid& asteroid, const glm::vec3& position, float radius){
        glm::vec3 separation = asteroid.position - position;
        const float distance = glm::length(separation);
        const float minimumDistance = asteroid.radius + radius;
        if (distance >= minimumDistance){
            return;
        }

        glm::vec3 normal;
        if (distance > 0.0f){
            normal = separation / distance;
        } else {
            normal = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        asteroid.position = position + normal * (minimumDistance + 0.001f);

        const float velocityAlongNormal = glm::dot(asteroid.velocity, normal);
        if (velocityAlongNormal < 0.0f){
            asteroid.velocity -= 2.0f * velocityAlongNormal * normal;
        }
    }

    void AsteroidField::ResolveAsteroidCollision(Asteroid& first, Asteroid& second){
        const glm::vec3 separation = second.position - first.position;
        const float distance = glm::length(separation);
        const float minimumDistance = first.radius + second.radius;
        if (distance >= minimumDistance){
            return;
        }

        glm::vec3 normal;
        if (distance > 0.0f){
            normal = separation / distance;
        } else {
            normal = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        const float overlap = minimumDistance - distance + 0.001f;
        first.position -= normal * (overlap * 0.5f);
        second.position += normal * (overlap * 0.5f);

        const float relativeVelocity = glm::dot(first.velocity - second.velocity, normal);
        if (relativeVelocity > 0.0f){
            first.velocity -= relativeVelocity * normal;
            second.velocity += relativeVelocity * normal;
        }
    }
}
