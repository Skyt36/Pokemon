#include "Game.h"

const char WindowName[] = "Pokemons";
const int WindowWidth = 800, WindowHeight = 800;

GameState Game::state = GameState::MAIN_MENU;

void Game::Initialize() {
	ResourceManager::Load();//сначала загружаем все ресурсы

	//map = Map.InitMap(); //метод-фабрикатор
	//Ash = Player();

	InitWindow(WindowWidth, WindowHeight, WindowName);
	InitAudioDevice();
	SetTargetFPS(60);
}

void Game::Run()
{
	Initialize();
	while (!WindowShouldClose()) {
		float delta = GetFrameTime();
		ProcessInput();
		Update(delta);
		Render();
	}
	Down();
}

void Game::Down()
{
	ResourceManager::Unload();
	CloseAudioDevice();
	CloseWindow();
}

void Game::Update(float)
{
}

void Game::ProcessInput()
{
}

void Game::Render()
{
	BeginDrawing();
	ClearBackground(RAYWHITE);


	EndDrawing();
}
