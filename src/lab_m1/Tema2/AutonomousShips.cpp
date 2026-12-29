#include "lab_m1/Tema2/AutonomousShips.h"

#include <cmath>
#include <random>
#include <string>

using namespace std;

namespace
{
    const float mapMinimum = -100.0f;
    const float mapMaximum = 100.0f;
    const float shipBoundaryRadius = 2.0f;
}

namespace tema2
{
    void AutonomousShips::Init(){
        ships.clear();

        struct ShipConfig
        {
            glm::vec3 position;
            glm::vec3 color;
        };

        const ShipConfig shipConfigs[] =
        {
            {glm::vec3(20.0f, 5.0f, 0.0f), glm::vec3(255.0f, 219.0f, 219.0f) / 255.0f},
            {glm::vec3(-20.0f, -5.0f, 0.0f), glm::vec3(255.0f, 242.0f, 230.0f) / 255.0f},
            {glm::vec3(0.0f, 15.0f, -25.0f), glm::vec3(249.0f, 255.0f, 224.0f) / 255.0f},
            {glm::vec3(30.0f, -10.0f, -20.0f), glm::vec3(219.0f, 231.0f, 255.0f) / 255.0f},
            {glm::vec3(-30.0f, 12.0f, -20.0f), glm::vec3(236.0f, 222.0f, 255.0f) / 255.0f},
            {glm::vec3(0.0f, -15.0f, 25.0f), glm::vec3(255.0f, 219.0f, 219.0f) / 255.0f},
            {glm::vec3(45.0f, 0.0f, 20.0f), glm::vec3(255.0f, 242.0f, 230.0f) / 255.0f},
            {glm::vec3(-45.0f, 0.0f, 20.0f), glm::vec3(249.0f, 255.0f, 224.0f) / 255.0f}
        };

        mt19937 generator(230);
        uniform_real_distribution<float> directionDistribution(-1.0f, 1.0f);
        uniform_real_distribution<float> speedDistribution(2.0f, 4.0f);

        for (size_t i = 0; i < sizeof(shipConfigs) / sizeof(shipConfigs[0]); ++i){
            AutonomousShip ship;
            const glm::vec3 bodyColor = shipConfigs[i].color;
            const SpaceShipColors colors =
            {
                bodyColor,
                (bodyColor + glm::vec3(1.0f)) * 0.5f,
                bodyColor * 0.75f,
                bodyColor
            };
            const string meshPrefix = "autonomousShip" + to_string(i);
            ship.ship.Init(shipConfigs[i].position, colors, meshPrefix);

            glm::vec3 direction(
                directionDistribution(generator),
                directionDistribution(generator),
                directionDistribution(generator)
            );
            if (glm::length(direction) < 0.01f){
                direction = glm::vec3(1.0f, 0.0f, 0.0f);
            }
            ship.velocity = glm::normalize(direction) * speedDistribution(generator);
            ship.ship.SetYawAngle(atan2(ship.velocity.x, ship.velocity.z));
            ships.push_back(ship);
        }
    }

    void AutonomousShips::Update(float deltaTimeSeconds){
        for (AutonomousShip& ship : ships){
            ship.ship.SetPosition(ship.ship.GetPosition() + ship.velocity * deltaTimeSeconds);
            ResolveBoundaryCollision(ship);
            ship.ship.SetYawAngle(atan2(ship.velocity.x, ship.velocity.z));
        }
    }

    const vector<AutonomousShip>& AutonomousShips::GetShips() const{
        return ships;
    }

    void AutonomousShips::ResolveBoundaryCollision(AutonomousShip& ship){
        const float minimum = mapMinimum + shipBoundaryRadius;
        const float maximum = mapMaximum - shipBoundaryRadius;
        glm::vec3 position = ship.ship.GetPosition();

        for (int axis = 0; axis < 3; ++axis){
            if (position[axis] < minimum){
                position[axis] = minimum;
                ship.velocity[axis] = abs(ship.velocity[axis]);
            } else if (position[axis] > maximum){
                position[axis] = maximum;
                ship.velocity[axis] = -abs(ship.velocity[axis]);
            }
        }
        ship.ship.SetPosition(position);
    }
}
