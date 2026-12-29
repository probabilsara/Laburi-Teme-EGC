#include "lab_m1/Tema2/SpaceShip.h"
#include "lab_m1/Tema2/meshes.h"

#include <cmath>

static glm::mat4 CreatePartTransform(const glm::vec3& position, const glm::vec3& scale){
    glm::mat4 modelMatrix(1.0f);
    modelMatrix = glm::translate(modelMatrix, position);
    return glm::scale(modelMatrix, scale);
}

namespace tema2
{
    namespace
    {
        const float thrustAcceleration = 8.0f;
        const float maximumSpeed = 10.0f;
        const float brakingDeceleration = 12.0f;
    }

    SpaceShip::SpaceShip() : position(0.0f, 0.0f, 14.0f), velocity(0.0f), yawAngle(glm::pi<float>()), durability(100.0f){
    }

    void SpaceShip::Init(){
        const SpaceShipColors colors =
        {
            glm::vec3(255.0f, 170.0f, 165.0f) / 255.0f,
            glm::vec3(168.0f, 230.0f, 207.0f) / 255.0f,
            glm::vec3(255.0f, 139.0f, 148.0f) / 255.0f,
            glm::vec3(255.0f, 211.0f, 182.0f) / 255.0f
        };
        Init(glm::vec3(0.0f, 0.0f, 14.0f), colors, "ship");
    }

    void SpaceShip::Init(const glm::vec3& initialPosition, const SpaceShipColors& colors, const std::string& meshPrefix){
        parts.clear();
        position = initialPosition;
        velocity = glm::vec3(0.0f);
        yawAngle = glm::pi<float>();
        durability = 100.0f;

        Mesh* body = ::tema2Meshes::CreateCuboid(meshPrefix + "Body", colors.body);
        Mesh* cockpit = ::tema2Meshes::CreateHemisphere(meshPrefix + "Cockpit", colors.cockpit);
        Mesh* thruster = ::tema2Meshes::CreateCone(meshPrefix + "Thruster", colors.thruster);
        Mesh* wing = ::tema2Meshes::CreateTriangularPrism(meshPrefix + "Wing", colors.wing);

        parts.push_back({body, CreatePartTransform(glm::vec3(0.0f), glm::vec3(0.75f, 0.42f, 2.0f))});
        parts.push_back({cockpit, CreatePartTransform(glm::vec3(0.0f, 0.21f, 0.78f), glm::vec3(0.34f, 0.34f, 0.34f))});
        parts.push_back({thruster, CreatePartTransform(glm::vec3(-0.27f, -0.05f, -1.05f), glm::vec3(0.24f, 0.24f, 0.75f))});
        parts.push_back({thruster, CreatePartTransform(glm::vec3(0.27f, -0.05f, -1.05f), glm::vec3(0.24f, 0.24f, 0.75f))});
        parts.push_back({wing, CreatePartTransform(glm::vec3(0.34f, 0.0f, 0.0f), glm::vec3(1.35f, 0.08f, 1.0f))});
        parts.push_back({wing, CreatePartTransform(glm::vec3(-0.34f, 0.0f, 0.0f), glm::vec3(-1.35f, 0.08f, 1.0f))});
    }

    void SpaceShip::UpdateMovement(const glm::vec3& localInput, float deltaTimeSeconds, bool braking){
        const glm::vec3 forward = GetForward();
        const glm::vec3 right(forward.z, 0.0f, -forward.x);
        glm::vec3 direction = right * localInput.x + glm::vec3(0.0f, localInput.y, 0.0f) + forward * localInput.z;
        const float inputLength = glm::length(direction);
        if (inputLength > 1.0f){
            direction /= inputLength;
        }

        velocity += direction * thrustAcceleration * deltaTimeSeconds;
        float speed = glm::length(velocity);
        if (speed > maximumSpeed){
            velocity *= maximumSpeed / speed;
            speed = maximumSpeed;
        }

        if (braking && speed > 0.0f){
            const float newSpeed = glm::max(speed - brakingDeceleration * deltaTimeSeconds, 0.0f);
            velocity *= newSpeed / speed;
        }
        position += velocity * deltaTimeSeconds;
    }

    void SpaceShip::RotateYaw(float angle){
        yawAngle += angle;
    }

    void SpaceShip::SetPosition(const glm::vec3& newPosition){
        position = newPosition;
    }

    void SpaceShip::SetYawAngle(float angle){
        yawAngle = angle;
    }

    void SpaceShip::BounceFromSurface(const glm::vec3& surfaceNormal, const glm::vec3& surfaceVelocity){
        const glm::vec3 relativeVelocity = velocity - surfaceVelocity;
        const float velocityAlongNormal = glm::dot(relativeVelocity, surfaceNormal);
        if (velocityAlongNormal < 0.0f){
            velocity -= 2.0f * velocityAlongNormal * surfaceNormal;
        }
    }

    void SpaceShip::ApplyDamage(float damage){
        durability -= damage;
        if (durability < 0.0f){
            durability = 0.0f;
        }
    }

    void SpaceShip::Reset(){
        position = glm::vec3(0.0f, 0.0f, 14.0f);
        velocity = glm::vec3(0.0f);
        yawAngle = glm::pi<float>();
        durability = 100.0f;
    }

    const std::vector<SpaceShipPart>& SpaceShip::GetParts() const{
        return parts;
    }

    glm::vec3 SpaceShip::GetPosition() const{
        return position;
    }

    glm::vec3 SpaceShip::GetForward() const{
        return glm::vec3(std::sin(yawAngle), 0.0f, std::cos(yawAngle));
    }

    glm::vec3 SpaceShip::GetMuzzlePosition() const{
        return position + GetForward() * 2.15f;
    }

    glm::mat4 SpaceShip::GetModelMatrix() const{
        glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), position);
        return glm::rotate(modelMatrix, yawAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    float SpaceShip::GetCollisionRadius() const{
        return 2.0f;
    }

    float SpaceShip::GetDurability() const{
        return durability;
    }

    bool SpaceShip::IsAlive() const{
        return durability > 0.0f;
    }
}