#include "raylib.h"
#include <string>
#include <locale>
#include "Game.h"

using namespace std;

int main() {
    // локализация
    locale::global(locale(""));

    Game::Run();
}