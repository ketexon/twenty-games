#pragma once

#include <memory>
#include <variant>

struct Scene;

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

class Scene : public std::enable_shared_from_this<Scene> {
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual void init();
	virtual SceneCommand update();

	bool did_init = false;
};
