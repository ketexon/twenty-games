#include <assets.hpp>

#include <raylib.h>


Asset::Asset(const std::string& asset_path)
	: path(asset_path)
{}




TextureAsset::TextureAsset(const std::string& asset_path)
	: Asset(asset_path)
{
	texture = LoadTexture(path.c_str());
}

TextureAsset::TextureAsset(TextureAsset&& other)
	: Asset(std::move(other))
	, texture { other.texture }
{
	other.texture = {};
}

TextureAsset& TextureAsset::operator=(TextureAsset&& other) {
	if (this != &other) {
		Asset::operator=(std::move(other));
		texture = other.texture;
		other.texture = {};
	}
	return *this;
}

TextureAsset::~TextureAsset() {
	if (IsTextureValid(texture)) {
		UnloadTexture(texture);
	}
}


SpriteSheet::SpriteSheet(const std::shared_ptr<TextureAsset>& asset, int n_rows, int n_cols)
	: texture_asset { asset }
	, n_rows { n_rows }
	, n_cols { n_cols }
{}

Rectangle SpriteSheet::get_rect(int row, int col) const {
	float width = static_cast<float>(texture_asset->texture.width) / n_cols;
	float height = static_cast<float>(texture_asset->texture.height) / n_rows;
	return Rectangle{
		col * width,
		row * height,
		width,
		height
	};
}

TextureSlice SpriteSheet::get_slice(int row, int col) const {
	return TextureSlice{
		texture_asset,
		get_rect(row, col)
	};
}

SoundAsset::SoundAsset(const std::string& asset_path)
	: Asset(asset_path)
{
	sound = LoadSound(path.c_str());
}

SoundAsset::SoundAsset(SoundAsset&& other)
	: Asset(std::move(other))
	, sound { other.sound }
{
	other.sound = {};
}

SoundAsset& SoundAsset::operator=(SoundAsset&& other) {
	if (this != &other) {
		sound = other.sound;
		other.sound = {};
	}
	return *this;
}

SoundAsset::~SoundAsset() {
	if (IsSoundValid(sound)) {
		UnloadSound(sound);
	}
}

MusicAsset::MusicAsset(const std::string& asset_path)
	: Asset(asset_path)
{
	music = LoadMusicStream(path.c_str());
}

MusicAsset::MusicAsset(MusicAsset&& other)
	: Asset(std::move(other))
	, music { other.music }
{
	other.music = {};
}

MusicAsset& MusicAsset::operator=(MusicAsset&& other) {
	if (this != &other) {
		music = other.music;
		other.music = {};
	}
	return *this;
}

MusicAsset::~MusicAsset() {
	if (IsMusicValid(music)) {
		UnloadMusicStream(music);
	}
}
