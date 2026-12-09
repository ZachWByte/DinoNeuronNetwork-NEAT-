#include "main.hpp"
#include "UI/UI.hpp"
#include "assets.hpp"
#include <iostream>
#include "learn.hpp"

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, TITLE);
    SetTargetFPS(60);

    // load assets relative to the executable, not wherever it was launched from
    ChangeDirectory(GetApplicationDirectory());

    App index;
    index.screen_player.MainGame.init(1); // this i may want to 
    Assets::LoadText();

    index.init();  // DO NOT DELETE THIS

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        index._update();
        EndDrawing();
        NEAT::EncodersInput(index.screen_player.MainGame, index.screen_player.MainGame.dino[0]);
    }

    Assets::UnloadText();
    CloseWindow();
    return 0;
}