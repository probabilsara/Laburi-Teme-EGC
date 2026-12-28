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
