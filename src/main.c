#include <raylib.h>
#include "game.h"
#include "menu.h"
#include "audio.h"

typedef enum {
    STATE_TITLE,
    STATE_GAMEPLAY,
    STATE_GAME_OVER,
    STATE_WIN
} GameState;

GameState gstate;

int gamepad = 0;

const float leftStickDeadzoneX = 0.1f;
const float leftStickDeadzoneY = 0.1f;
const float rightStickDeadzoneX = 0.1f;
const float rightStickDeadzoneY = 0.1f;
const float leftTriggerDeadzone = -0.9f;
const float rightTriggerDeadzone = -0.9f;


int main() {
    const int screenWidth = 1000, screenHeight = 800;
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Breakout [Raylib] by Ankit Dwivedi");
    SetTargetFPS(60);

    InitAudio();
    
    gstate = STATE_TITLE;

    InitGame();

    while (!WindowShouldClose()) {
        UpdateMusicStream(GetCurrentMusic());
        
        switch(gstate) {
            case STATE_TITLE:
                UpdateMenu();
                DrawStart();
                break;
            case STATE_GAMEPLAY:
                UpdateGame();
                DrawGame();
                break;
            case STATE_GAME_OVER:
                UpdateGameOver();
                DrawGameOver();
                break;
            case STATE_WIN:
                UpdateGameWon();
                DrawGameWon();
                break;
        }
    }
    
    UnloadAudio();
    CloseWindow();
    return 0;
}