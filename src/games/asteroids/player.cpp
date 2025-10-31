#include <scene.hpp>
#include <palette.hpp>
#include <cassert>
#include <games/asteroids/player.hpp>
#include <games/asteroids/bullet.hpp>
#include <raymath.h>
#include <iostream>

namespace asteroids {

class PlayerSprite;

class PlayerBody : public RigidBody2D {
	REGISTER_CLASS(asteroids::PlayerBody, RigidBody2D);
public:
	constexpr static float linear_damping = 1.0f;
	constexpr static float angular_damping = 2.0f;

	void set_rocket_on(bool on);

	PlayerBody(const PhysicsWorld& world, float x, float y)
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

	void notification(Notification what) override;

	static void add_shape_to_body(b2BodyId body_id) {
		std::vector<Vector2> shape_points = get_vertices();
		std::vector<size_t> shape_indices = get_indices();

		// since it might not be convex, add each triangle individually
		for (size_t i = 0; i < shape_indices.size(); i += 3) {
			Vector2 p1 = shape_points[shape_indices[i]];
			Vector2 p2 = shape_points[shape_indices[i + 1]];
			Vector2 p3 = shape_points[shape_indices[i + 2]];
			std::vector<b2Vec2> b2_shape_points = {
				{ p1.x, p1.y },
				{ p2.x, p2.y },
				{ p3.x, p3.y },
			};
			b2Hull hull = b2ComputeHull(
				b2_shape_points.data(),
				3
			);

			b2Polygon shape = b2MakePolygon(&hull, 0);

			b2ShapeDef shape_def = b2DefaultShapeDef();
			shape_def.isSensor = true;
			shape_def.density = 2.0f;
			b2CreatePolygonShape(body_id, &shape_def, &shape);
		}
	}

	static std::vector<Vector2> get_vertices();
	static std::vector<size_t> get_indices();

private:
	std::weak_ptr<PlayerSprite> sprite;
};

class PlayerSprite : public SpatialNode {
	REGISTER_CLASS(asteroids::PlayerSprite, SpatialNode);
public:
	constexpr static float rocket_draw_interval = 0.1f;

	PlayerSprite() = default;

	bool rocket_on = false;

	static std::vector<Vector2> get_rocket_vertices() {
		return {
			Vector2 { -16.0f, 24.0f } / 56.0f,
			Vector2 { 0.0f, 56.0f } / 56.0f,
			Vector2 { 16.0f, 24.0f } / 56.0f,
		};
	}

	void notification(Notification what) override {
		Base::notification(what);
		if (what == Notification::Draw) {
			draw();
		}
	}

	void draw() {
		draw_body();
		draw_rocket();
	}

	void draw_body() {
		Matrix transform = get_global_transform();

		std::vector<Vector2> shape = PlayerBody::get_vertices();
		for (Vector2& point : shape) {
			Vector3 point_3d = Vector3 { point.x, point.y, 0 };
			Vector3 transformed_point = point_3d * transform;
			point = Vector2 { transformed_point.x, transformed_point.y };
		}
		shape.push_back(shape[0]);

		DrawLineStrip(
			shape.data(),
			static_cast<int>(shape.size()),
			THEME_COLOR_TEXT
		);
	}

	void draw_rocket() {
		if (!rocket_on) {
			return;
		}

		double time = GetTime();
		if (fmod(time, rocket_draw_interval * 2) > rocket_draw_interval) {
			return;
		}

		Matrix transform = get_global_transform();

		std::vector<Vector2> shape = get_rocket_vertices();
		for (Vector2& point : shape) {
			Vector3 point_3d = Vector3 { point.x, point.y, 0 };
			Vector3 transformed_point = point_3d * transform;
			point = Vector2 { transformed_point.x, transformed_point.y };
		}
		shape.push_back(shape[0]);

		DrawLineStrip(
			shape.data(),
			static_cast<int>(shape.size()),
			THEME_COLOR_TEXT
		);
	}
};

void PlayerBody::set_rocket_on(bool on) {
	sprite.lock()->rocket_on = on;
}

void PlayerBody::notification(Notification what) {
	Base::notification(what);
	if (what == Notification::Construct) {
		sprite = add_child<PlayerSprite>();
	}
}

Player::Player() {
	// calculate the highest point in the shape as the forward offset
	std::vector<Vector2> shape = PlayerBody::get_vertices();
	for (const Vector2& point : shape) {
		forward_offset = std::max(forward_offset, -point.y);
	}
}

void Player::init(){
	auto scene_ptr = scene.lock();
	auto& world = scene_ptr->world;

	for (size_t i = 0; i < 9; ++ i) {
		auto child = add_child<PlayerBody>(world, 0.0f, 0.0f);
		child->set_name("PlayerBody " + std::to_string(i));
		bodies.push_back(child);
	}
}

void Player::update() {
	update_main_body();
	warp();

	for (auto& body_weak : bodies) {
		auto rb = body_weak.lock();
		auto player_body = std::static_pointer_cast<PlayerBody>(rb);
		player_body->set_rocket_on(IsKeyDown(KEY_UP));
	}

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
}

std::vector<Vector2> PlayerBody::get_vertices() {
	// taken from original game
	// https://arcadeblogger.com/2018/10/24/atari-asteroids-creating-a-vector-arcade-classic/
	return {
		Vector2 { 0, -56.0f } / 56.0f,
		Vector2 { -32.0f, 40.0f } / 56.0f,
		Vector2 { -16.0f, 24.0f } / 56.0f,
		Vector2 { 16.0f, 24.0f } / 56.0f,
		Vector2 { 32.0f, 40.0f } / 56.0f,
	};
}

std::vector<size_t> PlayerBody::get_indices() {
	return {
		0, 1, 2,
		0, 2, 3,
		0, 3, 4
	};
}

void Player::shoot() {
	auto main_body = get_main_body().lock();
	assert(main_body && "Player body must exist");

	auto scene_ptr = scene.lock();

	// up is forward since we are in 2D
	Vector3 forward = main_body->get_up_vector();
	Vector2 forward_2d = Vector2 { forward.x, forward.y };

	Vector3 position = main_body->get_global_position();
	Vector2 position_2d = Vector2 { position.x, position.y };
	position_2d += forward_2d * forward_offset;

	auto bullet = scene_ptr->root->add_child<Bullet>(
		position_2d,
		forward_2d
	);
}

}
