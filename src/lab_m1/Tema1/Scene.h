#pragma once

#include "components/simple_scene.h"


namespace saraScene
{
    class Scene : public gfxc::SimpleScene
    {
    public:
        Scene();
        ~Scene();

        void Init() override;

    protected:
        float cx, cy;
        glm::mat3 modelMatrix;
        float translateX, translateY;
        float scaleX, scaleY;
        float angularStep;
        float angularStep2;
        float translateDir, scaleDir;

        float tableWidth, tableHeight, gapBetweenTables = 20;
        float tableX, playerTableBottom, opponentTableBottom;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;
    };
}
