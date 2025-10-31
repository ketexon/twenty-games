#pragma once

#include <node/spatial_node.hpp>

class Renderer : public SpatialNode {
	REGISTER_CLASS(Renderer, SpatialNode)
public:
	void set_self_tint(Color color);
	Color get_self_tint() const;

	void set_tint(Color color);
	Color get_tint() const;

	Color get_computed_tint() const;
	Color get_computed_self_tint() const;

private:
	Color self_tint = WHITE;
	Color tint = WHITE;
};