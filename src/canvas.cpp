#include "node_scene.hpp"
#include <canvas.hpp>

void Canvas::draw() {
	std::shared_ptr<NodeScene> node_scene = std::dynamic_pointer_cast<NodeScene>(scene.lock());
	if (!node_scene) {
		Parent::draw();
		return;
	}

	node_scene->end_camera();

	Parent::draw();

	node_scene->begin_camera();
}
