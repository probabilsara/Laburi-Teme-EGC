#pragma once


#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "lab_m1/Tema2/AsteroidField.h"
#include "lab_m1/Tema2/AutonomousShips.h"
#include "lab_m1/Tema2/SolarSystem.h"
#include "lab_m1/Tema2/SpaceShip.h"

#include <set>
#include <vector>

namespace tema2
{
    class Scene : public gfxc::SimpleScene
    {
    public:
        Scene();
        ~Scene();

        void Init() override;

    private:
        struct Projectile
        {
            glm::vec3 position;
            glm::vec3 direction;
            float distanceTravelled;
        };

        SolarSystem solarSystem;
        AsteroidField asteroidField;
        AutonomousShips autonomousShips;
        SpaceShip spaceShip;
        std::vector<Projectile> projectiles;
        std::set<int> playerContacts;
        gfxc::TextRenderer* textRenderer;
        bool spectatorMode;
        glm::vec3 spectatorPosition;
        float spectatorYaw;
        float spectatorPitch;

        void UpdateFollowCamera();
        void UpdateSpectatorCamera();
        void StartSpectatorMode();
        void RestartGame();
        void ResolvePlayerCollision(const glm::vec3& position, float radius, float damage, int contactId, std::set<int>& currentContacts);
        void ResolveAsteroidShipCollisions();
        void UpdateProjectiles(float deltaTimeSeconds);
        void DrawHUD();
        void FireProjectile();
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;
    };
}
