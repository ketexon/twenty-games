#pragma once

#include <node/node.hpp>
#include <raylib.h>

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
