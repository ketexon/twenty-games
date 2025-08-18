#pragma once

#include "palette.hpp"
#include <scene.hpp>
#include <box2d/box2d.h>
#include <vector>
#include <memory>

struct PhysicsWorld {
	PhysicsWorld(Vector2 gravity = {0, -10.0f}, float pixels_per_meter = 100.0f);

	PhysicsWorld(const PhysicsWorld&) = delete;
	PhysicsWorld& operator=(const PhysicsWorld&) = delete;

	~PhysicsWorld();

	float pixels_per_meter = 100.0f;
	b2WorldId id;
};

struct PhysicsNode2D : public Node {
	PhysicsNode2D(const PhysicsWorld& world, float x, float y, b2BodyType type);
	~PhysicsNode2D() override;

	PhysicsNode2D(const PhysicsNode2D&) = delete;
	PhysicsNode2D& operator=(const PhysicsNode2D&) = delete;

	PhysicsNode2D(PhysicsNode2D&&);
	PhysicsNode2D& operator=(PhysicsNode2D&&);

	inline Vector2 get_size() const {
		return size;
	}

	inline float get_width() const {
		return size.x;
	}

	inline float get_height() const {
		return size.y;
	}

	Vector2 get_position() const;
	void set_position(Vector2 pos);

	Rectangle get_rect() const;

	Vector2 size;
	b2BodyId body_id;
};

struct PhysicsNodeRect2D : public PhysicsNode2D {
	PhysicsNodeRect2D(const PhysicsWorld& world, float x, float y, float width, float height, float mass, b2BodyType type, Color color);

	void draw() override;

	Color color;
};

struct PhysicsNodeCircle2D : public PhysicsNode2D {
	PhysicsNodeCircle2D(const PhysicsWorld& world, float x, float y, float radius, float mass, b2BodyType type, Color color);

	void draw() override;

	Color color;
};

struct BreakoutBlockNode : public PhysicsNodeRect2D {
	BreakoutBlockNode(
		const PhysicsWorld& world,
		float x, float y,
		float width, float height,
		Color color,
		int score = 100
	);

	int score;
};

class Breakout : public Scene {
public:
	Breakout();
	SceneCommand update() override;

private:
	static constexpr float paddle_width = 100.0f;
	static constexpr float paddle_height = 10.0f;
	static constexpr float paddle_margin = 10.0f;
	static constexpr float paddle_speed = 400.0f;

	static constexpr float ball_radius = 5.0f;
	static constexpr float ball_start_offset = 5.0f;
	static constexpr float ball_start_speed = 400.0f;
	static constexpr float ball_min_component_value = 100.0f;
	static constexpr float ball_max_component_value = 500.0f;

	static constexpr float impulse_magnitude_min = 10.0f;
	static constexpr float impulse_magnitude_max = 50.0f;

	static constexpr float block_margin_top = 50.0f;
	static constexpr float block_margin = 5.0f;
	static constexpr int blocks_per_row = 10;
	static constexpr float block_height = 10.0f;
	static constexpr float block_gap = 5.0f;
	static constexpr int num_rows = 2;
	static constexpr Color block_colors[] = {
		THEME_COLOR_RED,
		THEME_COLOR_PEACH,
		THEME_COLOR_GREEN,
		THEME_COLOR_TEAL,
		THEME_COLOR_BLUE,
	};
	static constexpr size_t n_block_colors = sizeof(block_colors) / sizeof(Color);
	static constexpr float blocks_move_in_time = 1.0f;

	static constexpr int base_block_score = 100;
	static constexpr int score_mult_per_row = 2;
	static constexpr int score_mult_per_round = 2;

	PhysicsWorld world;
	PhysicsNodeRect2D paddle_node;
	PhysicsNodeCircle2D ball_node;
	std::vector<std::unique_ptr<BreakoutBlockNode>> blocks;

	bool started_game = false;
	int score = 0;
	int round_num = 0;

	std::unique_ptr<Timer> blocks_move_in_timer = nullptr;

	void new_game();
	void new_blocks(bool instant = false);

	void update_paddle();
	void update_ball();
	void update_blocks();

	void update_physics();

	void on_collision(
		PhysicsNode2D& node_a, PhysicsNode2D& node_b,
		const b2ContactHitEvent& contact_hit_event
	);

	void break_block(BreakoutBlockNode* block);

	void draw();
};
