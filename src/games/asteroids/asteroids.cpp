#include <games/asteroids/player.hpp>
#include <games/asteroids/asteroids.hpp>
#include <games/asteroids/asteroid_spawner.hpp>
#include <node/camera.hpp>
#include <iostream>
#include <raymath.h>

static std::shared_ptr<Scene> create_asteroids(){
	return std::make_shared<asteroids::Asteroids>();
}

GameEntry asteroids_game_entry {
	.create_game = create_asteroids,
	.name = "Asteroids",
	.idx = 3,
};

namespace asteroids {

void Asteroids::init() {
	Base::init();

	world.set_gravity(Vector2Zeros);

	auto player = root->add_child<Player>();

	auto camera = root->add_child<CameraNode>();
	camera->half_height = 20.0f;

	root->add_child<AsteroidSpawner>();
}


}
