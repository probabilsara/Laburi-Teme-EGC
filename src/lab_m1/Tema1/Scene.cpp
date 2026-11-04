#include "lab_m1/Tema1/Scene.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/meshes.h"

#include <vector>
#include <iostream>

using namespace saraScene;


Scene::Scene()
{
}


Scene::~Scene()
{
}

void Scene::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    glDisable(GL_DEPTH_TEST);   // 2D scene: draw order decides what's in front

    glm::vec3 corner = glm::vec3(0, 0, 0);

    tableWidth = 1000;
    tableHeight = 200;
    gapBetweenTables = 20;

    float squareSide = 100;
    float rectangleWidth = 80;
    float rectangleHeight = 120;
    float triangleSide = 100;
    float diamondWidth = 100;
    float diamondHeight = 200;
    float heartSize = 30;

    float baseWidth = 60;
    float baseHeight = 10;
    float edgeWidth = 20;
    float edgeHeight = 100;
    float tip = 100;
    
    glm::vec3 center = glm::vec3(0, 0, 0);
    float radius = 20;

    // TODO(student): Compute coordinates of a square's center, and store
    // then in the `cx` and `cy` class variables (see the header). Use
    // `corner` and `squareSide`. These two class variables will be used
    // in the `Update()` function. Think about it, why do you need them?
    cx = corner.x + squareSide / 2;
    cy = corner.y + squareSide / 2;
    translateDir = 1;
    scaleDir = 1;

    // Initialize tx and ty (the translation steps)
    translateX = 0;
    translateY = 0;

    // Initialize sx and sy (the scale factors)
    scaleX = 1;
    scaleY = 1;

    // Initialize angularStep
    angularStep = 0;

    Mesh* opponentTable = meshes::CreateRectangle("opponentTable", corner, tableWidth, tableHeight, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(opponentTable);

    Mesh* playerTable = meshes::CreateRectangle("playerTable", corner, tableWidth, tableHeight, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(playerTable);

    Mesh* square = meshes::CreateSquare("square", corner, squareSide, glm::vec3(1, 0, 0), true);
    AddMeshToList(square);

    Mesh* rectangle = meshes::CreateRectangle("rectangle", corner, rectangleWidth, rectangleHeight, glm::vec3(131 / 255.0f, 178 / 255.0f, 188 / 255.0f), true);


    Mesh* bigCircle = meshes::CreateCircle("bigCircle", center, 1, glm::vec3(46 / 255.0f, 15 / 255.0f, 17 / 255.0f), true);
    AddMeshToList(bigCircle);

    Mesh* smallCircle = meshes::CreateCircle("smallCircle", center, 1, glm::vec3(214 / 255.0f, 0 / 255.0f, 0 / 255.0f), true);
    AddMeshToList(smallCircle);


    AddMeshToList(rectangle);

    Mesh* circle = meshes::CreateCircle("circle", center, radius, glm::vec3(1, 0, 0), true);
    AddMeshToList(circle);

    Mesh* triangle = meshes::CreateTriangle("triangle", corner, triangleSide, glm::vec3(1, 0, 0), true);
    AddMeshToList(triangle);

    Mesh* diamond = meshes::CreateDiamond("diamond", corner, diamondWidth, diamondHeight, glm::vec3(1, 0, 0), true);
    AddMeshToList(diamond);

    Mesh* heart = meshes::CreateHeart("heart", corner, heartSize, glm::vec3(1, 0, 0), true);
    AddMeshToList(heart);

    Mesh* sword = meshes::CreateSword("sword", corner, baseWidth, baseHeight, edgeWidth, edgeHeight, tip, glm::vec3(1, 0, 0), true);
    AddMeshToList(sword);
}


void Scene::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(242 / 255.0f, 230 / 255.0f, 215 / 255.0f, 1);
    
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    
    // positions that depend on the window size, computed once per frame
    float blockHeight = 2 * tableHeight + gapBetweenTables;   // both tables + the gap

    tableX = (resolution.x - tableWidth) / 2.0f;
    playerTableBottom = (resolution.y - blockHeight) / 2.0f;
    opponentTableBottom = playerTableBottom + tableHeight + gapBetweenTables;

    glViewport(0, 0, resolution.x, resolution.y);
}


void Scene::Update(float deltaTimeSeconds)
{   
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(tableX, opponentTableBottom);
    RenderMesh2D(meshes["opponentTable"], shaders["VertexColor"], modelMatrix);

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(tableX, playerTableBottom);
    RenderMesh2D(meshes["playerTable"], shaders["VertexColor"], modelMatrix);

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(10, 100);
    RenderMesh2D(meshes["rectangle"], shaders["VertexColor"], modelMatrix);

    float x = 600, y = 300;
    float bigRadius = 50;
    float smallRadius = 35;

    glm::mat3 object = transform2D::Translate(x, y);

    modelMatrix = object * transform2D::Scale(bigRadius, bigRadius);
    RenderMesh2D(meshes["bigCircle"], shaders["VertexColor"], modelMatrix);

    modelMatrix = object * transform2D::Scale(smallRadius, smallRadius);
    RenderMesh2D(meshes["smallCircle"], shaders["VertexColor"], modelMatrix);



    // modelMatrix = glm::mat3(1); // identity
    // modelMatrix *= transform2D::Translate(300, 200);  // move it 300 right, 200 up
    // RenderMesh2D(meshes["square"], shaders["VertexColor"], modelMatrix);


    

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(450, 300);
    // RenderMesh2D(meshes["circle"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(500, 400);
    // RenderMesh2D(meshes["triangle"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(700, 400);
    // RenderMesh2D(meshes["diamond"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(200, 350);
    // modelMatrix *= transform2D::Rotate(glm::radians(90.0f));
    // RenderMesh2D(meshes["heart"], shaders["VertexColor"], modelMatrix);

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(600, 350);
    RenderMesh2D(meshes["sword"], shaders["VertexColor"], modelMatrix);


}

void Scene::FrameEnd()
{
}
