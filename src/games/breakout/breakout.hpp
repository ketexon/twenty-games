#pragma once

#include <asset/asset.hpp>
#include <asset/sound_asset.hpp>
#include <asset/texture_asset.hpp>
#include <menu.hpp>
#include <palette.hpp>
#include <scene.hpp>
#include <node/node.hpp>
#include <node/timer.hpp>
#include <physics.hpp>
#include <box2d/box2d.h>
#include <vector>
#include <memory>

enum class BreakoutPowerupType {
	None,
	ExtraBall,
	ExpandPaddle,
	ExtraLife
};

enum class BreakoutCategory : uint64_t {
	Default = 1 << 0,
	Ball = 1 << 1,
};

struct BreakoutPowerup {
	BreakoutPowerup() = default;
	BreakoutPowerup(
		BreakoutPowerupType type,
		std::shared_ptr<TextureSliceAsset> texture_slice,
		std::shared_ptr<SoundAsset> sound_asset = {}
	);

	BreakoutPowerupType type = BreakoutPowerupType::None;
	std::shared_ptr<TextureSliceAsset> texture_slice;
	std::shared_ptr<SoundAsset> sound_asset;
};

struct BreakoutBlockNode : public PhysicsNodeRect2D, protected VirtualNodeMixin {
	REGISTER_CLASS(BreakoutBlockNode, PhysicsNodeRect2D)
public:
	BreakoutBlockNode(
		const PhysicsWorld& world,
		float x, float y,
		float width, float height,
		float rounding,
		Color color,
		int score = 100,
		BreakoutPowerup powerup = {}
	);

	int score;
	BreakoutPowerup powerup;

	VIRTUAL_NODE_NOTIFICATION_HANDLER

	void draw() override;
};

struct BreakoutPowerupNode : public PhysicsNodeCircle2D {
	REGISTER_CLASS(BreakoutPowerupNode, PhysicsNodeCircle2D)
public:
	BreakoutPowerupNode(
		const PhysicsWorld& world,
		float x, float y,
		float radius,
		Color color,
		BreakoutPowerup powerup
	);

	BreakoutPowerup powerup;

	void notification(Notification what) override;
};

struct BreakoutBallNode : public PhysicsNodeCircle2D {
	using PhysicsNodeCircle2D::PhysicsNodeCircle2D;
};

class Breakout : public Scene {
public:
	Breakout();
	~Breakout() override;

	inline void init() override {};
	SceneCommand update() override;

private:
	enum class BlockSpawnMode {
		Instant,
		MoveIn,
	};

	// TOP UI
	static constexpr int top_ui_margin = 5;
	static constexpr int score_text_size = 20;

	static constexpr int max_lives = 3;
	static constexpr float lives_outer_radius = 10.0f;
	static constexpr float lives_inner_radius = 8.0f;
	static constexpr float lives_gap = 5.0f;
	static constexpr Color lives_colors[max_lives] = {
		THEME_COLOR_RED,
		THEME_COLOR_PEACH,
		THEME_COLOR_GREEN,
	};

	// PADDLE
	static constexpr float paddle_default_width = 100.0f;
	static constexpr float paddle_expanded_width = 150.0f;
	static constexpr float paddle_expanded_duration = 10.0f;
	static constexpr float paddle_height = 10.0f;
	static constexpr float paddle_margin = 10.0f;
	static constexpr float paddle_speed = 400.0f;
	static constexpr float paddle_rounding = 4.0f;

	static constexpr float ball_radius = 5.0f;
	static constexpr float ball_mass = 1.0f;
	static constexpr float ball_start_offset = 5.0f;
	static constexpr float ball_start_speed = 400.0f;
	static constexpr float ball_min_component_value = 100.0f;
	static constexpr float ball_max_component_value = 1000.0f;
	static constexpr Color ball_colors[] = {
		THEME_COLOR_RED,
		THEME_COLOR_PEACH,
		THEME_COLOR_GREEN,
		THEME_COLOR_TEAL,
		THEME_COLOR_BLUE,
	};
	static constexpr size_t n_ball_colors = sizeof(ball_colors) / sizeof(ball_colors[0]);

	static constexpr float impulse_magnitude_min = 10.0f;
	static constexpr float impulse_magnitude_max = 50.0f;

	static constexpr float block_margin_top = 50.0f;
	static constexpr float block_margin = 5.0f;
	static constexpr int blocks_per_row = 10;
	static constexpr float block_height = 10.0f;
	static constexpr float block_rounding = 4.0f;
	static constexpr float block_gap = 5.0f;
	static constexpr int num_rows = 5;
	static constexpr Color block_colors[] = {
		THEME_COLOR_RED,
		THEME_COLOR_PEACH,
		THEME_COLOR_GREEN,
		THEME_COLOR_TEAL,
		THEME_COLOR_BLUE,
	};
	static constexpr size_t n_block_colors = sizeof(block_colors) / sizeof(block_colors[0]);
	static constexpr float blocks_move_in_time = 1.0f;

	static constexpr int base_block_score = 100;
	static constexpr int score_mult_per_row = 2;

	static constexpr float powerup_percent = 0.2f;
	static constexpr float powerup_radius = 8.0f;
	static constexpr float powerup_speed = 100.0f;

	static constexpr int game_over_font_size = 40;
	static constexpr int game_over_gap = 10;
	static constexpr int game_over_score_font_size = 30;
	static constexpr int game_over_score_gap = 5;
	static constexpr int game_over_restart_font_size = 20;

	PhysicsWorld world;
	std::unique_ptr<PhysicsNodeRect2D> screen_trigger_node;
	PhysicsNodeRect2D paddle_node;
	std::vector<std::unique_ptr<PhysicsNodeRect2D>> wall_nodes;
	std::vector<std::unique_ptr<BreakoutBallNode>> ball_nodes;
	std::vector<std::unique_ptr<BreakoutBlockNode>> block_nodes;
	std::vector<std::unique_ptr<BreakoutPowerupNode>> powerup_nodes;
	std::vector<std::unique_ptr<Node>> nodes;

	std::shared_ptr<MusicAsset> music;

	std::shared_ptr<SoundAsset> sound_wall_hit;
	std::shared_ptr<SoundAsset> sound_block_hit;
	std::shared_ptr<SoundAsset> sound_paddle_hit;
	std::shared_ptr<SoundAsset> sound_ball_lost;
	std::shared_ptr<SoundAsset> sound_life_lost;
	std::shared_ptr<SoundAsset> sound_lose;
	std::shared_ptr<SoundAsset> sound_start_game;
	std::shared_ptr<SoundAsset> sound_cleared_blocks;
	std::vector<BreakoutPowerup> powerups;

	bool started_game = false;
	int score = 0;
	int ball_num = 0;
	int num_lives = 3;
	int round_num = 0;

	float paddle_width;
	float paddle_target_width;

	std::unique_ptr<Timer> blocks_move_in_timer = nullptr;
	std::unique_ptr<Timer> paddle_deexpand_timer = nullptr;

	constexpr bool is_game_over() {
		return num_lives <= 0;
	}

	void load_assets();

	void new_game();
	void new_life();
	void new_ball();
	void new_blocks(BlockSpawnMode mode = BlockSpawnMode::MoveIn);

	void update_paddle();
	void update_balls();
	void update_ball(std::unique_ptr<BreakoutBallNode>& ball_node);
	void update_blocks();

	void update_physics();

	void update_music();

	void start_ball(std::unique_ptr<BreakoutBallNode>& ball_node);

	void spawn_powerup(
		BreakoutPowerup powerup,
		Vector2 position,
		Color color
	);

	void collect_powerup(BreakoutPowerupNode* powerup_node);

	void powerup_add_ball();
	void powerup_expand_paddle();
	void powerup_extra_life();

	void on_collision(
		PhysicsNode2D& node_a, PhysicsNode2D& node_b,
		const b2ContactHitEvent& event
	);

	void on_sensor_enter(
		PhysicsNode2D& node_sensor, PhysicsNode2D& node_visitor
	);

	void on_sensor_exit(
		PhysicsNode2D& node_sensor, PhysicsNode2D& node_visitor
	);

	void on_node_left_screen(PhysicsNode2D& node);

	void destroy_ball(BreakoutBallNode* ball_node_ptr);
	void lose_life();
	void game_over();

	void break_block(BreakoutBlockNode* block);

	constexpr int calculate_total_score() const {
		return score * round_num;
	}

	void draw();
	void draw_score();
	void draw_lives();
	void draw_game_over();
};

extern GameEntry breakout_game_entry;
