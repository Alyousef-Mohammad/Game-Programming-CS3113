/**
* Author: Mohammad Alyousef
* Assignment: Final Project
* Date due: 12/07/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "LevelC.h"

LevelC::LevelC()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LevelC::LevelC(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LevelC::~LevelC() { shutdown(); }

extern int glives;

static std::map<Direction, std::vector<int>> walkAtlas(int firstFrame){
    std::vector<int> frames;
    for (int i = 0; i < 6; i++) frames.push_back(firstFrame + i);
    return { { LEFT, frames }, { RIGHT, frames }, { UP, frames }, { DOWN, frames } };
}

void LevelC::initialise(){
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgm = LoadMusicStream("assets/music.wav");
    SetMusicVolume(mGameState.bgm, 0.5f);
    PlayMusicStream(mGameState.bgm);

    mButtonSound = LoadSound("assets/button.wav");
    mPotionSound = LoadSound("assets/potion.wav");
    mHitSound    = LoadSound("assets/hit.wav");
    mDoneSound    = LoadSound("assets/ding.wav");
    // MAP 

    Vector2 mapCentre = { LEVEL_WIDTH * TILE_SIZE / 2.0f, LEVEL_HEIGHT * TILE_SIZE / 2.0f };

    for (int i = 0; i < LEVEL_WIDTH * LEVEL_HEIGHT; i++)
        mLogic[i] = mLevelData[i]; 

    
    mTileMap = new Map(LEVEL_WIDTH, LEVEL_HEIGHT, mTileData,
                       "assets/tileset.png", TILE_SIZE, 16, 3, mapCentre);


    mGameState.map = new Map(LEVEL_WIDTH, LEVEL_HEIGHT, mLogic,
                             "assets/tileset.png", TILE_SIZE, 16, 3, mapCentre);

    // PROTAGONIST 
    mGameState.player = new Entity(
        tileCentre(mPlayerSpawn.x, mPlayerSpawn.y),
        { 192.0f, 192.0f },
        "assets/warrior.png",
        ATLAS, { 8, 6 }, walkAtlas(6),
        PLAYER
    );
    mGameState.player->setColliderDimensions({ 48.0f, 48.0f });
    mGameState.player->setAcceleration({ 0.0f, 0.0f });
    mGameState.player->setSpeed(300);

    // AI 
    for (TileSpawn &s : mTorchGoblinSpawns){
        Vector2 pos = tileCentre(s.x, s.y);
        Entity *e = new Entity(pos, { 156.0f, 156.0f }, "assets/goblin_torch.png",
                               ATLAS, { 5, 7 }, walkAtlas(7), NPC);
        e->setColliderDimensions({ 40.0f, 40.0f });
        e->setAcceleration({ 0.0f, 0.0f });
        e->setAIType(FOLLOWER);
        e->setSpeed(200);
        int rx, ry; roomOf(pos, &rx, &ry);
        mEnemies.push_back({ e, rx, ry });
    }

    
    for (PatrolPath &p : mPatrols){
        std::vector<Vector2> points;
        for (TileSpawn &t : p.points) points.push_back(tileCentre(t.x, t.y));

        Entity *e = new Entity(points[p.startIndex], { 156.0f, 156.0f }, "assets/goblin_tnt.png",
                               ATLAS, { 3, 7 }, walkAtlas(7), NPC);
        e->setColliderDimensions({ 40.0f, 40.0f });
        e->setAcceleration({ 0.0f, 0.0f });
        e->setAIType(PATROL);
        e->setSpeed(200);
        e->setWaypoints(points, p.loop, p.startIndex);
        int rx, ry; roomOf(points[0], &rx, &ry);
        mEnemies.push_back({ e, rx, ry });
    }

    
    for (Rail &r : mRails){
        Vector2 start = tileCentre(r.startX, r.startY), end = tileCentre(r.endX, r.endY);
        Entity *e = new Entity(start, { 156.0f, 156.0f }, "assets/goblin_charger_placeholder.png",
                               ATLAS, { 3, 7 }, walkAtlas(7), NPC);
        e->setColliderDimensions({ 40.0f, 40.0f });
        e->setAcceleration({ 0.0f, 0.0f });
        e->setAIType(CHARGER);
        e->setAIState(IDLE);
        e->setSpeed(400);
        e->setRail(start, end);
        int rx, ry; roomOf(start, &rx, &ry);
        mEnemies.push_back({ e, rx, ry });
    }

    // OBJECTS 
    for (TileSpawn &s : mBushSpawns){
        Entity *e = new Entity(tileCentre(s.x, s.y), { 128.0f, 128.0f }, "assets/bush.png",
                               ATLAS, { 1, 8 }, walkAtlas(0), NONE);
        mBushes.push_back({ e, s.x, s.y });
        mGameState.map->setTile(s.x, s.y, Map::SOLID_TILE);
    }

    for (TileSpawn &s : mButtonSpawns){
        Vector2 pos = tileCentre(s.x, s.y);
        Entity *e = new Entity(pos, { 64.0f, 64.0f }, "assets/button.png", NONE);
        int rx, ry; roomOf(pos, &rx, &ry);
        mPickups.push_back({ e, false, COLOUR_NONE, rx, ry, false });
    }

    for (PotionSpawn &s : mPotionSpawns)
    {
        const char *file = s.colour == COLOUR_RED   ? "assets/potion_red.png"   :
                           s.colour == COLOUR_GREEN ? "assets/potion_green.png" :
                           s.colour == COLOUR_BLUE  ? "assets/potion_blue.png"  :
                                                      "assets/potion_white.png";
        Vector2 pos = tileCentre(s.x, s.y);
        Entity *e = new Entity(pos, { 88.0f, 88.0f }, file, NONE);
        int rx, ry; roomOf(pos, &rx, &ry);
        mPickups.push_back({ e, true, s.colour, rx, ry, false });
    }

    // ROOM STATE
    for (int y = 0; y < ROOMS_Y; y++)
        for (int x = 0; x < ROOMS_X; x++) mCleared[y][x] = false;
    mOrderProgress = 0;
    mLocked        = false;
    roomOf(mGameState.player->getPosition(), &mRoomX, &mRoomY);
    mRoomEntryPoint = mGameState.player->getPosition();

    // rocks to block door
    for (int ry = 0; ry < ROOMS_Y; ry++){
        for (int rx = 0; rx < ROOMS_X; rx++){
            for (Vector2 t : doorTiles(mLevelData, rx, ry)){
                Entity *rock = new Entity(tileCentre((int) t.x, (int) t.y),
                                        { 64.0f, 64.0f }, "assets/rock.png", NONE);
                rock->deactivate();
                mRocks.push_back(rock);
            }
        }
    }
    mRooms[2][0].colour = COLOUR_WHITE;
    mRooms[1][1].colour = COLOUR_RED;
    mRooms[0][2].colour = COLOUR_GREEN;
    mRooms[2][2].colour = COLOUR_BLUE;
    glives = 3;


    mShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");
    

    for (int i = 0; i < 3; i++)
    mHearts[i] = new Entity({ 45.0f + i * 60.0f, 40.0f }, { 55.0f, 50.0f }, "assets/heart.png", NONE);

}

void LevelC::update(float deltaTime){
    UpdateMusicStream(mGameState.bgm);

    Entity *player = mGameState.player;
    player->update(deltaTime, nullptr, mGameState.map, nullptr, 0);


    for (Enemy &en : mEnemies)
        if (en.roomX == mRoomX && en.roomY == mRoomY)
            en.entity->update(deltaTime, player, mGameState.map, nullptr, 0);

    //  room change 
    int rx, ry;
    roomOf(player->getPosition(), &rx, &ry);
    if (rx != mRoomX || ry != mRoomY) onEnterRoom(rx, ry);

    bool wasCleared = mCleared[mRoomY][mRoomX];
    Map *map = mGameState.map;

    if(map->getTileAt(player->getPosition()) == TILE_WATER && !player->isInvincible() ){
        loseHeart();
        player->takeHit();
    }

    bool unlockdone = true;
    bool thereisanenemy = false;
    bool thereisapickup = false;

    if(player->isAttacking()){
        for (Enemy &en : mEnemies){
            if (en.roomX != mRoomX || en.roomY != mRoomY) continue;
           
            if (en.entity->getAIType() == FOLLOWER && en.entity->isActive() && en.entity->isCollidingWith(player->getSwordHitbox())){
                en.entity->deactivate();
            }
        }
    }
    for (Enemy &en : mEnemies){
        if (en.roomX != mRoomX || en.roomY != mRoomY) continue;   
        
        if (en.entity->getAIType() == FOLLOWER ){
            thereisanenemy = true;
            if(en.entity->isActive() )
                unlockdone = false;
        }
    }
    

    for (Enemy &en : mEnemies){
        if (en.roomX != mRoomX || en.roomY != mRoomY) continue;
        
        if (en.entity->isActive() && en.entity->isColliding(player) && !player->isInvincible()){
            player->takeHit();
            loseHeart();
        }
    }

    for(Pickup &p : mPickups){
        if(p.roomX == mRoomX && p.roomY == mRoomY && !p.isPotion){
            if(!p.used && player->isColliding(p.entity)){
                p.entity->setTexture("assets/button_pressed.png");
                PlaySound(mButtonSound);
                p.used = true;
            }
            if(!p.used) unlockdone = false;
            thereisapickup = true;
        }     
        else if(p.roomX == mRoomX && p.roomY == mRoomY && p.isPotion){
            if( !p.used && player->isColliding(p.entity)){
                if(p.colour == mRooms[mRoomY][mRoomX].colour){

                    mCleared[mRoomY][mRoomX] = true;
                    
                }
                else{
                    loseHeart();
                    player->takeHit();
                }
                p.entity->deactivate();
                PlaySound(mPotionSound);
                p.used = true;
                
            }
            if(p.used && p.colour == mRooms[mRoomY][mRoomX].colour) {mCleared[mRoomY][mRoomX] = true;}

            unlockdone = false;
            thereisapickup = true;
        }
    }
    if(thereisapickup && thereisanenemy && unlockdone){mCleared[mRoomY][mRoomX] = true;}
    else if(thereisanenemy && unlockdone){mCleared[mRoomY][mRoomX] = true;}
    else if(thereisapickup && unlockdone) {mCleared[mRoomY][mRoomX] = true;}

    if(mCleared[mRoomY][mRoomX])unlockRoom();
    if(!wasCleared && mCleared[mRoomY][mRoomX]) PlaySound(mDoneSound);
    if(mCleared[mRoomY][mRoomX] && mOrderProgress == 4) mGameState.nextSceneID = WIN;
    if (mFlashTimer > 0.0f) mFlashTimer -= deltaTime;
}

void LevelC::onEnterRoom(int roomX, int roomY){
    mRoomX = roomX;
    mRoomY = roomY;
    mRoomEntryPoint = mGameState.player->getPosition();
    const RoomInfo &room = mRooms[roomY][roomX];

    Entity *player = mGameState.player;


    if(room.colour != COLOUR_NONE){
        mFlashColour = room.colour;
        mFlashTimer = 1.0f;
        if (room.colour == COLOUR_ORDER[mOrderProgress])mOrderProgress +=1;
        else if(room.colour == COLOUR_ORDER[0]) mOrderProgress = 1;
        else mOrderProgress = 0;
    }


    if((room.goal == GOAL_KILL_ALL || room.goal == GOAL_BUTTONS || room.goal == GOAL_POTION)  && mCleared[roomY][roomX] == false){
        if(player->getDirection() == LEFT) player->setPosition({player->getPosition().x - 128, player->getPosition().y });
        if(player->getDirection() == RIGHT) player->setPosition({player->getPosition().x + 128, player->getPosition().y });
        if(player->getDirection() == UP) player->setPosition({player->getPosition().x , player->getPosition().y -128 });
        if(player->getDirection() == DOWN) player->setPosition({player->getPosition().x , player->getPosition().y +128 });

        lockRoom();
    }
}

void LevelC::lockRoom(){

    Map *map = mGameState.map;

    for(Entity *rock : mRocks){
        rock->activate();
        int tx = (int)(rock->getPosition().x / TILE_SIZE);
        int ty = (int)(rock->getPosition().y / TILE_SIZE);
        map->setTile(tx, ty, Map::SOLID_TILE); 
    }
}

void LevelC::unlockRoom(){

    Map *map = mGameState.map;

    for(Entity *rock : mRocks){
        rock->deactivate();
        int tx = (int)(rock->getPosition().x / TILE_SIZE);
        int ty = (int)(rock->getPosition().y / TILE_SIZE);
        map->setTile(tx, ty, TILE_FLOOR);        
    }
}



void LevelC::loseHeart(){
    PlaySound(mHitSound);
    glives--;
    if (glives <= 0) mGameState.nextSceneID = LOSS;
}

void LevelC::render(){
    ClearBackground(ColorFromHex(mBGColourHexCode));


    mShader.begin();
    mShader.setInt("roomColour", mFlashColour);
    mShader.setFloat("strength", mFlashTimer > 0.0f ? mFlashTimer * 0.75f : 0.0f);


    mTileMap->render();

    Color hint = { 55, 85, 25, 120 };
    DrawText("LEVEL 3",       536, 140, 80, hint);  
    DrawText("WASD  -  MOVE", 455, 250, 64, hint);
    DrawText("K  -  ATTACK",   473, 330, 64, hint);
    DrawText("TO WIN, ENTER THE ROOMS IN THIS ORDER:", 248, 430, 40, hint);

    DrawText("RED",   399, 490, 48, { 200, 40, 40, 200 });
    DrawText("GREEN", 525, 490, 48, { 20, 110, 20, 200 });
    DrawText("BLUE",  709, 490, 48, { 40, 70, 200, 200 });
    DrawText("WHITE", 864, 490, 48, { 255, 255, 255, 220 });

    for (Pickup &p : mPickups) p.entity->render();
    for (Bush   &b : mBushes)  b.entity->render();
    for (Entity *r : mRocks)   r->render();
    for (Enemy  &e : mEnemies) e.entity->render();
    mGameState.player->render();

    mShader.end();
}

void LevelC::renderUI(){
    for (int i = 0; i < glives; i++)
        mHearts[i]->render();
    
}

Vector2 LevelC::getCameraTarget() const{
    return { mRoomX * ROOM_TILES_X * TILE_SIZE, mRoomY * ROOM_TILES_Y * TILE_SIZE };
}

float LevelC::getCameraZoom() const{
    return GetScreenWidth() / (ROOM_TILES_X * TILE_SIZE);   // one room fills the window
}

void LevelC::shutdown(){
    for (int i = 0; i < 3; i++) delete mHearts[i];
    for (int i = 0; i < 3; i++) mHearts[i] = nullptr;

    delete mGameState.player; mGameState.player = nullptr;
    delete mGameState.map;    mGameState.map    = nullptr;

    delete mTileMap; mTileMap = nullptr;

    for (Enemy  &e : mEnemies) delete e.entity;
    for (Pickup &p : mPickups) delete p.entity;
    for (Bush   &b : mBushes)  delete b.entity;
    for (Entity *r : mRocks)   delete r;
    mEnemies.clear(); mPickups.clear(); mBushes.clear(); mRocks.clear();

    UnloadMusicStream(mGameState.bgm);
    UnloadSound(mButtonSound);
    UnloadSound(mPotionSound);
    UnloadSound(mHitSound);
    UnloadSound(mDoneSound);

    mShader.unload();
}
