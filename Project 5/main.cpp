/**
* Author: Mohammad Alyousef
* Assignment: Final Project
* Date due: 12/07/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/Menu.h"
#include "CS3113/Win.h"
#include "CS3113/Loss.h"


constexpr int SCREEN_WIDTH  = 1056,
              SCREEN_HEIGHT = 624,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Sound gSwingSound;

int      glives  = 3;
Camera2D gCamera = {};

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Final Project");
    InitAudioDevice();

    gLevels[MENU]    = new Menu (ORIGIN, "#1E2A1E");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#000000");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#000000");
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#000000");
    gLevels[WIN]     = new Win  (ORIGIN, "#1E2A1E");
    gLevels[LOSS]    = new Loss (ORIGIN, "#2A1E1E");

    switchToScene(gLevels[MENU]);

    gCamera.offset   = { 0.0f, 0.0f };  
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);

    gSwingSound = LoadSound("assets/swing.wav");
}

void processInput()
{
    Entity *player = gCurrentScene->getState().player;
    player->resetMovement();

    // ----- movement
    if      (IsKeyDown(KEY_A)) player->moveLeft();
    else if (IsKeyDown(KEY_D)) player->moveRight();

    if      (IsKeyDown(KEY_W)) player->moveUp();
    else if (IsKeyDown(KEY_S)) player->moveDown();

    // to avoid faster diagonal speed
    if (GetLength(player->getMovement()) > 1.0f) player->normaliseMovement();


    if (IsKeyPressed(KEY_K)) {player->startAttack(player->getDirection());   PlaySound(gSwingSound);}
    
    // skip keys 
    if (IsKeyPressed(KEY_ONE))   switchToScene(gLevels[LEVEL_A]);
    if (IsKeyPressed(KEY_TWO))   switchToScene(gLevels[LEVEL_B]);
    if (IsKeyPressed(KEY_THREE)) switchToScene(gLevels[LEVEL_C]);

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    // Delta time
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;
    }

    gTimeAccumulator = deltaTime;

    // The scene decides where the camera looks (levels: the current room)
    gCamera.target = gCurrentScene->getCameraTarget();
    gCamera.zoom   = gCurrentScene->getCameraZoom();
}

void render()
{
    BeginDrawing();

    BeginMode2D(gCamera);
    gCurrentScene->render();      // world
    EndMode2D();

    gCurrentScene->renderUI();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    UnloadSound(gSwingSound);
    
    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }

        render();
    }

    shutdown();

    return 0;
}
