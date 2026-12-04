#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"



constexpr int   ROOM_TILES_X = 22,
                ROOM_TILES_Y = 13,
                ROOMS_X      = 3,
                ROOMS_Y      = 3,
                LEVEL_WIDTH  = ROOM_TILES_X * ROOMS_X,   
                LEVEL_HEIGHT = ROOM_TILES_Y * ROOMS_Y;   
constexpr float TILE_SIZE    = 64.0f;

enum TileLogic  { TILE_FLOOR = 0, TILE_WALL = 1, TILE_WATER = 2 };
enum RoomGoal   { GOAL_NONE, GOAL_SPAWN, GOAL_KILL_ALL, GOAL_BUTTONS, GOAL_POTION };
enum RoomColour { COLOUR_NONE, COLOUR_RED, COLOUR_GREEN, COLOUR_BLUE, COLOUR_WHITE };

// The order the coloured rooms have to be entered in
static const RoomColour COLOUR_ORDER[4] = { COLOUR_RED, COLOUR_GREEN, COLOUR_BLUE, COLOUR_WHITE };

struct RoomInfo    { RoomGoal goal; RoomColour colour; const char *name; };
struct TileSpawn   { int x, y; };   // tile coordinates
struct PotionSpawn { RoomColour colour; int x, y; };
struct PatrolPath  { bool loop; int startIndex; std::vector<TileSpawn> points; };
struct Rail        { int startX, startY, endX, endY; };

struct Enemy  { Entity *entity; int roomX, roomY; };
struct Pickup { Entity *entity; bool isPotion; RoomColour colour; int roomX, roomY; bool used; };
struct Bush   { Entity *entity; int tileX, tileY; };

Vector2              tileCentre(int tileX, int tileY);
void                 roomOf(Vector2 position, int *roomX, int *roomY);
std::vector<Vector2> doorTiles(const unsigned int *levelData, int roomX, int roomY);



struct GameState
{
    Entity *player = nullptr;
    Map    *map    = nullptr;   

    Music bgm       = {};
    Sound jumpSound = {};

    SceneID nextSceneID = NO_SCENE;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;      
    virtual void renderUI() {}
    virtual void shutdown() = 0;


    virtual Vector2 getCameraTarget() const { return { 0.0f, 0.0f }; }
    virtual float   getCameraZoom()   const { return 1.0f; }

    GameState   getState()           const { return mGameState;       }
    Vector2     getOrigin()          const { return mOrigin;          }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif 
