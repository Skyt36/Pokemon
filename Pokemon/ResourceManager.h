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

	static void LoadTextures() {
		Texture2D playerTexture = LoadTexture("resources/player.png");
		Texture2D obstacleTexture = LoadTexture("resources/obstacle.png");
		Texture2D restBut = LoadTexture("resources/restart.png");
		Texture2D extBut = LoadTexture("resources/exit.png");

		textures["default"] = Texture2D();
		textures["player"] = playerTexture;
		textures["obstacle"] = obstacleTexture;
		textures["restBut"] = restBut;
		textures["extBut"] = extBut;
	}
	static void LoadSounds() {
		Sound moveSound = LoadSound("resources/move.wav");
		Sound winSound = LoadSound("resources/win.wav");
		Sound hitSound = LoadSound("resources/hit.wav");

		sounds["default"] = Sound();
		sounds["move"] = moveSound;
		sounds["win"] = winSound;
		sounds["hit"] = hitSound;
	}
	static void LoadFonts() {
		Font font = LoadFontEx("resources/arial.ttf", 32, 0, 0);

		fonts["default"] = Font();
		fonts["arial"] = font;
	}

public:
	static void Load() {
		LoadSounds();
		LoadTextures();
		LoadFonts();
	}
	static void Unload() {
		for (auto& texture_cell : textures) {
			UnloadTexture(texture_cell.second);
		}

		for (auto& sound_cell : sounds) {
			UnloadSound(sound_cell.second);
		}

		for (auto& font_cell : fonts) {
			UnloadFont(font_cell.second);
		}
	}
	static Texture2D& GetTexture(const string& key) {
		if (textures.count(key) > 0) {
			return textures[key];
		}
		return textures["default"];
	}
	static Sound& GetSound(const string& key) {
		if (sounds.count(key) > 0) {
			return sounds[key];
		}
		return sounds["default"];
	}
	static Font& GetFont(const string& key) {
		if (fonts.count(key) > 0) {
			return fonts[key];
		}
		return fonts["default"];
	}
};

map<string, Texture2D> ResourceManager::textures;
map<string, Sound> ResourceManager::sounds;
map<string, Font> ResourceManager::fonts;
