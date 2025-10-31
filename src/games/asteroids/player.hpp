#pragma once

#include <scene.hpp>
#include <node/rigidbody.hpp>
#include <vector>
#include <games/asteroids/warper.hpp>

namespace asteroids {

class Player : public Warper, protected VirtualNodeMixin {
	REGISTER_CLASS(asteroids::Player, Node);
public:
	Player();

	constexpr static float input_acceleration = 100.0f;
	constexpr static float input_torque = 10.0f;

	constexpr static float max_speed = 20.0f;
	constexpr static float max_angular_speed = 3.0f;

	VIRTUAL_NODE_NOTIFICATION_HANDLER

	void init() override;
	void update() override;

private:
	void update_main_body();

	void shoot();

	float forward_offset;
};

};
