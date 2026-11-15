#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema1/game/Game.h"
#include <vector>
#include <string>

namespace saraScene
{
    class Scene : public gfxc::SimpleScene
    {
    public:
        Scene();
        ~Scene();
        glm::vec3 getCardColor(CardType type) const;
        std::string getMeshName(CardType type) const;

        void Init() override;
        
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;

    protected:
        glm::mat3 modelMatrix;

        float tableWidth = 1000, tableHeight = 200, gapBetweenTables = 20;
        float tableX, playerTableBottomY, opponentTableBottomY;

        float cardWidth = 100, cardHeight = 140;
        float heroCardWidth = 110;
        float heroCardHeight = 150;

        Game game;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void renderCard(const Card& card, float x, float y, float w, float h,
                        float scale = 1, const char* outline = nullptr, bool gray = false);
        static constexpr float hoverScale = 1.08f, selectedScale = 1.15f;
        void renderCardBack(float x, float y, float w, float h);

        // rows of cards (hands and boards): move every card toward its slot, then draw it where it is
        void animateRow(const std::vector<Card>& cards, float centerX, float y, float dt, int skipIndex = -1);
        void renderRow(const std::vector<Card>& cards, bool faceUp, int skipIndex = -1, bool isMyBoard = false);
        bool cardContains(glm::vec2 center, float w, float h, glm::vec2 p) const;

        // layout, computed in FrameStart
        float heroX = 0, handLeft = 0, handRight = 0, handY = 0;
        float opponentHandY = 0, playerBoardY = 0, opponentBoardY = 0;
        float deckX = 0, playerHeroY = 0, opponentHeroY = 0;

        // drag and drop: the dragged card's position follows the mouse; after release it slides on its own
        bool dragging = false;
        size_t dragIndex = 0;
        glm::vec2 dragPos = glm::vec2(0);
        glm::vec2 dragOffset = glm::vec2(0);
        glm::vec2 mousePos = glm::vec2(0); // in scene coordinates (y up)

        void renderDeck(size_t count, float x, float y);
        void renderHero(const Card& hero, float x, float y);
        void renderMana(const Mana& mana);
        void renderArrow(glm::vec2 from, glm::vec2 to);

        // end-turn button and turn timer
        float buttonX = 0, buttonY = 0;
        float buttonRadius = 32; // black outer circle
        static constexpr float turnDuration = 30;
        float turnTimeLeft = turnDuration;
        float opponentDelay = 0;   // pause before the opponent moves, so its turn is visible
        
        int selectedAttacker = -1;   // index on your board, -1 = none selected

        void endPlayerTurn();
    };
}
