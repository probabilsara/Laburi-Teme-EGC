#include "lab_m1/Tema2/SolarSystem.h"

#include <cstddef>
#include <cmath>
#include <string>

#include "lab_m1/Tema2/meshes.h"

namespace tema2{
    void SolarSystem::init(){
        sun.mesh = ::tema2Meshes::CreateSphere("sun", 1.0f, glm::vec3(255.0f, 226.0f, 96.0f) / 255.0f, 3);
        sun.radius = 1.7f;
        sunRotationAngle = 0.0f;
        planets.clear();

        struct PlanetConfig{
            const char* name;
            float radius;
            float orbitRadius;
            float orbitSpeedDegrees;
            glm::vec3 color;
        };

        const PlanetConfig planetConfigs[] =
        {
            {"Mercury", 0.24f, 2.8f, 26.0f, glm::vec3(123.0f, 111.0f, 104.0f) / 255.0f},
            {"Venus", 0.34f, 4.0f, 20.0f, glm::vec3(234.0f, 157.0f, 82.0f) / 255.0f},
            {"Earth", 0.38f, 5.3f, 17.0f, glm::vec3(105.0f, 171.0f, 205.0f) / 255.0f},
            {"Mars", 0.29f, 6.6f, 13.0f, glm::vec3(211.0f, 87.0f, 52.0f) / 255.0f},
            {"Jupiter", 0.96f, 8.4f, 9.0f, glm::vec3(218.0f, 145.0f, 91.0f) / 255.0f},
            {"Saturn", 0.79f, 10.1f, 6.5f, glm::vec3(177.0f, 151.0f, 112.0f) / 255.0f},
            {"Uranus", 0.63f, 12.0f, 4.5f, glm::vec3(111.0f, 181.0f, 190.0f) / 255.0f}
        };

        const std::size_t planetCount = sizeof(planetConfigs) / sizeof(planetConfigs[0]);
        planets.reserve(planetCount);

        for(std::size_t i = 0; i < planetCount; i++){
            Planet planet;
            planet.body.mesh = ::tema2Meshes::CreateSphere(planetConfigs[i].name, 1.0f, planetConfigs[i].color, 2);
            planet.body.radius = planetConfigs[i].radius;
            planet.body.modelMatrix = glm::mat4(1.0f);
            planet.ringMesh = nullptr;
            planet.orbitRadius = planetConfigs[i].orbitRadius;
            planet.orbitSpeedDegrees = planetConfigs[i].orbitSpeedDegrees;
            planet.orbitalAngle = 2.0f * glm::pi<float>() * i / planetCount;

            Moon moon;
            moon.body.mesh = ::tema2Meshes::CreateSphere(std::string(planetConfigs[i].name) + "_moon", 1.0f, glm::vec3(0.68f, 0.73f, 0.78f), 1);
            moon.body.radius = glm::max(0.09f, planet.body.radius * 0.28f);
            moon.orbitRadius = planet.body.radius * 1.7f + 0.25f;
            moon.orbitSpeedDegrees = 68.0f + 6.0f * i;
            moon.orbitalAngle = glm::pi<float>() * i / planetCount;
            planet.moons.push_back(moon);

            // A8: ataseaza inelul de transformarea lui Saturn
            if (std::string(planetConfigs[i].name) == "Saturn"){
                planet.ringMesh = ::tema2Meshes::CreateRing("saturnRing", 1.45f, 2.50f, glm::vec3(174.0f, 145.0f, 119.0f) / 255.0f, 88);
            }

            planets.push_back(planet);
        }

        update(0.0f);
    }

    void SolarSystem::update(float deltaTimeSeconds){
        // roteste soarele si deplaseaza planetele si lunile pe orbite
        sunRotationAngle += glm::radians(20.0f) * deltaTimeSeconds;
        sun.modelMatrix = glm::rotate(glm::mat4(1.0f), sunRotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
        sun.modelMatrix = glm::scale(sun.modelMatrix, glm::vec3(sun.radius));

        for(Planet& planet : planets){
            planet.orbitalAngle += glm::radians(planet.orbitSpeedDegrees) * deltaTimeSeconds;

            const glm::vec3 position(planet.orbitRadius * std::cos(planet.orbitalAngle), 0.0f, planet.orbitRadius * std::sin(planet.orbitalAngle));

            planet.body.modelMatrix = glm::translate(glm::mat4(1.0f), position);
            planet.body.modelMatrix = glm::scale(planet.body.modelMatrix, glm::vec3(planet.body.radius));

            for(Moon& moon : planet.moons){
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

    void SolarSystem::reset(){
        // restaureaza fazele orbitale initiale si matricele corpurilor
        sunRotationAngle = 0.0f;
        const std::size_t planetCount = planets.size();
        for(std::size_t i = 0; i < planets.size(); i++){
            Planet& planet = planets[i];
            planet.orbitalAngle = 2.0f * glm::pi<float>() * i / planetCount;
            for(Moon& moon : planet.moons){
                moon.orbitalAngle = glm::pi<float>() * i / planetCount;
            }
        }
        update(0.0f);
    }

    const CelestialBody& SolarSystem::getSun() const{
        return sun;
    }

    const std::vector<Planet>& SolarSystem::getPlanets() const{
        return planets;
    }
}