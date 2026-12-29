#include "lab_m1/Tema2/Scene.h"
#include "lab_m1/Tema2/meshes.h"

#include <cmath>
#include <random>
#include <string>

using namespace std;

namespace
{
    const float projectileRadius = 0.12f;
    const float projectileSpeed = 20.0f;
    const float projectileMaxDistance = 80.0f;
    const float playerContactHysteresis = 0.25f;
    const float destructionDuration = 0.5f;

    bool SegmentIntersectsSphere(const glm::vec3& start, const glm::vec3& end, const glm::vec3& center, float radius, float& time){
        const glm::vec3 segment = end - start;
        const glm::vec3 offset = start - center;
        const float segmentLengthSquared = glm::dot(segment, segment);
        const float constant = glm::dot(offset, offset) - radius * radius;
        if (constant <= 0.0f){
            time = 0.0f;
            return true;
        }
        if (segmentLengthSquared <= 0.000001f){
            return false;
        }

        const float linear = glm::dot(offset, segment);
        const float discriminant = linear * linear - segmentLengthSquared * constant;
        if (discriminant < 0.0f){
            return false;
        }

        time = (-linear - sqrt(discriminant)) / segmentLengthSquared;
        return time >= 0.0f && time <= 1.0f;
    }

    glm::vec3 GetBodyPosition(const tema2::CelestialBody& body){
        return glm::vec3(body.modelMatrix[3]);
    }
}

namespace tema2
{
    Scene::Scene() : particleGenerator(random_device{}()), textRenderer(nullptr), spectatorMode(false), spectatorPosition(0.0f), spectatorYaw(0.0f), spectatorPitch(0.0f){
    }

    Scene::~Scene(){
        delete textRenderer;
    }

    void Scene::Init(){
        solarSystem.Init();
        asteroidField.Init(solarSystem);
        autonomousShips.Init();
        spaceShip.Init();
        meshes["projectile"] = ::tema2Meshes::CreateSphere("projectile", projectileRadius, glm::vec3(1.0f, 0.9f, 0.2f), 1);

        const vector<VertexFormat> backgroundVertices =
        {
            VertexFormat(glm::vec3(-1.0f, -1.0f, 0.0f)),
            VertexFormat(glm::vec3(1.0f, -1.0f, 0.0f)),
            VertexFormat(glm::vec3(1.0f, 1.0f, 0.0f)),
            VertexFormat(glm::vec3(-1.0f, 1.0f, 0.0f))
        };
        const vector<unsigned int> backgroundIndices = { 0, 1, 2, 0, 2, 3 };
        meshes["background"] = new Mesh("background");
        meshes["background"]->InitFromData(backgroundVertices, backgroundIndices);

        Shader* backgroundShader = new Shader("BackgroundGradient");
        backgroundShader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "BackgroundGradient.VS.glsl"), GL_VERTEX_SHADER);
        backgroundShader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "BackgroundGradient.FS.glsl"), GL_FRAGMENT_SHADER);
        backgroundShader->CreateAndLink();
        shaders[backgroundShader->GetName()] = backgroundShader;

        Shader* asteroidShader = new Shader("AsteroidDeformation");
        asteroidShader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "AsteroidDeformation.VS.glsl"), GL_VERTEX_SHADER);
        asteroidShader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "AsteroidDeformation.FS.glsl"), GL_FRAGMENT_SHADER);
        asteroidShader->CreateAndLink();
        shaders[asteroidShader->GetName()] = asteroidShader;

        const glm::ivec2 resolution = window->GetResolution();
        textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
        textRenderer->Load(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 18);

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
        ResolveAsteroidShipCollisions();

        if (spaceShip.IsAlive()){
            set<int> currentContacts;
            const CelestialBody& sun = solarSystem.GetSun();
            ResolvePlayerCollision(GetBodyPosition(sun), sun.radius, 20.0f, 1, currentContacts);

            for (size_t i = 0; i < solarSystem.GetPlanets().size() && spaceShip.IsAlive(); ++i){
                const Planet& planet = solarSystem.GetPlanets()[i];
                ResolvePlayerCollision(GetBodyPosition(planet.body), planet.body.radius, 15.0f, 100 + static_cast<int>(i), currentContacts);
                for (size_t j = 0; j < planet.moons.size() && spaceShip.IsAlive(); ++j){
                    ResolvePlayerCollision(GetBodyPosition(planet.moons[j].body), planet.moons[j].body.radius, 15.0f,
                        10000 + static_cast<int>(i * 100 + j), currentContacts);
                }
            }

            vector<Asteroid>& asteroids = asteroidField.GetAsteroids();
            for (size_t i = 0; i < asteroids.size() && spaceShip.IsAlive(); ++i){
                Asteroid& asteroid = asteroids[i];
                if (!asteroid.isDying && !asteroid.isDestroyed){
                    ResolvePlayerCollision(asteroid.position, asteroid.radius, 10.0f, 20000 + static_cast<int>(i), currentContacts);
                }
            }

            const vector<AutonomousShip>& ships = autonomousShips.GetShips();
            for (size_t i = 0; i < ships.size() && spaceShip.IsAlive(); ++i){
                const AutonomousShip& ship = ships[i];
                if (!ship.isDying && !ship.isDestroyed){
                    ResolvePlayerCollision(ship.ship.GetPosition(), ship.ship.GetCollisionRadius(), 5.0f,
                        30000 + static_cast<int>(i), currentContacts);
                }
            }
            playerContacts.swap(currentContacts);
        } else {
            playerContacts.clear();
        }

        UpdateProjectiles(deltaTimeSeconds);
        UpdateParticles(deltaTimeSeconds);
        if (spectatorMode){
            UpdateSpectatorCamera();
        } else {
            UpdateFollowCamera();
        }

        const GLboolean depthTestWasEnabled = glIsEnabled(GL_DEPTH_TEST);
        const GLboolean cullingWasEnabled = glIsEnabled(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        RenderMesh(meshes["background"], shaders["BackgroundGradient"], glm::mat4(1.0f));
        if (depthTestWasEnabled){
            glEnable(GL_DEPTH_TEST);
        }
        if (cullingWasEnabled){
            glEnable(GL_CULL_FACE);
        }

        const CelestialBody& sun = solarSystem.GetSun();
        RenderMesh(sun.mesh, shaders["VertexColor"], sun.modelMatrix);

        for (const Planet& planet : solarSystem.GetPlanets()){
            RenderMesh(planet.body.mesh, shaders["VertexColor"], planet.body.modelMatrix);
            if (planet.ringMesh != nullptr){
                const GLboolean cullingWasEnabled = glIsEnabled(GL_CULL_FACE);
                glDisable(GL_CULL_FACE);
                RenderMesh(planet.ringMesh, shaders["VertexColor"], planet.body.modelMatrix);
                if (cullingWasEnabled){
                    glEnable(GL_CULL_FACE);
                }
            }
            for (const Moon& moon : planet.moons){
                RenderMesh(moon.body.mesh, shaders["VertexColor"], moon.body.modelMatrix);
            }
        }

        Shader* asteroidShader = shaders["AsteroidDeformation"];
        const GLint deformationAmplitudeLocation = asteroidShader->GetUniformLocation("deformationAmplitude");
        const GLint deformationFrequencyLocation = asteroidShader->GetUniformLocation("deformationFrequency");
        const GLint deformationOffsetLocation = asteroidShader->GetUniformLocation("deformationOffset");
        for (const Asteroid& asteroid : asteroidField.GetAsteroids()){
            if (asteroid.isDestroyed){
                continue;
            }
            glm::mat4 asteroidModelMatrix = glm::translate(glm::mat4(1.0f), asteroid.position);
            const float meshScale = asteroid.radius / (1.0f + asteroid.deformationAmplitude);
            asteroidModelMatrix = glm::scale(asteroidModelMatrix, glm::vec3(meshScale));

            asteroidShader->Use();
            glUniform1f(deformationAmplitudeLocation, asteroid.deformationAmplitude);
            glUniform1f(deformationFrequencyLocation, asteroid.deformationFrequency);
            glUniform3f(deformationOffsetLocation, asteroid.deformationOffset.x, asteroid.deformationOffset.y, asteroid.deformationOffset.z);
            RenderMesh(asteroid.mesh, asteroidShader, asteroidModelMatrix);
        }

        for (const AutonomousShip& ship : autonomousShips.GetShips()){
            if (ship.isDestroyed){
                continue;
            }
            glm::mat4 shipModelMatrix = ship.ship.GetModelMatrix();
            if (ship.isDying){
                const float scale = glm::clamp(ship.destructionTimeRemaining / destructionDuration, 0.0f, 1.0f);
                shipModelMatrix = glm::scale(shipModelMatrix, glm::vec3(scale));
            }
            for (const SpaceShipPart& part : ship.ship.GetParts()){
                RenderMesh(part.mesh, shaders["VertexColor"], shipModelMatrix * part.localModelMatrix);
            }
        }

        if (spaceShip.IsAlive()){
            const glm::mat4 shipModelMatrix = spaceShip.GetModelMatrix();
            for (const SpaceShipPart& part : spaceShip.GetParts()){
                RenderMesh(part.mesh, shaders["VertexColor"], shipModelMatrix * part.localModelMatrix);
            }
        }

        for (const Projectile& projectile : projectiles){
            const glm::mat4 projectileModelMatrix = glm::translate(glm::mat4(1.0f), projectile.position);
            RenderMesh(meshes["projectile"], shaders["VertexColor"], projectileModelMatrix);
        }

        for (const Particle& particle : particles){
            glm::mat4 particleModelMatrix = glm::translate(glm::mat4(1.0f), particle.position);
            particleModelMatrix = glm::scale(particleModelMatrix, glm::vec3(particle.radius));
            RenderMesh(particle.mesh, shaders["VertexColor"], particleModelMatrix);
        }
    }

    void Scene::UpdateFollowCamera(){
        if (spectatorMode){
            return;
        }
        const glm::vec3 shipPosition = spaceShip.GetPosition();
        const glm::vec3 shipForward = spaceShip.GetForward();
        const glm::vec3 cameraPosition = shipPosition - shipForward * 6.0f + glm::vec3(0.0f, 5.0f, 0.0f);
        const glm::vec3 cameraTarget = shipPosition + shipForward * 2.5f + glm::vec3(0.0f, 0.5f, 0.0f);
        const glm::mat4 viewMatrix = glm::lookAt(cameraPosition, cameraTarget, glm::vec3(0.0f, 1.0f, 0.0f));

        GetSceneCamera()->SetPosition(cameraPosition);
        GetSceneCamera()->SetRotation(glm::quat_cast(glm::inverse(viewMatrix)));
    }

    void Scene::UpdateSpectatorCamera(){
        const glm::vec3 forward(
            cos(spectatorPitch) * sin(spectatorYaw),
            sin(spectatorPitch),
            cos(spectatorPitch) * cos(spectatorYaw)
        );
        const glm::mat4 viewMatrix = glm::lookAt(spectatorPosition, spectatorPosition + forward, glm::vec3(0.0f, 1.0f, 0.0f));
        GetSceneCamera()->SetPosition(spectatorPosition);
        GetSceneCamera()->SetRotation(glm::quat_cast(glm::inverse(viewMatrix)));
    }

    void Scene::StartSpectatorMode(){
        spectatorMode = true;
        const glm::vec3 forward = spaceShip.GetForward();
        spectatorYaw = atan2(forward.x, forward.z);
        spectatorPitch = 0.0f;
        spectatorPosition = spaceShip.GetPosition() - forward * 6.0f + glm::vec3(0.0f, 5.0f, 0.0f);
        UpdateSpectatorCamera();
    }

    void Scene::RestartGame(){
        solarSystem.Reset();
        asteroidField.Reset();
        autonomousShips.Reset();
        spaceShip.Reset();
        projectiles.clear();
        particles.clear();
        playerContacts.clear();
        spectatorMode = false;
        UpdateFollowCamera();
    }

    void Scene::ResolvePlayerCollision(const glm::vec3& position, float radius, float damage, int contactId, set<int>& currentContacts){
        const glm::vec3 shipPosition = spaceShip.GetPosition();
        glm::vec3 separation = shipPosition - position;
        const float distance = glm::length(separation);
        const float minimumDistance = spaceShip.GetCollisionRadius() + radius;
        const bool overlapping = distance < minimumDistance;
        const bool continuingContact = playerContacts.find(contactId) != playerContacts.end() &&
            distance <= minimumDistance + playerContactHysteresis;

        if (!overlapping && !continuingContact){
            return;
        }

        currentContacts.insert(contactId);
        if (overlapping){
            glm::vec3 normal(1.0f, 0.0f, 0.0f);
            if (distance > 0.0001f){
                normal = separation / distance;
            }
            spaceShip.SetPosition(position + normal * (minimumDistance + 0.001f));
        }

        if (!continuingContact){
            spaceShip.ApplyDamage(damage);
            if (!spaceShip.IsAlive()){
                StartSpectatorMode();
            }
        }
    }

    void Scene::ResolveAsteroidShipCollisions(){
        vector<Asteroid>& asteroids = asteroidField.GetAsteroids();
        vector<AutonomousShip>& ships = autonomousShips.GetShips();
        for (Asteroid& asteroid : asteroids){
            if (asteroid.isDying || asteroid.isDestroyed){
                continue;
            }
            for (AutonomousShip& ship : ships){
                if (ship.isDying || ship.isDestroyed){
                    continue;
                }
                const glm::vec3 separation = ship.ship.GetPosition() - asteroid.position;
                const float minimumDistance = asteroid.radius + ship.ship.GetCollisionRadius();
                if (abs(separation.y) >= minimumDistance){
                    continue;
                }
                const float minimumHorizontalDistance = sqrt(
                    minimumDistance * minimumDistance - separation.y * separation.y
                );
                glm::vec3 horizontalSeparation(separation.x, 0.0f, separation.z);
                const float horizontalDistance = glm::length(horizontalSeparation);
                if (horizontalDistance >= minimumHorizontalDistance){
                    continue;
                }

                glm::vec3 normal(1.0f, 0.0f, 0.0f);
                if (horizontalDistance > 0.0001f){
                    normal = horizontalSeparation / horizontalDistance;
                }
                const float overlap = minimumHorizontalDistance - horizontalDistance + 0.001f;
                asteroid.position -= normal * (overlap * 0.5f);
                ship.ship.SetPosition(ship.ship.GetPosition() + normal * (overlap * 0.5f));

                const float relativeVelocity = glm::dot(asteroid.velocity - ship.velocity, normal);
                if (relativeVelocity > 0.0f){
                    asteroid.velocity -= relativeVelocity * normal;
                    ship.velocity += relativeVelocity * normal;
                    ship.ship.SetYawAngle(atan2(ship.velocity.x, ship.velocity.z));
                }
            }
        }
    }

    void Scene::UpdateProjectiles(float deltaTimeSeconds){
        for (size_t i = 0; i < projectiles.size();){
            Projectile& projectile = projectiles[i];
            const float stepDistance = glm::min(projectileSpeed * deltaTimeSeconds, projectileMaxDistance - projectile.distanceTravelled);
            const glm::vec3 endPosition = projectile.position + projectile.direction * stepDistance;
            float closestTime = 2.0f;
            int hitType = 0;
            size_t hitIndex = 0;

            const CelestialBody& sun = solarSystem.GetSun();
            float hitTime = 0.0f;
            if (SegmentIntersectsSphere(projectile.position, endPosition, GetBodyPosition(sun), sun.radius + projectileRadius, hitTime) && hitTime < closestTime){
                closestTime = hitTime;
                hitType = 1;
            }

            const vector<Planet>& planets = solarSystem.GetPlanets();
            for (const Planet& planet : planets){
                if (SegmentIntersectsSphere(projectile.position, endPosition, GetBodyPosition(planet.body), planet.body.radius + projectileRadius, hitTime) && hitTime < closestTime){
                    closestTime = hitTime;
                    hitType = 1;
                }
                for (const Moon& moon : planet.moons){
                    if (SegmentIntersectsSphere(projectile.position, endPosition, GetBodyPosition(moon.body), moon.body.radius + projectileRadius, hitTime) && hitTime < closestTime){
                        closestTime = hitTime;
                        hitType = 1;
                    }
                }
            }

            vector<Asteroid>& asteroids = asteroidField.GetAsteroids();
            for (size_t j = 0; j < asteroids.size(); ++j){
                const Asteroid& asteroid = asteroids[j];
                if (asteroid.isDying || asteroid.isDestroyed){
                    continue;
                }
                if (SegmentIntersectsSphere(projectile.position, endPosition, asteroid.position, asteroid.radius + projectileRadius, hitTime) && hitTime < closestTime){
                    closestTime = hitTime;
                    hitType = 2;
                    hitIndex = j;
                }
            }

            const vector<AutonomousShip>& ships = autonomousShips.GetShips();
            for (size_t j = 0; j < ships.size(); ++j){
                const AutonomousShip& ship = ships[j];
                if (ship.isDying || ship.isDestroyed){
                    continue;
                }
                if (SegmentIntersectsSphere(projectile.position, endPosition, ship.ship.GetPosition(),
                    ship.ship.GetCollisionRadius() + projectileRadius, hitTime) && hitTime < closestTime){
                    closestTime = hitTime;
                    hitType = 3;
                    hitIndex = j;
                }
            }

            if (hitType != 0){
                const glm::vec3 impactPosition = projectile.position + (endPosition - projectile.position) * closestTime;
                if (hitType == 2){
                    SpawnAsteroidParticles(impactPosition, asteroids[hitIndex].mesh);
                    asteroidField.BeginDestruction(asteroids[hitIndex]);
                } else if (hitType == 3){
                    autonomousShips.BeginDestruction(autonomousShips.GetShips()[hitIndex]);
                }
                projectiles.erase(projectiles.begin() + i);
                continue;
            }

            projectile.position = endPosition;
            projectile.distanceTravelled += stepDistance;
            if (projectile.distanceTravelled >= projectileMaxDistance){
                projectiles.erase(projectiles.begin() + i);
            } else {
                ++i;
            }
        }
    }

    void Scene::SpawnAsteroidParticles(const glm::vec3& impactPosition, Mesh* fragmentMesh){
        const unsigned int particleCount = 20;
        uniform_real_distribution<float> directionDistribution(-1.0f, 1.0f);
        uniform_real_distribution<float> speedDistribution(2.0f, 6.0f);
        uniform_real_distribution<float> radiusDistribution(0.07f, 0.16f);
        uniform_real_distribution<float> lifetimeDistribution(0.5f, 1.1f);

        for (unsigned int i = 0; i < particleCount; ++i){
            glm::vec3 direction(
                directionDistribution(particleGenerator),
                directionDistribution(particleGenerator),
                directionDistribution(particleGenerator)
            );
            if (glm::length(direction) < 0.01f){
                direction = glm::vec3(1.0f, 0.0f, 0.0f);
            } else {
                direction = glm::normalize(direction);
            }

            Particle particle;
            particle.mesh = fragmentMesh;
            particle.position = impactPosition + direction * 0.08f;
            particle.velocity = direction * speedDistribution(particleGenerator);
            particle.initialRadius = radiusDistribution(particleGenerator);
            particle.radius = particle.initialRadius;
            particle.lifetime = lifetimeDistribution(particleGenerator);
            particle.lifetimeRemaining = particle.lifetime;
            particles.push_back(particle);
        }
    }

    void Scene::UpdateParticles(float deltaTimeSeconds){
        for (size_t i = 0; i < particles.size();){
            Particle& particle = particles[i];
            particle.position += particle.velocity * deltaTimeSeconds;
            particle.lifetimeRemaining -= deltaTimeSeconds;
            if (particle.lifetimeRemaining <= 0.0f){
                particles.erase(particles.begin() + i);
                continue;
            }

            const float remainingLife = particle.lifetimeRemaining / particle.lifetime;
            particle.radius = particle.initialRadius * remainingLife;
            ++i;
        }
    }

    void Scene::DrawHUD(){
        if (textRenderer == nullptr){
            return;
        }
        const string durabilityText = "Durability: " + to_string(static_cast<int>(ceil(spaceShip.GetDurability())));
        const glm::vec3 durabilityColor = spaceShip.GetDurability() > 50.0f
            ? glm::vec3(0.45f, 1.0f, 0.45f)
            : glm::vec3(1.0f, 0.45f, 0.35f);
        textRenderer->RenderText(durabilityText, 18.0f, 18.0f, 1.0f, durabilityColor);
        if (spectatorMode){
            textRenderer->RenderText("Spectator mode - press R to restart", 18.0f, 44.0f, 1.0f, glm::vec3(1.0f));
        }
    }

    void Scene::FireProjectile(){
        if (spaceShip.IsAlive()){
            projectiles.push_back({spaceShip.GetMuzzlePosition(), spaceShip.GetForward(), 0.0f});
        }
    }

    void Scene::FrameEnd(){
        DrawHUD();
        // DrawCoordinateSystem();
    }

    void Scene::OnInputUpdate(float deltaTime, int mods){
        if (spectatorMode){
            const float spectatorSpeed = 8.0f;
            const glm::vec3 forward(
                cos(spectatorPitch) * sin(spectatorYaw),
                sin(spectatorPitch),
                cos(spectatorPitch) * cos(spectatorYaw)
            );
            const glm::vec3 right(cos(spectatorYaw), 0.0f, -sin(spectatorYaw));
            glm::vec3 direction(0.0f);
            if (window->KeyHold(GLFW_KEY_W)){
                direction += forward;
            }
            if (window->KeyHold(GLFW_KEY_S)){
                direction -= forward;
            }
            if (window->KeyHold(GLFW_KEY_D)){
                direction += right;
            }
            if (window->KeyHold(GLFW_KEY_A)){
                direction -= right;
            }
            if (window->KeyHold(GLFW_KEY_E) || window->KeyHold(GLFW_KEY_LEFT_SHIFT)){
                direction.y += 1.0f;
            }
            if (window->KeyHold(GLFW_KEY_Q) || window->KeyHold(GLFW_KEY_Z)){
                direction.y -= 1.0f;
            }
            const float length = glm::length(direction);
            if (length > 1.0f){
                direction /= length;
            }
            spectatorPosition += direction * spectatorSpeed * deltaTime;
            UpdateSpectatorCamera();
            return;
        }

        if (!spaceShip.IsAlive()){
            return;
        }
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
        spaceShip.UpdateMovement(movementInput, deltaTime, window->KeyHold(GLFW_KEY_SPACE));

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
        if (key == GLFW_KEY_R && spectatorMode){
            RestartGame();
        }
    }

    void Scene::OnKeyRelease(int key, int mods){
    }

    void Scene::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY){
        if (!spectatorMode){
            return;
        }
        const float mouseSensitivity = 0.003f;
        spectatorYaw += deltaX * mouseSensitivity;
        spectatorPitch -= deltaY * mouseSensitivity;
        spectatorPitch = glm::clamp(spectatorPitch, -1.5f, 1.5f);
        UpdateSpectatorCamera();
    }

    void Scene::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods){
        if (button == GLFW_MOUSE_BUTTON_LEFT){
            FireProjectile();
        }
    }

    void Scene::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods){
    }

    void Scene::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY){
    }

    void Scene::OnWindowResize(int width, int height){
    }
}
