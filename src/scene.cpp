#include <cassert>
#include <palette.hpp>
#include <node/node.hpp>
#include <node/ui_layer.hpp>
#include <node/timer.hpp>
#include <node/camera.hpp>
#include <scene.hpp>
#include <raymath.h>
#include <iostream>

#include <box2d/box2d.h>

class DebugNotification : public Timer {
	REGISTER_CLASS(DebugNotification, Timer)
public:
	DebugNotification(std::string text)
		: Timer(2.0f, true)
		, text { text }
	{}

	void notification(Notification what) override {
		Base::notification(what);
		if (what == Notification::Draw) {
			int screen_width = GetScreenWidth();
			int screen_height = GetScreenHeight();
			int text_height = 20;
			int text_width = MeasureText(text.c_str(), text_height);

			int pos_x = screen_width - text_width - 10;
			int pos_y = screen_height - text_height - 10;
			DrawText(
				text.c_str(),
				pos_x, pos_y,
				20,
				THEME_COLOR_TEXT
			);
			return;
		}

		if (what == Notification::Update) {
			if (triggered) {
				deparent();
			}
		}
	}

private:
	std::string text;
};

void Scene::init() {
	root = std::make_shared<Node>();
	root->scene = weak_from_this();

	debug_ui_layer = root->add_child<UILayer>();

	world.scene = weak_from_this();
}

void Scene::begin_camera() {
	if (in_camera) {
		return;
	}
	std::shared_ptr<CameraNode> camera_ptr = camera.lock();
	if (camera_ptr) {
		Camera2D camera_2d = camera_ptr->get_camera2d();
		BeginMode2D(camera_2d);
		in_camera = true;
	}
}

void Scene::end_camera() {
	if (!in_camera) {
		return;
	}
	std::shared_ptr<CameraNode> camera_ptr = camera.lock();
	if (camera_ptr) {
		EndMode2D();
		in_camera = false;
	}
}

SceneCommand Scene::update() {
	if (!did_init) {
		init();
		did_init = true;
	}

	if (b2World_IsValid(world.id)) {
		b2World_Step(
			world.id,
			GetFrameTime(),
			1
		);
	}

	root->broadcast(Notification::Update);

	begin_camera();

	root->broadcast(Notification::PreDraw, BroadcastMode::InitializedOnly);
	root->broadcast(Notification::Draw, BroadcastMode::InitializedOnly);

	if (debug_draw_physics) {
		world.debug_draw();
	}

	end_camera();

	root->remove_queued_children();

	if (IsKeyPressed(KEY_Q)) {
		return SceneCommandPop{};
	}
	if (IsKeyPressed(KEY_F5)) {
		debug_draw_physics = !debug_draw_physics;
		show_notification(
			std::string("Debug draw physics ")
			+ (debug_draw_physics ? "ON" : "OFF")
		);
	}

	return {};
}

void Scene::show_notification(std::string what) {
	if (auto debug_notification_ptr = debug_notification.lock()) {
		debug_notification_ptr->deparent();
	}
	std::shared_ptr<UILayer> canvas_ptr = debug_ui_layer.lock();
	if (!canvas_ptr) {
		return;
	}

	debug_notification = canvas_ptr->add_child<DebugNotification>(what);
}
