#pragma once

#include <scene.hpp>
#include <rigidbody.hpp>
#include <vector>

namespace asteroids {

class PlayerBody;

class Player : public Node {
	using Parent = Node;
public:
	Player() = default;

	constexpr static float input_acceleration = 100.0f;
	constexpr static float input_torque = 10.0f;

	constexpr static float max_speed = 20.0f;
	constexpr static float max_angular_speed = 3.0f;

	void init() override;
	void update() override;

private:
	std::vector<std::weak_ptr<PlayerBody>> bodies;

	inline std::weak_ptr<PlayerBody> get_main_body() const {
		return bodies[4];
	}

	void update_main_body();
	void sync_clones();
	void sync_clone(std::weak_ptr<PlayerBody> body, b2Vec2 offset);

	void shoot();
};

class PlayerBody : public RigidBody2D {
	using Parent = RigidBody2D;
public:
	constexpr static float linear_damping = 1.0f;
	constexpr static float angular_damping = 2.0f;

	PlayerBody(const PhysicsWorld& world, float x, float y);
	void init() override;

	static void add_shape_to_body(b2BodyId body_id);
	static std::vector<Vector2> get_shape();
};

class PlayerSprite : public SpatialNode {
	using Parent = SpatialNode;
public:
	PlayerSprite() = default;
	void draw() override;
};

};
