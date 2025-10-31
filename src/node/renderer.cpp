#include <node/renderer.hpp>
#include <operators.hpp>

void Renderer::set_self_tint(Color color) {
	self_tint = color;
}

Color Renderer::get_self_tint() const {
	return self_tint;
}

void Renderer::set_tint(Color color) {
	tint = color;
}

Color Renderer::get_tint() const {
	return tint;
}

Color Renderer::get_computed_tint() const {
	if (auto parent_ptr = parent.lock()) {
		if (auto parent_renderer = std::dynamic_pointer_cast<Renderer>(parent_ptr)) {
			return tint * parent_renderer->get_computed_tint();
		}
	}
	return tint;
}

Color Renderer::get_computed_self_tint() const {
	return self_tint * get_computed_tint();
}