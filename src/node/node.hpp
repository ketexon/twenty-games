#pragma once

#include "raylib.h"
#include <cassert>
#include <memory>
#include <vector>
#include <string>
#include <cstdint>
#include <reflect.hpp>
#include <object.hpp>

class Scene;

enum class Notification : uint32_t {
	Construct = 1,
	Init,
	Update,
	PreDraw,
	Draw,
	Parented,
	Deparented,
};

enum class BroadcastMode {
	Default,
	InitializedOnly,
};

class Node : public Object {
	REGISTER_CLASS(Node, Object)
public:
	virtual ~Node();

	virtual void notification(Notification what);
	void broadcast(Notification what, BroadcastMode mode = BroadcastMode::Default);

	void remove_queued_children();

	void add_child(std::shared_ptr<Node> child);

	template<typename T, typename... Args>
		requires
			requires(Args&&... args) { T(std::forward<Args>(args)...); }
			&& std::derived_from<T, Node>
	static std::shared_ptr<T> create(Args&&... args) {
		auto node = std::make_shared<T>(std::forward<Args>(args)...);
		node->notification(Notification::Construct);
		return node;
	}

	template<typename T, typename... Args>
		requires requires(Args&&... args) { T(std::forward<Args>(args)...); }
	std::shared_ptr<T> add_child(Args&&... args) {
		auto child = Node::create<T>(std::forward<Args>(args)...);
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

class VirtualNodeMixin {
public:
	virtual ~VirtualNodeMixin() = default;

	void notification(Notification what);

	virtual void on_parented();
	virtual void on_deparented();

	virtual void init();
	virtual void update();
	virtual void draw();
};

#define VIRTUAL_NODE_NOTIFICATION_HANDLER \
	inline void notification(Notification what) override { \
		Base::notification(what); \
		VirtualNodeMixin::notification(what); \
	}

class VirtualNode : public Node, public VirtualNodeMixin {
	REGISTER_CLASS(VirtualNode, Node)
public:
	VIRTUAL_NODE_NOTIFICATION_HANDLER
};

struct Node2D : public VirtualNode {
	REGISTER_CLASS(Node2D, VirtualNode)
public:
	Node2D(float x = 0, float y = 0, Color color = {});

	virtual ~Node2D() = default;

	Vector2 position;
	Color color;
};

class NodeRect2D : public Node2D {
	REGISTER_CLASS(NodeRect2D, Node2D)
public:
	NodeRect2D(float x, float y, float w, float h, Color color = {});

	NodeRect2D(Rectangle r, Color color = {});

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