#include "ResourceManager.h"

void ResourceManager::LoadTextures() {

}

void ResourceManager::LoadSounds() {

}

void ResourceManager::LoadFonts() {

}

map<string, Texture2D> ResourceManager::textures = map<string, Texture2D>();
map<string, Sound> ResourceManager::sounds = map<string, Sound>();
map<string, Font> ResourceManager::fonts = map<string, Font>();

void ResourceManager::Load() {
	//Создаем значения по умолчанию. Можно загрузить свои файлы по умолчанию
	textures["default"] = Texture2D();
	sounds["default"] = Sound();
	fonts["default"] = Font();

	LoadTextures();
	LoadSounds();
	LoadFonts();
}

void ResourceManager::Unload() {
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

Texture2D& ResourceManager::GetTexture(const string& key)
{
	if (textures.count(key) > 0) {
		return textures[key];
	}
	return textures["default"];
}

Sound& ResourceManager::GetSound(const string& key)
{
	if (sounds.count(key) > 0) {
		return sounds[key];
	}
	return sounds["default"];
}

Font& ResourceManager::GetFont(const string& key)
{
	if (fonts.count(key) > 0) {
		return fonts[key];
	}
	return fonts["default"];
}
