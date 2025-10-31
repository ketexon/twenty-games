#include <games/asteroids/asteroid.hpp>

#include <iostream>
#include <vector>

namespace asteroids {

std::vector<
	std::tuple<
		std::vector<Vector2>, // vertices
		std::vector<int>, // indices for rendering
		std::vector<std::vector<int>> // collision polygons
	>
> asteroid_shapes = {
	{
		{
			{ -1.57f, -2.42f },
			{ -1.56f, -2.23f },
			{ -1.47f, -1.88f },
			{ -1.46f, -1.39f },
			{ -1.27f, -0.72f },
			{ -1.00f, -0.13f },
			{ -0.49f, 0.53f },
			{ 0.18f, 0.95f },
			{ 0.71f, 1.24f },
			{ 1.38f, 1.44f },
			{ 1.88f, 1.46f },
			{ 2.23f, 1.56f },
			{ 2.43f, 1.58f },
		},
		{
			0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0,
		},
		// needs to be convex
		{
			{
				0, 1, 2, 12,
			},
			{
				2, 3, 4, 2
			},
			{

			}
		}
	},
};



// class AsteroidBody : public RigidBody2D {
// 	REGISTER_CLASS(AsteroidBody, RigidBody2D);
// public:
// 	AsteroidBody(
// 		const PhysicsWorld& world,
// 		float x, float y,
// 		float size
// 	)
// 		: RigidBody2D{
// 			world,
// 			RigidBody2DSettings{
// 				.type = b2_dynamicBody,
// 				.position = { x, y }
// 			}
// 		}
// 		, size { size }
// 	{

// 	)

// 	void notification(Notification what) override {
// 		Base::notification(what);
// 		if (what == Notification::Init) {

// 		}
// 	}
// };

Asteroid::Asteroid(int size_level)
	: Warper()
	, size_level(size_level)
{
	set_name("Asteroid");
}

void Asteroid::notification(Notification what) {
	Base::notification(what);
	switch(what) {
	case Notification::Init:
		init();
		break;
	}
}

void Asteroid::init() {
}

void Asteroid::register_fields(ClassDB& class_db) {
	// class_db.register_field<Self, Vector2>(
	// 	"start_position",
	// 	&Self::start_position,
	// 	Vector2 { 0, 0 }
	// );
	std::cout << "REGISTERING FIELDS" << std::endl;
}

}