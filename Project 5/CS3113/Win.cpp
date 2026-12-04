/**
* Author: Mohammad Alyousef
* Assignment: Final Project
* Date due: 12/07/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Win.h"

extern int glives;

Win::Win() : Scene{ { 0.0f, 0.0f }, "#000000" } {}
Win::Win(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}
Win::~Win() { shutdown(); }

void Win::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    
    mGameState.player = new Entity();
    mGameState.player->setPosition(mOrigin);

    screen = new Entity(
        mOrigin,
        { 1056.0f, 624.0f },
        "assets/win.png",
        NONE
    );

}

void Win::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    if (IsKeyPressed(KEY_ENTER)) mGameState.nextSceneID = MENU;
}

void Win::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));
    screen->render();
}

void Win::shutdown()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete screen;
    screen = nullptr;
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}
