#pragma once

#include <string>
#include <vector>

#include "core/gpu/mesh.h"

namespace tema2
{
    struct SpaceShipPart
    {
        Mesh* mesh;
        glm::mat4 localModelMatrix;
    };

    struct SpaceShipColors
    {
        glm::vec3 body;
        glm::vec3 cockpit;
        glm::vec3 thruster;
        glm::vec3 wing;
    };

    class SpaceShip
    {
    public:
        SpaceShip();
        void Init();
        void Init(const glm::vec3& initialPosition, const SpaceShipColors& colors, const std::string& meshPrefix);
        void UpdateMovement(const glm::vec3& localInput, float deltaTimeSeconds, bool braking);
        void RotateYaw(float angle);
        void SetPosition(const glm::vec3& position);
        void SetYawAngle(float angle);
        void BounceFromSurface(const glm::vec3& surfaceNormal, const glm::vec3& surfaceVelocity = glm::vec3(0.0f));
        void ApplyDamage(float damage);
        void Reset();
        glm::vec3 GetPosition() const;
        glm::vec3 GetForward() const;
        glm::vec3 GetMuzzlePosition() const;
        glm::mat4 GetModelMatrix() const;
        float GetCollisionRadius() const;
        float GetDurability() const;
        bool IsAlive() const;
        const std::vector<SpaceShipPart>& GetParts() const;

    private:
        std::vector<SpaceShipPart> parts;
        glm::vec3 position;
        glm::vec3 velocity;
        float yawAngle;
        float durability;
    };
}