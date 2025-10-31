#include <node/node.hpp>
#include <iostream>

Node::~Node() {
	if (!parent.expired()) {
		deparent();
	}
}

void Node::broadcast(Notification what, BroadcastMode mode) {
	if (!did_init && mode == BroadcastMode::InitializedOnly) {
		return;
	}

	std::vector<std::shared_ptr<Node>> children_copy { children };
	for (auto& child : children_copy) {
		child->broadcast(what, mode);
	}

	notification(what);
}

void Node::notification(Notification what) {
	if (what == Notification::Update) {
		if (!did_init) {
			notification(Notification::Init);
			did_init = true;
		}
	}
}

void Node::add_child(std::shared_ptr<Node> child) {
	assert(child->parent.expired() && "Child already has a parent");
	assert(!weak_from_this().expired() && "Cannot add child to a node that is not managed by shared_ptr");
	child->scene = scene;
	children.push_back(child);
	child->parent = std::static_pointer_cast<Node>(shared_from_this());

	child->notification(Notification::Parented);
}

void Node::deparent() {
	if (auto parent_ptr = parent.lock()) {
		parent_ptr->remove_child(this);
	}
}

void Node::queue_deparent() {
	queued_for_removal = true;
}

// NOTE: this will "redundantly" remove children of children, then remove children
// this is desired behavior in some cases (eg. "deactivating" a node by removing
// it from the tree)
void Node::remove_queued_children() {
	for (auto& child : children) {
		child->remove_queued_children();
	}

	for (auto it = children.begin(); it != children.end();) {
		if ((*it)->queued_for_removal) {
			it = erase_child(it);
		} else {
			++it;
		}
	}
}

std::vector<std::shared_ptr<Node>>::iterator
Node::erase_child(std::vector<std::shared_ptr<Node>>::iterator it) {
	std::shared_ptr<Node> child = *it;

	child->parent.reset();
	child->scene.reset();
	child->queued_for_removal = false;
	child->notification(Notification::Deparented);
	return children.erase(it);
}

std::string Node::get_name() const {
	return name;
}

void Node::set_name(const std::string& new_name) {
	name = new_name;
}

Node2D::Node2D(float x, float y, Color color)
	: position { x, y }
	, color { color }
{}

NodeRect2D::NodeRect2D(float x, float y, float w, float h, Color color)
	: Node2D { x, y, color }
	, size { w, h }
{}

NodeRect2D::NodeRect2D(Rectangle r, Color color)
	: NodeRect2D { r.x, r.y, r.width, r.height, color }
{}

void NodeRect2D::draw() {
	Rectangle rect = get_rect();
	DrawRectanglePro(
		rect,
		Vector2{},
		0.0f,
		color
	);
}

void VirtualNodeMixin::notification(Notification what) {
	switch (what) {
	case Notification::Init:
		init();
		break;
	case Notification::Update:
		update();
		break;
	case Notification::Draw:
		draw();
		break;
	case Notification::Parented:
		on_parented();
		break;
	case Notification::Deparented:
		on_deparented();
		break;
	default:
		break;
	}
}

void VirtualNodeMixin::init() {}
void VirtualNodeMixin::on_parented() {}
void VirtualNodeMixin::on_deparented() {}

void VirtualNodeMixin::update() {}
void VirtualNodeMixin::draw() {}
