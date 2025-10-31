#include <games/breakout/breakout.hpp>
#include <iostream>

BreakoutBlockNode::BreakoutBlockNode(
	const PhysicsWorld& world,
	float x, float y,
	float width, float height,
	float rounding,
	Color color,
	int score,
	BreakoutPowerup powerup
)
	: PhysicsNodeRect2D(world, x, y, width, height, rounding, PhysicsNodeSettings::kinematic_body(), color)
	, score { score }
	, powerup { powerup }
{}

void BreakoutBlockNode::draw() {
	Rectangle rect = get_rect();

	if (powerup.texture_slice) {
		auto image_texture_asset = std::dynamic_pointer_cast<ImageTextureAsset>(
			powerup.texture_slice->texture_asset
		);
		Texture texture = image_texture_asset->texture;
		Rectangle source_rect = powerup.texture_slice->rect;
		Rectangle dest_rect {
			rect.x + (rect.width - source_rect.width) / 2,
			rect.y + (rect.height - source_rect.height) / 2,
			source_rect.width,
			source_rect.height
		};
		DrawTexturePro(
			texture,
			source_rect,
			dest_rect,
			Vector2 { 0, 0 },
			0.0f,
			THEME_COLOR_BASE
		);
	}
}
