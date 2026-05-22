#pragma once
#include "Pokemon.h"
#include "vector"
using std::vector;

class Player {
	Vector2 targetPos;
	Vector2 actualPos;
	float moveSpeed = 8.0f;

	//vector<Pokemon> pokemons;
	//vector<Pokemon*> pokemons;
public:
	void MoveTo(Vector2);							//Меняет targetPos
	void Update();									//Изменяется actualPos
	Vector2& GetPos() { return targetPos; }
	Vector2 GetActualPos() { return actualPos; }	//Позиция для отрисовки
	//Pokemon& GetPokemon(int k);
	//Pokemon* GetPokemon(int k);
};
