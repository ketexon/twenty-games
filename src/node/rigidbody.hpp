#pragma once

#include <physics.hpp>
#include <node/spatial_node.hpp>
#include <box2d/box2d.h>

struct RigidBody2DSettings {
	b2BodyType type = b2_dynamicBody;
	b2Vec2 position = {0, 0};
};

class RigidBody2D : public SpatialNode {
	REGISTER_CLASS(RigidBody2D, SpatialNode)
public:
	RigidBody2D(const PhysicsWorld& world, RigidBody2DSettings settings = {});

	RigidBody2D(const RigidBody2D&) = delete;
	RigidBody2D& operator=(const RigidBody2D&) = delete;

	virtual ~RigidBody2D();

	void notification(Notification what) override;

	b2BodyId id;

	void sync_transform();
	void sync_world();

	void set_name(const std::string& name) override;

	const PhysicsWorld& world;
};
