#pragma once
#include "ResourceManager.h"
#include "Player.h"
#include "Map.h"

enum class GameState {
    SPLASH_SCREEN,
    MAIN_MENU,      //кнопки начать игру, выйти, ур. сложность (если реализовано)
    TEAM_SELECTION, //выбор покемонов 1 экран
    EXPLORATION,    //передвижение по полю
    BATTLE,         //отрисовка боя
    POKEMON_MENU,
    ITEM_MENU,
    GAME_OVER,      //проигрыш + кнопки exit, restart
    VICTORY,        //победа + кнопки exit, restart
    PAUSE_MENU
};

class Game {
    static GameState state;     //Объявление. Нужна инициализация в cpp
    static Map map;
    static Player Ash;

public:
    static void Initialize();   //инициализация
    static void Run();          //игровой процесс. Инициализация + while + освобождение ресурсов
    static void Down();         //освобождение ресурсов

    //вспомогательные функции
    static void Update(float);  //изменение состояния
    static void ProcessInput(); //обработка нажатия кнопок
    static void Render();       //отрисовка. BeginDrawing(), графические функции, EndDrawing();
};
