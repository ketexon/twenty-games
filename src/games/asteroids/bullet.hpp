#pragma once

#include <rigidbody.hpp>
#include <iostream>

namespace asteroids {

class Bullet : public RigidBody2D {
	using Parent = RigidBody2D;
public:
	constexpr static float speed = 50.0f;
	constexpr static float lifetime = 2.0f;

	Bullet(const PhysicsWorld& world, float x, float y, Vector2 direction);
	void init() override;
	void update() override;

	void on_deparented() override {
		Parent::on_deparented();
		std::cout << "DEPARENTED" << std::endl;
	}

private:
	std::weak_ptr<Timer> life_timer;
};

}
