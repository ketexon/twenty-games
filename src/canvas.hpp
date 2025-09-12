#pragma once

#include <node.hpp>

class Canvas : public Node {
	using Parent = Node;
public:
	void draw() override;
};
