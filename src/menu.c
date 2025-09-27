#include "menu.h"
#include "audio.h"
#include <raylib.h>
#include <stdlib.h>

#define MAX_BRICKS 10
#define MAX_ROWS 5

typedef struct Brick {
    Rectangle rect;
    bool active;
    Color color;
} Brick;

extern const int screenWidth, screenHeight;
extern Brick bricks[MAX_ROWS][MAX_BRICKS];
extern int score, lives;
extern int gamepad;
extern void InitGame(void);

typedef enum {
    STATE_TITLE,
    STATE_GAMEPLAY,
    STATE_GAME_OVER,
    STATE_WIN
} GameState;
extern GameState gstate;


typedef enum {
    MENU_PLAY,
    MENU_CONTROLS,
    MENU_EXIT
} MenuOption;

typedef enum {
    VIEW_MAIN,
    VIEW_CONTROLS
} MenuView;

MenuOption currentMenuOption = MENU_PLAY;
MenuView currentView = VIEW_MAIN;

void UpdateMenu(void) {
    PlayMenuMusic();
    
    if (currentView == VIEW_MAIN) {
        if (IsKeyPressed(KEY_UP)) {
            PlayMenuSelectSound();
            currentMenuOption = (currentMenuOption - 1 + 3) % 3;
        }
        if (IsKeyPressed(KEY_DOWN)) {
            PlayMenuSelectSound();
            currentMenuOption = (currentMenuOption + 1) % 3;
        }
        if (IsKeyPressed(KEY_ENTER)) {
            switch(currentMenuOption) {
                case MENU_PLAY:
                    gstate = STATE_GAMEPLAY;
                    break;
                case MENU_CONTROLS:
                    currentView = VIEW_CONTROLS;
                    break;
                case MENU_EXIT:
                    exit(0);
                    break;
            }
        }

        if (IsGamepadAvailable(gamepad)) {
            static double lastStickTime = 0.0;
            if (GetTime() - lastStickTime > 0.2) {
                if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP) || GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_Y) < -0.5f) {

                    PlayMenuSelectSound();
                    currentMenuOption = (currentMenuOption - 1 + 3) % 3;
                    lastStickTime = GetTime();
                }
                if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN) || GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_Y) > 0.5f) {
                    PlayMenuSelectSound();
                    currentMenuOption = (currentMenuOption + 1) % 3;
                    lastStickTime = GetTime();
                }
            }

            if (IsGamepadButtonPressed(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) {
                switch(currentMenuOption) {
                    case MENU_PLAY:
                        gstate = STATE_GAMEPLAY;
                        break;
                    case MENU_CONTROLS:
                        currentView = VIEW_CONTROLS;
                        break;
                    case MENU_EXIT:
                        exit(0);
                        break;
                }
            }
        }
    } else if (currentView == VIEW_CONTROLS) {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || (IsGamepadAvailable(gamepad) && IsGamepadButtonPressed(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
            currentView = VIEW_MAIN;
        }
    }
}

void DrawStart(void) {
    BeginDrawing();
        ClearBackground(BLACK);
        
        if (currentView == VIEW_MAIN) {
            for (int i = 0; i < MAX_ROWS; i++) {
                for(int j = 0; j < MAX_BRICKS; j++) {
                    DrawRectangleRec(bricks[i][j].rect, bricks[i][j].color);
                }
            }

            DrawText("BREAKOUT GAME", (screenWidth / 2) - 325, (screenHeight / 2) - 100, 75, WHITE);
            DrawText("BY ANKIT DWIVEDI", (screenWidth / 2) - 100, (screenHeight - 50), 20, GRAY);
            const char* menuItems[] = {"PLAY", "CONTROLS", "EXIT"};
            int menuY = (screenHeight / 2) + 50;
            int menuSpacing = 60;
            
            for (int i = 0; i < 3; i++) {
                Color textColor = WHITE;
                Color bgColor = BLACK;
                
                if (i == currentMenuOption) {
                    textColor = BLACK;
                    bgColor = WHITE;
                }
                
                int textWidth = MeasureText(menuItems[i], 30);
                int rectX = (screenWidth / 2) - (textWidth / 2) - 10;
                int rectY = menuY + (i * menuSpacing) - 5;
                int rectWidth = textWidth + 20;
                int rectHeight = 40;
                
                DrawRectangle(rectX, rectY, rectWidth, rectHeight, bgColor);
                DrawText(menuItems[i], (screenWidth / 2) - (textWidth / 2), menuY + (i * menuSpacing), 30, textColor);
            }
        } else if (currentView == VIEW_CONTROLS) {
            DrawText("CONTROLS", (screenWidth / 2) - 150, 100, 50, WHITE);
            
            DrawText("KEYBOARD CONTROLS:", 100, 200, 30, YELLOW);
            DrawText("LEFT ARROW - Move paddle left", 120, 250, 25, WHITE);
            DrawText("RIGHT ARROW - Move paddle right", 120, 280, 25, WHITE);
            
            DrawText("GAMEPAD CONTROLS:", 100, 350, 30, YELLOW);
            DrawText("LEFT STICK / D-PAD LEFT - Move paddle left", 120, 400, 25, WHITE);
            DrawText("LEFT STICK / D-PAD RIGHT - Move paddle right", 120, 430, 25, WHITE);
            
            DrawText("Press ENTER to return to main menu", (screenWidth / 2) - 250, screenHeight - 100, 25, GRAY);
        }

    EndDrawing();
}

void UpdateGameOver(void) {
    PlayMenuMusic();
    if (IsKeyPressed(KEY_ENTER) || (IsGamepadAvailable(gamepad) && IsGamepadButtonPressed(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        InitGame();
        gstate = STATE_TITLE;
        currentView = VIEW_MAIN;
        currentMenuOption = MENU_PLAY;
    }
}

void DrawGameOver(void) {
    BeginDrawing();
        ClearBackground(BLACK);
        
        DrawText("GAME OVER", (screenWidth / 2) - 250, (screenHeight / 2) - 100, 75, RED);
        DrawText(TextFormat("Final Score: %d", score), (screenWidth / 2) - 150, (screenHeight / 2), 30, WHITE);
        DrawText("Press ENTER to return to main menu", (screenWidth / 2) - 250, (screenHeight / 2) + 100, 25, GRAY);

    EndDrawing();
}


void UpdateGameWon(void) {
    PlayMenuMusic();
    if (IsKeyPressed(KEY_ENTER) || (IsGamepadAvailable(gamepad) && IsGamepadButtonPressed(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        InitGame();
        gstate = STATE_TITLE;
        currentView = VIEW_MAIN;
        currentMenuOption = MENU_PLAY;
    }
}

void DrawGameWon(void) {
    BeginDrawing();
        ClearBackground(BLACK);
        
        DrawText("YOU WIN!", (screenWidth / 2) - 200, (screenHeight / 2) - 100, 75, GREEN);
        DrawText(TextFormat("Final Score: %d", score), (screenWidth / 2) - 150, (screenHeight / 2), 30, WHITE);
        DrawText("Press ENTER to return to main menu", (screenWidth / 2) - 250, (screenHeight / 2) + 100, 25, GRAY);

    EndDrawing();
}