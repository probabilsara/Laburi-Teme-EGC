#include "lab_m1/Tema1/Scene.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/meshes.h"

using namespace saraScene;


Scene::Scene()
{
}


Scene::~Scene()
{
}

glm::vec3 Scene::getCardColor(CardType type) const{
    switch(type){
        case CardType::Hero:
            return glm::vec3(0.85f, 0.70f, 0.20f); // gold
        case CardType::Knight:        
            return glm::vec3(0.75f, 0.20f, 0.20f); // red
        case CardType::SpecialKnight: 
            return glm::vec3(0.90f, 0.55f, 0.10f); // orange
        case CardType::Witch:         
            return glm::vec3(0.45f, 0.25f, 0.65f); // purple
        case CardType::Ghost:        
            return glm::vec3(0.55f, 0.75f, 0.85f); // light blue
        case CardType::Giant:        
            return glm::vec3(0.30f, 0.55f, 0.25f); // green
    }
    return glm::vec3(1, 0, 1); // magenta: only reached for a type without a case
}

std::string Scene::getMeshName(CardType type) const
{
    switch (type)
    {
    case CardType::Hero:          return "card_Hero";
    case CardType::Knight:        return "card_Knight";
    case CardType::SpecialKnight: return "card_SpecialKnight";
    case CardType::Witch:         return "card_Witch";
    case CardType::Ghost:         return "card_Ghost";
    case CardType::Giant:         return "card_Giant";
    }
    return "cardBody"; // fallback: the magenta mesh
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

    const CardType allTypes[] = { CardType::Hero, CardType::Knight, CardType::SpecialKnight,
                                CardType::Witch, CardType::Ghost, CardType::Giant };
    for (CardType type : allTypes)
    {
        Mesh* body = meshes::CreateRectangle(getMeshName(type), glm::vec3(-0.5f, -0.5f, 0), 1, 1, getCardColor(type), true);
        AddMeshToList(body);
    }

    cards.push_back(Card(CardType::Knight));
    cards.push_back(Card(CardType::Hero));

    Mesh* playerManaBkg = meshes::CreateRectangle("playerManaBkg", corner, 300, 50, glm::vec3(1, 0, 201 / 255.0f), true);
    AddMeshToList(playerManaBkg);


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

    for (Card& card : cards)
    {
        card.setPosition(resolution.x / 2.0f, resolution.y / 2.0f);
    }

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

    for (const Card& card : cards)
    {
        modelMatrix = glm::mat3(1);
        if(card.getType() == CardType::Hero){
            modelMatrix *= transform2D::Translate(tableX, playerTableBottomY + 300);
            //modelMatrix *= transform2D::Scale(card.getWidth() * 1.1f, card.getHeight() * 1.1f);
        }
        else{
            modelMatrix *= transform2D::Translate(card.getX(), card.getY());
            //modelMatrix *= transform2D::Scale(card.getWidth(), card.getHeight());
        }
        
        // RenderMesh2D(meshes["cardBody"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes[getMeshName(card.getType())], shaders["VertexColor"], modelMatrix);
    }

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(manaBottomCornerX, manaBottomCornerY);
    RenderMesh2D(meshes["playerManaBkg"], shaders["VertexColor"], modelMatrix);
    
    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(10, 100);
    // RenderMesh2D(meshes["rectangle"], shaders["VertexColor"], modelMatrix);

    // float x = 600, y = 300;
    // float bigRadius = 50;
    // float smallRadius = 35;

    // glm::mat3 object = transform2D::Translate(x, y);

    // modelMatrix = object * transform2D::Scale(bigRadius, bigRadius);
    // RenderMesh2D(meshes["bigCircle"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = object * transform2D::Scale(smallRadius, smallRadius);
    // RenderMesh2D(meshes["smallCircle"], shaders["VertexColor"], modelMatrix);



    // modelMatrix = glm::mat3(1); // identity
    // modelMatrix *= transform2D::Translate(300, 200);  // move it 300 right, 200 up
    // RenderMesh2D(meshes["square"], shaders["VertexColor"], modelMatrix);


    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(450, 300);
    // RenderMesh2D(meshes["circle"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(500, 400);
    // RenderMesh2D(meshes["triangle"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(700, 400);
    // RenderMesh2D(meshes["diamond"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(200, 350);
    // modelMatrix *= transform2D::Rotate(glm::radians(90.0f));
    // RenderMesh2D(meshes["heart"], shaders["VertexColor"], modelMatrix);

    // modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(600, 350);
    // RenderMesh2D(meshes["sword"], shaders["VertexColor"], modelMatrix);


}

void Scene::FrameEnd()
{
}
