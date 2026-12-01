#include "gameMain.h"
#include <asserts.h>
#include <assetManager.h>
#include <gameMap.h>
#include <iostream>
#include <raylib.h>

// Define the GameData datatype to hold the game state
struct GameData {
    float positionX = 100;
    float positionY = 100;

    GameMap gameMap;
    Camera2D camera;
};

// Define global variables
GameData gameData;
AssetManager assetManager;

//================================================================
//                    INITIALIZE GAME STATE
//================================================================
bool initGame() {

    assetManager.loadAll(); // Load assets

    gameData.gameMap.create(30, 10);

    gameData.gameMap.getBlockUnsafe(0, 0).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(1, 1).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(2, 2).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(3, 3).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(4, 4).type = Block::dirt;

    gameData.camera.target = {0, 0}; // world-space center of view
    gameData.camera.rotation = 0.0f;
    gameData.camera.zoom = 100.0f;

    return true;
}

//================================================================
//                    RPG++ UPDATE FUNTION
//================================================================
bool updateGame() {

    float deltaTime = GetFrameTime(); // Get the time elapsed since the last frame

    if (deltaTime > 1.f / 5) {
        deltaTime = 1 / 5.f;
    }

    ClearBackground({75, 75, 150, 255});

    gameData.camera.offset = {GetScreenWidth() / 2.f, GetScreenHeight() / 2.f};

#pragma region camera movement

    if (IsKeyDown(KEY_W)) {
        gameData.camera.target.y += deltaTime * 5.f;
    }
    if (IsKeyDown(KEY_S)) {
        gameData.camera.target.y -= deltaTime * 5.f;
    }

    if (IsKeyDown(KEY_A)) {
        gameData.camera.target.x += deltaTime * 5.f;
    }

    if (IsKeyDown(KEY_D)) {
        gameData.camera.target.x -= deltaTime * 5.f;
    }
#pragma endregion

    BeginMode2D(gameData.camera);

    for (int y = 0; y < gameData.gameMap.h; y++)
        for (int x = 0; x < gameData.gameMap.w; x++) {
            auto &b = gameData.gameMap.getBlockUnsafe(x, y);

            if (b.type != Block::air) {

                float size = 1.f;

                float posX = x * size;
                float posY = y * size;
                DrawTexturePro(
                    assetManager.dirt,
                    Rectangle{0.f, 0.f, (float)assetManager.dirt.width, (float)assetManager.dirt.height}, // source
                    {posX, posY, size, size},                                                             // dest
                    {0, 0}, // origin (top-left corner)
                    0.f,    // rotation
                    WHITE   // tint
                );
            }
        }

    EndMode2D();

    DrawFPS(10, 10); // Display the FPS in the top-left corner of the window

  return true;
}

void closeGame() {
  // Clean up game state here
}
