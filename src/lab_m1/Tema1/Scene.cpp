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
    return glm::vec3(1, 0, 1);
}

static std::string getSymbolName(CardType type)
{
    switch (type)
    {
        case CardType::Hero: 
            return "sym_Hero";
        case CardType::Knight: // patrat
            return "sym_Knight";
        case CardType::SpecialKnight: // romb
            return "sym_SpecialKnight";
        case CardType::Witch: // triunghi
            return "sym_Witch";
        case CardType::Ghost: // cerc
            return "sym_Ghost";
        case CardType::Giant: // dreptunghi
            return "sym_Giant";
    }
    return "sym_Knight";
}

// special cards use their own symbol meshes, e.g. "sym_Knight" + "_Tank"
static std::string getAbilitySuffix(SpecialAbility ability)
{
    switch (ability)
    {
    case SpecialAbility::LifeSteal: 
        return "_LifeSteal";
    case SpecialAbility::Charge:
        return "_Charge";
    case SpecialAbility::Tank:
        return "_Tank";
    case SpecialAbility::Silence:
        return "_Silence";
    default:
        return "";
    }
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
    return "card_Knight";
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

// everything is drawn relative to `base`, so the whole card (outline included) scales and shakes together
void Scene::renderCard(const Card& card, float x, float y, float w, float h, float scale, const char* outline, bool gray)
{
    glm::mat3 base = transform2D::Translate(x, y) * transform2D::Rotate(card.getShakeAngle())
                   * transform2D::Scale(scale, scale);

    if (outline)
        RenderMesh2D(meshes[outline], shaders["VertexColor"], base * transform2D::Scale(w + 10, h + 10));

    bool special = card.getAbility() != SpecialAbility::None;
    if (special)
        RenderMesh2D(meshes["frameSpecial"], shaders["VertexColor"], base * transform2D::Scale(w, h));

    // body
    float frame = special ? 8.0f : 0.0f;
    RenderMesh2D(meshes[gray ? "card_Gray" : getMeshName(card.getType())], shaders["VertexColor"],
        base * transform2D::Scale(w - frame, h - frame));

    float s = std::min(w, h) * 0.4f;
    RenderMesh2D(meshes[getSymbolName(card.getType()) + getAbilitySuffix(card.getAbility())], shaders["VertexColor"],
        base * transform2D::Translate(0, h * 0.1f) * transform2D::Scale(s, s));

    if (card.getType() == CardType::Hero)
        return;

    float u = h / 12.0f; // one stat unit
    float size = u * 0.8f;

    float pitch = (w - 8) / 10.0f; // room for 10 icons per row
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


    for (int i = 0; i < card.getManaCost(); i++)
        RenderMesh2D(meshes["mana_blue"], shaders["VertexColor"],
            base * transform2D::Translate(-w / 2 + 2 * u + i * u * 1.5f, h / 2 - u) * transform2D::Scale(size, size));
}


void Scene::animateRow(const std::vector<Card>& cards, float centerX, float y, float dt, int skipIndex)
{
    float n = (float)cards.size();
    float totalW = n * cardWidth + (n - 1) * handGap;
    float firstX = centerX - totalW / 2 + cardWidth / 2;
    float t = std::min(1.0f, std::min(dt, 0.05f) * 10.0f);   // dt capped so a slow frame doesn't teleport cards

    for (size_t i = 0; i < cards.size(); i++)
    {
        const Card& card = cards[i];
        card.updateShake(dt);
        float slotX = firstX + i * (cardWidth + handGap);
        if (!card.isPlaced()) // new card appears in its slot, no animation
            card.setPosition(slotX, y);
        if ((int)i == skipIndex)
            continue; // the dragged card follows the mouse instead

        card.setPosition(card.getX() + (slotX - card.getX()) * t,
                        card.getY() + (y - card.getY()) * t);
    }
}

static glm::vec2 posOf(const Card& card)
{
    return glm::vec2(card.getX(), card.getY());
}


// deseneaza randul de carti si decide cum arata: fata/ spate, marita sau nu, contur sau gri
// nu muta cartile - pozitia o stabilieste animateRow
void Scene::renderRow(const std::vector<Card>& cards, bool faceUp, int skipIndex, bool isMyBoard)
{
    for (size_t i = 0; i < cards.size(); i++)
    {
        if ((int)i == skipIndex) // cartea tarsa cu mouse-ul nu se deseneaza aici, ci in update, ca sa fie deasupra
            continue;// dragged card drawn last
        
        const Card& card = cards[i];
        if (!faceUp)
        {
            renderCardBack(card.getX(), card.getY(), cardWidth, cardHeight);
            continue;
        }

        bool selected = isMyBoard && (int)i == selectedAttacker;
        bool usedUp = isMyBoard && !(game.isPlayerTurn() && card.canAttack());
        float scale = 1;
        if (selected) 
            scale = selectedScale; // ANIMATIA DE SCALARE
        else if (!usedUp && cardContains(posOf(card), cardWidth, cardHeight, mousePos))
            scale = hoverScale;

        const char* outline = nullptr;
        SpecialAbility a = card.getAbility();
        if (game.isChoosingSilenceTarget())
        {
            if (a == SpecialAbility::LifeSteal || a == SpecialAbility::Tank)
                outline = "outlineSilence";
        }
        else if (selected)
            outline = "outlineSelected";

        bool gray = isMyBoard && game.isPlayerTurn() && !card.canAttack();
        renderCard(card, card.getX(), card.getY(), cardWidth, cardHeight, scale, outline, gray);
    }
}

bool Scene::cardContains(glm::vec2 c, float w, float h, glm::vec2 p) const
{
    return c.x - w / 2 <= p.x && p.x <= c.x + w / 2 && //x_min <= x <= x_max
            c.y - h / 2 <= p.y && p.y <= c.y + h / 2; //y_min <= y <= y_max
}

void Scene::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT) || dragging || game.isGameOver())
        return;

    glm::vec2 m(mouseX, window->GetResolution().y - mouseY);   // window y goes down, ours goes up

    if (glm::distance(m, glm::vec2(buttonX, buttonY)) <= buttonRadius)
    {
        if (game.isPlayerTurn())
            endPlayerTurn();
        return;
    }
    if (!game.isPlayerTurn())
        return; // no dragging during the opponent's turn
    
    const std::vector<Card>& myBoard = game.getPlayer().getBoard();
    const std::vector<Card>& theirBoard = game.getOpponent().getBoard();

    // silence
    if (game.isChoosingSilenceTarget())
    {
        for (size_t i = 0; i < theirBoard.size(); i++)
            if (cardContains(posOf(theirBoard[i]), cardWidth, cardHeight, m) && game.silence(true, i))
                return;
        for (size_t i = 0; i < myBoard.size(); i++)
            if (cardContains(posOf(myBoard[i]), cardWidth, cardHeight, m) && game.silence(false, i))
                return;
        game.cancelSilence();
        return;
    }

    // pick the target
    if (selectedAttacker != -1)
    {
        for (size_t i = 0; i < theirBoard.size(); i++)
            if (cardContains(posOf(theirBoard[i]), cardWidth, cardHeight, m))
            {
                game.attack(selectedAttacker, (int)i);
                selectedAttacker = -1;
                return;
            }
        if (cardContains(glm::vec2(heroX, opponentHeroY), heroCardWidth, heroCardHeight, m))
            game.attack(selectedAttacker, Game::HERO_TARGET);
        selectedAttacker = -1; // any other click cancels the selection
        return;
    }

    // first click -- pick a card that does the attack
    for (size_t i = 0; i < myBoard.size(); i++)
        if (cardContains(posOf(myBoard[i]), cardWidth, cardHeight, m))
        {
            if (myBoard[i].canAttack())
                selectedAttacker = (int)i;
            return;
        }

    const std::vector<Card>& cards = game.getPlayer().getHand().getCards();
    for (int i = (int)cards.size() - 1; i >= 0; i--)
    {
        glm::vec2 pos = posOf(cards[i]);
        if (cardContains(pos, cardWidth, cardHeight, m))
        {
            dragging = true;
            dragIndex = i;
            dragPos = pos;
            dragOffset = pos - m; // keep the grab point under the cursor
            return;
        }
    }
}

void Scene::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    mousePos = glm::vec2(mouseX, window->GetResolution().y - mouseY);
    if (dragging)
        dragPos = mousePos + dragOffset;
}

void Scene::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT) || !dragging)
        return;
    dragging = false;
    game.getPlayer().getHand().getCards()[dragIndex].setPosition(dragPos.x, dragPos.y);

    glm::vec2 m(mouseX, window->GetResolution().y - mouseY);
    bool overMyTable = tableX <= m.x && m.x <= tableX + tableWidth &&
                    playerTableBottomY <= m.y && m.y <= playerTableBottomY + tableHeight;

    if (overMyTable)
        game.playCard(dragIndex);
}

// shaft: thin rectangle rotated toward the mouse; head: triangle at the end, rotated the same way
void Scene::renderArrow(glm::vec2 from, glm::vec2 to)
{
    glm::vec2 d = to - from;
    float len = glm::length(d);
    float headL = 18, headW = 18, thickness = 4;
    if (len <= headL)
        return; // too short to draw

    float angle = std::atan2(d.y, d.x); 
    glm::vec2 headBase = from + d / len * (len - headL);

    RenderMesh2D(meshes["arrowShaft"], shaders["VertexColor"],
        transform2D::Translate(from.x, from.y) * transform2D::Rotate(angle) * transform2D::Scale(len - headL, thickness));
    RenderMesh2D(meshes["arrowHead"], shaders["VertexColor"],
        transform2D::Translate(headBase.x, headBase.y) * transform2D::Rotate(angle - glm::radians(90.0f))
        * transform2D::Scale(headW, headL * 1.3f));
}

void Scene::renderDeck(size_t count, float x, float y)
{
    if (count > 0)
        renderCardBack(x, y, cardWidth, cardHeight);
}

void Scene::renderHero(const Card& hero, float x, float y)
{
    renderCard(hero, x, y, heroCardWidth, heroCardHeight);

    // HP: one heart per point, 10 per row, filling from the bottom row up (relative to the card, so they shake with it)
    glm::mat3 base = transform2D::Translate(x, y) * transform2D::Rotate(hero.getShakeAngle());
    float pitch = (heroCardWidth - 8) / 10.0f; // d dintre 2 inimi
    float icon = pitch * 0.9f;
    float startX = -heroCardWidth / 2 + 4 + pitch / 2;
    float startY = -heroCardHeight / 2 + 4 + pitch / 2;
    for (int i = 0; i < hero.getHp(); i++)
    {
        int row = i / 10, col = i % 10;
        RenderMesh2D(meshes["stat_hp"], shaders["VertexColor"],
            base * transform2D::Translate(startX + col * pitch, startY + row * pitch)
            * transform2D::Scale(icon, icon) * transform2D::Rotate(glm::radians(90.0f)));
    }
}

void Scene::renderMana(const Mana& mana)
{
    float step = 24;
    float barY = buttonY - buttonRadius - 6 - 8;    
    float topY = barY - 25; 
    float colH = (Mana::maxMana - 1) * step + 26 + 12;

    RenderMesh2D(meshes["manaColumnBg"], shaders["VertexColor"],
        transform2D::Translate(buttonX, topY - (Mana::maxMana - 1) * step / 2) * transform2D::Scale(34, colH));

    for (int i = 0; i < Mana::maxMana; i++)
    {
        std::string name = i < mana.getCurrent() ? "mana_blue"
                        : i < mana.getCapacity() ? "mana_white" : "mana_black";
        RenderMesh2D(meshes[name], shaders["VertexColor"],
            transform2D::Translate(buttonX, topY - i * step) * transform2D::Scale(18, 26));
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

    Mesh* opponentTable = meshes::CreateRectangle("opponentTable", corner, tableWidth, tableHeight, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(opponentTable);

    Mesh* playerTable = meshes::CreateRectangle("playerTable", corner, tableWidth, tableHeight, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true);
    AddMeshToList(playerTable);

    AddMeshToList(meshes::CreateRectangle("manaColumnBg", glm::vec3(-0.5f, -0.5f, 0), 1, 1, glm::vec3(241 / 255.0f, 222 / 255.0f, 201 / 255.0f), true));

    glm::vec3 white(1, 1, 1);
    glm::vec3 c(-0.5f, -0.5f, 0);

    AddMeshToList(meshes::CreateRectangle("cardBack", c, 1, 1, glm::vec3(166 / 255.0f, 123 / 255.0f, 96 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("cardBackLine", c, 1, 1, glm::vec3(110 / 255.0f, 78 / 255.0f, 58 / 255.0f), true));


    // one symbol per type; its color is the card s color, blended 60% toward white
    auto light = [this](CardType t) {
        glm::vec3 color = getCardColor(t);
        return color + (glm::vec3(1) - color) * 0.6f;
    };

    AddMeshToList(meshes::CreateSquare("sym_Knight", c, 1, light(CardType::Knight), true));
    AddMeshToList(meshes::CreateDiamond("sym_SpecialKnight", glm::vec3(0, 0, 0), 1, 1, light(CardType::SpecialKnight), true));
    AddMeshToList(meshes::CreateTriangle("sym_Witch", c, 1, light(CardType::Witch), true));
    AddMeshToList(meshes::CreateCircle("sym_Ghost", glm::vec3(0, 0, 0), 0.5f, light(CardType::Ghost), true));
    AddMeshToList(meshes::CreateRectangle("sym_Giant", glm::vec3(-0.5f, -0.3f, 0), 1, 0.6f, light(CardType::Giant), true));
    AddMeshToList(meshes::CreateCircle("sym_Hero", glm::vec3(0, 0, 0), 0.5f, light(CardType::Hero), true));

    AddMeshToList(meshes::CreateHeart("stat_hp", glm::vec3(0.337f, 0, 0), 0.385f, glm::vec3(238 / 255.0f, 105 / 255.0f, 105 / 255.0f), true));
    AddMeshToList(meshes::CreateSword("stat_atk", glm::vec3(-0.1f, -0.5f, 0), 0.6f, 0.12f, 0.2f, 0.7f, 0.3f, glm::vec3(48 / 255.0f, 48 / 255.0f, 48 / 255.0f), true));

    AddMeshToList(meshes::CreateDiamond("mana_blue", glm::vec3(0, 0, 0), 1, 1, glm::vec3(102 / 255.0f, 223 / 255.0f, 254 / 255.0f), true));
    AddMeshToList(meshes::CreateDiamond("mana_white", glm::vec3(0, 0, 0), 1, 1, white, true));
    AddMeshToList(meshes::CreateDiamond("mana_black", glm::vec3(0, 0, 0), 1, 1, glm::vec3(204 / 255.0f, 231 / 255.0f, 241 / 255.0f), true));

    AddMeshToList(meshes::CreateCircle("btnOuter", glm::vec3(0, 0, 0), 0.5f, glm::vec3(0, 0, 0), true));
    AddMeshToList(meshes::CreateCircle("btnRed", glm::vec3(0, 0, 0), 0.5f, glm::vec3(220 / 255.0f, 50 / 255.0f, 50 / 255.0f), true));
    AddMeshToList(meshes::CreateCircle("btnGray", glm::vec3(0, 0, 0), 0.5f, glm::vec3(150 / 255.0f, 150 / 255.0f, 150 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("timerBg", glm::vec3(0, 0, 0), 1, 1, glm::vec3(200 / 255.0f, 185 / 255.0f, 165 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("timerFill", glm::vec3(0, 0, 0), 1, 1, glm::vec3(240 / 255.0f, 190 / 255.0f, 70 / 255.0f), true));

    const CardType allTypes[] = { CardType::Hero, CardType::Knight, CardType::SpecialKnight,
                                CardType::Witch, CardType::Ghost, CardType::Giant };
    for (CardType type : allTypes)
    {
        Mesh* body = meshes::CreateRectangle(getMeshName(type), glm::vec3(-0.5f, -0.5f, 0), 1, 1, getCardColor(type), true);
        AddMeshToList(body);
    }

    AddMeshToList(meshes::CreateRectangle("outlineSelected", c, 1, 1, glm::vec3(205 / 255.0f, 185 / 255.0f, 165 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("card_Gray", c, 1, 1, glm::vec3(170 / 255.0f, 170 / 255.0f, 170 / 255.0f), true));

    // Silence target outline + gold frame for special cards
    AddMeshToList(meshes::CreateRectangle("outlineSilence", c, 1, 1, glm::vec3(80 / 255.0f, 140 / 255.0f, 230 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("frameSpecial", c, 1, 1, glm::vec3(212 / 255.0f, 175 / 255.0f, 55 / 255.0f), true));

    // special cards: the same type symbols, in the ability's color
    struct AbilityColor { std::string suffix; glm::vec3 color; };
    const AbilityColor abilityColors[] = {
        { "_LifeSteal", glm::vec3(119 / 255.0f, 171 / 255.0f, 89 / 255.0f) }, // verde
        { "_Tank", glm::vec3(59 / 255.0f, 59 / 255.0f, 59 / 255.0f) }, // gri inchis
        { "_Charge", glm::vec3(255 / 255.0f, 234 / 255.0f, 97 / 255.0f) }, // galben
        { "_Silence", glm::vec3(113 / 255.0f, 199 / 255.0f, 236 / 255.0f) }, // albastru deschis
    };

    for (const AbilityColor& a : abilityColors)
    {
        AddMeshToList(meshes::CreateSquare("sym_Knight" + a.suffix, c, 1, a.color, true));
        AddMeshToList(meshes::CreateDiamond("sym_SpecialKnight" + a.suffix, glm::vec3(0, 0, 0), 1, 1, a.color, true));
        AddMeshToList(meshes::CreateTriangle("sym_Witch" + a.suffix, c, 1, a.color, true));
        AddMeshToList(meshes::CreateCircle("sym_Ghost" + a.suffix, glm::vec3(0, 0, 0), 0.5f, a.color, true));
        AddMeshToList(meshes::CreateRectangle("sym_Giant" + a.suffix, glm::vec3(-0.5f, -0.3f, 0), 1, 0.6f, a.color, true));
    }

    glm::vec3 brown(110 / 255.0f, 78 / 255.0f, 58 / 255.0f);
    AddMeshToList(meshes::CreateRectangle("arrowShaft", glm::vec3(0, -0.5f, 0), 1, 1, brown, true));
    AddMeshToList(meshes::CreateTriangle("arrowHead", glm::vec3(-0.5f, 0, 0), 1, brown, true));

    // game-over screen
    AddMeshToList(meshes::CreateRectangle("screenWin", c, 1, 1, glm::vec3(90 / 255.0f, 180 / 255.0f, 90 / 255.0f), true));
    AddMeshToList(meshes::CreateRectangle("screenLose", c, 1, 1, glm::vec3(200 / 255.0f, 60 / 255.0f, 60 / 255.0f), true));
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

    heroX = tableX + heroCardWidth / 2;
    handLeft = heroX + heroCardWidth / 2 + 30;
    handRight = resolution.x - 10.0f;
    handY = cardHeight / 2 + 10;
    opponentHandY = resolution.y - cardHeight / 2 - 10;
    playerBoardY = playerTableBottomY + tableHeight / 2;
    opponentBoardY = opponentTableBottomY + tableHeight / 2;
    playerHeroY = heroCardHeight / 2 + 10;
    opponentHeroY = resolution.y - heroCardHeight / 2 - 10;
    deckX = tableX + tableWidth + cardWidth / 2 + 20;

    buttonX = tableX / 2;   
    buttonY = playerTableBottomY + tableHeight + gapBetweenTables / 2;  
}

void Scene::endPlayerTurn()
{
    dragging = false;   
    selectedAttacker = -1;  
    game.endRound();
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

    if (!game.isGameOver())
    {
        if (game.isPlayerTurn())
        {
            turnTimeLeft -= deltaTimeSeconds;
            if (turnTimeLeft <= 0)
                endPlayerTurn(); 
        }
        else
        {
            opponentDelay += deltaTimeSeconds;
            if (opponentDelay >= 1.0f)
            {
                game.playOpponentTurn();
                opponentDelay = 0;
                turnTimeLeft = turnDuration;
            }
        }
    }
    
    const std::vector<Card>& myHand = p.getHand().getCards();
    int skip = dragging ? (int)dragIndex : -1;
    if (dragging)
        myHand[dragIndex].setPosition(dragPos.x, dragPos.y);
    float handCenterX = (handLeft + handRight) / 2;
    float boardCenterX = tableX + tableWidth / 2;
    animateRow(myHand, handCenterX, handY, deltaTimeSeconds, skip);
    animateRow(o.getHand().getCards(), handCenterX, opponentHandY, deltaTimeSeconds);
    animateRow(p.getBoard(), boardCenterX, playerBoardY, deltaTimeSeconds);
    animateRow(o.getBoard(), boardCenterX, opponentBoardY, deltaTimeSeconds);

    p.getHero().updateShake(deltaTimeSeconds);
    o.getHero().updateShake(deltaTimeSeconds);
    renderHero(p.getHero(), heroX, playerHeroY);
    renderHero(o.getHero(), heroX, opponentHeroY);

    // decks: right of each table
    renderDeck(p.getDeck().size(), deckX, playerBoardY);
    renderDeck(o.getDeck().size(), deckX, opponentBoardY);

    renderRow(p.getBoard(), true, -1, true);
    renderRow(o.getBoard(), true);
    renderRow(o.getHand().getCards(), false);
    renderRow(myHand, true, skip);

    // player mana, on the existing bar
    renderMana(p.getMana());

    // timer bar: from just after the button to the end of the tables, shrinking with the time left
    float barW = 2 * buttonRadius + 12;
    float barH = 8;
    float barLeft = buttonX - barW / 2;
    float barY = buttonY - buttonRadius - 6 - barH;

    RenderMesh2D(meshes["timerBg"], shaders["VertexColor"],
        transform2D::Translate(barLeft, barY) * transform2D::Scale(barW, barH));
    if (game.isPlayerTurn())
        RenderMesh2D(meshes["timerFill"], shaders["VertexColor"],
            transform2D::Translate(barLeft, barY) * transform2D::Scale(barW * turnTimeLeft / turnDuration, barH));

    // end-turn button
    RenderMesh2D(meshes["btnOuter"], shaders["VertexColor"],
        transform2D::Translate(buttonX, buttonY) * transform2D::Scale(2 * buttonRadius, 2 * buttonRadius));
    RenderMesh2D(meshes[game.isPlayerTurn() ? "btnRed" : "btnGray"], shaders["VertexColor"],
        transform2D::Translate(buttonX, buttonY) * transform2D::Scale(1.3f * buttonRadius, 1.3f * buttonRadius));

    // attack arrow from the selected card to the mouse
    if (selectedAttacker != -1 && selectedAttacker < (int)p.getBoard().size())
        renderArrow(posOf(p.getBoard()[selectedAttacker]), mousePos);

    // dragged card last, so it's on top
    if (dragging)
        renderCard(myHand[dragIndex], dragPos.x, dragPos.y, cardWidth, cardHeight, selectedScale);

    if (game.isGameOver())
    {
        std::string screen = "screenLose";
        if (p.getHero().getHp() > 0)
            screen = "screenWin";
        RenderMesh2D(meshes[screen], shaders["VertexColor"],
            transform2D::Translate(res.x / 2.0f, res.y / 2.0f) * transform2D::Scale((float)res.x, (float)res.y));
    }
}

void Scene::FrameEnd()
{
}
