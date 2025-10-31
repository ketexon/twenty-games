#include <cassert>
#include <games/asteroids/bullet.hpp>
#include <node/sprite_renderer.hpp>
#include <scene.hpp>
#include <iostream>

namespace asteroids {

class BulletBody : public RigidBody2D {
	REGISTER_CLASS(asteroids::BulletBody, RigidBody2D);
public:
	BulletBody(
		const PhysicsWorld& world,
		Vector2 position,
		float width
	)
		: RigidBody2D{
			world,
			RigidBody2DSettings{
				.type = b2_dynamicBody,
				.position = { position.x, position.y }
			}
		}
		, width { width }
	{
		auto shape = b2MakeBox(width, width);
		b2ShapeDef shape_def = b2DefaultShapeDef();
		shape_def.isSensor = true;
		b2CreatePolygonShape(id, &shape_def, &shape);
	}

	void notification(Notification what) override {
		Base::notification(what);
		if (what == Notification::Init) {
			auto sprite_renderer = add_child<SpriteRenderer>();
			sprite_renderer->texture = std::make_shared<SolidRectTextureAsset>(1, 1, WHITE);
			sprite_renderer->scale = Vector3{ width, width, 1.0f };
		}
	}

private:
	float width;
};

Bullet::Bullet(Vector2 position, Vector2 direction)
	: position { position }
	, direction { direction }
{
	set_name("Bullet");
}

void Bullet::init() {
	auto scene_ptr = scene.lock();
	auto& world = scene_ptr->world;

	life_timer = add_child<Timer>(lifetime, true);

	for (size_t i = 0; i < 9; ++ i) {
		auto child = add_child<BulletBody>(
			world,
			position,
			width
		);
		child->set_name("BulletBody " + std::to_string(i));
		bodies.push_back(child);
	}

	b2Vec2 velocity = b2MulSV(
		speed,
		b2Vec2{ direction.x, direction.y }
	);
	auto main_body = get_main_body().lock();
	b2Body_SetLinearVelocity(
		main_body->id,
		velocity
	);
}

void Bullet::update() {
	auto life_timer_ptr = this->life_timer.lock();
	assert(life_timer_ptr && "Bullet must have a life timer");
	if (life_timer_ptr->triggered) {
		queue_deparent();
		return;
	}

	warp();
}

}
