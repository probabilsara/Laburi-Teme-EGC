#pragma once

#include "core/gpu/mesh.h"

namespace tema2Meshes
{
    Mesh* CreateSphere(const std::string &name, float radius, glm::vec3 color, unsigned int fragmentationDepth);
}
