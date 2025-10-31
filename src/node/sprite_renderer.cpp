#include <node/sprite_renderer.hpp>
#include <raymath.h>
#include <stdexcept>
#include <scene.hpp>
#include <iostream>

void SpriteRenderer::notification(Notification what) {
	Base::notification(what);
	switch (what) {
		case Notification::Init:
			init();
			break;
		case Notification::Draw:
			draw();
			break;
		default:
			break;
	}
}

SpriteRenderer::~SpriteRenderer() {
	UnloadMesh(mesh);
	if (IsMaterialValid(material)) {
		UnloadMaterial(material);
	}
}

void SpriteRenderer::init() {
}


void SpriteRenderer::draw() {
	if (!texture) {
		return;
	}

	float width = static_cast<float>(texture->get_width());
	float height = static_cast<float>(texture->get_height());

	auto global_transform = get_global_transform();

	Vector3 center = Vector3Zeros;
	Vector3 right { 1.0f, 0.0f, 0.0f };
	Vector3 up { 0.0f, -1.0f, 0.0f };

	center = center * global_transform;
	right = right * global_transform;
	up = up * global_transform;

	float scale_x = Vector3Length(right - center);
	float scale_y = Vector3Length(up - center);
	float rot = atan2f(right.y, right.x);

	width *= scale_x;
	height *= scale_y;

	Rectangle rect {
		center.x - width / 2, center.y - height / 2,
		width,
		height
	};

	DrawRectanglePro(
		rect,
		Vector2 { 0, 0 },
		0,
		get_computed_tint()
	);
}