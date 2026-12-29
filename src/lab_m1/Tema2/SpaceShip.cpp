#include "lab_m1/Tema2/SpaceShip.h"
#include "lab_m1/Tema2/meshes.h"

#include <cmath>

static glm::mat4 CreatePartTransform(const glm::vec3& position, const glm::vec3& scale){
    // combina deplasarea si scalarea locale ale fiecarei componente
    glm::mat4 modelMatrix(1.0f);
    modelMatrix = glm::translate(modelMatrix, position);
    return glm::scale(modelMatrix, scale);
}

namespace tema2{
    // A4: acceleratia, viteza maxima si franarea sunt exprimate pe secunda
    static const float thrustAcceleration = 8.0f;
    static const float maximumSpeed = 10.0f;
    static const float brakingDeceleration = 12.0f;
    static const float projectileSpawnOffset = 2.25f;

    SpaceShip::SpaceShip() : position(0.0f, 0.0f, 14.0f), velocity(0.0f), yawAngle(glm::pi<float>()), durability(100.0f){
    }

    void SpaceShip::init(){
        const SpaceShipColors colors =
        {
            glm::vec3(214.0f, 132.0f, 155.0f) / 255.0f,
            glm::vec3(133.0f, 202.0f, 185.0f) / 255.0f,
            glm::vec3(226.0f, 121.0f, 104.0f) / 255.0f,
            glm::vec3(231.0f, 184.0f, 124.0f) / 255.0f
        };
        init(glm::vec3(0.0f, 0.0f, 14.0f), colors, "ship");
    }

    void SpaceShip::init(const glm::vec3& initialPosition, const SpaceShipColors& colors, const std::string& meshPrefix){
        parts.clear();
        position = initialPosition;
        velocity = glm::vec3(0.0f);
        yawAngle = glm::pi<float>();
        durability = 100.0f;

        // construieste nava din forme reutilizabile si transformari locale
        Mesh* body = ::tema2Meshes::CreateCuboid(meshPrefix + "Body", colors.body);
        Mesh* cockpit = ::tema2Meshes::CreateHemisphere(meshPrefix + "Cockpit", colors.cockpit);
        Mesh* thruster = ::tema2Meshes::CreateCone(meshPrefix + "Thruster", colors.thruster);
        Mesh* wing = ::tema2Meshes::CreateTriangularPrism(meshPrefix + "Wing", colors.wing);

        parts.push_back({body, CreatePartTransform(glm::vec3(0.0f), glm::vec3(0.82f, 0.46f, 1.9f))});
        parts.push_back({cockpit, CreatePartTransform(glm::vec3(0.0f, 0.24f, 0.74f), glm::vec3(0.36f, 0.32f, 0.38f))});
        parts.push_back({thruster, CreatePartTransform(glm::vec3(-0.29f, -0.04f, -1.02f), glm::vec3(0.22f, 0.27f, 0.72f))});
        parts.push_back({thruster, CreatePartTransform(glm::vec3(0.29f, -0.04f, -1.02f), glm::vec3(0.22f, 0.27f, 0.72f))});
        parts.push_back({wing, CreatePartTransform(glm::vec3(0.38f, 0.02f, 0.0f), glm::vec3(1.28f, 0.12f, 0.95f))});
        parts.push_back({wing, CreatePartTransform(glm::vec3(-0.38f, 0.02f, 0.0f), glm::vec3(-1.28f, 0.12f, 0.95f))});
    }

    void SpaceShip::UpdateMovement(const glm::vec3& localInput, float deltaTimeSeconds, bool braking){
        const glm::vec3 forward = getForward();
        const glm::vec3 right(forward.z, 0.0f, -forward.x);
        glm::vec3 direction = right * localInput.x + glm::vec3(0.0f, localInput.y, 0.0f) + forward * localInput.z;
        const float inputLength = glm::length(direction);
        if (inputLength > 1.0f){
            // normalizeaza directia diagonala pentru a pastra acceleratia constanta
            direction /= inputLength;
        }

        velocity += direction * thrustAcceleration * deltaTimeSeconds;
        float speed = glm::length(velocity);
        if (speed > maximumSpeed){
            velocity *= maximumSpeed / speed;
            speed = maximumSpeed;
        }

        if (braking && speed > 0.0f){
            // reduce viteza fara a inversa directia la franare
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
        // e = 1: reflecta componenta vitezei pe normala suprafetei
        const glm::vec3 relativeVelocity = velocity - surfaceVelocity;
        const float velocityAlongNormal = glm::dot(relativeVelocity, surfaceNormal);
        if (velocityAlongNormal < 0.0f){
            velocity -= 2.0f * velocityAlongNormal * surfaceNormal;
        }
    }

    void SpaceShip::applyDamage(float damage){
        durability -= damage;
        if (durability < 0.0f){
            durability = 0.0f;
        }
    }

    void SpaceShip::reset(){
        position = glm::vec3(0.0f, 0.0f, 14.0f);
        velocity = glm::vec3(0.0f);
        yawAngle = glm::pi<float>();
        durability = 100.0f;
    }

    const std::vector<SpaceShipPart>& SpaceShip::getParts() const{
        return parts;
    }

    glm::vec3 SpaceShip::getPosition() const{
        return position;
    }

    glm::vec3 SpaceShip::getForward() const{
        return glm::vec3(std::sin(yawAngle), 0.0f, std::cos(yawAngle));
    }

    glm::vec3 SpaceShip::getMuzzlePosition() const{
        return position + getForward() * projectileSpawnOffset;
    }

    glm::mat4 SpaceShip::getModelMatrix() const{
        glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), position);
        return glm::rotate(modelMatrix, yawAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    float SpaceShip::getCollisionRadius() const{
        return 2.0f;
    }

    float SpaceShip::getDurability() const{
        return durability;
    }

    bool SpaceShip::isAlive() const{
        return durability > 0.0f;
    }
}