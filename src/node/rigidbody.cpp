#include <node/rigidbody.hpp>
#include <iostream>
#include <raymath.h>

RigidBody2D::RigidBody2D(const PhysicsWorld& world, RigidBody2DSettings settings)
	: world { world }
{
	b2BodyDef body_def = b2DefaultBodyDef();
	body_def.type = settings.type;
	body_def.position = settings.position;
	body_def.userData = this;

	id = b2CreateBody(world.id, &body_def);

	position = Vector3 { settings.position.x, settings.position.y, 0 };
}

void RigidBody2D::set_name(const std::string& name) {
	Base::set_name(name);
	if (b2Body_IsValid(id)) {
		b2Body_SetName(id, name.c_str());
	}
}

RigidBody2D::~RigidBody2D() {
	if (b2Body_IsValid(id)) {
		b2DestroyBody(id);
	}
}

void RigidBody2D::notification(Notification what) {
	Base::notification(what);

	if (what == Notification::Update) {
		sync_transform();
	}
}

void RigidBody2D::sync_transform() {
	if (b2Body_IsValid(id)) {
		b2Vec2 world_position = b2Body_GetPosition(id);
		b2Rot world_rotation = b2Body_GetRotation(id);
		float world_rotation_rad = b2Rot_GetAngle(world_rotation);
		position = Vector3 { world_position.x, world_position.y, position.z };
		rotation = QuaternionFromEuler(0, 0, world_rotation_rad);
	}
}

void RigidBody2D::sync_world() {
	if (b2Body_IsValid(id)) {
		float angle = QuaternionToEuler(rotation).z;
		b2Body_SetTransform(
			id,
			b2Vec2 { position.x, position.y },
			b2MakeRot(angle)
		);
	}
}
