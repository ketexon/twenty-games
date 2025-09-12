#include "palette.hpp"
#include <node_scene.hpp>
#include <iostream>

class DebugNotification : public Timer {
	using Parent = Timer;
public:
	DebugNotification(std::string text)
		: Timer(2.0f, true)
		, text { text }
	{
	}

	void draw() override {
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
	}

	void update() override {
		Parent::update();

		if (triggered) {
			deparent();
		}
	}

private:
	std::string text;
};

NodeScene::NodeScene()
{
}

void NodeScene::init() {
	Parent::init();

	root = std::make_shared<Node>();
	root->scene = weak_from_this();

	debug_canvas = root->add_child<Canvas>();

	world.scene = weak_from_this();
}

void NodeScene::begin_camera() {
	std::shared_ptr<CameraNode> camera_ptr = camera.lock();
	if (camera_ptr) {
		Camera2D camera_2d = camera_ptr->get_camera2d();
		BeginMode2D(camera_2d);
	}
}

void NodeScene::end_camera() {
	std::shared_ptr<CameraNode> camera_ptr = camera.lock();
	if (camera_ptr) {
		EndMode2D();
	}
}

SceneCommand NodeScene::update() {
	Parent::update();

	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	b2World_Step(
		world.id,
		GetFrameTime(),
		1
	);
	root->update();

	std::shared_ptr<CameraNode> camera_ptr = camera.lock();

	begin_camera();

	root->draw();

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

void NodeScene::show_notification(std::string what) {
	if (auto debug_notification_ptr = debug_notification.lock()) {
		debug_notification_ptr->deparent();
	}
	std::shared_ptr<Canvas> canvas_ptr = debug_canvas.lock();
	if (!canvas_ptr) {
		return;
	}

	debug_notification = canvas_ptr->add_child<DebugNotification>(what);
}
