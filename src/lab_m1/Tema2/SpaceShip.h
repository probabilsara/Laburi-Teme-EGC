#pragma once

#include <string>
#include <vector>

#include "core/gpu/mesh.h"

namespace tema2{
    struct SpaceShipPart{
        Mesh* mesh;
        glm::mat4 localModelMatrix;
    };

    struct SpaceShipColors{
        glm::vec3 body;
        glm::vec3 cockpit;
        glm::vec3 thruster;
        glm::vec3 wing;
    };

    class SpaceShip{
    public:
        SpaceShip();
        void init();
        void init(const glm::vec3& initialPosition, const SpaceShipColors& colors, const std::string& meshPrefix);
        void UpdateMovement(const glm::vec3& localInput, float deltaTimeSeconds, bool braking);
        void RotateYaw(float angle);
        void SetPosition(const glm::vec3& position);
        void SetYawAngle(float angle);
        
        // reflecta doar componenta de apropiere, tinand cont de viteza suprafetei
        void BounceFromSurface(const glm::vec3& surfaceNormal, const glm::vec3& surfaceVelocity = glm::vec3(0.0f));
        void applyDamage(float damage);
        void reset();
        glm::vec3 getPosition() const;
        glm::vec3 getForward() const;
        glm::vec3 getMuzzlePosition() const;
        glm::mat4 getModelMatrix() const;
        float getCollisionRadius() const;
        float getDurability() const;
        bool isAlive() const;
        const std::vector<SpaceShipPart>& getParts() const;

    private:
        std::vector<SpaceShipPart> parts;
        glm::vec3 position;

        // A4: viteza persistenta permite acceleratie, inertie, franare si ricoseu
        glm::vec3 velocity;
        float yawAngle;
        float durability;
    };
}