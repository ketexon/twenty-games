#include <games/breakout/breakout.hpp>
#include <iostream>

BreakoutPowerup::BreakoutPowerup(
	BreakoutPowerupType type,
	TextureSlice texture_slice,
	std::shared_ptr<SoundAsset> sound_asset
)
	: type { type }
	, texture_slice { texture_slice }
	, sound_asset { sound_asset }
{}


BreakoutPowerupNode::BreakoutPowerupNode(
	const PhysicsWorld& world,
	float x, float y,
	float radius,
	Color color,
	BreakoutPowerup powerup
)
	: PhysicsNodeCircle2D(world, x, y, radius, PhysicsNodeSettings::sensor(), color)
	, powerup { powerup }
{}

void BreakoutPowerupNode::draw() {
	Rectangle rect = get_rect();
	DrawCircleLines(
		rect.x + rect.width / 2,
		rect.y + rect.height / 2,
		rect.width / 2,
		color
	);

	if (powerup.texture_slice.texture_asset) {
		Texture texture = powerup.texture_slice.texture_asset->texture;
		Rectangle source_rect = powerup.texture_slice.rect;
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
			color
		);
	}
}
