#pragma once

#include <node.hpp>

#include <physics.hpp>
#include <scene.hpp>
#include <box2d/box2d.h>

struct RigidBody2DSettings {
	b2BodyType type = b2_dynamicBody;
	b2Vec2 position = {0, 0};
};

class RigidBody2D : public SpatialNode {
	using Parent = SpatialNode;

public:
	RigidBody2D(const PhysicsWorld& world, RigidBody2DSettings settings = {});

	RigidBody2D(const RigidBody2D&) = delete;
	RigidBody2D& operator=(const RigidBody2D&) = delete;

	virtual ~RigidBody2D();

	void update() override;

	b2BodyId id = { 0 };

	void sync_transform();
	void sync_world();

	void set_name(const std::string& name) override;

	const PhysicsWorld& world;
};
