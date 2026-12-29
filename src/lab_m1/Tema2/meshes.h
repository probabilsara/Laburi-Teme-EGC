#pragma once

#include "core/gpu/mesh.h"

namespace tema2Meshes
{
    Mesh* CreateSphere(const std::string &name, float radius, glm::vec3 color, unsigned int fragmentationDepth);
    Mesh* CreateRing(const std::string& name, float innerRadius, float outerRadius, const glm::vec3& color, unsigned int segments);
    
    Mesh* CreateCuboid(const std::string& name, const glm::vec3& color);
    Mesh* CreateHemisphere(const std::string& name, const glm::vec3& color);
    Mesh* CreateCone(const std::string& name, const glm::vec3& color);
    Mesh* CreateTriangularPrism(const std::string& name, const glm::vec3& color);
}
