#pragma once
#include <cmath>
#include <vector>
#include "ResourceManager.h"
using namespace std;

enum GameState {
    GAME_PLAYING,
    GAME_OVER,
    EXIT
    // перключение между разными экранами
};

float MyLerp(float start, float end, float t) {
    return start + t * (end - start);
}

// проверка стенки
bool isForbiddenCell(int x, int y, const vector<Vector2>& forbiddenCells) {
    for (const auto& cell : forbiddenCells) {
        if (cell.x == x && cell.y == y) {
            return true;
        }
    }
    return false;
}

const int screenWidth = 800;
const int screenHeight = 800;

class Game {
    static GameState state;
    static const int boardSize;
    static Color lightColor, darkColor, playerColor, highlightColor, forbiddenColor;
    static Vector2 targetPos, actualPos;
    static int cellSize;
    static vector<Vector2> forbiddenCells;
    static GameState current;
    static bool playedWinSound;
    static float moveSpeed;

public:
    static void Initialize() {

        InitWindow(screenWidth, screenHeight, "Window");

        // размер клетки
        cellSize = screenWidth / boardSize;

        lightColor = LIGHTGRAY;
        darkColor = DARKGREEN;
        playerColor = DARKBLUE;
        highlightColor = GREEN;
        forbiddenColor = YELLOW;

        // позиция персонажа
        targetPos = { 0, 0 };
        actualPos = { 0, 0 };

        moveSpeed = 8.0f;

        // звук
        InitAudioDevice();

        ResourceManager::Load();


        // стенки
        forbiddenCells = { {2, 2}, {4, 5} };

        // состояние игры
        current = GAME_PLAYING;
        playedWinSound = false;

        // установка FPS
        SetTargetFPS(60);
    }
    static void Run() {
        Initialize();
        while (!WindowShouldClose()&&state!=GameState::EXIT) {
            float delta = GetFrameTime();
            ProcessInput();
            Update(delta);
            Render();
        }
        Down();
    }
    static void Down() {
        ResourceManager::Unload();
        CloseAudioDevice();
        CloseWindow();
    }

    static void Update(float delta) {

        if (targetPos.x == boardSize - 1 && targetPos.y == boardSize - 1 && !playedWinSound) {
            PlaySound(ResourceManager::GetSound("win"));
            playedWinSound = true;
            current = GAME_OVER;

        }

        actualPos.x = MyLerp(actualPos.x, targetPos.x, moveSpeed * delta);
        actualPos.y = MyLerp(actualPos.y, targetPos.y, moveSpeed * delta);
    }
    static void ProcessInput() {
        if (current == GAME_PLAYING) {

            // движение персонажа
            Vector2 newTargetPos = targetPos;
            bool moved = false;

            if (IsKeyPressed(KEY_RIGHT) && newTargetPos.x < boardSize - 1) {
                newTargetPos.x += 1;
            }
            if (IsKeyPressed(KEY_LEFT) && newTargetPos.x > 0) {
                newTargetPos.x -= 1;
            }
            if (IsKeyPressed(KEY_UP) && newTargetPos.y > 0) {
                newTargetPos.y -= 1;
            }
            if (IsKeyPressed(KEY_DOWN) && newTargetPos.y < boardSize - 1) {
                newTargetPos.y += 1;
            }
            if (!isForbiddenCell(newTargetPos.x, newTargetPos.y, forbiddenCells)) {
                targetPos = newTargetPos;
                moved = true;
            }
            else {
                // звук врезания в стенку
                PlaySound(ResourceManager::GetSound("hit"));
            }

            if (moved) {
                // звук движения
                PlaySound(ResourceManager::GetSound("move"));
            }
        }
    }
    static void Render() {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        // отрисовка шахматки
        for (int row = 0; row < boardSize; row++) {
            for (int col = 0; col < boardSize; col++) {
                Color color = ((row + col) % 2 == 0) ? lightColor : darkColor;

                // отрисовка финиша
                if (row == boardSize - 1 && col == boardSize - 1) {
                    color = ColorAlpha(highlightColor, 0.5f);

                    // отрисовка стенок
                }
                else if (isForbiddenCell(col, row, forbiddenCells)) {
                    color = forbiddenColor;
                }

                DrawRectangle(col * cellSize, row * cellSize, cellSize, cellSize, color);

                if (isForbiddenCell(col, row, forbiddenCells)) {
                    Texture2D texture = ResourceManager::GetTexture("obstacle");
                    DrawTexturePro(
                        texture,
                        { 0, 0, (float)texture.width, (float)texture.height },
            {
              (float)col * cellSize,
              (float)row * cellSize,
              (float)cellSize,
              (float)cellSize,
            },
                        { 0, 0 }, 0.0f, WHITE);
                }
            }
        }

        for (int i = 0; i <= boardSize; i++) {
            DrawLine(i * cellSize, 0, i * cellSize, screenHeight, BLACK);
            DrawLine(0, i * cellSize, screenWidth, i * cellSize, BLACK);
        }

        if (current == GAME_PLAYING) {
            Texture2D texture = ResourceManager::GetTexture("player");
            DrawTexturePro(

                texture,
                { 0, 0, (float)texture.width, (float)texture.height },
        {
          actualPos.x * cellSize,
          actualPos.y * cellSize,
          (float)cellSize,
          (float)cellSize,
        },
                { 0, 0 }, 0.0f, WHITE);
        }

        DrawText(TextFormat("Position: [%d, %d]", (int)targetPos.x,
            (int)targetPos.y), 10, 10, 20, BLACK);


        if (current == GAME_OVER) {
            DrawRectangle(0, 0, screenWidth, screenWidth, ColorAlpha(BLACK, 0.5f));

            Font font = ResourceManager::GetFont("font");
            DrawTextEx(font, "Win!!!", { screenWidth / 2 -
              MeasureTextEx(font, "WIN!!!", 50, 2).x / 2, 200 }, 50, 2, GREEN);

            Rectangle restB = { screenWidth / 2 - 150, 300, 300, 80 };

            Texture2D texture = ResourceManager::GetTexture("restBut");
            DrawTexturePro(
                texture,
                { 0, 0, (float)texture.width, (float)texture.height },
                restB,
                { 0, 0 },
                0.0f,
                WHITE
            );

            Rectangle extB = { screenWidth / 2 - 150, 400, 300, 80 };
            texture = ResourceManager::GetTexture("extBut");

            DrawTexturePro(
                texture,
                { 0, 0, (float)texture.width, (float)texture.height },
                extB,
                { 0, 0 },
                0.0f,
                WHITE
            );

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePos = GetMousePosition();
                if (CheckCollisionPointRec(mousePos, restB)) {
                    targetPos = { 0, 0 };
                    actualPos = { 0, 0 };
                    current = GAME_PLAYING;
                    playedWinSound = false;
                }
                else if (CheckCollisionPointRec(mousePos, extB)) {
                    state = GameState::EXIT;
                    return;
                }
            }
        }


        EndDrawing();
    }
};

GameState Game::state;
const int Game::boardSize = 8;
Color Game::lightColor;
Color Game::darkColor;
Color Game::playerColor;
Color Game::highlightColor;
Color Game::forbiddenColor;
Vector2 Game::targetPos;
Vector2 Game::actualPos;
int Game::cellSize;
vector<Vector2> Game::forbiddenCells;
GameState Game::current;
bool Game::playedWinSound;
float Game::moveSpeed;
