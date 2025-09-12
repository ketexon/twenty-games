#include <cassert>
#include <games/asteroids/bullet.hpp>

namespace asteroids {

Bullet::Bullet(const PhysicsWorld& world, float x, float y, Vector2 direction)
	: RigidBody2D{
		world,
		RigidBody2DSettings{
			.type = b2_dynamicBody,
			.position = { x, y }
		}
	}
{
	set_name("Bullet");
}

void Bullet::init() {
	Parent::init();

	life_timer = add_child<Timer>(lifetime, true);
}

void Bullet::update() {
	Parent::update();

	auto life_timer_ptr = this->life_timer.lock();
	assert(life_timer_ptr && "Bullet must have a life timer");
	if (life_timer_ptr->triggered) {
		queue_deparent();
		return;
	}
}

}
