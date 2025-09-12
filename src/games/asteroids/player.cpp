#include "node_scene.hpp"
#include "palette.hpp"
#include <cassert>
#include <games/asteroids/player.hpp>
#include <games/asteroids/bullet.hpp>
#include <raymath.h>
#include <iostream>

namespace asteroids {

PlayerBody::PlayerBody(const PhysicsWorld& world, float x, float y)
	: RigidBody2D{
		world,
		RigidBody2DSettings{
			.type = b2_dynamicBody,
			.position = { x, y }
		}
	}
{
	add_shape_to_body(id);

	b2Body_SetLinearDamping(id, linear_damping);
	b2Body_SetAngularDamping(id, angular_damping);
}

void PlayerBody::add_shape_to_body(b2BodyId body_id) {
	std::vector<Vector2> shape_points = get_shape();
	std::vector<b2Vec2> b2_shape_points;
	for (const Vector2& point : shape_points) {
		b2_shape_points.push_back(b2Vec2 { point.x, point.y });
	}

	// since it might not be convex, add each triangle individually
	for (size_t i = 0; i < b2_shape_points.size() - 2; ++i) {
		b2Hull hull = b2ComputeHull(
			b2_shape_points.data() + i,
			3
		);

		b2Polygon shape = b2MakePolygon(&hull, 0);

		b2ShapeDef shape_def = b2DefaultShapeDef();
		shape_def.isSensor = true;
		b2ShapeId shape_id = b2CreatePolygonShape(body_id, &shape_def, &shape);
	}
}

void PlayerBody::init() {
	add_child<PlayerSprite>();
}

void Player::init(){
	auto node_scene =	std::dynamic_pointer_cast<NodeScene>(scene.lock());
	assert(node_scene && "Player must be in a NodeScene");
	auto& world = node_scene->world;

	for (size_t i = 0; i < 9; ++ i) {
		auto child = add_child<PlayerBody>(world, 0, 0);
		child->set_name("PlayerBody " + std::to_string(i));
		bodies.push_back(child);
	}
}

void Player::update() {
	Parent::update();

	update_main_body();
	sync_clones();

	if (IsKeyPressed(KEY_SPACE)) {
		shoot();
	}
}

void Player::update_main_body() {
	auto main_body = get_main_body().lock();
	assert(main_body && "Player body must exist");

	auto id = main_body->id;
	// accelerate
	Vector3 up_vector = main_body->get_up_vector();
	b2Vec2 force { up_vector.x, up_vector.y };
	float torque = 0.0f;
	if (IsKeyDown(KEY_UP)) {
		force = b2MulSV(input_acceleration, force);
	}
	else if (IsKeyDown(KEY_DOWN)) {
		force = b2MulSV(-input_acceleration, force);
	}
	else {
		force = b2Vec2_zero;
	}

	if (IsKeyDown(KEY_LEFT)) {
		torque = -input_torque;
	}
	else if (IsKeyDown(KEY_RIGHT)) {
		torque = input_torque;
	}
	force = b2MulSV(1.0f / b2Body_GetMass(id), force);
	torque = torque / b2Body_GetRotationalInertia(id);

	b2Body_ApplyForceToCenter(id, force, true);
	b2Body_ApplyTorque(id, torque, true);

	// cap speed
	b2Vec2 velocity = b2Body_GetLinearVelocity(id);
	float speed_squared = b2LengthSquared(velocity);

	if (speed_squared > max_speed * max_speed) {
		velocity = b2MulSV(max_speed / sqrtf(speed_squared), velocity);
		b2Body_SetLinearVelocity(id, velocity);
	}

	// cap angular speed
	float angular_velocity = b2Body_GetAngularVelocity(id);
	float angular_speed = std::abs(angular_velocity);
	if (angular_speed > max_angular_speed) {
		angular_velocity *= max_angular_speed / angular_speed;
		b2Body_SetAngularVelocity(id, angular_velocity);
	}

	// warp
	std::shared_ptr<NodeScene> node_scene = std::dynamic_pointer_cast<NodeScene>(this->scene.lock());
	assert(node_scene && "Player must be in a NodeScene");

	std::shared_ptr<CameraNode> camera = node_scene->camera.lock();
	assert(camera && "NodeScene must have a CameraNode");

	float half_height = camera->get_half_height();
	float half_width = camera->get_half_width();

	b2Vec2 b2_position = b2Body_GetPosition(id);
	b2Vec2 new_b2_position = b2_position;
	if (b2_position.x < -half_width) {
		new_b2_position.x += 2 * half_width;
	} else if (b2_position.x > half_width) {
		new_b2_position.x -= 2 * half_width;
	}

	if (b2_position.y < -half_height) {
		new_b2_position.y += 2 * half_height;
	} else if (b2_position.y > half_height) {
		new_b2_position.y -= 2 * half_height;
	}

	if (new_b2_position.x != b2_position.x || new_b2_position.y != b2_position.y) {
		b2Body_SetTransform(id, new_b2_position, b2Body_GetRotation(id));
	}
}

void Player::sync_clones() {
	auto node_scene =	std::dynamic_pointer_cast<NodeScene>(scene.lock());
	assert(node_scene && "PlayerClone must be in a NodeScene");

	auto camera = node_scene->camera.lock();
	assert(camera && "NodeScene must have a CameraNode");

	float half_height = camera->get_half_height();
	float half_width = camera->get_half_width();

	size_t i = 0;
	for (int x = -1; x <= 1; ++x) {
		for (int y = -1; y <= 1; ++y) {
			if (x == 0 && y == 0) {
				++i;
				continue;
			}
			auto body = bodies[i].lock();
			assert(body && "Player body must exist");
			b2Vec2 offset_direction = b2Vec2 { static_cast<float>(x), static_cast<float>(y) };
			b2Vec2 offset = b2Mul(
				b2Vec2 { half_width * 2.0f, half_height * 2.0f },
				offset_direction
			);
			sync_clone(body, offset);

			++i;
		}
	}
}

void Player::sync_clone(std::weak_ptr<PlayerBody> body, b2Vec2 offset) {
	auto body_ptr = body.lock();
	assert(body_ptr && "Player body must exist");
	auto id = body_ptr->id;

	std::shared_ptr<PlayerBody> player = this->get_main_body().lock();

	b2Vec2 player_position = b2Body_GetPosition(player->id);
	b2Rot player_rotation = b2Body_GetRotation(player->id);

	auto node_scene =	std::dynamic_pointer_cast<NodeScene>(scene.lock());
	assert(node_scene && "PlayerClone must be in a NodeScene");

	auto camera = node_scene->camera.lock();
	assert(camera && "NodeScene must have a CameraNode");

	player_position = b2Add(player_position, offset);

	b2Body_SetTransform(id, player_position, player_rotation);
}

std::vector<Vector2> PlayerBody::get_shape() {
	return {
		{ 0, -1.0f },
		{ -0.7f, 1.0f },
		{ 0.7f, 1.0f },
	};
}

void Player::shoot() {
	auto main_body = get_main_body().lock();
	assert(main_body && "Player body must exist");

	auto node_scene =	std::dynamic_pointer_cast<NodeScene>(scene.lock());
	assert(node_scene && "Player must be in a NodeScene");

	Vector3 forward = main_body->get_forward_vector();
	Vector2 forward_2d = Vector2 { forward.x, forward.y };
	auto bullet = node_scene->root->add_child<Bullet>(
		node_scene->world,
		main_body->get_global_position().x,
		main_body->get_global_position().y,
		forward_2d
	);
}

void PlayerSprite::draw() {
	Parent::draw();

	Matrix transform = get_global_transform();

	std::vector<Vector2> shape = PlayerBody::get_shape();
	std::vector<Vector2> transformed_shape;
	for (const Vector2& point : shape) {
		Vector3 point_3d = Vector3 { point.x, point.y, 0 };
		Vector3 transformed_point = point_3d * transform;
		transformed_shape.push_back(Vector2 { transformed_point.x, transformed_point.y });
	}

	std::shared_ptr<NodeScene> node_scene = std::dynamic_pointer_cast<NodeScene>(this->scene.lock());
	assert(node_scene && "PlayerSprite must be in a NodeScene");

	std::shared_ptr<CameraNode> camera = node_scene->camera.lock();
	assert(camera && "NodeScene must have a CameraNode");

	float half_height = camera->get_half_height();
	float half_width = camera->get_half_width();

	// draw lines
	for (size_t i = 0; i < transformed_shape.size(); ++i) {
		size_t j = (i + 1) % transformed_shape.size();
		Vector2 p1 = transformed_shape[i]; 
		Vector2 p2 = transformed_shape[j];

		auto draw_offset = [p1,p2](Vector2 offset) {
			DrawLineV(
				p1 + offset,
				p2 + offset,
				THEME_COLOR_TEXT
			);
		};

		draw_offset(Vector2Zeros);

		if (p1.x < -half_width || p2.x < -half_width) {
			draw_offset(Vector2{ 2 * half_width, 0 });
		}
		if (p1.x > half_width || p2.x > half_width) {
			draw_offset(Vector2{ -2 * half_width, 0 });
		}

		if (p1.y < -half_height || p2.y < -half_height) {
			draw_offset(Vector2{ 0, 2 * half_height });
		}
		if (p1.y > half_height || p2.y > half_height) {
			draw_offset(Vector2{ 0, -2 * half_height });
		}

		if (p1.x < -half_width && p2.y < -half_height) {
			draw_offset(Vector2{ 2 * half_width, 2 * half_height });
		}
		if (p1.x < -half_width && p2.y > half_height) {
			draw_offset(Vector2{ 2 * half_width, -2 * half_height });
		}
		if (p1.x > half_width && p2.y < -half_height) {
			draw_offset(Vector2{ -2 * half_width, 2 * half_height });
		}
		if (p1.x > half_width && p2.y > half_height) {
			draw_offset(Vector2{ -2 * half_width, -2 * half_height });
		}
	}
}

}
