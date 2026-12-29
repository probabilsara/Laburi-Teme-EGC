#include "lab_m1/Tema2/Scene.h"
#include "lab_m1/Tema2/meshes.h"

#include <cmath>
#include <random>
#include <string>

using namespace std;

static const float projectileRadius = 0.18f;
static const float projectileSpeed = 32.0f;
static const float projectileMaxDistance = 115.0f;
static const float playerContactHysteresis = 0.25f;
static const float destructionDuration = 0.5f;

// verifica intregul segment al proiectilului pentru a evita ratarea tintelor mici
static bool SegmentIntersectsSphere(const glm::vec3& start, const glm::vec3& end, const glm::vec3& center, float radius, float& time){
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

// coloana a patra a matricei contine centrul corpului in coordonate globale
static glm::vec3 getBodyPosition(const tema2::CelestialBody& body){
    return glm::vec3(body.modelMatrix[3]);
}

namespace tema2{
    Scene::Scene() : particleGenerator(random_device{}()), textRenderer(nullptr), spectatorMode(false), spectatorPosition(0.0f), spectatorYaw(0.0f), spectatorPitch(0.0f){
    }

    Scene::~Scene(){
        delete textRenderer;
    }

    void Scene::Init(){
        solarSystem.init();
        spaceShip.init();
        asteroidField.init(solarSystem, spaceShip.getPosition());
        autonomousShips.init();
        meshes["projectile"] = ::tema2Meshes::CreateSphere("projectile", projectileRadius, glm::vec3(190.0f, 227.0f, 182.0f) / 255.0f, 1);

        // A7: patrulaterul in spatiul clip acopera fereastra cu gradientul
        const vector<VertexFormat> backgroundVertices =
        {
            VertexFormat(glm::vec3(-1.0f, -1.0f, 0.0f)),
            VertexFormat(glm::vec3(1.0f, -1.0f, 0.0f)),
            VertexFormat(glm::vec3(1.0f, 1.0f, 0.0f)),
            VertexFormat(glm::vec3(-1.0f, 1.0f, 0.0f))
        };
        const vector<unsigned int> backgroundIndices = { 0, 1, 2, 0, 2, 3 };
        meshes["background"] = new Mesh("background");
        ::tema2Meshes::initMeshFromIndices(meshes["background"], backgroundVertices, backgroundIndices);

        Shader* backgroundShader = new Shader("BkgGradient");
        backgroundShader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "BkgGradient.VS.glsl"), GL_VERTEX_SHADER);
        backgroundShader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "BkgGradient.FS.glsl"), GL_FRAGMENT_SHADER);
        backgroundShader->CreateAndLink();
        shaders[backgroundShader->GetName()] = backgroundShader;

        // A2: shaderul de zgomot deplaseaza varfurile asteroizilor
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
        // actualizeaza lumea inainte de rezolvarea coliziunilor
        solarSystem.update(deltaTimeSeconds);
        asteroidField.update(deltaTimeSeconds, solarSystem);
        autonomousShips.update(deltaTimeSeconds);
        ResolveAsteroidShipCollisions();

        if (spaceShip.isAlive()){
            set<size_t> currentContacts;
            const CelestialBody& sun = solarSystem.getSun();
            ResolvePlayerCollision(getBodyPosition(sun), sun.radius, 20.0f, 1, currentContacts);

            for(size_t i = 0; i < solarSystem.getPlanets().size() && spaceShip.isAlive(); i++){
                const Planet& planet = solarSystem.getPlanets()[i];
                ResolvePlayerCollision(getBodyPosition(planet.body), planet.body.radius, 15.0f, 100 + i, currentContacts);
                for(size_t j = 0; j < planet.moons.size() && spaceShip.isAlive(); j++){
                    ResolvePlayerCollision(getBodyPosition(planet.moons[j].body), planet.moons[j].body.radius, 15.0f,
                        10000 + i * 100 + j, currentContacts);
                }
            }

            vector<Asteroid>& asteroids = asteroidField.getAsteroids();
            for(size_t i = 0; i < asteroids.size() && spaceShip.isAlive(); i++){
                Asteroid& asteroid = asteroids[i];
                if (!asteroid.isDying && !asteroid.isDestroyed){
                    ResolvePlayerCollision(asteroid.position, asteroid.radius, 10.0f, 20000 + i, currentContacts, asteroid.velocity);
                }
            }

            const vector<AutonomousShip>& ships = autonomousShips.getShips();
            for(size_t i = 0; i < ships.size() && spaceShip.isAlive(); i++){
                const AutonomousShip& autonomousShip = ships[i];
                if (!autonomousShip.isDying && !autonomousShip.isDestroyed){
                    ResolvePlayerCollision(autonomousShip.ship.getPosition(), autonomousShip.ship.getCollisionRadius(), 5.0f,
                        30000 + i, currentContacts, autonomousShip.velocity);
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

        // A7: deseneaza fundalul fara test de adancime sau eliminare a fetelor
        const GLboolean depthTestWasEnabled = glIsEnabled(GL_DEPTH_TEST);
        const GLboolean cullingWasEnabled = glIsEnabled(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        RenderMesh(meshes["background"], shaders["BkgGradient"], glm::mat4(1.0f));
        if (depthTestWasEnabled){
            glEnable(GL_DEPTH_TEST);
        }
        if (cullingWasEnabled){
            glEnable(GL_CULL_FACE);
        }

        const CelestialBody& sun = solarSystem.getSun();
        RenderMesh(sun.mesh, shaders["VertexColor"], sun.modelMatrix);

        // A8: deseneaza inelele pe ambele fete
        for(const Planet& planet : solarSystem.getPlanets()){
            RenderMesh(planet.body.mesh, shaders["VertexColor"], planet.body.modelMatrix);
            if (planet.ringMesh != nullptr){
                const GLboolean cullingWasEnabled = glIsEnabled(GL_CULL_FACE);
                glDisable(GL_CULL_FACE);
                RenderMesh(planet.ringMesh, shaders["VertexColor"], planet.body.modelMatrix);
                if (cullingWasEnabled){
                    glEnable(GL_CULL_FACE);
                }
            }
            for(const Moon& moon : planet.moons){
                RenderMesh(moon.body.mesh, shaders["VertexColor"], moon.body.modelMatrix);
            }
        }

        // A2: seteaza parametrii de deformare pentru fiecare asteroid
        Shader* asteroidShader = shaders["AsteroidDeformation"];
        const GLint deformationAmplitudeLocation = asteroidShader->GetUniformLocation("deformationAmplitude");
        const GLint deformationFrequencyLocation = asteroidShader->GetUniformLocation("deformationFrequency");
        const GLint deformationOffsetLocation = asteroidShader->GetUniformLocation("deformationOffset");
        for(const Asteroid& asteroid : asteroidField.getAsteroids()){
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

        for(const AutonomousShip& autonomousShip : autonomousShips.getShips()){
            if (autonomousShip.isDestroyed){
                continue;
            }
            glm::mat4 shipModelMatrix = autonomousShip.ship.getModelMatrix();
            if (autonomousShip.isDying){
                const float scale = glm::clamp(autonomousShip.destructionTimeRemaining / destructionDuration, 0.0f, 1.0f);
                shipModelMatrix = glm::scale(shipModelMatrix, glm::vec3(scale));
            }
            for(const SpaceShipPart& part : autonomousShip.ship.getParts()){
                RenderMesh(part.mesh, shaders["VertexColor"], shipModelMatrix * part.localModelMatrix);
            }
        }

        if (spaceShip.isAlive()){
            const glm::mat4 shipModelMatrix = spaceShip.getModelMatrix();
            for(const SpaceShipPart& part : spaceShip.getParts()){
                RenderMesh(part.mesh, shaders["VertexColor"], shipModelMatrix * part.localModelMatrix);
            }
        }

        for(const Projectile& projectile : projectiles){
            const glm::mat4 projectileModelMatrix = glm::translate(glm::mat4(1.0f), projectile.position);
            RenderMesh(meshes["projectile"], shaders["VertexColor"], projectileModelMatrix);
        }

        for(const Particle& particle : particles){
            glm::mat4 particleModelMatrix = glm::translate(glm::mat4(1.0f), particle.position);
            particleModelMatrix = glm::scale(particleModelMatrix, glm::vec3(particle.radius));
            RenderMesh(particle.mesh, shaders["VertexColor"], particleModelMatrix);
        }
    }

    void Scene::UpdateFollowCamera(){
        if (spectatorMode){
            return;
        }
        // pastreaza camera in spatele si deasupra navei
        const glm::vec3 shipPosition = spaceShip.getPosition();
        const glm::vec3 shipForward = spaceShip.getForward();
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

    void Scene::startSpectatorMode(){
        // foloseste directia navei distruse pentru vederea initiala a spectatorului
        spectatorMode = true;
        const glm::vec3 forward = spaceShip.getForward();
        spectatorYaw = atan2(forward.x, forward.z);
        spectatorPitch = 0.0f;
        spectatorPosition = spaceShip.getPosition() - forward * 6.0f + glm::vec3(0.0f, 5.0f, 0.0f);
        UpdateSpectatorCamera();
    }

    void Scene::restartGame(){
        // tasta R reseteaza simularea si efectele temporare
        solarSystem.reset();
        asteroidField.reset();
        autonomousShips.reset();
        spaceShip.reset();
        projectiles.clear();
        particles.clear();
        playerContacts.clear();
        spectatorMode = false;
        UpdateFollowCamera();
    }

    void Scene::ResolvePlayerCollision(const glm::vec3& position, float radius, float damage, size_t contactId,
        set<size_t>& currentContacts, const glm::vec3& surfaceVelocity){
        const glm::vec3 shipPosition = spaceShip.getPosition();
        glm::vec3 separation = shipPosition - position;
        const float distance = glm::length(separation);
        const float minimumDistance = spaceShip.getCollisionRadius() + radius;
        const bool overlapping = distance < minimumDistance;
        const bool continuingContact = playerContacts.find(contactId) != playerContacts.end() &&
            distance <= minimumDistance + playerContactHysteresis;

        if (!overlapping && !continuingContact){
            return;
        }

        currentContacts.insert(contactId);
        if (overlapping){
            // normala indica directia obstacol-jucator pentru separarea corpurilor
            glm::vec3 normal(1.0f, 0.0f, 0.0f);
            if (distance > 0.0001f){
                normal = separation / distance;
            }
            spaceShip.SetPosition(position + normal * (minimumDistance + 0.001f));
            spaceShip.BounceFromSurface(normal, surfaceVelocity);
        }

        if (!continuingContact){
            spaceShip.applyDamage(damage);
            if (!spaceShip.isAlive()){
                startSpectatorMode();
            }
        }
    }

    void Scene::ResolveAsteroidShipCollisions(){
        // bonus: pastreaza traiectoria navei npc si ricoseaza asteroidul
        vector<Asteroid>& asteroids = asteroidField.getAsteroids();
        vector<AutonomousShip>& ships = autonomousShips.getShips();
        for(Asteroid& asteroid : asteroids){
            if (asteroid.isDying || asteroid.isDestroyed){
                continue;
            }
            for(AutonomousShip& autonomousShip : ships){
                if (autonomousShip.isDying || autonomousShip.isDestroyed){
                    continue;
                }
                const glm::vec3 separation = autonomousShip.ship.getPosition() - asteroid.position;
                const float minimumDistance = asteroid.radius + autonomousShip.ship.getCollisionRadius();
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
                asteroid.position -= normal * overlap;

                const float velocityTowardShip = glm::dot(asteroid.velocity - autonomousShip.velocity, normal);
                if (velocityTowardShip > 0.0f){
                    asteroid.velocity -= 2.0f * velocityTowardShip * normal;
                }
            }
        }
    }

    void Scene::UpdateProjectiles(float deltaTimeSeconds){
        // alege impactul cel mai apropiat de-a lungul segmentului proiectilului
        for(size_t i = 0; i < projectiles.size();){
            Projectile& projectile = projectiles[i];
            const float stepDistance = glm::min(projectileSpeed * deltaTimeSeconds, projectileMaxDistance - projectile.distanceTravelled);
            const glm::vec3 endPosition = projectile.position + projectile.direction * stepDistance;
            float closestTime = 2.0f;
            int hitType = 0;
            size_t hitIndex = 0;

            const CelestialBody& sun = solarSystem.getSun();
            float hitTime = 0.0f;
            if (SegmentIntersectsSphere(projectile.position, endPosition, getBodyPosition(sun), sun.radius + projectileRadius, hitTime) && hitTime < closestTime){
                closestTime = hitTime;
                hitType = 1;
            }

            const vector<Planet>& planets = solarSystem.getPlanets();
            for(const Planet& planet : planets){
                if (SegmentIntersectsSphere(projectile.position, endPosition, getBodyPosition(planet.body), planet.body.radius + projectileRadius, hitTime) && hitTime < closestTime){
                    closestTime = hitTime;
                    hitType = 1;
                }
                for(const Moon& moon : planet.moons){
                    if (SegmentIntersectsSphere(projectile.position, endPosition, getBodyPosition(moon.body), moon.body.radius + projectileRadius, hitTime) && hitTime < closestTime){
                        closestTime = hitTime;
                        hitType = 1;
                    }
                }
            }

            vector<Asteroid>& asteroids = asteroidField.getAsteroids();
            for(size_t j = 0; j < asteroids.size(); j++){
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

            const vector<AutonomousShip>& ships = autonomousShips.getShips();
            for(size_t j = 0; j < ships.size(); j++){
                const AutonomousShip& autonomousShip = ships[j];
                if (autonomousShip.isDying || autonomousShip.isDestroyed){
                    continue;
                }
                if (SegmentIntersectsSphere(projectile.position, endPosition, autonomousShip.ship.getPosition(),
                    autonomousShip.ship.getCollisionRadius() + projectileRadius, hitTime) && hitTime < closestTime){
                    closestTime = hitTime;
                    hitType = 3;
                    hitIndex = j;
                }
            }

            if (hitType != 0){
                const glm::vec3 impactPosition = projectile.position + (endPosition - projectile.position) * closestTime;
                if (hitType == 2){
                    SpawnAsteroidParticles(impactPosition, asteroids[hitIndex].mesh);
                    asteroidField.beginDestruction(asteroids[hitIndex]);
                } else if (hitType == 3){
                    autonomousShips.beginDestruction(autonomousShips.getShips()[hitIndex]);
                }
                projectiles.erase(projectiles.begin() + i);
                continue;
            }

            projectile.position = endPosition;
            projectile.distanceTravelled += stepDistance;
            if (projectile.distanceTravelled >= projectileMaxDistance){
                projectiles.erase(projectiles.begin() + i);
            } else {
                i++;
            }
        }
    }



    void Scene::SpawnAsteroidParticles(const glm::vec3& impactPosition, Mesh* fragmentMesh){
        // A6: fragmentele folosesc forma asteroidului lovit
        const int particleCount = 24;
        uniform_real_distribution<float> directionDistribution(-1.0f, 1.0f);
        uniform_real_distribution<float> speedDistribution(2.4f, 6.4f);
        uniform_real_distribution<float> radiusDistribution(0.08f, 0.18f);
        uniform_real_distribution<float> lifetimeDistribution(0.6f, 1.2f);

        for(int i = 0; i < particleCount; i++){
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
            particle.position = impactPosition + direction * 0.10f;
            particle.velocity = direction * speedDistribution(particleGenerator);
            particle.initialRadius = radiusDistribution(particleGenerator);
            particle.radius = particle.initialRadius;
            particle.lifetime = lifetimeDistribution(particleGenerator);
            particle.lifetimeRemaining = particle.lifetime;
            particles.push_back(particle);
        }
    }

    void Scene::UpdateParticles(float deltaTimeSeconds){
        // deplaseaza fragmentele si le micsoreaza pe masura ce dispar
        for(size_t i = 0; i < particles.size();){
            Particle& particle = particles[i];
            particle.position += particle.velocity * deltaTimeSeconds;
            particle.lifetimeRemaining -= deltaTimeSeconds;
            if (particle.lifetimeRemaining <= 0.0f){
                particles.erase(particles.begin() + i);
                continue;
            }

            const float remainingLife = particle.lifetimeRemaining / particle.lifetime;
            particle.radius = particle.initialRadius * remainingLife;
            i++;
        }
    }

    void Scene::drawDurabilityUI(){
        if (textRenderer == nullptr) return;

        const int displayedDurability = ceil(spaceShip.getDurability());
        const string durabilityText = "Durability: " + to_string(displayedDurability);
        textRenderer->RenderText(durabilityText, 18.0f, 18.0f, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));
        if (spectatorMode){
            textRenderer->RenderText("Press R to restart!", 18.0f, 44.0f, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));
        }
    }

    void Scene::fireProjectile(){
        if (spaceShip.isAlive()){
            projectiles.push_back({spaceShip.getMuzzlePosition(), spaceShip.getForward(), 0.0f});
        }
    }

    void Scene::FrameEnd(){
        drawDurabilityUI();
        // DrawCoordinateSystem();
    }

    void Scene::OnInputUpdate(float deltaTime, int mods){
        if (spectatorMode){
            // comenzile de zbor liber sunt disponibile dupa distrugerea navei
            const float spectatorSpeed = 8.0f;
            const glm::vec3 forward(
                cos(spectatorPitch) * sin(spectatorYaw),
                sin(spectatorPitch),
                cos(spectatorPitch) * cos(spectatorYaw)
            );
            const glm::vec3 right(cos(spectatorYaw), 0.0f, -sin(spectatorYaw));
            glm::vec3 direction(0.0f);
            if (window->KeyHold(GLFW_KEY_W)){ direction += forward;}
            if (window->KeyHold(GLFW_KEY_S)){ direction -= forward;}
            if (window->KeyHold(GLFW_KEY_D)){ direction += right;}
            if (window->KeyHold(GLFW_KEY_A)){ direction -= right;}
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

        if (!spaceShip.isAlive()){
            return;
        }
        // miscarea foloseste axele navei, iar rotirea nu depinde de rata cadrelor
        const float rotationSpeed = RADIANS(60.0f);
        glm::vec3 movementInput(0.0f);

        if (window->KeyHold(GLFW_KEY_W)){ movementInput.z += 1.0f;}
        if (window->KeyHold(GLFW_KEY_S)){ movementInput.z -= 1.0f;}
        if (window->KeyHold(GLFW_KEY_Q)){ movementInput.x -= 1.0f;}
        if (window->KeyHold(GLFW_KEY_E)){ movementInput.x += 1.0f;}
        if (window->KeyHold(GLFW_KEY_LEFT_SHIFT) || window->KeyHold(GLFW_KEY_RIGHT_SHIFT)){
            movementInput.y += 1.0f;
        }
        if (window->KeyHold(GLFW_KEY_Z)){ movementInput.y -= 1.0f;}
        spaceShip.UpdateMovement(movementInput, deltaTime, window->KeyHold(GLFW_KEY_SPACE));

        float yawInput = 0.0f;
        if (window->KeyHold(GLFW_KEY_A)){ yawInput += 1.0f;}
        if (window->KeyHold(GLFW_KEY_D)){ yawInput -= 1.0f;}
        spaceShip.RotateYaw(yawInput * rotationSpeed * deltaTime);
    }

    void Scene::OnKeyPress(int key, int mods){
        if (key == GLFW_KEY_SPACE){
            fireProjectile();
        }
        if (key == GLFW_KEY_R && spectatorMode){
            restartGame();
        }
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
            fireProjectile();
        }
    }
}


