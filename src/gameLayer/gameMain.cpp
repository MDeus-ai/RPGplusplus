#include "gameMain.h"
#include <asserts.h>
#include <assetManager.h>
#include <gameMap.h>
#include <helpers.h>
#include <iostream>
#include <raylib.h>
#include <raymath.h>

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

    gameData.gameMap.create(500, 200);

    for (int i = 0; i < 500; i++) {
        for (int j = 0; j < 200; j++) {
            gameData.gameMap.getBlockUnsafe(i, j).type = Block::stone;
        }
    }

    gameData.gameMap.getBlockUnsafe(0, 0).type = Block::dirt;
    gameData.gameMap.getBlockUnsafe(1, 1).type = Block::grass;
    gameData.gameMap.getBlockUnsafe(2, 2).type = Block::goldBlock;
    gameData.gameMap.getBlockUnsafe(3, 3).type = Block::glass;
    gameData.gameMap.getBlockUnsafe(4, 4).type = Block::platform;

    gameData.camera.target = {0, 0}; // world-space center of view
    gameData.camera.rotation = 0.0f;
    gameData.camera.zoom = 100.0f;

    return true;
}

//================================================================
//                    RPG++ UPDATE FUNTION
//================================================================
bool updateGame() {

    float deltaTime = GetFrameTime(); // Get the time elapsed since
                                      // the last frame

    if (deltaTime > 1.f / 5) {
        deltaTime = 1 / 5.f;
    }

    ClearBackground({75, 75, 150, 255});

    gameData.camera.offset = {GetScreenWidth() / 2.f,
                              GetScreenHeight() / 2.f};

#pragma region camera movement

    if (IsKeyDown(KEY_W)) {
        gameData.camera.target.y -= deltaTime * 5.f;
    }
    if (IsKeyDown(KEY_S)) {
        gameData.camera.target.y += deltaTime * 5.f;
    }

    if (IsKeyDown(KEY_A)) {
        gameData.camera.target.x -= deltaTime * 5.f;
    }

    if (IsKeyDown(KEY_D)) {
        gameData.camera.target.x += deltaTime * 5.f;
    }
#pragma endregion

#pragma region draw world

    // Mouse Position in World Space
    Vector2 worldPos =
        GetScreenToWorld2D(GetMousePosition(), gameData.camera);

    int blockX = (int)floor(worldPos.x);
    int blockY = (int)floor(worldPos.y);

    // Placing and Writing Blocks
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
        if (b) {
            *b = {};
        }
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
        if (b) {
            b->type = Block::gold;
        }
    }

    BeginMode2D(gameData.camera);

    Vector2 topLeftView = GetScreenToWorld2D({0, 0}, gameData.camera);
    Vector2 bottomRightView = GetScreenToWorld2D(
        {(float)GetScreenWidth(), (float)GetScreenHeight()},
        gameData.camera);

    int startXView = (int)floorf(topLeftView.x - 1);
    int endXView = (int)ceilf(bottomRightView.x + 1);
    int startYView = (int)floorf(topLeftView.y - 1);
    int endYView = (int)ceilf(bottomRightView.y + 1);

    startXView = Clamp(startXView, 0, gameData.gameMap.w - 1);
    endXView = Clamp(endXView, 0, gameData.gameMap.w - 1);

    startYView = Clamp(startYView, 0, gameData.gameMap.h - 1);
    endYView = Clamp(endYView, 0, gameData.gameMap.h - 1);

    for (int y = startYView; y < endYView; y++)
        for (int x = startXView; x <= endXView; x++) {
            auto &b = gameData.gameMap.getBlockUnsafe(x, y);

            if (b.type != Block::air) {

                DrawTexturePro(assetManager.textures,
                               getTextureAtlas(b.type, 0, 32,
                                               32),        // source
                               {(float)x, (float)y, 1, 1}, // dest
                               {0, 0}, // origin (top-left corner)
                               0.f,    // rotation
                               WHITE   // tint
                );
            }
        }

    // Draw selected Block
    DrawTexturePro(assetManager.frame,
                   {0, 0, (float)assetManager.frame.width,
                    (float)assetManager.frame.height},   // source
                   {(float)blockX, (float)blockY, 1, 1}, // dest
                   {0, 0},                               // origin
                   0.f,                                  //  rotation
                   WHITE);                               // tint

    EndMode2D();

#pragma endregion

    DrawFPS(10, 10); // Display the FPS in the top-left
                     // corner of the window

    return true;
}

void closeGame() {
    // Clean up game state here
}
