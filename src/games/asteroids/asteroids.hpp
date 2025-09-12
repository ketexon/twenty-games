#pragma once

#include <node_scene.hpp>
#include <menu.hpp>

namespace asteroids {

class Asteroids : public NodeScene {
	using Parent = NodeScene;
public:
	void init() override;
};

}

extern GameEntry asteroids_game_entry;
