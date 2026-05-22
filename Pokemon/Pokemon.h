#pragma once
#include "Ability.h"
#include <string>
#include <vector>
using std::string;
using std::vector;

enum class PokemonType {
    FIRE,
    WATER,
    GRASS,
    ELECTRIC,
    NORMAL,
    FIGHTING,
    POISON,
    GROUND,
    FLYING,
    PSYCHIC,
    ROCK,
    GHOST,
    DRAGON,
    DARK,
    STEEL,
    FAIRY
};

class Pokemon {
    PokemonType type;
    string name;
    int BaseDamage;
    //vector<Ability> abilities;
    //vector<Ability*> abilities;

};
