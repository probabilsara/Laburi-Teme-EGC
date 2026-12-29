#include "meshes.h"

#include <cmath>
#include <vector>

using namespace std;

void tema2Meshes::initMeshFromIndices(Mesh* mesh, const vector<VertexFormat>& vertices, const vector<unsigned int>& indices){
    mesh->InitFromData(vertices, indices);
}

Mesh* tema2Meshes::CreateSphere(const string &name, float radius, glm::vec3 color, int fragmentationDepth){
    // porneste de la un icosaedru
    struct Triangle{
        glm::vec3 a;
        glm::vec3 b;
        glm::vec3 c;
    };

    const float goldenRatio = (1.0f + sqrt(5.0f)) / 2.0f; // dim dreptunghiurilor

    vector<glm::vec3> baseVertices =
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

    for(glm::vec3& vertex : baseVertices){
        vertex = glm::normalize(vertex); // proiecteaza vf pe suprafata sferei
    }

    const unsigned int faceIndices[][3] =
    {
        {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
        {1, 5, 9}, {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4}, {3, 4, 2}, {3, 2, 6}, {3, 6, 8}, {3, 8, 9},
        {4, 9, 5}, {2, 4, 11}, {6, 2, 10}, {8, 6, 7}, {9, 8, 1}
    };

    vector<Triangle> triangles;
    triangles.reserve(20);
    for(const auto& face : faceIndices){
        triangles.push_back({baseVertices[face[0]], baseVertices[face[1]], baseVertices[face[2]]});
    }

    for(int depth = 0; depth < fragmentationDepth; depth++){
        vector<Triangle> refinedTriangles;
        refinedTriangles.reserve(triangles.size() * 4);

        for(const Triangle& triangle : triangles){
            // proiecteaza mijloacele pe sfera unitate
            const glm::vec3 ab = glm::normalize(triangle.a + triangle.b);
            const glm::vec3 bc = glm::normalize(triangle.b + triangle.c);
            const glm::vec3 ca = glm::normalize(triangle.c + triangle.a);

            refinedTriangles.push_back({triangle.a, ab, ca});
            refinedTriangles.push_back({triangle.b, bc, ab});
            refinedTriangles.push_back({triangle.c, ca, bc});
            refinedTriangles.push_back({ab, bc, ca});
        }

        triangles.swap(refinedTriangles); // pastram triunghiurile subdivided
    }

    vector<VertexFormat> vertices;
    vector<unsigned int> indices;
    vertices.reserve(triangles.size() * 3);
    indices.reserve(triangles.size() * 3);

    unsigned int nextVertexIndex = 0;
    for(const Triangle& triangle : triangles){
        const glm::vec3 triangleVertices[] = { triangle.a, triangle.b, triangle.c };
        for(const glm::vec3& vertex : triangleVertices){
            vertices.push_back(VertexFormat(vertex * radius, color, vertex));
            indices.push_back(nextVertexIndex);
            nextVertexIndex++;
        }
    }

    Mesh* sphere = new Mesh(name);
    tema2Meshes::initMeshFromIndices(sphere, vertices, indices);
    return sphere;
}

// corpul navei
Mesh* tema2Meshes::CreateCuboid(const string& name, const glm::vec3& color){
    const glm::vec3 corners[] =
    {
        {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, -0.5f},
        {0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f},
        {-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f},
        {0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}
    };

    vector<VertexFormat> vertices;
    for(const glm::vec3& corner : corners){
        vertices.push_back(VertexFormat(corner, color));
    }

    const unsigned int triangleIndices[][3] =
    {
        {0, 1, 2}, {0, 2, 3}, {4, 6, 5}, {4, 7, 6},
        {0, 4, 5}, {0, 5, 1}, {3, 2, 6}, {3, 6, 7},
        {0, 3, 7}, {0, 7, 4}, {1, 5, 6}, {1, 6, 2}
    };

    vector<unsigned int> indices;
    for(const auto& triangle : triangleIndices){
        indices.insert(indices.end(), {triangle[0], triangle[1], triangle[2]});
    }

    Mesh* mesh = new Mesh(name);
    tema2Meshes::initMeshFromIndices(mesh, vertices, indices);
    return mesh;
}



// Cockpit
Mesh* tema2Meshes::CreateHemisphere(const string& name, const glm::vec3& color){
    const int latitudeSegments = 12;
    const int longitudeSegments = 24;
    vector<VertexFormat> vertices;
    vector<unsigned int> indices;

    for(unsigned int i = 0; i <= latitudeSegments; i++){
        const float theta = (glm::pi<float>() * 0.5f) * i / latitudeSegments; // unghiul de la varf la baza
        for(unsigned int j = 0; j <= longitudeSegments; j++){
            const float phi = 2.0f * glm::pi<float>() * j / longitudeSegments;
            const glm::vec3 normal(sin(theta) * cos(phi), cos(theta), sin(theta) * sin(phi));
            vertices.push_back(VertexFormat(normal, color, normal));
        }
    }

    for(unsigned int i = 0; i < latitudeSegments; i++){
        for(unsigned int j = 0; j < longitudeSegments; j++){
            const unsigned int a = i * (longitudeSegments + 1) + j;
            const unsigned int b = a + longitudeSegments + 1;
            const unsigned int c = a + 1;
            const unsigned int d = b + 1;
            indices.insert(indices.end(), {a, c, b, c, d, b});
        }
    }

    Mesh* mesh = new Mesh(name);
    tema2Meshes::initMeshFromIndices(mesh, vertices, indices);
    return mesh;
}

Mesh* tema2Meshes::CreateCone(const string& name, const glm::vec3& color){
    const unsigned int sectors = 24;
    vector<VertexFormat> vertices;
    vector<unsigned int> indices;
    vertices.push_back(VertexFormat(glm::vec3(0.0f, 0.0f, -0.5f), color));

    for(unsigned int i = 0; i < sectors; i++){
        const float angle = 2.0f * glm::pi<float>() * i / sectors;
        vertices.push_back(VertexFormat(glm::vec3(0.5f * cos(angle), 0.5f * sin(angle), -0.5f), color));
    }

    const unsigned int tip = sectors + 1;
    vertices.push_back(VertexFormat(glm::vec3(0.0f, 0.0f, 0.5f), color));

    for(unsigned int i = 0; i < sectors; i++){
        const unsigned int current = i + 1;
        const unsigned int next = (i + 1) % sectors + 1;
        indices.insert(indices.end(), {0, next, current, current, next, tip});
    }

    Mesh* mesh = new Mesh(name);
    tema2Meshes::initMeshFromIndices(mesh, vertices, indices);
    return mesh;
}

// wings
Mesh* tema2Meshes::CreateTriangularPrism(const string& name, const glm::vec3& color){
    const vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0.0f, 0.5f, 0.5f), color),
        VertexFormat(glm::vec3(0.0f, 0.5f, -0.5f), color),
        VertexFormat(glm::vec3(1.0f, 0.5f, -0.5f), color),
        VertexFormat(glm::vec3(0.0f, -0.5f, 0.5f), color),
        VertexFormat(glm::vec3(0.0f, -0.5f, -0.5f), color),
        VertexFormat(glm::vec3(1.0f, -0.5f, -0.5f), color)
    };

    const vector<unsigned int> indices =
    {
        0, 1, 2, 3, 5, 4,
        0, 3, 4, 0, 4, 1,
        1, 4, 5, 1, 5, 2,
        2, 5, 3, 2, 3, 0
    };

    Mesh* mesh = new Mesh(name);
    tema2Meshes::initMeshFromIndices(mesh, vertices, indices);
    return mesh;
}



// A8 - Saturn rings
Mesh* tema2Meshes::CreateRing(const string& name, float innerRadius, float outerRadius, const glm::vec3& color, unsigned int segments){
    vector<VertexFormat> vertices;
    vector<unsigned int> indices;
    vertices.reserve((segments + 1) * 2);
    indices.reserve((segments + 1) * 2);

    for(unsigned int i = 0; i <= segments; i++){
        const float angle = 2.0f * glm::pi<float>() * i / segments;
        vertices.push_back(VertexFormat(glm::vec3(outerRadius * cos(angle), 0.0f, outerRadius * sin(angle)), color, glm::vec3(0.0f, 1.0f, 0.0f)));
        vertices.push_back(VertexFormat(glm::vec3(innerRadius * cos(angle), 0.0f, innerRadius * sin(angle)), color, glm::vec3(0.0f, 1.0f, 0.0f)));
        indices.push_back(i * 2); // outer vertex
        indices.push_back(i * 2 + 1); // inner vertex
    }

    Mesh* ring = new Mesh(name);
    tema2Meshes::initMeshFromIndices(ring, vertices, indices);
    ring->SetDrawMode(GL_TRIANGLE_STRIP);
    return ring;
}
