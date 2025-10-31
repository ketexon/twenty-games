#pragma once

#include <scene.hpp>
#include <menu.hpp>
#include <reflect.hpp>

namespace asteroids {

class Asteroids : public Scene {
	REGISTER_CLASS(asteroids::Asteroids, Scene)
public:
	void init() override;
};

}

extern GameEntry asteroids_game_entry;
