/**
* Author: Mohammad Alyousef
* Assignment: Final Project
* Date due: 12/07/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/
#include "Scene.h"
#include <algorithm>

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mGameState{}, mOrigin{ origin }, mBGColourHexCode{ bgHexCode }
{}

// helper functions

Vector2 tileCentre(int tileX, int tileY)
{
    return { (tileX + 0.5f) * TILE_SIZE, (tileY + 0.5f) * TILE_SIZE };
}

void roomOf(Vector2 position, int *roomX, int *roomY)
{
    *roomX = (int) floor(position.x / (ROOM_TILES_X * TILE_SIZE));
    *roomY = (int) floor(position.y / (ROOM_TILES_Y * TILE_SIZE));
    *roomX = std::max(0, std::min(*roomX, ROOMS_X - 1));
    *roomY = std::max(0, std::min(*roomY, ROOMS_Y - 1));
}


std::vector<Vector2> doorTiles(const unsigned int *levelData, int roomX, int roomY)
{
    std::vector<Vector2> tiles;
    int x0 = roomX * ROOM_TILES_X, y0 = roomY * ROOM_TILES_Y;
    auto open = [&](int x, int y) { return levelData[y * LEVEL_WIDTH + x] == TILE_FLOOR; };

    for (int dx = 10; dx <= 11; dx++)
    {
        if (open(x0 + dx, y0 + 1))                tiles.push_back({ (float)(x0 + dx), (float)(y0 + 1) });
        if (open(x0 + dx, y0 + ROOM_TILES_Y - 1)) tiles.push_back({ (float)(x0 + dx), (float)(y0 + ROOM_TILES_Y - 1) });
    }
    for (int dy = 6; dy <= 7; dy++)
    {
        if (open(x0, y0 + dy))                    tiles.push_back({ (float)x0, (float)(y0 + dy) });
        if (open(x0 + ROOM_TILES_X - 1, y0 + dy)) tiles.push_back({ (float)(x0 + ROOM_TILES_X - 1), (float)(y0 + dy) });
    }
    return tiles;
}
