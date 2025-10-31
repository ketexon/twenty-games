#pragma once

#include <node/node.hpp>
#include <node/rigidbody.hpp>

namespace asteroids {

class Warper : public Node {
	REGISTER_CLASS(asteroids::Warper, Node);
public:
	void warp();
	std::vector<std::weak_ptr<RigidBody2D>> bodies;

	inline std::weak_ptr<RigidBody2D> get_main_body() const {
		return bodies[4];
	}
private:
	void sync_clones();
	void sync_clone(std::shared_ptr<RigidBody2D> body, b2Vec2 offset);
};

}