#include "meshes.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* meshes::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices = // counterclock
    {
        VertexFormat(corner, color), // (0, 0)
        VertexFormat(corner + glm::vec3(length, 0, 0), color), //(100, 0)
        VertexFormat(corner + glm::vec3(length, length, 0), color), // (100, 100)
        VertexFormat(corner + glm::vec3(0, length, 0), color) // (0, 100)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices;

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
        indices = { 0, 1, 2, 3 };
    } else {
        indices = { 0, 1, 2,   // lower-right triangle
                    0, 2, 3 }; // upper-left triangle
    }

    square->InitFromData(vertices, indices); // uploads the vertices and indices to the GPU
    return square;
}


Mesh* meshes::CreateRectangle(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices = 
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color), 
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* rectangle = new Mesh(name);
    std::vector<unsigned int> indices;

    if (!fill) {
        rectangle->SetDrawMode(GL_LINE_LOOP);
        indices = { 0, 1, 2, 3 };
    } else {
        indices = { 0, 1, 2,  
                    0, 2, 3 }; 
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}

Mesh* meshes::CreateTriangle(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices = 
    {
        VertexFormat(corner, color), // (0, 0)
        VertexFormat(corner + glm::vec3(length, 0, 0), color),  //(l, 0)
        VertexFormat(corner + glm::vec3(length / 2, length / 1.3f, 0), color), // (l/2, l)
    };

    Mesh* triangle = new Mesh(name);
    std::vector<unsigned int> indices = {0, 1, 2};

    if (!fill) {
        triangle->SetDrawMode(GL_LINE_LOOP);
    }

    triangle->InitFromData(vertices, indices);
    return triangle;
}


Mesh* meshes::CreateDiamond(
    const std::string &name,
    glm::vec3 center,
    float width,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = center;

    std::vector<VertexFormat> vertices = 
    {
        VertexFormat(corner + glm::vec3(0, height / 2, 0), color), 
        VertexFormat(corner + glm::vec3(-width / 2, 0, 0), color),
        VertexFormat(corner + glm::vec3(0, -height / 2, 0), color), 
        VertexFormat(corner + glm::vec3(width / 2, 0, 0), color)
    };

    Mesh* diamond = new Mesh(name);
    std::vector<unsigned int> indices;

    if (!fill) {
        diamond->SetDrawMode(GL_LINE_LOOP);
        indices = { 0, 1, 2, 3 };
    } else {
        indices = { 0, 1, 2,   // left half
                    0, 2, 3 }; // right half
    }

    diamond->InitFromData(vertices, indices);
    return diamond;
}

Mesh* meshes::CreateCircle(
    const std::string &name,
    glm::vec3 center,
    float radius,
    glm::vec3 color,
    bool fill)
{
    const int segments = 7000;
    std::vector<unsigned int> indices;
    std::vector<VertexFormat> vertices;
    vertices.push_back(VertexFormat(center, color));

    for(int i = 0; i < segments; i++){
        float theta = 2.0f * glm::pi<float>() * i / segments; // theta = 2 * pi * i / segments
        glm::vec3 offset = glm::vec3(radius * std::cos(theta), radius * std::sin(theta), 0); // offset = (R * cos(theta), R* sin(theta))
        vertices.push_back(VertexFormat(center + offset, color));
    };

    Mesh* circle = new Mesh(name);
    
    if (!fill) {
        circle->SetDrawMode(GL_LINE_LOOP);
        for(int i = 1; i <= segments; i++){
            indices.push_back(i);
        }
    } else {
        int next;
        for(int i = 1; i <= segments; i++){
            if(i == segments)
                next = 1;
            else next = i + 1;
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(next);
        }
    }

    circle->InitFromData(vertices, indices);
    return circle;
}

Mesh* meshes::CreateHeart(
    const std::string &name,
    glm::vec3 center,
    float size, // a
    glm::vec3 color,
    bool fill)  
{
    const int segments = 100;
    std::vector<unsigned int> indices;
    std::vector<VertexFormat> vertices;
    vertices.push_back(VertexFormat(center, color));

    for(int i = 0; i < segments; i++){
        float theta = 2.0f * glm::pi<float>() * i / segments;
        float radius = size * (1 - std::cos(theta));
        glm::vec3 offset = glm::vec3(radius * std::cos(theta), radius * std::sin(theta), 0);
        vertices.push_back(VertexFormat(center + offset, color));
    };

    Mesh* heart = new Mesh(name);
    
    if (!fill) {
        heart->SetDrawMode(GL_LINE_LOOP);
        for(int i = 1; i <= segments; i++){
            indices.push_back(i);
        }
    } else {
        int next;
        for(int i = 1; i <= segments; i++){
            if(i == segments)
                next = 1;
            else next = i + 1;
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(next);
        }
    }

    heart->InitFromData(vertices, indices);
    return heart;
}

// Mesh* meshes::CreateSword(
//     const std::string &name,
//     glm::vec3 center,
//     float a,
//     float b,
//     float c,
//     glm::vec3 color,
//     bool fill)
// {
//     const int segments = 7000;
//     std::vector<unsigned int> indices;
//     std::vector<VertexFormat> vertices;
//     vertices.push_back(VertexFormat(center, color));

//     for(int i = 1; i < segments; i++){
//         float theta = 2.0f * glm::pi<float>() * i / segments;
//         float radius = a + b * std::sin(segments * theta) / (c + i * std::cos(theta));
//         glm::vec3 offset = glm::vec3(radius * std::cos(theta), radius * std::sin(theta), 0);
//         vertices.push_back(VertexFormat(center + offset, color));
//     };

//     Mesh* sword = new Mesh(name);
    
//     if (!fill) {
//         sword->SetDrawMode(GL_LINE_LOOP);
//         for(int i = 0; i <= segments; i++){
//             indices.push_back(i);
//         }
//     } else {
//         int next;
//         for(int i = 1; i <= segments; i++){
//             if(i == segments)
//                 next = 1;
//             else next = i + 1;
//             indices.push_back(0);
//             indices.push_back(i);
//             indices.push_back(next);
//         }
//     }

//     sword->InitFromData(vertices, indices);
//     return sword;
// }

Mesh* meshes::CreateSword(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float baseWidth, 
    float baseHeight, 
    float edgeWidth, 
    float edgeHeight, 
    float tip,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices = 
    {
        VertexFormat(corner + glm::vec3(edgeWidth, edgeHeight, 0), color),
        VertexFormat(corner + glm::vec3(0, edgeHeight, 0), color),
        VertexFormat(corner + glm::vec3(- (baseWidth - edgeWidth) / 2.0f, edgeHeight / 3.0f + baseHeight, 0), color), 
        VertexFormat(corner + glm::vec3(- (baseWidth - edgeWidth) / 2.0f, edgeHeight / 3.0f, 0), color),

        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(edgeWidth, 0, 0), color), 
        VertexFormat(corner + glm::vec3(edgeWidth + (baseWidth - edgeWidth) / 2.0f, edgeHeight / 3.0f, 0), color),
        VertexFormat(corner + glm::vec3(edgeWidth + (baseWidth - edgeWidth) / 2.0f, edgeHeight / 3.0f + baseHeight, 0), color), 
    
        VertexFormat(corner + glm::vec3(edgeWidth / 2.0f, edgeHeight + tip, 0), color),


        // inner corners, only used by the outline
        VertexFormat(corner + glm::vec3(0, edgeHeight / 3.0f + baseHeight, 0), color),
        VertexFormat(corner + glm::vec3(0, edgeHeight / 3.0f, 0), color), 
        VertexFormat(corner + glm::vec3(edgeWidth, edgeHeight / 3.0f, 0), color),     
        VertexFormat(corner + glm::vec3(edgeWidth, edgeHeight / 3.0f + baseHeight, 0), color)  
    };

    Mesh* rectangle = new Mesh(name);
    std::vector<unsigned int> indices;

    if (!fill) {
        rectangle->SetDrawMode(GL_LINE_LOOP);
        indices = { 0, 8, 1, 9, 2, 3, 10, 4, 5, 11, 6, 7, 12};
    } else {
        indices = { 0, 1, 4,  
                    0, 4, 5,
                    7, 2, 3,
                    7, 3, 6,
                    0, 8, 1 }; 
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}