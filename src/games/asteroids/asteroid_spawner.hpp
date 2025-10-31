#pragma once

#include <scene.hpp>
#include <node/timer.hpp>

namespace asteroids {

class AsteroidSpawner : public Node {
	REGISTER_CLASS(asteroids::AsteroidSpawner, Node);
public:
	static constexpr int num_to_spawn = 4;

	void notification(Notification what) override;
private:
	void init();
};

}