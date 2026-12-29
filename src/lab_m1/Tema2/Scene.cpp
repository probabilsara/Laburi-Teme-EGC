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

    void Scene::Init(){
        solarSystem.Init();
        asteroidField.Init(solarSystem);
        autonomousShips.Init();
        spaceShip.Init();
        meshes["projectile"] = ::tema2Meshes::CreateSphere("projectile", 0.12f, glm::vec3(1.0f, 0.9f, 0.2f), 1);
        UpdateFollowCamera();
    }

    void Scene::FrameStart(){
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::ivec2 resolution = window->GetResolution();
        glViewport(0, 0, resolution.x, resolution.y);
    }

    void Scene::Update(float deltaTimeSeconds){
        solarSystem.Update(deltaTimeSeconds);
        asteroidField.Update(deltaTimeSeconds, solarSystem);
        autonomousShips.Update(deltaTimeSeconds);
        UpdateFollowCamera();

        const float projectileSpeed = 20.0f;
        const float projectileMaxDistance = 80.0f;
        for (size_t i = 0; i < projectiles.size();){
            Projectile& projectile = projectiles[i];
            const float distance = projectileSpeed * deltaTimeSeconds;
            projectile.position += projectile.direction * distance;
            projectile.distanceTravelled += distance;
            if (projectile.distanceTravelled >= projectileMaxDistance){
                projectiles.erase(projectiles.begin() + i);
            } else {
                ++i;
            }
        }

        const CelestialBody& sun = solarSystem.GetSun();
        RenderMesh(sun.mesh, shaders["VertexColor"], sun.modelMatrix);

        for (const Planet& planet : solarSystem.GetPlanets()){
            RenderMesh(planet.body.mesh, shaders["VertexColor"], planet.body.modelMatrix);
            for (const Moon& moon : planet.moons){
                RenderMesh(moon.body.mesh, shaders["VertexColor"], moon.body.modelMatrix);
            }
        }

        for (const Asteroid& asteroid : asteroidField.GetAsteroids()){
            glm::mat4 asteroidModelMatrix = glm::translate(glm::mat4(1.0f), asteroid.position);
            asteroidModelMatrix = glm::scale(asteroidModelMatrix, glm::vec3(asteroid.radius));
            RenderMesh(asteroid.mesh, shaders["VertexColor"], asteroidModelMatrix);
        }

        for (const AutonomousShip& ship : autonomousShips.GetShips()){
            const glm::mat4 shipModelMatrix = ship.ship.GetModelMatrix();
            for (const SpaceShipPart& part : ship.ship.GetParts()){
                RenderMesh(part.mesh, shaders["VertexColor"], shipModelMatrix * part.localModelMatrix);
            }
        }

        const glm::mat4 shipModelMatrix = spaceShip.GetModelMatrix();
        for (const SpaceShipPart& part : spaceShip.GetParts()){
            RenderMesh(part.mesh, shaders["VertexColor"], shipModelMatrix * part.localModelMatrix);
        }

        for (const Projectile& projectile : projectiles){
            const glm::mat4 projectileModelMatrix = glm::translate(glm::mat4(1.0f), projectile.position);
            RenderMesh(meshes["projectile"], shaders["VertexColor"], projectileModelMatrix);
        }
    }

    void Scene::UpdateFollowCamera(){
        const glm::vec3 shipPosition = spaceShip.GetPosition();
        const glm::vec3 shipForward = spaceShip.GetForward();
        const glm::vec3 cameraPosition = shipPosition - shipForward * 6.0f + glm::vec3(0.0f, 5.0f, 0.0f);
        const glm::vec3 cameraTarget = shipPosition + shipForward * 2.5f + glm::vec3(0.0f, 0.5f, 0.0f);
        const glm::mat4 viewMatrix = glm::lookAt(cameraPosition, cameraTarget, glm::vec3(0.0f, 1.0f, 0.0f));

        GetSceneCamera()->SetPosition(cameraPosition);
        GetSceneCamera()->SetRotation(glm::quat_cast(glm::inverse(viewMatrix)));
    }

    void Scene::FrameEnd(){
        // DrawCoordinateSystem();
    }

    void Scene::FireProjectile(){
        projectiles.push_back({spaceShip.GetMuzzlePosition(), spaceShip.GetForward(), 0.0f});
    }

    void Scene::OnInputUpdate(float deltaTime, int mods){
        const float movementSpeed = 5.0f;
        const float rotationSpeed = RADIANS(60.0f);
        glm::vec3 movementInput(0.0f);

        if (window->KeyHold(GLFW_KEY_W)){
            movementInput.z += 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_S)){
            movementInput.z -= 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_Q)){
            movementInput.x -= 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_E)){
            movementInput.x += 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_LEFT_SHIFT) || window->KeyHold(GLFW_KEY_RIGHT_SHIFT)){
            movementInput.y += 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_Z)){
            movementInput.y -= 1.0f;
        }
        spaceShip.Move(movementInput, movementSpeed * deltaTime);

        float yawInput = 0.0f;
        if (window->KeyHold(GLFW_KEY_A)){
            yawInput += 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_D)){
            yawInput -= 1.0f;
        }
        spaceShip.RotateYaw(yawInput * rotationSpeed * deltaTime);
    }

    void Scene::OnKeyPress(int key, int mods){
        if (key == GLFW_KEY_SPACE){
            FireProjectile();
        }
        if (key == GLFW_KEY_R){
            spaceShip.Reset();
            projectiles.clear();
            UpdateFollowCamera();
        }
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
