#pragma once
#include <iostream>
#include "raylib.h"
#include <string>
#include <map>

using std::string;
using std::map;

class ResourceManager {
	static map<string, Texture2D> textures;
	static map<string, Sound> sounds;
	static map<string, Font> fonts;

	static void LoadTextures();
	static void LoadSounds();
	static void LoadFonts();

public:
	static void Load();
	static void Unload();
	static Texture2D& GetTexture(const string&);
	static Sound& GetSound(const string&);
	static Font& GetFont(const string&);
};
