/**
* Author: Mohammad Alyousef
* Assignment: Final Project
* Date due: 12/07/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Menu.h"

extern int glives;

Menu::Menu() : Scene{ { 0.0f, 0.0f }, "#000000" } {}
Menu::Menu(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}
Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    glives = 3;

    mGameState.player = new Entity();
    mGameState.player->setPosition(mOrigin);

    screen = new Entity(
        mOrigin,
        { 1056.0f, 624.0f },
        "assets/menu.png",
        NONE
    );

}

void Menu::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    if (IsKeyPressed(KEY_ENTER)) mGameState.nextSceneID = LEVEL_A;
}

void Menu::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    screen->render();
}

void Menu::shutdown()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete screen;
    screen = nullptr;
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}
