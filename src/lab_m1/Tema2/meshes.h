#pragma once

#include <vector>

#include "core/gpu/mesh.h"

namespace tema2Meshes{
    Mesh* CreateSphere(const std::string &name, float radius, glm::vec3 color, int fragmentationDepth);
    void initMeshFromIndices(Mesh* mesh, const std::vector<VertexFormat>& vertices, const std::vector<unsigned int>& indices);
    
    Mesh* CreateCuboid(const std::string& name, const glm::vec3& color);
    Mesh* CreateHemisphere(const std::string& name, const glm::vec3& color);
    Mesh* CreateCone(const std::string& name, const glm::vec3& color);
    Mesh* CreateTriangularPrism(const std::string& name, const glm::vec3& color);

    Mesh* CreateRing(const std::string& name, float innerRadius, float outerRadius, const glm::vec3& color, unsigned int segments);

}
