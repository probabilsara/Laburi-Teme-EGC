#include "meshes.h"

#include <cmath>
#include <vector>

Mesh* tema2Meshes::CreateSphere(const std::string &name, float radius, glm::vec3 color, unsigned int fragmentationDepth){
    struct Triangle
    {
        glm::vec3 a;
        glm::vec3 b;
        glm::vec3 c;
    };

    const float goldenRatio = (1.0f + std::sqrt(5.0f)) / 2.0f; // dim dreptunghiurilor

    std::vector<glm::vec3> baseVertices =
    {
        {-1, goldenRatio, 0}, 
        {1, goldenRatio, 0},
        {-1, -goldenRatio, 0}, 
        {1, -goldenRatio, 0},
        {0, -1, goldenRatio}, 
        {0, 1, goldenRatio},
        {0, -1, -goldenRatio}, 
        {0, 1, -goldenRatio},
        { goldenRatio, 0, -1}, 
        { goldenRatio, 0, 1},
        {-goldenRatio, 0, -1}, 
        {-goldenRatio, 0, 1}
    };

    for (glm::vec3& vertex : baseVertices){
        vertex = glm::normalize(vertex); // proiecteaza vf pe suprafata sferei
    }

    const unsigned int faceIndices[][3] =
    {
        {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
        {1, 5, 9}, {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4}, {3, 4, 2}, {3, 2, 6}, {3, 6, 8}, {3, 8, 9},
        {4, 9, 5}, {2, 4, 11}, {6, 2, 10}, {8, 6, 7}, {9, 8, 1}
    };

    std::vector<Triangle> triangles;
    triangles.reserve(20);
    for(const auto& face : faceIndices){
        triangles.push_back({baseVertices[face[0]], baseVertices[face[1]], baseVertices[face[2]]});
    }

    for(unsigned int depth = 0; depth < fragmentationDepth; depth++){
        std::vector<Triangle> refinedTriangles;
        refinedTriangles.reserve(triangles.size() * 4);

        for(const Triangle& triangle : triangles){
            const glm::vec3 ab = glm::normalize(triangle.a + triangle.b);
            const glm::vec3 bc = glm::normalize(triangle.b + triangle.c);
            const glm::vec3 ca = glm::normalize(triangle.c + triangle.a);

            refinedTriangles.push_back({triangle.a, ab, ca});
            refinedTriangles.push_back({triangle.b, bc, ab});
            refinedTriangles.push_back({triangle.c, ca, bc});
            refinedTriangles.push_back({ab, bc, ca});
        }

        triangles.swap(refinedTriangles);
    }

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    vertices.reserve(triangles.size() * 3);
    indices.reserve(triangles.size() * 3);

    for (const Triangle& triangle : triangles){
        const glm::vec3 triangleVertices[] = { triangle.a, triangle.b, triangle.c };
        for (const glm::vec3& vertex : triangleVertices){
            vertices.push_back(VertexFormat(vertex * radius, color, vertex));
            indices.push_back(static_cast<unsigned int>(indices.size()));
        }
    }

    Mesh* sphere = new Mesh(name);
    sphere->InitFromData(vertices, indices);
    return sphere;
}

Mesh* tema2Meshes::CreateRing(const std::string& name, float innerRadius, float outerRadius, const glm::vec3& color, unsigned int segments){
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    vertices.reserve((segments + 1) * 2);
    indices.reserve((segments + 1) * 2);

    for (unsigned int i = 0; i <= segments; ++i){
        const float angle = 2.0f * glm::pi<float>() * static_cast<float>(i) / segments;
        const float cosine = std::cos(angle);
        const float sine = std::sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(outerRadius * cosine, 0.0f, outerRadius * sine), color, glm::vec3(0.0f, 1.0f, 0.0f)));
        vertices.push_back(VertexFormat(glm::vec3(innerRadius * cosine, 0.0f, innerRadius * sine), color, glm::vec3(0.0f, 1.0f, 0.0f)));
        indices.push_back(i * 2);
        indices.push_back(i * 2 + 1);
    }

    Mesh* ring = new Mesh(name);
    ring->InitFromData(vertices, indices);
    ring->SetDrawMode(GL_TRIANGLE_STRIP);
    return ring;
}

// Space Ship
Mesh* tema2Meshes::CreateCuboid(const std::string& name, const glm::vec3& color){
    const glm::vec3 corners[] =
    {
        {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, -0.5f},
        {0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f},
        {-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f},
        {0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}
    };

    std::vector<VertexFormat> vertices;
    for (const glm::vec3& corner : corners){
        vertices.push_back(VertexFormat(corner, color));
    }

    const std::vector<unsigned int> indices =
    {
        0, 1, 2, 0, 2, 3,
        4, 6, 5, 4, 7, 6,
        0, 4, 5, 0, 5, 1,
        3, 2, 6, 3, 6, 7,
        0, 3, 7, 0, 7, 4,
        1, 5, 6, 1, 6, 2
    };

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* tema2Meshes::CreateHemisphere(const std::string& name, const glm::vec3& color){
    const unsigned int stacks = 12;
    const unsigned int sectors = 24;
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i <= stacks; ++i){
        const float theta = (glm::pi<float>() * 0.5f) * static_cast<float>(i) / stacks;
        for (unsigned int j = 0; j <= sectors; ++j){
            const float phi = 2.0f * glm::pi<float>() * static_cast<float>(j) / sectors;
            const glm::vec3 normal(
                std::sin(theta) * std::cos(phi),
                std::cos(theta),
                std::sin(theta) * std::sin(phi)
            );
            vertices.push_back(VertexFormat(normal, color, normal));
        }
    }

    for (unsigned int i = 0; i < stacks; ++i){
        for (unsigned int j = 0; j < sectors; ++j){
            const unsigned int a = i * (sectors + 1) + j;
            const unsigned int b = a + sectors + 1;
            const unsigned int c = a + 1;
            const unsigned int d = b + 1;
            indices.insert(indices.end(), {a, c, b, c, d, b});
        }
    }

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* tema2Meshes::CreateCone(const std::string& name, const glm::vec3& color){
    const unsigned int sectors = 24;
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    vertices.push_back(VertexFormat(glm::vec3(0.0f, 0.0f, -0.5f), color));

    for (unsigned int i = 0; i < sectors; ++i){
        const float angle = 2.0f * glm::pi<float>() * static_cast<float>(i) / sectors;
        vertices.push_back(VertexFormat(glm::vec3(0.5f * std::cos(angle), 0.5f * std::sin(angle), -0.5f), color));
    }

    const unsigned int tip = static_cast<unsigned int>(vertices.size());
    vertices.push_back(VertexFormat(glm::vec3(0.0f, 0.0f, 0.5f), color));

    for (unsigned int i = 0; i < sectors; ++i){
        const unsigned int current = i + 1;
        const unsigned int next = (i + 1) % sectors + 1;
        indices.insert(indices.end(), {0, next, current, current, next, tip});
    }

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* tema2Meshes::CreateTriangularPrism(const std::string& name, const glm::vec3& color){
    const std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0.0f, 0.5f, 0.5f), color),
        VertexFormat(glm::vec3(0.0f, 0.5f, -0.5f), color),
        VertexFormat(glm::vec3(1.0f, 0.5f, -0.5f), color),
        VertexFormat(glm::vec3(0.0f, -0.5f, 0.5f), color),
        VertexFormat(glm::vec3(0.0f, -0.5f, -0.5f), color),
        VertexFormat(glm::vec3(1.0f, -0.5f, -0.5f), color)
    };
    const std::vector<unsigned int> indices =
    {
        0, 1, 2, 3, 5, 4,
        0, 3, 4, 0, 4, 1,
        1, 4, 5, 1, 5, 2,
        2, 5, 3, 2, 3, 0
    };

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}
