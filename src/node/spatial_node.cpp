#include <node/spatial_node.hpp>
#include <raymath.h>

SpatialNode::SpatialNode()
	: position { 0, 0, 0 }
	, rotation { QuaternionIdentity() }
	, scale { 1, 1, 1 }
{}

Matrix SpatialNode::get_local_transform() const {
	auto translation_mat = MatrixTranslate(position.x, position.y, position.z);
	auto rotation_mat = QuaternionToMatrix(rotation);
	auto scale_mat = MatrixScale(scale.x, scale.y, scale.z);

	return  rotation_mat * scale_mat * translation_mat;
}

Matrix SpatialNode::get_global_transform() const {
	Matrix global_transform = get_local_transform();
	std::weak_ptr<Node> parent = this->parent;
	while(!parent.expired()) {
		std::shared_ptr<SpatialNode> parent_spatial = (
			std::dynamic_pointer_cast<SpatialNode>(parent.lock())
		);
		if (parent_spatial) {
			global_transform = global_transform * parent_spatial->get_local_transform();
		}
		parent = parent.lock()->parent;
	}
	return global_transform;
}

Vector3 SpatialNode::get_global_position() const {
	Matrix global_transform = get_global_transform();
	return Vector3Transform(Vector3Zero(), global_transform);
}

Vector3 SpatialNode::get_local_position() const {
	return position;
}

Vector3 SpatialNode::set_local_position(Vector3 pos) {
	position = pos;
	return position;
}

Vector3 SpatialNode::get_forward_vector() const {
	return Vector3Transform(Vector3 { 0, 0, 1.0f }, QuaternionToMatrix(rotation));
}

Vector3 SpatialNode::get_right_vector() const {
	return Vector3Transform(Vector3 { 1.0f, 0, 0 }, QuaternionToMatrix(rotation));
}

Vector3 SpatialNode::get_up_vector() const {
	return Vector3Transform(Vector3 { 0, -1.0f, 0 }, QuaternionToMatrix(rotation));
}
