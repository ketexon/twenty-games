#include <asset/texture_asset.hpp>

ImageTextureAsset::ImageTextureAsset(const std::string& asset_path)
	: TextureAsset(asset_path)
{
	texture = LoadTexture(path.c_str());
}

ImageTextureAsset::ImageTextureAsset(ImageTextureAsset&& other)
	: TextureAsset(std::move(other))
	, texture { other.texture }
{
	other.texture = {};
}

ImageTextureAsset& ImageTextureAsset::operator=(ImageTextureAsset&& other) {
	if (this != &other) {
		Asset::operator=(std::move(other));
		texture = other.texture;
		other.texture = {};
	}
	return *this;
}

ImageTextureAsset::~ImageTextureAsset() {
	if (IsTextureValid(texture)) {
		UnloadTexture(texture);
	}
}

size_t ImageTextureAsset::get_width() const {
	return static_cast<size_t>(texture.width);
}

size_t ImageTextureAsset::get_height() const {
	return static_cast<size_t>(texture.height);
}

TextureSliceAsset::TextureSliceAsset(std::shared_ptr<TextureAsset> asset, Rectangle rect)
	: texture_asset { std::move(asset) }
	, rect { rect }
{}

size_t TextureSliceAsset::get_width() const {
	return static_cast<size_t>(rect.width);
}

size_t TextureSliceAsset::get_height() const {
	return static_cast<size_t>(rect.height);
}


SpriteSheet::SpriteSheet(std::shared_ptr<ImageTextureAsset> asset, int n_rows, int n_cols)
	: texture_asset { std::move(asset) }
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

std::shared_ptr<TextureSliceAsset> SpriteSheet::get_slice(int row, int col) const {
	return std::make_shared<TextureSliceAsset>(
		texture_asset,
		get_rect(row, col)
	);
}

SolidRectTextureAsset::SolidRectTextureAsset(size_t width, size_t height, Color color)
	: width { width }
	, height { height }
	, color { color }
{}

size_t SolidRectTextureAsset::get_width() const {
	return width;
}

size_t SolidRectTextureAsset::get_height() const {
	return height;
}

Color SolidRectTextureAsset::get_color() const {
	return color;
}