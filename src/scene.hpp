#pragma once

#include "raylib.h"
#include <box2d/box2d.h>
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

class Scene {
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual SceneCommand update() = 0;
};

struct Node {
	virtual ~Node() = default;

	virtual void update() {};
	virtual void draw() {};
};

struct Node2D : public Node {
	constexpr Node2D(float x, float y, Color color = {})
		: position { x, y }
		, color { color }
	{}

	virtual ~Node2D() = default;

	Vector2 position;
	Color color;
};

struct NodeRect2D : public Node2D {
	constexpr NodeRect2D(float x, float y, float w, float h, Color color = {})
		: Node2D { x, y, color }
		, size { w, h }
	{}

	constexpr NodeRect2D(Rectangle r, Color color = {})
		: NodeRect2D { r.x, r.y, r.width, r.height, color }
	{}

	Vector2 size;

	constexpr float get_width() const {
		return size.x;
	}

	constexpr float get_height() const {
		return size.y;
	}

	constexpr Rectangle get_rect() const {
		return Rectangle {
			position.x,
			position.y,
			size.x,
			size.y,
		};
	}

	constexpr void set_rect(Rectangle r) {
		position = Vector2 { r.x, r.y };
		size = Vector2 { r.width, r.height };
	}

	void draw() override;
};

struct Timer : Node {
	Timer();
	Timer(float duration, bool start_immediately = true);

	void update() override;

	void start();

	constexpr void reset()
	{
		started = false;
		triggered = false;
		just_triggered = false;
	}

	bool started = false;
	bool triggered = false;
	bool just_triggered = false;
	float start_time;
	float duration;
};
