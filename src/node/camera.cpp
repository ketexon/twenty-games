#include <scene.hpp>
#include <node/camera.hpp>
#include <cassert>

void CameraNode::notification(Notification what) {
	if (what != Notification::Parented) {
		Base::notification(what);
		return;
	}

	assert(!scene.expired() && "CameraNode must be added to a scene");
	auto scene_ptr = scene.lock();
	scene_ptr->camera = std::static_pointer_cast<CameraNode>(shared_from_this());
}

Camera2D CameraNode::get_camera2d() const {
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	float aspect_ratio = static_cast<float>(screen_width) / static_cast<float>(screen_height);
	float half_width = half_height * aspect_ratio;

	return Camera2D{
		.offset = Vector2{ screen_width / 2.0f, screen_height / 2.0f },
		.target = Vector2{ position.x, position.y },
		.rotation = 0.0f,
		.zoom = screen_height / (half_height * 2.0f)
	};
}

Vector2 CameraNode::world_to_screen(Vector2 world_pos) const {
	Camera2D camera_2d = get_camera2d();
	return GetWorldToScreen2D(world_pos, camera_2d);
}

float CameraNode::get_aspect_ratio() const {
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	return static_cast<float>(screen_width) / static_cast<float>(screen_height);
}

float CameraNode::get_half_height() const {
	return half_height;
}

float CameraNode::get_half_width() const {
	return half_height * get_aspect_ratio();
}
