#include <games/asteroids/warper.hpp>
#include <node/camera.hpp>
#include <scene.hpp>

namespace asteroids {

void Warper::warp() {
	auto id = get_main_body().lock()->id;
	auto scene_ptr = scene.lock();
	std::shared_ptr<CameraNode> camera = scene_ptr->camera.lock();
	assert(camera && "Scene must have a CameraNode");

	float half_height = camera->get_half_height();
	float half_width = camera->get_half_width();

	b2Vec2 b2_position = b2Body_GetPosition(id);
	b2Vec2 new_b2_position = b2_position;
	if (b2_position.x < -half_width) {
		new_b2_position.x += 2 * half_width;
	} else if (b2_position.x > half_width) {
		new_b2_position.x -= 2 * half_width;
	}

	if (b2_position.y < -half_height) {
		new_b2_position.y += 2 * half_height;
	} else if (b2_position.y > half_height) {
		new_b2_position.y -= 2 * half_height;
	}

	if (new_b2_position.x != b2_position.x || new_b2_position.y != b2_position.y) {
		b2Body_SetTransform(id, new_b2_position, b2Body_GetRotation(id));
	}

	sync_clones();
}

void Warper::sync_clones() {
	auto scene_ptr = scene.lock();
	auto camera = scene_ptr->camera.lock();
	assert(camera && "Scene must have a CameraNode");

	float half_height = camera->get_half_height();
	float half_width = camera->get_half_width();

	size_t i = 0;
	for (int x = -1; x <= 1; ++x) {
		for (int y = -1; y <= 1; ++y) {
			if (x == 0 && y == 0) {
				++i;
				continue;
			}
			auto body = bodies[i].lock();
			assert(body && "Player body must exist");
			b2Vec2 offset_direction = b2Vec2 {
				static_cast<float>(x),
				static_cast<float>(y)
			};
			b2Vec2 offset = b2Mul(
				b2Vec2 { half_width * 2.0f, half_height * 2.0f },
				offset_direction
			);
			sync_clone(body, offset);

			++i;
		}
	}
}

void Warper::sync_clone(std::shared_ptr<RigidBody2D> body, b2Vec2 offset) {
	auto id = body->id;

	std::shared_ptr<RigidBody2D> main_body = get_main_body().lock();
	assert(main_body && "Main body must exist");

	b2Vec2 main_position = b2Body_GetPosition(main_body->id);
	b2Rot main_rotation = b2Body_GetRotation(main_body->id);

	main_position = b2Add(main_position, offset);

	b2Body_SetTransform(id, main_position, main_rotation);
}

}