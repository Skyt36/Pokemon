#include "raylib.h"
#include <string>
#include <locale>
#include <cmath>
#include <vector>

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

    // шрифты
    Font font = LoadFontEx("resources/arial.ttf", 32, 0, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);

    // задача текстур
    Texture2D playerTexture = LoadTexture("resources/player.png");
    Texture2D obstacleTexture = LoadTexture("resources/obstacle.png");
    Texture2D restBut = LoadTexture("resources/restart.png");
    Texture2D extBut = LoadTexture("resources/exit.png");

    // звук
    InitAudioDevice();
    // загрузка звука
    Sound moveSound = LoadSound("resources/move.wav");
    Sound winSound = LoadSound("resources/win.wav");
    Sound hitSound = LoadSound("resources/hit.wav");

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
                PlaySound(hitSound);
            }

            if (moved) {
                // звук движения
                PlaySound(moveSound);
            }

            if (targetPos.x == boardSize - 1 && targetPos.y == boardSize - 1 && !playedWinSound) {
                PlaySound(winSound);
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

                /*Рисует прямоугольник с указанными координатами, шириной и высотой.
                Параметры:
                int x – координата X верхнего левого угла.
                int y – координата Y верхнего левого угла.
                int width – ширина прямоугольника.
                int height – высота прямоугольника.
                Color color – цвет прямоугольника.*/
                DrawRectangle(col * cellSize, row * cellSize, cellSize, cellSize, color);

                if (isForbiddenCell(col, row, forbiddenCells)) {
                    DrawTexturePro(
                        obstacleTexture,
                        { 0, 0, (float)obstacleTexture.width, (float)obstacleTexture.height },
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

        // орисовка персонажа кружок
        /*
        DrawCircle(
          actualPos.x * cellSize + cellSize / 2,
          actualPos.y * cellSize + cellSize / 2,
          cellSize / 2 - 10,
          playerColor);
        */

        if (current == GAME_PLAYING) {
            /*
            Рисует текстуру с настройками масштабирования, поворота и точки опоры
              Параметры:
              texture  - текстура (Texture2D)
              source   - область исходной текстуры (Rectangle)
              dest     - целевой прямоугольник на экране (Rectangle)
              origin   - точка вращения (Vector2)
              rotation - угол поворота в градусах (float)
              tint     - цвет оттенка (Color)
            */
            DrawTexturePro(
                playerTexture,
                { 0, 0, (float)playerTexture.width, (float)playerTexture.height },
        {
          actualPos.x * cellSize,
          actualPos.y * cellSize,
          (float)cellSize,
          (float)cellSize,
        },
                { 0, 0 }, 0.0f, WHITE);
        }



        /*
        Рисует текст на экране с указанными параметрами
       Текст для отрисовки (const char*)
       Позиция X верхнего левого угла (int)
       Позиция Y верхнего левого угла (int)
       Размер шрифта в пикселях (int)
       Цвет текста (Color)
       */
       /*
        TextFormat Форматирует текст
        Пример:
        Текст (char*)
        Координаты по х (int)
        Координаты по y (const char*)
        Аргументы для подстановки (...)

        Возвращает указатель на буфер
        */
        DrawText(TextFormat("Position: [%d, %d]", (int)targetPos.x,
            (int)targetPos.y), 10, 10, 20, BLACK);


        if (current == GAME_OVER) {
            DrawRectangle(0, 0, screenWidth, screenWidth, ColorAlpha(BLACK, 0.5f));
            /*
            Рисует текст с дополнительными параметрами форматирования
             Шрифт для отрисовки (Font)
             Текст для вывода (const char*)
             Позиция текста (Vector2)
             Размер шрифта (float)
             Межсимвольный интервал (float)
             Цвет текста (Color)
             */
            DrawTextEx(font, "Win!!!", { screenWidth / 2 -
              MeasureTextEx(font, "WIN!!!", 50, 2).x / 2, 200 }, 50, 2, GREEN);

            Rectangle restB = { screenWidth / 2 - 150, 300, 300, 80 };

            DrawTexturePro(
                restBut,
                { 0, 0, (float)restBut.width, (float)restBut.height },
                restB,
                { 0, 0 },
                0.0f,
                WHITE
            );

            Rectangle extB = { screenWidth / 2 - 150, 400, 300, 80 };

            DrawTexturePro(
                extBut,
                { 0, 0, (float)extBut.width, (float)extBut.height },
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

    // очистка
    UnloadSound(moveSound);
    UnloadSound(winSound);
    UnloadSound(hitSound);
    UnloadFont(font);

    // закрытие
    CloseAudioDevice();
    CloseWindow();
}