#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema1/game/Card.h"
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

        std::vector<Card> cards;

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
    };
}
