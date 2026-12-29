#pragma once

#include <vector>

#include "lab_m1/Tema2/SpaceShip.h"

namespace tema2
{
    struct AutonomousShip
    {
        SpaceShip ship;
        glm::vec3 velocity;
    };

    class AutonomousShips
    {
    public:
        void Init();
        void Update(float deltaTimeSeconds);
        const std::vector<AutonomousShip>& GetShips() const;

    private:
        std::vector<AutonomousShip> ships;

        void ResolveBoundaryCollision(AutonomousShip& ship);
    };
}
