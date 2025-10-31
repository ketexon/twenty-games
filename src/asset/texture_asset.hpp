#pragma once

#include <asset/asset.hpp>

class TextureAsset : public Asset {
	REGISTER_CLASS(TextureAsset, Asset);
public:
	using Asset::Asset;

	virtual size_t get_width() const = 0;
	virtual size_t get_height() const = 0;
};

class ImageTextureAsset : public TextureAsset {
	REGISTER_CLASS(ImageTextureAsset, TextureAsset);
public:
	Texture texture;

	size_t get_width() const override;
	size_t get_height() const override;

	ImageTextureAsset(const std::string& asset_path);

	ImageTextureAsset(const ImageTextureAsset&) = delete;
	ImageTextureAsset& operator=(const ImageTextureAsset&) = delete;

	ImageTextureAsset(ImageTextureAsset&&);
	ImageTextureAsset& operator=(ImageTextureAsset&&);

	~ImageTextureAsset() override;
};

class SolidRectTextureAsset : public TextureAsset {
	REGISTER_CLASS(SolidRectTextureAsset, TextureAsset);
public:
	SolidRectTextureAsset(size_t width, size_t height, Color color);

	size_t get_width() const override;
	size_t get_height() const override;
	Color get_color() const;

private:
	size_t width;
	size_t height;
	Color color;
};

class TextureSliceAsset : public TextureAsset {
	REGISTER_CLASS(TextureSliceAsset, TextureAsset);
public:
	TextureSliceAsset(std::shared_ptr<TextureAsset> asset, Rectangle rect);

	size_t get_width() const override;
	size_t get_height() const override;

	std::shared_ptr<TextureAsset> texture_asset;
	Rectangle rect;
};

class SpriteSheet {
	REGISTER_CLASS(SpriteSheet);
public:
	std::shared_ptr<ImageTextureAsset> texture_asset;
	int n_rows;
	int n_cols;

	SpriteSheet(std::shared_ptr<ImageTextureAsset> asset, int num_rows, int num_cols);

	Rectangle get_rect(int row, int col) const;
	std::shared_ptr<TextureSliceAsset> get_slice(int row, int col) const;
};