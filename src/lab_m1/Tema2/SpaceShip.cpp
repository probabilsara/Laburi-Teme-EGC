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
    SpaceShip::SpaceShip() : position(0.0f, 0.0f, 14.0f), yawAngle(glm::pi<float>()){
    }

    void SpaceShip::Init(){
        parts.clear();

        Mesh* body = ::tema2Meshes::CreateCuboid("ship_body", glm::vec3(0.18f, 0.36f, 0.82f));
        Mesh* cockpit = ::tema2Meshes::CreateHemisphere("ship_cockpit", glm::vec3(0.30f, 0.82f, 0.94f));
        Mesh* thruster = ::tema2Meshes::CreateCone("ship_thruster", glm::vec3(0.62f, 0.22f, 0.72f));
        Mesh* wing = ::tema2Meshes::CreateTriangularPrism("ship_wing", glm::vec3(1.0f, 0.40f, 0.08f));

        parts.push_back({body, CreatePartTransform(glm::vec3(0.0f), glm::vec3(0.75f, 0.42f, 2.0f))});
        parts.push_back({cockpit, CreatePartTransform(glm::vec3(0.0f, 0.21f, 0.78f), glm::vec3(0.34f, 0.34f, 0.34f))});
        parts.push_back({thruster, CreatePartTransform(glm::vec3(-0.27f, -0.05f, -1.05f), glm::vec3(0.24f, 0.24f, 0.75f))});
        parts.push_back({thruster, CreatePartTransform(glm::vec3(0.27f, -0.05f, -1.05f), glm::vec3(0.24f, 0.24f, 0.75f))});
        parts.push_back({wing, CreatePartTransform(glm::vec3(0.34f, 0.0f, 0.0f), glm::vec3(1.35f, 0.08f, 1.0f))});
        parts.push_back({wing, CreatePartTransform(glm::vec3(-0.34f, 0.0f, 0.0f), glm::vec3(-1.35f, 0.08f, 1.0f))});
    }

    void SpaceShip::Move(const glm::vec3& localInput, float distance){
        const glm::vec3 forward = GetForward();
        const glm::vec3 right(GetForward().z, 0.0f, -GetForward().x);
        glm::vec3 direction = right * localInput.x + glm::vec3(0.0f, localInput.y, 0.0f) + forward * localInput.z;
        const float inputLength = glm::length(direction);
        if (inputLength > 1.0f){
            direction /= inputLength;
        }
        position += direction * distance;
    }

    void SpaceShip::RotateYaw(float angle){
        yawAngle += angle;
    }

    void SpaceShip::Reset(){
        position = glm::vec3(0.0f, 0.0f, 14.0f);
        yawAngle = glm::pi<float>();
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
        return position + GetForward() * 1.25f;
    }

    glm::mat4 SpaceShip::GetModelMatrix() const{
        glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), position);
        return glm::rotate(modelMatrix, yawAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    }
}