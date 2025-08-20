#pragma once

#include <memory>
#include <string>
#include <raylib.h>

struct Asset {
	std::string path;

	Asset(const std::string& asset_path);

	Asset(const Asset&) = delete;
	Asset& operator=(const Asset&) = delete;

	Asset(Asset&&) = default;
	Asset& operator=(Asset&&) = default;

	virtual ~Asset() = default;
};

struct TextureAsset : public Asset {
	Texture texture;

	TextureAsset(const std::string& asset_path);

	TextureAsset(const TextureAsset&) = delete;
	TextureAsset& operator=(const TextureAsset&) = delete;

	TextureAsset(TextureAsset&&);
	TextureAsset& operator=(TextureAsset&&);

	~TextureAsset() override;
};

struct TextureSlice {
	std::shared_ptr<TextureAsset> texture_asset;
	Rectangle rect;
};

struct SpriteSheet {
	std::shared_ptr<TextureAsset> texture_asset;
	int n_rows;
	int n_cols;

	SpriteSheet(const std::shared_ptr<TextureAsset>& asset, int num_rows, int num_cols);

	Rectangle get_rect(int row, int col) const;
	TextureSlice get_slice(int row, int col) const;
};

struct SoundAsset : Asset {
	Sound sound;

	SoundAsset(const std::string& asset_path);

	SoundAsset(const SoundAsset&) = delete;
	SoundAsset& operator=(const SoundAsset&) = delete;

	SoundAsset(SoundAsset&&);
	SoundAsset& operator=(SoundAsset&&);

	~SoundAsset() override;
};

struct MusicAsset : Asset {
	Music music;

	MusicAsset(const std::string& asset_path);

	MusicAsset(const MusicAsset&) = delete;
	MusicAsset& operator=(const MusicAsset&) = delete;

	MusicAsset(MusicAsset&&);
	MusicAsset& operator=(MusicAsset&&);

	~MusicAsset() override;
};
