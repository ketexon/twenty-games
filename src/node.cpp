#include <node.hpp>
#include <iostream>

Node::~Node() {
	if (!parent.expired()) {
		deparent();
	}
}

void Node::init() {}
void Node::on_parented() {}
void Node::on_deparented() {}

void Node::update() {
	if (!did_init) {
		init();
		did_init = true;
	}
	std::vector<std::shared_ptr<Node>> children_copy = children;
	for (auto& child : children_copy) {
		child->update();
	}
}

void Node::draw() {
	std::vector<std::shared_ptr<Node>> children_copy = children;
	for (auto& child : children_copy) {
		child->draw();
	}
}

void Node::add_child(std::shared_ptr<Node> child) {
	assert(child->parent.expired() && "Child already has a parent");
	assert(!weak_from_this().expired() && "Cannot add child to a node that is not managed by shared_ptr");
	child->scene = scene;
	children.push_back(child);
	child->parent = shared_from_this();

	child->on_parented();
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
	std::cout << "ERASING CHILD: " << (*it)->get_name() << std::endl;

	(*it)->parent.reset();
	(*it)->scene.reset();
	it = children.erase(it);
	(*it)->on_deparented();
	return it;
}

std::string Node::get_name() const {
	return name;
}

void Node::set_name(const std::string& new_name) {
	name = new_name;
}
