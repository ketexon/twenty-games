#include <games/asteroids/asteroid_spawner.hpp>
#include <games/asteroids/asteroid.hpp>

#include <random>

namespace asteroids {

void AsteroidSpawner::notification(Notification what) {
	Base::notification(what);
	switch(what) {
	case Notification::Init:
		init();
		break;
	}
}

void AsteroidSpawner::init() {
	static std::mt19937 rng(std::random_device{}());

	auto scene_ptr = scene.lock();
	auto camera = scene_ptr->camera.lock();
	float half_width = camera->get_half_width();
	float half_height = camera->get_half_height();

	std::uniform_real_distribution<float> width_distribution(-half_width, half_width);
	std::uniform_real_distribution<float> height_distribution(-half_height, half_height);

	for (int i = 0; i < num_to_spawn; ++i) {
		auto asteroid = scene_ptr->root->add_child<Asteroid>();
		asteroid->start_position = Vector2 {
			width_distribution(rng),
			height_distribution(rng)
		};
	}
}

}
