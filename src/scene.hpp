#pragma once

#include <memory>
#include <variant>
#include <physics.hpp>
#include <node/camera.hpp>

class Scene;
class UILayer;

struct SceneCommandPush {
	std::shared_ptr<Scene> scene;
};

struct SceneCommandPop {};

struct SceneCommandReplace {
	std::shared_ptr<Scene> scene;
};

using SceneCommand = std::variant<
	std::monostate,
	SceneCommandPush,
	SceneCommandPop,
	SceneCommandReplace
>;

class DebugNotification;

class Scene : public std::enable_shared_from_this<Scene> {
	REGISTER_CLASS(Scene)
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual void init();
	virtual SceneCommand update();

	bool did_init = false;

	void begin_camera();
	void end_camera();
	bool in_camera = false;

	PhysicsWorld world;
	std::weak_ptr<CameraNode> camera;
	std::shared_ptr<Node> root;

	bool debug_draw_physics = false;

private:
	void show_notification(std::string what);

	std::weak_ptr<UILayer> debug_ui_layer;
	std::weak_ptr<DebugNotification> debug_notification;
};
