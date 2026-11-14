#include "lab_m1/Tema1/Scene.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/meshes.h"

#include <algorithm>
#include <string>
#include <cmath>

using namespace saraScene;

static const float handGap = 15;

Scene::Scene()
{
}


Scene::~Scene()
{
}

glm::vec3 Scene::getCardColor(CardType type) const{
    switch(type){
        case CardType::Hero:
            return glm::vec3(0.85f, 0.70f, 0.20f);
        case CardType::Knight:
            return glm::vec3(253 / 255.0f, 170 / 255.0f, 170 / 255.0f);

        case CardType::SpecialKnight:
            return glm::vec3(249 / 255.0f, 124 / 255.0f, 124 / 255.0f);

        case CardType::Witch:
            return glm::vec3(216 / 255.0f, 150 / 255.0f, 255 / 255.0f);

        case CardType::Ghost:
            return glm::vec3(131 / 255.0f, 137 / 255.0f, 150 / 255.0f);

        case CardType::Giant:
            return glm::vec3(255 / 255.0f, 146 / 255.0f, 72 / 255.0f);
    }
    return glm::vec3(1, 0, 1); // magenta: only reached for a type without a case
}

static std::string getSymbolName(CardType type)
{
    switch (type)
    {
    case CardType::Hero:          return "sym_Hero";
    case CardType::Knight:        return "sym_Knight";
    case CardType::SpecialKnight: return "sym_SpecialKnight";
    case CardType::Witch:         return "sym_Witch";
    case CardType::Ghost:         return "sym_Ghost";
    case CardType::Giant:         return "sym_Giant";
    }
    return "sym_Knight";
}

std::string Scene::getMeshName(CardType type) const
{
    switch (type)
    {
    case CardType::Hero:          
        return "card_Hero";
    
    case CardType::Knight:        
        return "card_Knight";
    
    case CardType::SpecialKnight: 
        return "card_SpecialKnight";
    
    case CardType::Witch:  
        return "card_Witch";
    
    case CardType::Ghost: 
        return "card_Ghost";
    
    case CardType::Giant:
        return "card_Giant";
    }
    return "cardBody";
}

void Scene::renderCardBack(float x, float y, float w, float h)
{
    glm::mat3 base = transform2D::Translate(x, y);
    RenderMesh2D(meshes["cardBack"], shaders["VertexColor"], base * transform2D::Scale(w, h));

    // X: two thin rectangles, each rotated to go corner to corner
    float thickness = 3;
    float diag = std::sqrt(w * w + h * h) - thickness;
    float angle = std::atan2(h, w);
    RenderMesh2D(meshes["cardBackLine"], shaders["VertexColor"],
        base * transform2D::Rotate(angle) * transform2D::Scale(diag, thickness));
    RenderMesh2D(meshes["cardBackLine"], shaders["VertexColor"],
        base * transform2D::Rotate(-angle) * transform2D::Scale(diag, thickness));
}

void Scene::renderCard(const Card& card, float x, float y, float w, float h)
{
    glm::mat3 base = transform2D::Translate(x, y);

    // body
    RenderMesh2D(meshes[getMeshName(card.getType())], shaders["VertexColor"],
        base * transform2D::Scale(w, h));

    // type symbol
    float s = std::min(w, h) * 0.4f;
    RenderMesh2D(meshes[getSymbolName(card.getType())], shaders["VertexColor"],
        base * transform2D::Translate(0, h * 0.1f) * transform2D::Scale(s, s));

    if (card.getType() == CardType::Hero)
        return; // the hero shows its HP as a bar, see renderHero

    float u = h / 12.0f;   // one stat unit
    float size = u * 0.8f;

    // HP and ATK: two rows at the bottom of the card (hearts below, swords above)
    float pitch = (w - 8) / 10.0f;   // room for 10 icons per row
    float icon = pitch * 0.9f;
    float rowX = -w / 2 + 4 + pitch / 2;
    float hpY = -h / 2 + 4 + pitch / 2;
    float atkY = hpY + pitch + 2;

    for (int i = 0; i < card.getHp(); i++)
        RenderMesh2D(meshes["stat_hp"], shaders["VertexColor"],
            base * transform2D::Translate(rowX + i * pitch, hpY) * transform2D::Scale(icon, icon)
                 * transform2D::Rotate(glm::radians(90.0f)));

    for (int i = 0; i < card.getAtk(); i++)
        RenderMesh2D(meshes["stat_atk"], shaders["VertexColor"],
            base * transform2D::Translate(rowX + i * pitch, atkY) * transform2D::Scale(icon * 1.3f, icon * 1.3f));


    for (int i = 0; i < card.getManaCost(); i++)  // mana cost: top row
        RenderMesh2D(meshes["mana_blue"], shaders["VertexColor"],
            base * transform2D::Translate(-w / 2 + 2 * u + i * u * 1.5f, h / 2 - u) * transform2D::Scale(size, size));
}

void Scene::renderHand(const Hand& hand, float y, bool faceUp, float left, float right, int skipIndex)
{
    const std::vector<Card>& cards = hand.getCards();
    int n = (int)cards.size();
    if (n == 0)
        return;

    float totalW = n * cardWidth + (n - 1) * handGap;
    float x = (left + right) / 2.0f - totalW / 2.0f + cardWidth / 2.0f;

    for (int i = 0; i < n; i++)
    {
        if (i != skipIndex)   // the dragged card is drawn separately, on top
        {
            if (faceUp)
                renderCard(cards[i], x, y, cardWidth, cardHeight);
            else
                renderCardBack(x, y, cardWidth, cardHeight);
        }
        x += cardWidth + handGap;
    }
}
void Scene::renderBoard(const std::vector<Card>& board, float y)
{
    if (board.empty())
        return;
    float n = (float)board.size();
    float totalW = n * cardWidth + (n - 1) * handGap;
    float x = tableX + tableWidth / 2 - totalW / 2 + cardWidth / 2;
    for (const Card& card : board)
    {
        renderCard(card, x, y, cardWidth, cardHeight);
        x += cardWidth + handGap;
    }
}

// center of the hand slot at `index` when the hand has `count` cards (same math as renderHand)
glm::vec2 Scene::handSlot(size_t index, size_t count) const
{
    float n = (float)count;
    float totalW = n * cardWidth + (n - 1) * handGap;
    float x = (handLeft + handRight) / 2.0f - totalW / 2.0f + cardWidth / 2.0f + index * (cardWidth + handGap);
    return glm::vec2(x, handY);
}

// x_min <= x <= x_max and y_min <= y <= y_max
bool Scene::cardContains(glm::vec2 c, float w, float h, glm::vec2 p) const
{
    return c.x - w / 2 <= p.x && p.x <= c.x + w / 2 &&
            c.y - h / 2 <= p.y && p.y <= c.y + h / 2;
}

void Scene::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT) || dragging || returning)
        return;

    glm::vec2 m(mouseX, window->GetResolution().y - mouseY);   // window y goes down, ours goes up
    const std::vector<Card>& cards = game.getPlayer().getHand().getCards();
    for (size_t i = 0; i < cards.size(); i++)
    {
        glm::vec2 slot = handSlot(i, cards.size());
        if (cardContains(slot, cardWidth, cardHeight, m))
        {
            dragging = true;
            dragIndex = i;
            dragPos = slot;
            dragOffset = slot - m;   // keep the grab point under the cursor
            return;
        }
    }
}

void Scene::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    if (dragging)
        dragPos = glm::vec2(mouseX, window->GetResolution().y - mouseY) + dragOffset;
}

void Scene::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT) || !dragging)
        return;
    dragging = false;

    glm::vec2 m(mouseX, window->GetResolution().y - mouseY);
    bool overMyTable = tableX <= m.x && m.x <= tableX + tableWidth &&
                    playerTableBottomY <= m.y && m.y <= playerTableBottomY + tableHeight;

    if (overMyTable && game.playCard(dragIndex))
        return;   // valid: the card is on the board now

    // invalid: slide back to its slot
    returning = true;
    returnIndex = dragIndex;
    returnPos = dragPos;
}

void Scene::renderDeck(size_t count, float x, float y)
{
    size_t layers = std::min<size_t>(count, 5);   // a stack of up to 5 offset cards
    for (size_t i = 0; i < layers; i++)
        renderCardBack(x + i * 3, y + i * 3, cardWidth, cardHeight);
}

void Scene::renderHero(const Card& hero, float x, float y)
{
    renderCard(hero, x, y, heroCardWidth, heroCardHeight);

    // HP: one heart per point, 10 per row, filling from the bottom row up
    float pitch = (heroCardWidth - 8) / 10.0f;
    float icon = pitch * 0.9f;
    float startX = x - heroCardWidth / 2 + 4 + pitch / 2;
    float startY = y - heroCardHeight / 2 + 4 + pitch / 2;
    for (int i = 0; i < hero.getHp(); i++)
    {
        int row = i / 10, col = i % 10;
        RenderMesh2D(meshes["stat_hp"], shaders["VertexColor"],
            transform2D::Translate(startX + col * pitch, startY + row * pitch)
            * transform2D::Scale(icon, icon) * transform2D::Rotate(glm::radians(90.0f)));
    }
}

void Scene::renderMana(const Mana& mana)
{
    for (int i = 0; i < Mana::maxMana; i++)
    {
        std::string name = i < mana.getCurrent() ? "mana_blue"
                         : i < mana.getCapacity() ? "mana_white" : "mana_black";
        RenderMesh2D(meshes[name], shaders["VertexColor"],
            transform2D::Translate(manaBottomCornerX + 20 + i * 29, manaBottomCornerY + 25) * transform2D::Scale(22, 32));
    }
}


void Scene::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    glDisable(GL_DEPTH_TEST); // 2D scene: draw order decides what's in front

    glm::vec3 corner = glm::vec3(0, 0, 0);

    glm::vec3 center = glm::vec3(0, 0, 0);
    float radius = 20;

    // TODO(student): Compute coordinates of a square's center, and store
    // then in the `cx` and `cy` class variables (see the header). Use
    // `corner` and `squareSide`. These two class variables will be used
    // in the `Update()` function. Think about it, why do you need them?
    cx = corner.x + squareSide / 2;
    cy = corner.y + squareSide / 2;
    translateDir = 1;
    scaleDir = 1;

    // Initialize tx and ty (the translation steps)
    translateX = 0;
    translateY = 0;

    // Initialize sx and sy (the scale factors)
    scaleX = 1;
    scaleY = 1;

    // Initialize angularStep
    angularStep = 0;

    Mesh* opponentTable = meshes::CreateRectangle("opponentTable", corner, tableWidth, tableHeight, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(opponentTable);

    Mesh* playerTable = meshes::CreateRectangle("playerTable", corner, tableWidth, tableHeight, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(playerTable);

    // Mesh* heroCard = meshes::CreateRectangle("heroCard", glm::vec3(-0.5f, -0.5f, 0), 1, 1, glm::vec3(1,0,0), true); // where the bottom left corner starts --> now middle is going to be in (0, 0)
    // AddMeshToList(heroCard);
    // //cards.push_back(Card(CardType::Hero, resolution.x / 2.0f, resolution.y / 2.0f, cardWidth, cardHeight, 5, 3, 2)); // x, y, width, height, hp, atk, manaCost


    // Mesh* cardBody = meshes::CreateRectangle("cardBody", glm::vec3(-0.5f, -0.5f, 0), 1, 1, glm::vec3(1,0,1), true); // where the bottom left corner starts --> now middle is going to be in (0, 0)
    // AddMeshToList(cardBody);
    // cards.push_back(Card(CardType::Knight, resolution.x / 2.0f, resolution.y / 2.0f, cardWidth, cardHeight, 5, 3, 2)); // x, y, width, height, hp, atk, manaCost
    // cards.push_back(Card(CardType::Hero, resolution.x / 3.0f, resolution.y / 4.0f, heroCardWidth, heroCardHeight, 5, 3, 2)); // x, y, width, height, hp, atk, manaCost


    Mesh* playerManaBkg = meshes::CreateRectangle("playerManaBkg", corner, 300, 50, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(playerManaBkg);

    // Mesh* manaPoints = meshes::CreateDiamond("manaPoints", corner, manaPointWidth, manaPonintHeight, glm::vec3(155 / 255.0f, 230 / 255.0f, 243/ 255.0f), true);
    // AddMeshToList(manaPoints);

    glm::vec3 white(1, 1, 1);
    glm::vec3 c(-0.5f, -0.5f, 0);

    AddMeshToList(meshes::CreateRectangle("cardBack", c, 1, 1, glm::vec3(166 / 255.0f, 123 / 255.0f, 96 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("cardBackLine", c, 1, 1, glm::vec3(110 / 255.0f, 78 / 255.0f, 58 / 255.0f), true));

    // one symbol per type
     // symbol color = the card's color, blended 60% toward white
    auto light = [this](CardType t) {
        glm::vec3 col = getCardColor(t);
        return col + (glm::vec3(1) - col) * 0.6f;
    };

    AddMeshToList(meshes::CreateSquare("sym_Knight", c, 1, light(CardType::Knight), true));
    AddMeshToList(meshes::CreateDiamond("sym_SpecialKnight", glm::vec3(0, 0, 0), 1, 1, light(CardType::SpecialKnight), true));
    AddMeshToList(meshes::CreateTriangle("sym_Witch", c, 1, light(CardType::Witch), true));
    AddMeshToList(meshes::CreateCircle("sym_Ghost", glm::vec3(0, 0, 0), 0.5f, light(CardType::Ghost), true));
    AddMeshToList(meshes::CreateRectangle("sym_Giant", glm::vec3(-0.5f, -0.3f, 0), 1, 0.6f, light(CardType::Giant), true));
    AddMeshToList(meshes::CreateCircle("sym_Hero", glm::vec3(0, 0, 0), 0.5f, light(CardType::Hero), true));

    // heart: size 0.385 makes it 1 unit wide; the 0.337 shift centers it after it's rotated upright when drawn
    AddMeshToList(meshes::CreateHeart("stat_hp", glm::vec3(0.337f, 0, 0), 0.385f, glm::vec3(238 / 255.0f, 105 / 255.0f, 105 / 255.0f), true));
    // sword: guard 0.6 wide, blade 0.2 wide and 0.7 tall, tip 0.3 -> 1 unit tall, centered on (0, 0)
    AddMeshToList(meshes::CreateSword("stat_atk", glm::vec3(-0.1f, -0.5f, 0), 0.6f, 0.12f, 0.2f, 0.7f, 0.3f, glm::vec3(48 / 255.0f, 48 / 255.0f, 48 / 255.0f), true));

    AddMeshToList(meshes::CreateDiamond("mana_blue", glm::vec3(0, 0, 0), 1, 1, glm::vec3(102 / 255.0f, 223 / 255.0f, 254 / 255.0f), true));
    AddMeshToList(meshes::CreateDiamond("mana_white", glm::vec3(0, 0, 0), 1, 1, white, true));
    AddMeshToList(meshes::CreateDiamond("mana_black", glm::vec3(0, 0, 0), 1, 1, glm::vec3(204 / 255.0f, 231 / 255.0f, 241 / 255.0f), true));

    const CardType allTypes[] = { CardType::Hero, CardType::Knight, CardType::SpecialKnight,
                                CardType::Witch, CardType::Ghost, CardType::Giant };
    for (CardType type : allTypes)
    {
        Mesh* body = meshes::CreateRectangle(getMeshName(type), glm::vec3(-0.5f, -0.5f, 0), 1, 1, getCardColor(type), true);
        AddMeshToList(body);
    }

    // Mesh* diamond = meshes::CreateDiamond("diamond", corner, diamondWidth, diamondHeight, glm::vec3(1, 0, 0), true);
    // AddMeshToList(diamond);


    // Mesh* square = meshes::CreateSquare("square", corner, squareSide, glm::vec3(1, 0, 0), true);
    // AddMeshToList(square);

    // Mesh* rectangle = meshes::CreateRectangle("rectangle", corner, rectangleWidth, rectangleHeight, glm::vec3(131 / 255.0f, 178 / 255.0f, 188 / 255.0f), true);


    // Mesh* bigCircle = meshes::CreateCircle("bigCircle", center, 1, glm::vec3(46 / 255.0f, 15 / 255.0f, 17 / 255.0f), true);
    // AddMeshToList(bigCircle);

    // Mesh* smallCircle = meshes::CreateCircle("smallCircle", center, 1, glm::vec3(214 / 255.0f, 0 / 255.0f, 0 / 255.0f), true);
    // AddMeshToList(smallCircle);


    // AddMeshToList(rectangle);

    // Mesh* circle = meshes::CreateCircle("circle", center, radius, glm::vec3(1, 0, 0), true);
    // AddMeshToList(circle);

    // Mesh* triangle = meshes::CreateTriangle("triangle", corner, triangleSide, glm::vec3(1, 0, 0), true);
    // AddMeshToList(triangle);

    // Mesh* diamond = meshes::CreateDiamond("diamond", corner, diamondWidth, diamondHeight, glm::vec3(1, 0, 0), true);
    // AddMeshToList(diamond);

    // Mesh* heart = meshes::CreateHeart("heart", corner, heartSize, glm::vec3(1, 0, 0), true);
    // AddMeshToList(heart);

    // Mesh* sword = meshes::CreateSword("sword", corner, baseWidth, baseHeight, edgeWidth, edgeHeight, tip, glm::vec3(1, 0, 0), true);
    // AddMeshToList(sword);
}


void Scene::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(242 / 255.0f, 230 / 255.0f, 215 / 255.0f, 1);
    
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->Update();

    glViewport(0, 0, resolution.x, resolution.y);
    
    // positions that depend on the window size, computed once per frame
    float blockHeight = 2 * tableHeight + gapBetweenTables;   // both tables + the gap

    tableX = (resolution.x - tableWidth) / 2.0f;
    playerTableBottomY = (resolution.y - blockHeight) / 2.0f;
    opponentTableBottomY = playerTableBottomY + tableHeight + gapBetweenTables;

    heroX = manaBottomCornerX + 300 + 10 + heroCardWidth / 2;
    handLeft = heroX + heroCardWidth / 2 + 30;
    handRight = resolution.x - 10.0f;
    handY = cardHeight / 2 + 10;

    manaBottomCornerX = tableX;
    manaBottomCornerY = playerTableBottomY - 100;
}


void Scene::Update(float deltaTimeSeconds)
{   
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(tableX, opponentTableBottomY);
    RenderMesh2D(meshes["opponentTable"], shaders["VertexColor"], modelMatrix);

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(tableX, playerTableBottomY);
    RenderMesh2D(meshes["playerTable"], shaders["VertexColor"], modelMatrix);

    const Player& p = game.getPlayer();
    const Player& o = game.getOpponent();
    glm::ivec2 res = window->GetResolution();

    
    renderHero(p.getHero(), heroX, heroCardHeight / 2 + 10);
    renderHero(o.getHero(), heroX, res.y - heroCardHeight / 2 - 10);

    int skip = dragging ? (int)dragIndex : (returning ? (int)returnIndex : -1);
    renderHand(p.getHand(), handY, true, handLeft, handRight, skip);

    // boards, centered on each table
    renderBoard(p.getBoard(), playerTableBottomY + tableHeight / 2);
    renderBoard(o.getBoard(), opponentTableBottomY + tableHeight / 2);

    renderHand(o.getHand(), res.y - cardHeight / 2 - 10, false, handLeft, handRight);

    // decks: right of each table
    float deckX = tableX + tableWidth + cardWidth / 2 + 20;
    renderDeck(p.getDeck().size(), deckX, playerTableBottomY + tableHeight / 2);
    renderDeck(o.getDeck().size(), deckX, opponentTableBottomY + tableHeight / 2);

    // player mana, on the existing bar
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(manaBottomCornerX, manaBottomCornerY);
    RenderMesh2D(meshes["playerManaBkg"], shaders["VertexColor"], modelMatrix);
    renderMana(p.getMana());

    // card sliding back to the hand
    if (returning)
    {
        const std::vector<Card>& cards = p.getHand().getCards();
        glm::vec2 target = handSlot(returnIndex, cards.size());
        returnPos += (target - returnPos) * std::min(1.0f, deltaTimeSeconds * 12.0f);
        renderCard(cards[returnIndex], returnPos.x, returnPos.y, cardWidth, cardHeight);
        if (glm::distance(returnPos, target) < 1.0f)
            returning = false;
    }

    // dragged card last, so it's on top
    if (dragging)
        renderCard(p.getHand().getCards()[dragIndex], dragPos.x, dragPos.y, cardWidth, cardHeight);
}

void Scene::FrameEnd()
{
}
