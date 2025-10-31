#pragma once

#include <games/asteroids/warper.hpp>
#include <vector>

namespace asteroids {

class Asteroid : public Warper {
	REGISTER_CLASS(asteroids::Asteroid, asteroids::Warper);
public:
	Asteroid(int size_level = 3);

	void notification(Notification what) override;

	Vector2 start_position;
private:
	int size_level;

	void init();

public:
	static void register_fields(ClassDB& class_db);
};

}