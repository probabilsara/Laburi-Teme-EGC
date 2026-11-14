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
        float cx, cy;
        glm::mat3 modelMatrix;
        float translateX, translateY;
        float scaleX, scaleY;
        float angularStep;
        float angularStep2;
        float translateDir, scaleDir;

        float tableWidth = 1000, tableHeight = 200, gapBetweenTables = 20;
        float tableX, playerTableBottomY, opponentTableBottomY;

        float cardWidth = 100, cardHeight = 140;
        float heroCardWidth = 110;
        float heroCardHeight = 150;

        //std::vector<Card> cards;
        Game game;

        float manaPointWidth = 30;
        float manaPonintHeight = 40;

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


        float manaBottomCornerX, manaBottomCornerY;
    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void renderCard(const Card& card, float x, float y, float w, float h);
        void renderCardBack(float x, float y, float w, float h);
        
        void renderHand(const Hand& hand, float y, bool faceUp, float left, float right, int skipIndex = -1);
        void renderBoard(const std::vector<Card>& board, float y);
        glm::vec2 handSlot(size_t index, size_t count) const;
        bool cardContains(glm::vec2 center, float w, float h, glm::vec2 p) const;

        // layout, computed in FrameStart
        float heroX = 0, handLeft = 0, handRight = 0, handY = 0;

        // drag and drop
        bool dragging = false;
        size_t dragIndex = 0;
        glm::vec2 dragPos = glm::vec2(0);
        glm::vec2 dragOffset = glm::vec2(0);

        // card sliding back to the hand after an invalid drop
        bool returning = false;
        size_t returnIndex = 0;
        glm::vec2 returnPos = glm::vec2(0);

        void renderDeck(size_t count, float x, float y);
        void renderHero(const Card& hero, float x, float y);
        void renderMana(const Mana& mana);
    };
}
