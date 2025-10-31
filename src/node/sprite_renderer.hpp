#pragma once

#include <node/renderer.hpp>
#include <asset/texture_asset.hpp>
#include <raylib.h>

class SpriteRenderer : public Renderer {
	REGISTER_CLASS(SpriteRenderer, Renderer)
public:
	void notification(Notification what) override;

	~SpriteRenderer() override;

	std::shared_ptr<TextureAsset> texture;

private:
	Mesh mesh;
	Color base_color = WHITE;
	Material material;
	Rectangle source_rect = { 0, 0, 1, 1 };

	void init();
	void draw();
};