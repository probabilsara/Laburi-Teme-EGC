#include "lab_m1/Tema2/AsteroidField.h"

#include <cmath>
#include <random>
#include <string>

#include "lab_m1/Tema2/meshes.h"

static const float mapMinimum = -100.0f;
static const float mapMaximum = 100.0f;
static const int asteroidCount = 150;
static const float destructionDuration = 0.5f;

namespace tema2{
    void AsteroidField::init(const SolarSystem& solarSystem, const glm::vec3& playerSpawnPosition){
        std::mt19937 generator(1741);
        std::uniform_real_distribution<float> positionDistribution(mapMinimum, mapMaximum);
        std::uniform_real_distribution<float> radiusDistribution(0.65f, 1.65f);
        std::uniform_real_distribution<float> velocityComponentDistribution(-1.0f, 1.0f);
        std::uniform_real_distribution<float> speedDistribution(1.2f, 3.8f);

        const glm::vec3 asteroidColor(0.38f, 0.35f, 0.32f);

        const CelestialBody& sun = solarSystem.getSun();
        const glm::vec3 sunPosition(sun.modelMatrix[3]);
        const std::vector<Planet>& planets = solarSystem.getPlanets();

        struct AsteroidShape{
            float amplitude;
            float frequency;
            glm::vec3 offset;
        };
        // A2: variaza setarile deformarii pentru forme diferite ale asteroizilor
        const AsteroidShape shapeConfigs[] =
        {
            {0.27f, 3.8f, glm::vec3(1.0f, -2.0f, 3.0f)},
            {0.35f, 5.4f, glm::vec3(8.0f, 1.0f, -4.0f)},
            {0.43f, 6.8f, glm::vec3(-5.0f, 6.0f, 9.0f)}
        };
        const size_t shapeConfigCount = sizeof(shapeConfigs) / sizeof(shapeConfigs[0]);

        for(int i = 0; i < asteroidCount; i++){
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
                // pastreaza distanta fata de corpurile mari, ceilalti asteroizi si jucator
                clearPosition = glm::length(asteroid.position - sunPosition) >= asteroid.radius + sun.radius + 1.0f;
                clearPosition = clearPosition && glm::length(asteroid.position - playerSpawnPosition) >= asteroid.radius + 3.0f;

                for(const Planet& planet : planets){
                    const glm::vec3 planetPosition(planet.body.modelMatrix[3]);
                    if (glm::length(asteroid.position - planetPosition) < asteroid.radius + planet.body.radius + 1.0f){
                        clearPosition = false;
                        break;
                    }

                    for(const Moon& moon : planet.moons){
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

                for(const Asteroid& other : asteroids){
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
            // alege o directie valida si aplica viteza aleatoare
            asteroid.velocity = glm::normalize(velocity) * speedDistribution(generator);
            asteroid.initialPosition = asteroid.position;
            asteroid.initialVelocity = asteroid.velocity;
            asteroid.initialRadius = asteroid.radius;
            asteroid.destructionTimeRemaining = 0.0f;
            asteroid.isDying = false;
            asteroid.isDestroyed = false;

            asteroid.mesh = ::tema2Meshes::CreateSphere("asteroid_" + std::to_string(i), 1.0f, asteroidColor, 2);
            asteroids.push_back(asteroid);
        }
    }

    void AsteroidField::reset(){
        for(Asteroid& asteroid : asteroids){
            asteroid.position = asteroid.initialPosition;
            asteroid.velocity = asteroid.initialVelocity;
            asteroid.radius = asteroid.initialRadius;
            asteroid.destructionTimeRemaining = 0.0f;
            asteroid.isDying = false;
            asteroid.isDestroyed = false;
        }
    }

    void AsteroidField::update(float deltaTimeSeconds, const SolarSystem& solarSystem){
        // deplaseaza asteroizii activi si rezolva coliziunile cu corpurile fixe
        for(Asteroid& asteroid : asteroids){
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

            const CelestialBody& sun = solarSystem.getSun();
            ResolveStaticCollision(asteroid, glm::vec3(sun.modelMatrix[3]), sun.radius);

            for(const Planet& planet : solarSystem.getPlanets()){
                ResolveStaticCollision(asteroid, glm::vec3(planet.body.modelMatrix[3]), planet.body.radius);
                for(const Moon& moon : planet.moons){
                    ResolveStaticCollision(asteroid, glm::vec3(moon.body.modelMatrix[3]), moon.body.radius);
                }
            }
        }

        // verifica fiecare pereche o singura data si ignora asteroizii distrusi
        for(size_t i = 0; i < asteroids.size(); i++){
            if (asteroids[i].isDying || asteroids[i].isDestroyed){
                continue;
            }
            for(size_t j = i + 1; j < asteroids.size(); j++){
                if (asteroids[j].isDying || asteroids[j].isDestroyed){
                    continue;
                }
                ResolveAsteroidCollision(asteroids[i], asteroids[j]);
            }
        }

        for(Asteroid& asteroid : asteroids){
            if (!asteroid.isDying && !asteroid.isDestroyed){
                ResolveBoundaryCollision(asteroid);
            }
        }
    }

    const std::vector<Asteroid>& AsteroidField::getAsteroids() const{
        return asteroids;
    }

    std::vector<Asteroid>& AsteroidField::getAsteroids(){
        return asteroids;
    }

    void AsteroidField::beginDestruction(Asteroid& asteroid){
        if (asteroid.isDying || asteroid.isDestroyed){
            return;
        }
        asteroid.isDying = true;
        asteroid.destructionTimeRemaining = destructionDuration;
    }

    void AsteroidField::ResolveBoundaryCollision(Asteroid& asteroid){
        const float minimum = mapMinimum + asteroid.radius;
        const float maximum = mapMaximum - asteroid.radius;

        for(int axis = 0; axis < 3; axis++){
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

        // componenta negativa pe normala indica apropierea de suprafata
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

        // la apropiere, actualizeaza vitezele ambilor asteroizi cu raspuns elastic
        const float relativeVelocity = glm::dot(first.velocity - second.velocity, normal);
        if (relativeVelocity > 0.0f){
            first.velocity -= relativeVelocity * normal;
            second.velocity += relativeVelocity * normal;
        }
    }
}
