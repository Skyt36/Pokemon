#pragma once
#include "ResourceManager.h"
#include <array>
using std::array;

const int MAP_SIZE = 8;

class Cell {
public:
	virtual Texture2D GetImage() = 0;
	virtual ~Cell() = default;
};

class EmptyCell :public Cell {

};

class WallCell :public Cell {

};

class HealCell :public Cell {

};

class EnemyCell :public Cell {

public:
	EnemyCell(vector<Pokemon>);

	~EnemyCell();
};

class Map {
	array<array<Cell*, MAP_SIZE>, MAP_SIZE> map;

public:
	bool CanMove(int x, int y) {
		//использовать dynamic_cast для определения WallCell
	}

	int CountEnemies() {
		//использовать dynamic_cast для определения enemiesCell
		//или использовать счетчик и обновлять после победы
	}

	void SetEmptyCell(int x, int y) {
		//очистка ячейки после победы или использования зелия
	}
};
