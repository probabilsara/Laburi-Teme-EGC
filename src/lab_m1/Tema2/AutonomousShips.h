#pragma once

#include <vector>

#include "lab_m1/Tema2/SpaceShip.h"

namespace tema2
{
    struct AutonomousShip
    {
        SpaceShip ship;
        glm::vec3 velocity;
        glm::vec3 initialPosition;
        glm::vec3 initialVelocity;
        float destructionTimeRemaining;
        bool isDying;
        bool isDestroyed;
    };

    class AutonomousShips
    {
    public:
        void Init();
        void Reset();
        void Update(float deltaTimeSeconds);
        const std::vector<AutonomousShip>& GetShips() const;
        std::vector<AutonomousShip>& GetShips();
        void BeginDestruction(AutonomousShip& ship);

    private:
        std::vector<AutonomousShip> ships;

        void ResolveBoundaryCollision(AutonomousShip& ship);
        void ResolveShipCollision(AutonomousShip& first, AutonomousShip& second);
    };
}
