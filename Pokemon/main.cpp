#include "raylib.h"
#include <string>
#include <locale>
#include <cmath>
#include <vector>
#include "Game.h"

using namespace std;

enum GameState {
    GAME_PLAYING,
    GAME_OVER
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

int main() {
    // локализация
    locale::global(locale(""));

    // инициализация окна
    const int screenWidth = 800;
    const int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "Window");

    // размер доски
    const int boardSize = 8;

    // размер клетки
    const int cellSize = screenWidth / boardSize;

    Color lightColor = LIGHTGRAY;
    Color darkColor = DARKGREEN;
    Color playerColor = DARKBLUE;
    Color highlightColor = GREEN;
    Color forbiddenColor = YELLOW;

    // позиция персонажа
    Vector2 targetPos = { 0, 0 };
    Vector2 actualPos = { 0, 0 };

    float moveSpeed = 8.0f;

    // звук
    InitAudioDevice();

    ResourceManager::Load();
    

    // стенки
    vector<Vector2> forbiddenCells = { {2, 2}, {4, 5} };

    // состояние игры
    GameState current = GAME_PLAYING;
    bool playedWinSound = false;

    // установка FPS
    SetTargetFPS(60);

    // бесконечный цикл игры
    while (!WindowShouldClose()) {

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

            if (targetPos.x == boardSize - 1 && targetPos.y == boardSize - 1 && !playedWinSound) {
                PlaySound(ResourceManager::GetSound("win"));
                playedWinSound = true;
                current = GAME_OVER;

            }

            actualPos.x = MyLerp(actualPos.x, targetPos.x, moveSpeed * GetFrameTime());
            actualPos.y = MyLerp(actualPos.y, targetPos.y, moveSpeed * GetFrameTime());
        }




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

            Texture2D texture = ResourceManager::GetTexture("rest");
            DrawTexturePro(
                texture,
                { 0, 0, (float)texture.width, (float)texture.height },
                restB,
                { 0, 0 },
                0.0f,
                WHITE
            );

            Rectangle extB = { screenWidth / 2 - 150, 400, 300, 80 };
            texture = ResourceManager::GetTexture("ext");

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
                    break;
                }
            }
        }


        EndDrawing();

    }

    ResourceManager::Unload();

    // закрытие
    CloseAudioDevice();
    CloseWindow();
}