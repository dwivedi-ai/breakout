#include "game.h"
#include "audio.h"
#include <raylib.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_BRICKS 10
#define MAX_ROWS 5

typedef struct Brick {
    Rectangle rect;
    bool active;
    Color color;
} Brick;

const int screenWidth = 1000, screenHeight = 800;

Brick bricks[MAX_ROWS][MAX_BRICKS] = { 0 };

const float paddleWidth = 250, paddleHeight = 25;
Vector2 paddlePosition, paddleSize;
Color paddleColor;

float ballRadius = 25;
Vector2 ballPosition;
Color ballColor;
float ballDirectionX = 1, ballDirectionY = 1;

float ballSpeed = 10.0f;

int score = 0, lives = 3;
float countdownTimer = 0.0f;
bool gameStarted = false;


extern int gamepad;

extern const float leftStickDeadzoneX;
extern const float leftStickDeadzoneY;
extern const float rightStickDeadzoneX;
extern const float rightStickDeadzoneY;
extern const float leftTriggerDeadzone;
extern const float rightTriggerDeadzone;

typedef enum {
    STATE_TITLE,
    STATE_GAMEPLAY,
    STATE_GAME_OVER,
    STATE_WIN
} GameState;

extern GameState gstate;

void InitGame(void) {
    score = 0;
    lives = 3;
    ballSpeed = 10.0f;
    ballDirectionX = 1;
    ballDirectionY = 1;
    countdownTimer = 3.0f;
    gameStarted = false;
    int spacing = 0, rowSpace = 100;

    Color clr[] = {RED, ORANGE, YELLOW, GREEN, BLUE};
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_BRICKS; j++) {
            bricks[i][j].rect = (Rectangle){spacing + 2, rowSpace + 27, 96, 23};
            bricks[i][j].active = true;
            bricks[i][j].color = clr[i];
            spacing += 100;
        }
        spacing = 0;
        rowSpace += 25;
    }

    paddlePosition.x = (float)(screenWidth / 2) - (paddleWidth/2);
    paddlePosition.y = (float)(screenHeight - (paddleHeight));
    paddleSize.x = paddleWidth;
    paddleSize.y = paddleHeight;
    paddleColor = WHITE;

    ballPosition.x = (float)GetRandomValue(ballRadius + 5, screenWidth - ballRadius);
    ballPosition.y = GetRandomValue((screenHeight / 2) - 100, (screenHeight / 2) + 100);
    ballColor = LIGHTGRAY;
}

void UpdateGame(void) {

    if (lives <= 0) {
        PlayGameOverSound();
        gstate = STATE_GAME_OVER;
        return;
    }
    if (score >= MAX_ROWS * MAX_BRICKS * 10) {
        PlayGameWonSound();
        gstate = STATE_WIN;
        return;
    }
    
    // countdown
    if (!gameStarted) {
        PlayGameMusic();
        countdownTimer -= GetFrameTime();
        if (countdownTimer <= 0.0f) {
            gameStarted = true;
        }
        return;
    }
    
    if (IsGamepadAvailable(gamepad)) {
        float leftStickX = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_LEFT_X);
        float leftStickY = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_LEFT_Y);
        float rightStickX = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_X);
        float rightStickY = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_Y);
        float leftTrigger = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_LEFT_TRIGGER);
        float rightTrigger = GetGamepadAxisMovement(gamepad, GAMEPAD_AXIS_RIGHT_TRIGGER);

        if (leftStickX > -leftStickDeadzoneX && leftStickX < leftStickDeadzoneX) leftStickX = 0.0f;
        if (leftStickY > -leftStickDeadzoneY && leftStickY < leftStickDeadzoneY) leftStickY = 0.0f;
        if (rightStickX > -rightStickDeadzoneX && rightStickX < rightStickDeadzoneX) rightStickX = 0.0f;
        if (rightStickY > -rightStickDeadzoneY && rightStickY < rightStickDeadzoneY) rightStickY = 0.0f;
        if (leftTrigger < leftTriggerDeadzone) leftTrigger = -1.0f;
        if (rightTrigger < rightTriggerDeadzone) rightTrigger = -1.0f;

        paddlePosition.x += leftStickX * 25.0f;
        if (paddlePosition.x <= 0) {
            paddlePosition.x = 0;
        }
        if (paddlePosition.x >= screenWidth - paddleWidth) {
            paddlePosition.x = screenWidth - paddleWidth;
        }
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT)) {
            paddlePosition.x -= 25.0;
        }
        if (IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) {
            paddlePosition.x += 25.0;
        }
    }


    if (IsKeyDown(KEY_LEFT)) {
        paddlePosition.x -= 25.0;
    }
    if (IsKeyDown(KEY_RIGHT)) {
        paddlePosition.x += 25.0;
    }
    
    if (paddlePosition.x <= 0) {
        paddlePosition.x = 0;
    }
    if (paddlePosition.x >= screenWidth - paddleWidth) {
        paddlePosition.x = screenWidth - paddleWidth;
    }

    if (ballPosition.x <= ballRadius || ballPosition.x >= screenWidth - ballRadius) {
        ballDirectionX *= -1;
    }
    if (ballPosition.y <= ballRadius) {
        ballDirectionY *= -1;
    }
    if (ballPosition.y >= screenHeight - ballRadius) {
        lives -= 1;
        ballDirectionY *= -1;
        PlayLifeLostSound();
    }

    ballPosition.x += ballSpeed * ballDirectionX;
    ballPosition.y += ballSpeed * ballDirectionY;

    Rectangle paddleRect = { paddlePosition.x, paddlePosition.y, paddleSize.x, paddleSize.y };

    if (CheckCollisionCircleRec(ballPosition, ballRadius, paddleRect))
    {
        ballPosition.y = paddlePosition.y - ballRadius;
        float impactPoint = (ballPosition.x - (paddlePosition.x + paddleWidth / 2));
        float normalizedImpact = impactPoint / (paddleWidth / 2);

        ballDirectionX = normalizedImpact;
        if (ballDirectionX > 0.85f) ballDirectionX = 0.85f;
        if (ballDirectionX < -0.85f) ballDirectionX = -0.85f;

        ballDirectionY *= -1;
        if (ballSpeed < 25.0f)
            ballSpeed *= 1.05;
        
        PlayPaddleHitSound();
    }

    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_BRICKS; j++)
        {
            if (bricks[i][j].active)
            {
                if (CheckCollisionCircleRec(ballPosition, ballRadius, bricks[i][j].rect))
                {
                    bricks[i][j].active = false;

                    ballDirectionY *= -1;
                    score += 10;
                    PlayBrickBreakSound();
                    break; 
                }
            }
        }
    }
}

void DrawGame(void) {
    BeginDrawing();
        ClearBackground(BLACK);
        
        DrawText(TextFormat("Score: %d", score), 20, 20, 25, WHITE);
        DrawText(TextFormat("Lives: %d", lives), screenWidth - 110, 20, 25, WHITE);

        for (int i = 0; i < MAX_ROWS; i++) {
            for(int j = 0; j < MAX_BRICKS; j++) {
                if (bricks[i][j].active) {
                    DrawRectangleRec(bricks[i][j].rect, bricks[i][j].color);
                }
            }
        }

        DrawRectangleV(paddlePosition, paddleSize, paddleColor);

        DrawCircleV(ballPosition, ballRadius, ballColor);

        // draw countdown if game hasn't started
        if (!gameStarted) {
            int countdown = (int)countdownTimer + 1;
            if (countdown > 0) {
                DrawText(TextFormat("GET READY"), screenWidth/2 - 225, screenHeight/2 - 50, 80, WHITE);
                DrawText(TextFormat("%d", countdown), screenWidth/2 - 20, screenHeight/2 + 50, 80, WHITE);
            }
        }
    EndDrawing();
}