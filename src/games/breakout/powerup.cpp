#include <games/breakout/breakout.hpp>
#include <iostream>

BreakoutPowerup::BreakoutPowerup(
	BreakoutPowerupType type,
	std::shared_ptr<TextureSliceAsset> texture_slice,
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

void BreakoutPowerupNode::notification(Notification what) {
	if (what != Notification::Draw) {
		 // NOTE: don't draw the base since it draws a circle
		Base::notification(what);
		return;
	}

	std::cout << "DRAWING POWERUP" << std::endl;

	Rectangle rect = get_rect();
	DrawCircleLines(
		static_cast<int>(rect.x + rect.width / 2),
		static_cast<int>(rect.y + rect.height / 2),
		rect.width / 2,
		color
	);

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
			color
		);
	}
}
