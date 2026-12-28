#include "lab_m1/Tema2/Scene.h"
#include "lab_m1/Tema2/meshes.h"

namespace tema2
{
    Scene::Scene()
    {
    }

    Scene::~Scene()
    {
    }

    void Scene::Init()
    {
        meshes["sun"] = ::tema2Meshes::CreateSphere("sun", 0.8f, glm::vec3(255.0f, 238.0f, 80.0f) / 255.0f, 3);
    }

    void Scene::FrameStart()
    {
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::ivec2 resolution = window->GetResolution();
        glViewport(0, 0, resolution.x, resolution.y);
    }

    void Scene::Update(float deltaTimeSeconds)
    {
        glm::mat4 modelMatrix(1);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0, 0)); // poz
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.0f));

        RenderMesh(meshes["sun"], shaders["VertexColor"], modelMatrix);
    }

    void Scene::FrameEnd()
    {
        DrawCoordinateSystem();
    }

    void Scene::OnInputUpdate(float deltaTime, int mods)
    {

    }

    void Scene::OnKeyPress(int key, int mods)
    {

    }

    void Scene::OnKeyRelease(int key, int mods)
    {

    }

    void Scene::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
    {

    }

    void Scene::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
    {

    }

    void Scene::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
    {

    }

    void Scene::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
    {

    }

    void Scene::OnWindowResize(int width, int height)
    {

    }
}
