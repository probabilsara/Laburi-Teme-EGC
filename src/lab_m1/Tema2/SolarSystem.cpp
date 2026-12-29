#include "lab_m1/Tema2/SolarSystem.h"

#include <cmath>
#include <string>

#include "lab_m1/Tema2/meshes.h"

namespace tema2
{
    void SolarSystem::Init(){
        sun.mesh = ::tema2Meshes::CreateSphere("sun", 1.0f, glm::vec3(255.0f, 238.0f, 80.0f) / 255.0f, 3);
        sun.radius = 1.6f;
        sunRotationAngle = 0.0f;
        planets.clear();

        struct PlanetConfig
        {
            const char* name;
            float radius;
            float orbitRadius;
            float orbitSpeedDegrees;
            glm::vec3 color;
        };

        const PlanetConfig planetConfigs[] =
        {
            {"Mercury", 0.22f, 2.6f, 28.0f, glm::vec3(99.0f, 99.0f, 99.0f) / 255.0f},
            {"Venus", 0.32f, 3.8f, 22.0f, glm::vec3(255.0f, 141.0f, 0.0f) / 255.0f},
            {"Earth", 0.35f, 5.0f, 18.0f, glm::vec3(167.0f, 206.0f, 221.0f) / 255.0f},
            {"Mars", 0.27f, 6.2f, 14.0f, glm::vec3(255.0f, 77.0f, 4.0f) / 255.0f},
            {"Jupiter", 0.90f, 8.0f, 10.0f, glm::vec3(244.0f, 128.0f, 32.0f) / 255.0f},
            {"Saturn", 0.75f, 9.9f, 7.0f, glm::vec3(140.0f, 110.0f, 82.0f) / 255.0f},
            {"Uranus", 0.58f, 11.7f, 5.0f, glm::vec3(105.0f, 163.0f, 181.0f) / 255.0f}
        };

        const unsigned int planetCount = sizeof(planetConfigs) / sizeof(planetConfigs[0]);
        planets.reserve(planetCount);

        for (unsigned int i = 0; i < planetCount; ++i){
            Planet planet;
            planet.body.mesh = ::tema2Meshes::CreateSphere(planetConfigs[i].name, 1.0f, planetConfigs[i].color, 2);
            planet.body.radius = planetConfigs[i].radius;
            planet.body.modelMatrix = glm::mat4(1.0f);
            planet.ringMesh = nullptr;
            planet.orbitRadius = planetConfigs[i].orbitRadius;
            planet.orbitSpeedDegrees = planetConfigs[i].orbitSpeedDegrees;
            planet.orbitalAngle = 2.0f * glm::pi<float>() * static_cast<float>(i) / planetCount;

            Moon moon;
            moon.body.mesh = ::tema2Meshes::CreateSphere(std::string(planetConfigs[i].name) + "_moon", 1.0f, glm::vec3(0.72f, 0.72f, 0.76f), 1);
            moon.body.radius = glm::max(0.08f, planet.body.radius * 0.25f);
            moon.orbitRadius = planet.body.radius * 1.6f + 0.2f;
            moon.orbitSpeedDegrees = 75.0f + 5.0f * static_cast<float>(i);
            moon.orbitalAngle = glm::pi<float>() * static_cast<float>(i) / planetCount;
            planet.moons.push_back(moon);

            if (std::string(planetConfigs[i].name) == "Saturn"){
                planet.ringMesh = ::tema2Meshes::CreateRing(
                    "saturnRing",
                    1.35f,
                    2.35f,
                    glm::vec3(162.0f, 137.0f, 115.0f) / 255.0f,
                    96
                );
            }

            planets.push_back(planet);
        }

        Update(0.0f);
    }

    void SolarSystem::Update(float deltaTimeSeconds){
        sunRotationAngle += glm::radians(20.0f) * deltaTimeSeconds;
        sun.modelMatrix = glm::rotate(glm::mat4(1.0f), sunRotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
        sun.modelMatrix = glm::scale(sun.modelMatrix, glm::vec3(sun.radius));

        for (Planet& planet : planets){
            planet.orbitalAngle += glm::radians(planet.orbitSpeedDegrees) * deltaTimeSeconds;

            const glm::vec3 position(planet.orbitRadius * std::cos(planet.orbitalAngle), 0.0f, planet.orbitRadius * std::sin(planet.orbitalAngle));

            planet.body.modelMatrix = glm::translate(glm::mat4(1.0f), position);
            planet.body.modelMatrix = glm::scale(planet.body.modelMatrix, glm::vec3(planet.body.radius));

            for (Moon& moon : planet.moons){
                moon.orbitalAngle += glm::radians(moon.orbitSpeedDegrees) * deltaTimeSeconds;
                const glm::vec3 moonPosition(
                    position.x + moon.orbitRadius * std::cos(moon.orbitalAngle),
                    position.y,
                    position.z + moon.orbitRadius * std::sin(moon.orbitalAngle)
                );
                moon.body.modelMatrix = glm::translate(glm::mat4(1.0f), moonPosition);
                moon.body.modelMatrix = glm::scale(moon.body.modelMatrix, glm::vec3(moon.body.radius));
            }
        }
    }

    void SolarSystem::Reset(){
        sunRotationAngle = 0.0f;
        const float planetCount = static_cast<float>(planets.size());
        for (size_t i = 0; i < planets.size(); ++i){
            Planet& planet = planets[i];
            planet.orbitalAngle = 2.0f * glm::pi<float>() * static_cast<float>(i) / planetCount;
            for (Moon& moon : planet.moons){
                moon.orbitalAngle = glm::pi<float>() * static_cast<float>(i) / planetCount;
            }
        }
        Update(0.0f);
    }

    const CelestialBody& SolarSystem::GetSun() const{
        return sun;
    }

    const std::vector<Planet>& SolarSystem::GetPlanets() const{
        return planets;
    }
}