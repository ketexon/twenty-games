#pragma once

#include "raylib.h"
#include <cassert>
#include <memory>
#include <vector>

struct Scene;

struct Node : public std::enable_shared_from_this<Node> {
	virtual ~Node();

	virtual void on_parented();
	virtual void on_deparented();

	virtual void init();
	virtual void update();
	virtual void draw();

	void remove_queued_children();

	void add_child(std::shared_ptr<Node> child);

	template<typename T, typename... Args>
		requires requires(Args&&... args) { T(std::forward<Args>(args)...); }
	std::shared_ptr<T> add_child(Args&&... args) {
		auto child = std::make_shared<T>(std::forward<Args>(args)...);
		add_child(child);
		return child;
	}

	template<typename T>
	void remove_child(T child) {
		for (auto it = children.begin(); it != children.end(); ++it) {
			if (it->get() == child) {
				erase_child(it);
				return;
			}
		}
		assert(false && "Child not found");
	}

	void deparent();
	void queue_deparent();

	std::weak_ptr<Scene> scene;
	std::weak_ptr<Node> parent;
	std::vector<std::shared_ptr<Node>> children;

	bool did_init = false;
	bool queued_for_removal = false;

	virtual void set_name(const std::string& new_name);
	virtual std::string get_name() const;

private:
	std::string name;

	std::vector<std::shared_ptr<Node>>::iterator erase_child(std::vector<std::shared_ptr<Node>>::iterator it);
};

struct Node2D : public Node {
	constexpr Node2D(float x = 0, float y = 0, Color color = {})
		: position { x, y }
		, color { color }
	{}

	virtual ~Node2D() = default;

	Vector2 position;
	Color color;
};

struct SpatialNode : public Node {
	SpatialNode();
	virtual ~SpatialNode() = default;

	Vector3 position;
	Quaternion rotation;
	Vector3 scale;

	Matrix get_local_transform() const;
	Matrix get_global_transform() const;

	Vector3 get_local_position() const;
	Vector3 get_global_position() const;

	Vector3 set_local_position(Vector3 pos);

	Vector3 get_forward_vector() const;
	Vector3 get_right_vector() const;
	Vector3 get_up_vector() const;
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
