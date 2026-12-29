#include "lab_m1/Tema2/AutonomousShips.h"

#include <cmath>
#include <random>
#include <string>

using namespace std;

static const float mapMinimum = -100.0f;
static const float mapMaximum = 100.0f;
static const float destructionDuration = 0.5f; // t pana cand nava distrusa dispare

namespace tema2{
    void AutonomousShips::init(){
        ships.clear();

        struct ShipConfig{
            glm::vec3 position;
            glm::vec3 color;
        };

        const ShipConfig shipConfigs[] =
        {
            {glm::vec3(18.0f, 6.0f, -3.0f), glm::vec3(225.0f, 164.0f, 183.0f) / 255.0f},
            {glm::vec3(-23.0f, -4.0f, 2.0f), glm::vec3(237.0f, 205.0f, 169.0f) / 255.0f},
            {glm::vec3(3.0f, 17.0f, -27.0f), glm::vec3(192.0f, 218.0f, 160.0f) / 255.0f},
            {glm::vec3(32.0f, -12.0f, -18.0f), glm::vec3(155.0f, 187.0f, 229.0f) / 255.0f},
            {glm::vec3(-33.0f, 10.0f, -23.0f), glm::vec3(198.0f, 171.0f, 220.0f) / 255.0f},
            {glm::vec3(-2.0f, -17.0f, 28.0f), glm::vec3(224.0f, 177.0f, 156.0f) / 255.0f},
            {glm::vec3(43.0f, 2.0f, 23.0f), glm::vec3(160.0f, 205.0f, 198.0f) / 255.0f},
            {glm::vec3(-47.0f, -2.0f, 18.0f), glm::vec3(215.0f, 196.0f, 151.0f) / 255.0f}
        };

        // seedul fix pastreaza aceleasi directii si viteze intre rulari
        mt19937 generator(917);
        uniform_real_distribution<float> directionDistribution(-1.0f, 1.0f);
        uniform_real_distribution<float> speedDistribution(2.3f, 4.2f);

        for(size_t i = 0; i < sizeof(shipConfigs) / sizeof(shipConfigs[0]); i++){
            AutonomousShip autonomousShip;
            const glm::vec3 bodyColor = shipConfigs[i].color;
            const SpaceShipColors colors =
            {
                bodyColor,
                (bodyColor + glm::vec3(1.0f)) * 0.5f,
                bodyColor * 0.75f,
                bodyColor
            };
            const string meshPrefix = "autonomousShip" + to_string(i);
            autonomousShip.ship.init(shipConfigs[i].position, colors, meshPrefix);

            // navele npc zboara orizontal si isi pastreaza altitudinea initiala
            glm::vec3 direction(
                directionDistribution(generator),
                0.0f,
                directionDistribution(generator)
            );
            if (glm::length(direction) < 0.01f){
                direction = glm::vec3(1.0f, 0.0f, 0.0f);
            }
            autonomousShip.velocity = glm::normalize(direction) * speedDistribution(generator);
            autonomousShip.initialPosition = shipConfigs[i].position;
            autonomousShip.initialVelocity = autonomousShip.velocity;
            autonomousShip.destructionTimeRemaining = 0.0f;
            autonomousShip.isDying = false;
            autonomousShip.isDestroyed = false;
            autonomousShip.ship.SetYawAngle(atan2(autonomousShip.velocity.x, autonomousShip.velocity.z));
            ships.push_back(autonomousShip);
        }
    }

    void AutonomousShips::reset(){
        for(AutonomousShip& autonomousShip : ships){
            autonomousShip.ship.SetPosition(autonomousShip.initialPosition);
            autonomousShip.velocity = autonomousShip.initialVelocity;
            autonomousShip.destructionTimeRemaining = 0.0f;
            autonomousShip.isDying = false;
            autonomousShip.isDestroyed = false;
            autonomousShip.ship.SetYawAngle(atan2(autonomousShip.velocity.x, autonomousShip.velocity.z));
        }
    }

    void AutonomousShips::update(float deltaTimeSeconds){
        // deplaseaza navele active si rezolva coliziunile dintre ele
        for(AutonomousShip& autonomousShip : ships){
            if (autonomousShip.isDestroyed){
                continue;
            }
            if (autonomousShip.isDying){
                autonomousShip.destructionTimeRemaining -= deltaTimeSeconds;
                if (autonomousShip.destructionTimeRemaining <= 0.0f){
                    autonomousShip.isDestroyed = true;
                }
                continue;
            }
            autonomousShip.ship.SetPosition(autonomousShip.ship.getPosition() + autonomousShip.velocity * deltaTimeSeconds);
            ResolveBoundaryCollision(autonomousShip);
            autonomousShip.ship.SetYawAngle(atan2(autonomousShip.velocity.x, autonomousShip.velocity.z));
        }

        for(size_t i = 0; i < ships.size(); i++){
            if (ships[i].isDying || ships[i].isDestroyed){
                continue;
            }
            for(size_t j = i + 1; j < ships.size(); j++){
                if (ships[j].isDying || ships[j].isDestroyed){
                    continue;
                }
                ResolveShipCollision(ships[i], ships[j]);
            }
        }
    }

    void AutonomousShips::beginDestruction(AutonomousShip& autonomousShip){
        if (autonomousShip.isDying || autonomousShip.isDestroyed){
            return;
        }
        autonomousShip.isDying = true;
        autonomousShip.destructionTimeRemaining = destructionDuration;
    }

    const vector<AutonomousShip>& AutonomousShips::getShips() const{
        return ships;
    }

    vector<AutonomousShip>& AutonomousShips::getShips(){
        return ships;
    }

    void AutonomousShips::ResolveBoundaryCollision(AutonomousShip& autonomousShip){
        const float minimum = mapMinimum;
        const float maximum = mapMaximum;
        glm::vec3 position = autonomousShip.ship.getPosition();

        for(int axis = 0; axis < 3; axis += 2){
            if (position[axis] < minimum){
                position[axis] = minimum;
                autonomousShip.velocity[axis] = abs(autonomousShip.velocity[axis]);
            } else if (position[axis] > maximum){
                position[axis] = maximum;
                autonomousShip.velocity[axis] = -abs(autonomousShip.velocity[axis]);
            }
        }
        autonomousShip.ship.SetPosition(position);
    }

    void AutonomousShips::ResolveShipCollision(AutonomousShip& first, AutonomousShip& second){
        const glm::vec3 separation = second.ship.getPosition() - first.ship.getPosition();
        const float minimumDistance = first.ship.getCollisionRadius() + second.ship.getCollisionRadius();
        if (abs(separation.y) >= minimumDistance){
            return;
        }

        const float minimumHorizontalDistance = sqrt(minimumDistance * minimumDistance - separation.y * separation.y);
        const glm::vec3 horizontalSeparation(separation.x, 0.0f, separation.z);
        const float horizontalDistance = glm::length(horizontalSeparation);
        if (horizontalDistance >= minimumHorizontalDistance){
            return;
        }

        glm::vec3 normal(1.0f, 0.0f, 0.0f);
        if (horizontalDistance > 0.0001f){
            normal = horizontalSeparation / horizontalDistance;
        }

        const float overlap = minimumHorizontalDistance - horizontalDistance + 0.001f;
        first.ship.SetPosition(first.ship.getPosition() - normal * (overlap * 0.5f));
        second.ship.SetPosition(second.ship.getPosition() + normal * (overlap * 0.5f));

        // schimba doar componentele vitezei pe normala la apropierea navelor
        const float relativeVelocity = glm::dot(first.velocity - second.velocity, normal);
        if (relativeVelocity > 0.0f){
            first.velocity -= relativeVelocity * normal;
            second.velocity += relativeVelocity * normal;
            first.ship.SetYawAngle(atan2(first.velocity.x, first.velocity.z));
            second.ship.SetYawAngle(atan2(second.velocity.x, second.velocity.z));
        }
    }
}
