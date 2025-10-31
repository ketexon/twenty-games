#pragma once

#include <node/node.hpp>

class UILayer : public Node {
	REGISTER_CLASS(UILayer, Node)
public:
	void notification(Notification what) override;

private:
	bool should_restore_camera = false;
};
