#include <cassert>
#include <node.hpp>
#include <scene.hpp>
#include <raymath.h>
#include <iostream>

void Scene::init() {}

SceneCommand Scene::update() {
	if (!did_init) {
		init();
		did_init = true;
	}
	return {};
}

void NodeRect2D::draw() {
	Rectangle rect = get_rect();
	DrawRectanglePro(
		rect,
		Vector2{},
		0.0f,
		color
	);
}

SpatialNode::SpatialNode()
	: position { 0, 0, 0 }
	, rotation { QuaternionIdentity() }
	, scale { 1, 1, 1 }
{}

Matrix SpatialNode::get_local_transform() const {
	auto translation_mat = MatrixTranslate(position.x, position.y, position.z);
	auto rotation_mat = QuaternionToMatrix(rotation);
	auto scale_mat = MatrixScale(scale.x, scale.y, scale.z);

	return scale_mat * rotation_mat * translation_mat;
}

Matrix SpatialNode::get_global_transform() const {
	Matrix global_transform = get_local_transform();
	std::weak_ptr<Node> parent = this->parent;
	while(!parent.expired()) {
		std::shared_ptr<SpatialNode> parent_spatial = (
			std::dynamic_pointer_cast<SpatialNode>(parent.lock())
		);
		if (parent_spatial) {
			global_transform = parent_spatial->get_local_transform() * global_transform;
		}
		parent = parent.lock()->parent;
	}
	return global_transform;
}

Vector3 SpatialNode::get_global_position() const {
	Matrix global_transform = get_global_transform();
	return Vector3Transform(Vector3Zero(), global_transform);
}

Vector3 SpatialNode::get_local_position() const {
	return position;
}

Vector3 SpatialNode::set_local_position(Vector3 pos) {
	position = pos;
	return position;
}

Vector3 SpatialNode::get_forward_vector() const {
	return Vector3Transform(Vector3 { 0, 0, 1.0f }, QuaternionToMatrix(rotation));
}

Vector3 SpatialNode::get_right_vector() const {
	return Vector3Transform(Vector3 { 1.0f, 0, 0 }, QuaternionToMatrix(rotation));
}

Vector3 SpatialNode::get_up_vector() const {
	return Vector3Transform(Vector3 { 0, -1.0f, 0 }, QuaternionToMatrix(rotation));
}

Timer::Timer(float duration, bool start_immediately)
	: duration(duration)
{
	if (start_immediately) {
		start();
	}
}

Timer::Timer()
	: Timer(0.0f, false)
{}

void Timer::update() {
	if(triggered && !just_triggered) {
		return;
	}
	float cur_time = GetTime();

	if (cur_time - start_time >= duration) {
		if (!triggered) {
			triggered = true;
			just_triggered = true;
		} else {
			just_triggered = false;
		}
	}
}

void Timer::start() {
	start_time = GetTime();
	started = true;
}
