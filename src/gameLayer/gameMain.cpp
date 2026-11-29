#include "gameMain.h"
#include <asserts.h>
#include <iostream>
#include <raylib.h>

// Define the GameData datatype to hold the game state
struct GameData {
    float positionX = 100;
    float positionY = 100;
};

// Define a global GameData variable (gameData) to hold the game state
GameData gameData;

bool initGame() {
    // Initialize game state here
    return true;
}

bool updateGame() {

    DrawFPS(10, 10);                  // Display the FPS in the top-left corner of the window
    float deltaTime = GetFrameTime(); // Get the time elapsed since the last frame

    if (deltaTime > 1.f / 5) {
        deltaTime = 1.f / 5;
    }

    if (IsKeyDown(KEY_W)) {
        gameData.positionY -= deltaTime * 200.f;
    }
    if (IsKeyDown(KEY_S)) {
        gameData.positionY += deltaTime * 200.f;
    }
    if (IsKeyDown(KEY_A)) {
        gameData.positionX -= deltaTime * 200.f;
    }
    if (IsKeyDown(KEY_D)) {
        gameData.positionX += deltaTime * 200.f;
    }

    // positionX, positionY, sizeX, sizeY, color
    DrawRectangle(gameData.positionX, gameData.positionY, 50, 50, {55, 48, 170, 255});
    // std::cout << "Game is running..." << std::endl;

    return true;
}

void closeGame() {
    // Clean up game state here
}
