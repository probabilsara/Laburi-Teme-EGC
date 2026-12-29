#pragma once


#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "lab_m1/Tema2/AsteroidField.h"
#include "lab_m1/Tema2/AutonomousShips.h"
#include "lab_m1/Tema2/SolarSystem.h"
#include "lab_m1/Tema2/SpaceShip.h"

#include <set>
#include <random>
#include <vector>
#include <cstddef>

namespace tema2{
    class Scene : public gfxc::SimpleScene{
    public:
        Scene();
        ~Scene();

        void Init() override;

    private:
        // proiectilul se deplaseaza pe directie fixa pana la impact sau distanta maxima
        struct Projectile{
            glm::vec3 position;
            glm::vec3 direction;
            float distanceTravelled;
        };

        // A6: fragmentele de asteroizi se micsoreaza pana la disparitie
        struct Particle{
            Mesh* mesh;
            glm::vec3 position;
            glm::vec3 velocity;
            float initialRadius;
            float radius;
            float lifetime;
            float lifetimeRemaining;
        };

        SolarSystem solarSystem;
        AsteroidField asteroidField;
        AutonomousShips autonomousShips;
        SpaceShip spaceShip;

        // efecte temporare si contactele recente ale navei
        std::vector<Projectile> projectiles;
        std::vector<Particle> particles;
        std::mt19937 particleGenerator;
        std::set<std::size_t> playerContacts;
        gfxc::TextRenderer* textRenderer;

        // starea camerei libere dupa distrugerea navei jucatorului
        bool spectatorMode;
        glm::vec3 spectatorPosition;
        float spectatorYaw;
        float spectatorPitch;

        // camera si tranzitiile dintre starile jocului
        void UpdateFollowCamera();
        void UpdateSpectatorCamera();
        void startSpectatorMode();
        void restartGame();

        // coliziunile aplica daune, corecteaza pozitia si produc ricoseu
        void ResolvePlayerCollision(const glm::vec3& position, float radius, float damage, std::size_t contactId, std::set<std::size_t>& currentContacts,
            const glm::vec3& surfaceVelocity = glm::vec3(0.0f));
        void ResolveAsteroidShipCollisions();

        // ciclul de viata al proiectilelor si particulelor A6
        void UpdateProjectiles(float deltaTimeSeconds);
        void SpawnAsteroidParticles(const glm::vec3& impactPosition, Mesh* fragmentMesh);
        void UpdateParticles(float deltaTimeSeconds);

        // randare si functii de intrare cerute de SimpleScene
        void drawDurabilityUI();
        void fireProjectile();
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
    };
}
