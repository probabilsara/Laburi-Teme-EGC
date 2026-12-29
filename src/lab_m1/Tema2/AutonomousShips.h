#pragma once

#include <vector>

#include "lab_m1/Tema2/SpaceShip.h"

namespace tema2{
    // starea navei npc, cu viteza orizontala pentru pastrarea altitudinii
    struct AutonomousShip{
        SpaceShip ship;
        glm::vec3 velocity;
        glm::vec3 initialPosition;
        glm::vec3 initialVelocity;
        float destructionTimeRemaining;
        bool isDying;
        bool isDestroyed;
    };

    // miscarea, limitele, separarea si distrugerea navelor npc
    class AutonomousShips{
    public:
        void init();
        void reset();
        void update(float deltaTimeSeconds);
        const std::vector<AutonomousShip>& getShips() const;
        std::vector<AutonomousShip>& getShips();
        void beginDestruction(AutonomousShip& autonomousShip);

    private:
        std::vector<AutonomousShip> ships;

        // navele npc ricoseaza la margini si se separa la contact
        void ResolveBoundaryCollision(AutonomousShip& autonomousShip);
        void ResolveShipCollision(AutonomousShip& first, AutonomousShip& second);
    };
}
