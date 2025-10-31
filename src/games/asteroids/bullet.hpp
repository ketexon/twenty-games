#pragma once

#include <node/rigidbody.hpp>
#include <node/timer.hpp>
#include <iostream>
#include <memory>
#include <games/asteroids/warper.hpp>

namespace asteroids {

class Bullet : public Warper, public VirtualNodeMixin {
	REGISTER_CLASS(asteroids::Bullet, asteroids::Warper);
public:
	constexpr static float speed = 50.0f;
	constexpr static float lifetime = 1.0f;
	constexpr static float width = 0.1f;

	VIRTUAL_NODE_NOTIFICATION_HANDLER

	Bullet(Vector2 position, Vector2 direction);

	void init() override;
	void update() override;

private:
	std::weak_ptr<Timer> life_timer;

	Vector2 position;
	Vector2 direction;
};

}
