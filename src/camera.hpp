#pragma once

#include <node.hpp>

struct CameraNode : public SpatialNode {
	void on_parented() override;

	float half_height = 10.0f;

	Camera2D get_camera2d() const;

	Vector2 world_to_screen(Vector2 world_pos) const;

	float get_aspect_ratio() const;
	float get_half_height() const;
	float get_half_width() const;
};
