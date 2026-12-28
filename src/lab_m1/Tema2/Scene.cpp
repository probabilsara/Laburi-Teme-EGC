#include "lab_m1/Tema2/Scene.h"
#include "lab_m1/Tema2/meshes.h"

namespace tema2
{
    Scene::Scene(){
    }

    Scene::~Scene(){
    }

    void Scene::Init(){
        solarSystem.Init();
        GetSceneCamera()->SetPosition(glm::vec3(0.0f, 18.0f, 28.0f));
        GetSceneCamera()->SetRotation(glm::quat(glm::vec3(glm::radians(-33.0f), 0.0f, 0.0f)));
    }

    void Scene::FrameStart(){
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::ivec2 resolution = window->GetResolution();
        glViewport(0, 0, resolution.x, resolution.y);
    }

    void Scene::Update(float deltaTimeSeconds){
        solarSystem.Update(deltaTimeSeconds);

        const CelestialBody& sun = solarSystem.GetSun();
        RenderMesh(sun.mesh, shaders["VertexColor"], sun.modelMatrix);

        for (const Planet& planet : solarSystem.GetPlanets()){
            RenderMesh(planet.body.mesh, shaders["VertexColor"], planet.body.modelMatrix);
        }
    }

    void Scene::FrameEnd(){
        DrawCoordinateSystem();
    }

    void Scene::OnInputUpdate(float deltaTime, int mods){

    }

    void Scene::OnKeyPress(int key, int mods){

    }

    void Scene::OnKeyRelease(int key, int mods){

    }

    void Scene::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY){

    }

    void Scene::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods){

    }

    void Scene::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods){

    }

    void Scene::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY){

    }

    void Scene::OnWindowResize(int width, int height){

    }
}
