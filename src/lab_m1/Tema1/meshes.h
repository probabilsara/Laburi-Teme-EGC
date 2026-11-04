#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace meshes
{
    Mesh* CreateSquare(const std::string &name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateRectangle(const std::string &name, glm::vec3 leftBottomCorner, float width, float height, glm::vec3 color, bool fill = false);
    Mesh* CreateTriangle(const std::string &name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateDiamond(const std::string &name, glm::vec3 center, float width, float height, glm::vec3 color, bool fill = false);

    Mesh* CreateCircle(const std::string &name, glm::vec3 center, float radius, glm::vec3 color, bool fill = false);
    Mesh* CreateHeart(const std::string &name, glm::vec3 center, float size, glm::vec3 color, bool fill = false);
    Mesh* CreateSword(const std::string &name, glm::vec3 leftBottomCorner, float baseWidth, float baseHeight, float edgeWidth, float edgeHeight, float tip, glm::vec3 color, bool fill = false);
}
