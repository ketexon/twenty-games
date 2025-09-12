#pragma once

#include "canvas.hpp"
#include "physics.hpp"
#include <scene.hpp>
#include <memory>
#include <camera.hpp>
#include <node.hpp>

class DebugNotification;

class NodeScene : public Scene {
	using Parent = Scene;
public:
	NodeScene();

	void init() override;
	SceneCommand update() override;

	void begin_camera();
	void end_camera();

	PhysicsWorld world;
	std::weak_ptr<CameraNode> camera;
	std::shared_ptr<Node> root;

	bool debug_draw_physics = false;

private:
	void show_notification(std::string what);

	std::weak_ptr<Canvas> debug_canvas;
	std::weak_ptr<DebugNotification> debug_notification;
};
