#include <asset/sound_asset.hpp>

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
