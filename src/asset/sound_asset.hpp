#pragma once

#include <asset/asset.hpp>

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
