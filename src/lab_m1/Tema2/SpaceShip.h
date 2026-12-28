#pragma once

#include <vector>

#include "core/gpu/mesh.h"

namespace tema2
{
    struct SpaceShipPart
    {
        Mesh* mesh;
        glm::mat4 localModelMatrix;
    };

    class SpaceShip
    {
    public:
        SpaceShip();
        void Init();
        void Move(const glm::vec3& localInput, float distance);
        void RotateYaw(float angle);
        void Reset();
        glm::vec3 GetPosition() const;
        glm::vec3 GetForward() const;
        glm::vec3 GetMuzzlePosition() const;
        glm::mat4 GetModelMatrix() const;
        const std::vector<SpaceShipPart>& GetParts() const;

    private:
        std::vector<SpaceShipPart> parts;
        glm::vec3 position;
        float yawAngle;
    };
}