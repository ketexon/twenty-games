#include "palette.hpp"
#include <iostream>
#include <sstream>
#include <raylib.h>
#include <algorithm>
#include <raymath.h>
#include <games/breakout/breakout.hpp>
#include <box2d/box2d.h>

static std::shared_ptr<Scene> create_breakout() {
	return std::make_shared<Breakout>();
}

GameEntry breakout_game_entry {
	.create_game = create_breakout,
	.name = "Breakout",
	.idx = 1,
};

Breakout::Breakout()
	: world { Vector2Zeros, 10.0f }
	, paddle_node {
		world,
		0, 0,
		paddle_default_width, paddle_height,
		paddle_rounding,
		PhysicsNodeSettings::kinematic_body(),
		THEME_COLOR_TEXT,
	}
{
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	load_assets();

	// add surrounding walls to world
	// top wall
	wall_nodes.push_back(std::make_unique<PhysicsNodeRect2D>(
		world,
		screen_width / 2.0f, -5.0f,
		static_cast<float>(screen_width), 10.0f,
		0.0f,
		PhysicsNodeSettings::static_body()
	));

	// bottom wall
	wall_nodes.push_back(std::make_unique<PhysicsNodeRect2D>(
		world,
		-5.0f, screen_height / 2.0f,
		10.0f, static_cast<float>(screen_height),
		0.0f,
		PhysicsNodeSettings::static_body()
	));

	// right wall
	wall_nodes.push_back(std::make_unique<PhysicsNodeRect2D>(
		world,
		screen_width + 5.0f, screen_height / 2.0f,
		10.0f, static_cast<float>(screen_height),
		0.0f,
		PhysicsNodeSettings::static_body()
	));

	screen_trigger_node = std::make_unique<PhysicsNodeRect2D>(
		world,
		screen_width / 2.0f, screen_height / 2.0f,
		static_cast<float>(screen_width), static_cast<float>(screen_height),
		0.0f,
		PhysicsNodeSettings::static_body()
			.as_sensor(),
		WHITE
	);

	new_game();
}

Breakout::~Breakout() {
	if(IsMusicValid(music->music) && IsMusicStreamPlaying(music->music)) {
		StopMusicStream(music->music);
	}
}

void Breakout::load_assets() {
	SpriteSheet block_sheet {
		std::make_shared<ImageTextureAsset>("assets/breakout/sprites.png"),
		1, 3
	};
	std::shared_ptr<SoundAsset> extra_ball_sound = std::make_shared<SoundAsset>(
		"assets/sfx/coin5.ogg"
	);

	std::shared_ptr<SoundAsset> expand_paddle_sound = std::make_shared<SoundAsset>(
		"assets/sfx/jump1.ogg"
	);

	std::shared_ptr<SoundAsset> extra_life_sound = std::make_shared<SoundAsset>(
		"assets/sfx/coin1.ogg"
	);

	powerups = {
		BreakoutPowerup {
			BreakoutPowerupType::ExtraBall,
			block_sheet.get_slice(0, 0),
			extra_ball_sound,
		},
		BreakoutPowerup {
			BreakoutPowerupType::ExpandPaddle,
			block_sheet.get_slice(0, 1),
			expand_paddle_sound,
		},
		BreakoutPowerup {
			BreakoutPowerupType::ExtraLife,
			block_sheet.get_slice(0, 2),
			extra_life_sound,
		},
	};

	sound_block_hit = std::make_shared<SoundAsset>(
		"assets/sfx/hit1.ogg"
	);

	sound_wall_hit = std::make_shared<SoundAsset>(
		"assets/sfx/hit3.ogg"
	);

	sound_lose = std::make_shared<SoundAsset>(
		"assets/sfx/lose3.ogg"
	);

	sound_ball_lost = std::make_shared<SoundAsset>(
		"assets/sfx/hurt4.ogg"
	);

	sound_life_lost = std::make_shared<SoundAsset>(
		"assets/sfx/hurt1.ogg"
	);

	sound_start_game = std::make_shared<SoundAsset>(
		"assets/sfx/laser1.ogg"
	);

	sound_paddle_hit = std::make_shared<SoundAsset>(
		"assets/sfx/hit4.ogg"
	);

	sound_cleared_blocks = std::make_shared<SoundAsset>(
		"assets/sfx/upgrade1.ogg"
	);

	music = std::make_shared<MusicAsset>(
		"assets/music/retro_reggae.ogg"
	);
}

SceneCommand Breakout::update() {
	update_paddle();
	update_balls();
	update_blocks();

	update_physics();
	update_music();

	draw();

	if (IsKeyPressed(KEY_Q)) {
		return SceneCommandPop{};
	}
	if (IsKeyPressed(KEY_R)) {
		return SceneCommandReplace{
			std::make_shared<Breakout>(),
		};
	}
	return {};
}

void Breakout::draw(){
	draw_score();
	draw_lives();

	paddle_node.notification(Notification::Draw);
	for(const auto& ball : ball_nodes) {
		ball->notification(Notification::Draw);
	}
	for (const auto& block : block_nodes) {
		block->notification(Notification::Draw);
	}
	for (const auto& powerup : powerup_nodes) {
		powerup->notification(Notification::Draw);
	}

	for (const auto& node : nodes) {
		node->notification(Notification::Draw);
	}

	if (is_game_over()) {
		draw_game_over();
	}
}

void Breakout::draw_score() {
	std::stringstream ss;
	if (round_num > 1) {
		ss << round_num << "x";
	}
	ss << score;
	std::string str = ss.str();
	int offset_left = top_ui_margin;
	int offset_top = top_ui_margin;
	DrawText(str.c_str(), offset_left, offset_top, score_text_size, THEME_COLOR_TEXT);
}

void Breakout::draw_lives() {
	int screen_width = GetScreenWidth();

	float offset_left = screen_width - top_ui_margin - lives_outer_radius * 2;
	float offset_top = top_ui_margin;
	for(int i = 0; i < max_lives; ++i) {
		bool filled = i < num_lives;
		Color color = lives_colors[i];

		DrawCircleLines(
			static_cast<int>(offset_left + lives_outer_radius),
			static_cast<int>(offset_top + lives_outer_radius),
			lives_outer_radius,
			THEME_COLOR_TEXT
		);

		if(filled) {
			DrawCircle(
				static_cast<int>(offset_left + lives_outer_radius),
				static_cast<int>(offset_top + lives_outer_radius),
				lives_inner_radius,
				color
			);
		}

		offset_left -= lives_outer_radius * 2 + lives_gap;
	}
}

void Breakout::update_physics() {
	b2World_Step(world.id, GetFrameTime(), 1);

	b2ContactEvents contact_events = b2World_GetContactEvents(world.id);
	for (int i = 0; i < contact_events.hitCount; ++i) {
		const b2ContactHitEvent& hit_event = contact_events.hitEvents[i];
		b2ShapeId shape_id_a = hit_event.shapeIdA;
		b2ShapeId shape_id_b = hit_event.shapeIdB;

		b2BodyId body_a = b2Shape_GetBody(shape_id_a);
		b2BodyId body_b = b2Shape_GetBody(shape_id_b);

		PhysicsNode2D* node_a = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_a));
		PhysicsNode2D* node_b = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_b));
		if (node_a && node_b) {
			on_collision(*node_a, *node_b, hit_event);
		}
	}

	b2SensorEvents sensor_events = b2World_GetSensorEvents(world.id);
	for (int i = 0; i < sensor_events.beginCount; ++i) {
		const b2SensorBeginTouchEvent& sensor_event = sensor_events.beginEvents[i];
		b2ShapeId shape_id_sensor = sensor_event.sensorShapeId;
		b2ShapeId shape_id_visitor = sensor_event.visitorShapeId;

		b2BodyId body_sensor = b2Shape_GetBody(shape_id_sensor);
		b2BodyId body_visitor = b2Shape_GetBody(shape_id_visitor);

		PhysicsNode2D* node_sensor = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_sensor));
		PhysicsNode2D* node_visitor = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_visitor));
		if (node_sensor && node_visitor) {
			on_sensor_enter(*node_sensor, *node_visitor);
		}
	}

	for (int i = 0; i < sensor_events.endCount; ++i) {
		const b2SensorEndTouchEvent& sensor_event = sensor_events.endEvents[i];
		b2ShapeId shape_id_sensor = sensor_event.sensorShapeId;
		b2ShapeId shape_id_visitor = sensor_event.visitorShapeId;

		// these can be destroyed
		if (!b2Shape_IsValid(shape_id_sensor)) {
			continue;
		}
		if (!b2Shape_IsValid(shape_id_visitor)) {
			continue;
		}
		b2BodyId body_sensor = b2Shape_GetBody(shape_id_sensor);
		b2BodyId body_visitor = b2Shape_GetBody(shape_id_visitor);

		PhysicsNode2D* node_sensor = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_sensor));
		PhysicsNode2D* node_visitor = static_cast<PhysicsNode2D*>(b2Body_GetUserData(body_visitor));
		if (node_sensor && node_visitor) {
			on_sensor_exit(*node_sensor, *node_visitor);
		}
	}
}

void Breakout::update_music() {
	UpdateMusicStream(music->music);
	float time_played = GetMusicTimePlayed(music->music);
	float duration = GetMusicTimeLength(music->music);
	if (time_played >= duration) {
		SeekMusicStream(music->music, 0.0f);
	}
}

void Breakout::on_collision(
	PhysicsNode2D& node_a, PhysicsNode2D& node_b,
	const b2ContactHitEvent& contact_hit_event
) {
	BreakoutBallNode* node_a_ball_node_ptr = dynamic_cast<BreakoutBallNode*>(&node_a);
	BreakoutBallNode* node_b_ball_node_ptr = dynamic_cast<BreakoutBallNode*>(&node_b);
	if(node_a_ball_node_ptr && node_b_ball_node_ptr) {
		return;
	}
	if (!node_a_ball_node_ptr && node_b_ball_node_ptr) {
		on_collision(node_b, node_a, contact_hit_event);
		return;
	}

	bool played_sound = false;
	BreakoutBallNode* ball_node_ptr = dynamic_cast<BreakoutBallNode*>(&node_a);
	if(ball_node_ptr && &node_b == &paddle_node) {
		BreakoutBallNode& ball_node = *ball_node_ptr;

		float ppm = world.pixels_per_meter;
		b2Vec2 contact_point_b2 = contact_hit_event.point;
		contact_point_b2 = b2MulSV(ppm, contact_point_b2);

		Vector2 contact_point { contact_point_b2.x, contact_point_b2.y };
		Vector2 paddle_pos = paddle_node.get_position();
		float paddle_center_x = paddle_pos.x + paddle_node.get_width() / 2;
		float offset = contact_point.x - paddle_center_x;
		float offset_percent = offset / (paddle_node.get_width() / 2);
		offset_percent = std::clamp(offset_percent, -1.0f, 1.0f);

		float impulse_angle = std::asin(offset_percent);

		float impulse_magnitude = std::lerp(
			impulse_magnitude_min,
			impulse_magnitude_max,
			std::abs(offset_percent)
		);

		b2Vec2 normal = contact_hit_event.normal;
		b2Vec2 impulse_dir = b2RotateVector(
			b2MakeRot(impulse_angle),
			normal
		);
		b2Vec2 impulse = b2MulSV(
			impulse_magnitude,
			impulse_dir
		);

		float mpp = 1.0f / world.pixels_per_meter;
		impulse = b2MulSV(mpp, impulse);

		b2Body_ApplyLinearImpulseToCenter(
			ball_node.body_id,
			impulse,
			true
		);

		PlaySound(sound_paddle_hit->sound);
		played_sound = true;
	}

	BreakoutBlockNode* block_node_ptr = dynamic_cast<BreakoutBlockNode*>(&node_b);
	if (ball_node_ptr && block_node_ptr) {
		break_block(block_node_ptr);
		played_sound = true;
	}

	if (ball_node_ptr && !played_sound) {
		PlaySound(sound_wall_hit->sound);
	}
}

void Breakout::on_sensor_enter(PhysicsNode2D& sensor, PhysicsNode2D& visitor) {
	BreakoutPowerupNode* powerup_node_ptr = dynamic_cast<BreakoutPowerupNode*>(&sensor);
	if (powerup_node_ptr && &visitor == &paddle_node) {
		collect_powerup(powerup_node_ptr);
	}
}

void Breakout::on_sensor_exit(PhysicsNode2D& sensor, PhysicsNode2D& visitor) {
	if (&sensor == screen_trigger_node.get()) {
		on_node_left_screen(visitor);
	}
}

void Breakout::on_node_left_screen(PhysicsNode2D& node) {
	BreakoutBallNode* ball_node_ptr = dynamic_cast<BreakoutBallNode*>(&node);
	if (ball_node_ptr) {
		destroy_ball(ball_node_ptr);
	}
}

void Breakout::destroy_ball(BreakoutBallNode* ball_node_ptr) {
	ball_nodes.erase(
		std::remove_if(
			ball_nodes.begin(),
			ball_nodes.end(),
			[ball_node_ptr](const std::unique_ptr<BreakoutBallNode>& node) {
				return node.get() == ball_node_ptr;
			}
		),
		ball_nodes.end()
	);

	if(ball_nodes.empty()) {
		lose_life();
	} else {
		PlaySound(sound_ball_lost->sound);
	}
}

void Breakout::lose_life() {
	num_lives -= 1;
	if(num_lives > 0) {
		PlaySound(sound_life_lost->sound);
		new_life();
	} else {
		game_over();
	}
}

void Breakout::game_over() {
	powerup_nodes.clear();
	PlaySound(sound_lose->sound);
}

void Breakout::collect_powerup(BreakoutPowerupNode* powerup_node_ptr) {
	const BreakoutPowerup& powerup = powerup_node_ptr->powerup;

	switch (powerup.type) {
	case BreakoutPowerupType::ExtraBall:
		powerup_add_ball();
		break;
	case BreakoutPowerupType::ExpandPaddle:
		powerup_expand_paddle();
		break;
	case BreakoutPowerupType::ExtraLife:
		powerup_extra_life();
		break;
	default:
		std::cout << "WARNING: Unhandled powerup type " << static_cast<int>(powerup.type) << std::endl;
	}

	if (IsSoundValid(powerup.sound_asset->sound)) {
		PlaySound(powerup.sound_asset->sound);
	}

	powerup_nodes.erase(
		std::remove_if(
			powerup_nodes.begin(),
			powerup_nodes.end(),
			[powerup_node_ptr](const std::unique_ptr<BreakoutPowerupNode>& node) {
				return node.get() == powerup_node_ptr;
			}
		),
		powerup_nodes.end()
	);
}

void Breakout::powerup_add_ball() {
	new_ball();
}

void Breakout::powerup_expand_paddle() {
	paddle_target_width = paddle_expanded_width;
	paddle_deexpand_timer = std::make_unique<Timer>(paddle_expanded_duration);
}

void Breakout::powerup_extra_life() {
	num_lives = std::min(num_lives + 1, max_lives);
}

void Breakout::new_game() {
	ball_nodes.clear();

	score = 0;
	ball_num = 0;
	round_num = 0;
	num_lives = 3;
	paddle_width = paddle_default_width;
	paddle_target_width = paddle_width;

	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	Vector2 paddle_pos {
		screen_width / 2.0f,
		screen_height - paddle_node.get_height() / 2 - paddle_margin
	};
	paddle_node.set_position(paddle_pos);

	new_ball();

	// add blocks
	new_blocks(BlockSpawnMode::Instant);

	started_game = false;

	PlayMusicStream(music->music);
}

void Breakout::new_life() {
	powerup_nodes.clear();
	started_game = false;
	new_ball();
}

void Breakout::start_ball(std::unique_ptr<BreakoutBallNode>& ball_node) {
	int dir = GetRandomValue(0, 1) * 2 - 1;
	b2Vec2 velocity = b2Vec2{
		dir * ball_start_speed / std::sqrt(2.0f),
		-ball_start_speed / std::sqrt(2.0f)
	};
	velocity = world.px2m(velocity);
	b2Body_SetLinearVelocity(
		ball_node->body_id,
		velocity
	);
}

void Breakout::update_paddle() {
	if (is_game_over()) {
		b2Body_SetLinearVelocity(
			paddle_node.body_id,
			b2Vec2_zero
		);
		return;
	}
	int screen_width = GetScreenWidth();

	int input = 0;
	if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
		input = -1;
	} else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
		input = 1;
	}

	Vector2 paddle_pos = paddle_node.get_position();
	if (paddle_pos.x < paddle_node.get_width() / 2) {
		paddle_pos.x = paddle_node.get_width() / 2;
		paddle_node.set_position(paddle_pos);
		input = std::max(input, 0);
	} else if (paddle_pos.x + paddle_node.get_width() / 2 > screen_width) {
		paddle_pos.x = screen_width - paddle_node.get_width() / 2;
		paddle_node.set_position(paddle_pos);
		input = std::min(input, 0);
	}

	float mpp = 1.0f / world.pixels_per_meter;
	b2Body_SetLinearVelocity(
		paddle_node.body_id,
		b2MulSV(mpp, b2Vec2{ input * paddle_speed, 0 })
	);

	paddle_width = std::lerp(paddle_width, paddle_target_width, GetFrameTime());
	paddle_node.set_size(Vector2{ paddle_width, paddle_node.get_height() });
	if(paddle_deexpand_timer) {
		paddle_deexpand_timer->broadcast(Notification::Update);
		if(paddle_deexpand_timer->triggered) {
			paddle_deexpand_timer = nullptr;
			paddle_target_width = paddle_default_width;
		}
	}
}

void Breakout::update_blocks() {
	if(blocks_move_in_timer) {
		blocks_move_in_timer->broadcast(Notification::Update);
		if (blocks_move_in_timer->triggered) {
			// set the velocity of all blocks to 0
			for (auto& block : block_nodes) {
				b2Body_SetLinearVelocity(
					block->body_id,
					b2Vec2{ 0, 0 }
				);
			}

			blocks_move_in_timer = nullptr;
		}
	}
}

void Breakout::update_balls() {
	for(auto& ball : ball_nodes) {
		update_ball(ball);
	}
}

void Breakout::new_ball() {
	Color color = ball_colors[ball_num % n_ball_colors];
	Vector2 paddle_pos = paddle_node.get_position();
	Vector2 ball_pos {
		paddle_pos.x + paddle_node.get_width() / 2 - ball_radius,
		paddle_pos.y - ball_radius * 2 - ball_start_offset
	};
	std::unique_ptr<BreakoutBallNode> new_ball = std::make_unique<BreakoutBallNode>(
		world,
		ball_pos.x, ball_pos.y,
		ball_radius,
		PhysicsNodeSettings::dynamic_body(ball_mass)
			.with_category(BreakoutCategory::Ball)
			.filter_out(BreakoutCategory::Ball),
		color
	);
	if (started_game) {
		start_ball(new_ball);
	}
	ball_nodes.push_back(std::move(new_ball));
	ball_num += 1;
}

void Breakout::update_ball(std::unique_ptr<BreakoutBallNode>& ball_node) {
	if (!started_game) {
		// move with the paddle
		Vector2 paddle_pos = paddle_node.get_position();
		Vector2 ball_pos = ball_node->get_position();
		ball_pos.x = paddle_pos.x;

		ball_node->set_position(ball_pos);

		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
			started_game = true;
			PlaySound(sound_start_game->sound);
			start_ball(ball_node);
		}
	}

	if (started_game){
		// clamp speed
		b2Vec2 cur_vel = b2Body_GetLinearVelocity(ball_node->body_id);
		float min_component_vel_m = ball_min_component_value / world.pixels_per_meter;
		float max_component_vel_m = ball_max_component_value / world.pixels_per_meter;

		b2Vec2 new_vel = b2Vec2{
			cur_vel.x,
			cur_vel.y
		};

		new_vel = b2Clamp(
			new_vel,
			b2Vec2{ -max_component_vel_m, -max_component_vel_m },
			b2Vec2{ max_component_vel_m, max_component_vel_m }
		);

		if (std::abs(new_vel.x) < min_component_vel_m) {
			new_vel.x = (new_vel.x < 0 ? -1 : 1) * min_component_vel_m;
		}
		if (std::abs(new_vel.y) < min_component_vel_m) {
			new_vel.y = (new_vel.y < 0 ? -1 : 1) * min_component_vel_m;
		}

		float dist = b2Distance(cur_vel, new_vel);
		if (!FloatEquals(dist, 0.0f)) {
			b2Body_SetLinearVelocity(
				ball_node->body_id,
				new_vel
			);
		}
	}
}

void Breakout::new_blocks(Breakout::BlockSpawnMode mode) {
	int screen_width = GetScreenWidth();

	int total_blocks = blocks_per_row * num_rows;
	int total_powerups = static_cast<int>(total_blocks * powerup_percent);
	int powerups_remaining = total_powerups;
	int blocks_remaining = total_blocks;

	float block_width = (screen_width - block_margin * 2 + block_gap) / blocks_per_row - block_gap;
	float total_height = block_height * num_rows + block_gap * (num_rows - 1);

	b2Vec2 velocity = world.px2m(b2Vec2{
		0,
		(total_height + block_margin_top)
		/ blocks_move_in_time
	});

	float offset_top;
	if (mode == BlockSpawnMode::MoveIn) {
		// start offscreen
		offset_top = -total_height;
	} else {
		// start at the top of the screen
		offset_top = block_margin_top;
	}

	int base_score = base_block_score;
	for (int row = 0; row < num_rows; ++row) {
		float offset_left = block_margin;
		Color color = block_colors[row % (sizeof(block_colors) / sizeof(Color))];
		int score = static_cast<int>(
			base_score * std::pow(score_mult_per_row, num_rows - row - 1)
		);

		for(int block_i = 0; block_i < blocks_per_row; ++block_i) {
			BreakoutPowerup powerup = {};
			int random_value = GetRandomValue(0, blocks_remaining);
			if (random_value < powerups_remaining) {
				int powerup_index = GetRandomValue(0, static_cast<int>(powerups.size()) - 1);
				powerup = powerups[powerup_index];
				--powerups_remaining;
			}

			std::unique_ptr<BreakoutBlockNode> breakout_block = std::make_unique<BreakoutBlockNode>(
				world,
				offset_left + block_width / 2,
				offset_top + block_height / 2,
				block_width, block_height,
				block_rounding,
				color,
				score,
				powerup
			);
			if (mode == BlockSpawnMode::MoveIn) {
				b2Body_SetLinearVelocity(
					breakout_block->body_id,
					velocity
				);
			}

			block_nodes.push_back(std::move(breakout_block));

			offset_left += block_width + block_gap;

			--blocks_remaining;
		}
		offset_top += block_height + block_gap;
	}

	if(mode == BlockSpawnMode::MoveIn) {
		blocks_move_in_timer = std::make_unique<Timer>(blocks_move_in_time);
	} else {
		blocks_move_in_timer = nullptr;
	}

	++round_num;
}

void Breakout::break_block(BreakoutBlockNode* block) {
	BreakoutPowerup powerup = block->powerup;
	if (powerup.type != BreakoutPowerupType::None) {
		Vector2 block_pos = block->get_position();
		Vector2 block_center = (
			block_pos
			+ Vector2 {
				block->get_width() / 2,
				block->get_height() / 2
			}
		);
		spawn_powerup(
			powerup,
			block_center,
			block->color
		);
	}

	score += block->score;
	block_nodes.erase(
		std::remove_if(
			block_nodes.begin(),
			block_nodes.end(),
			[&](const std::unique_ptr<BreakoutBlockNode>& b) { return b.get() == block; }
		),
		block_nodes.end()
	);

	PlaySound(sound_block_hit->sound);

	if (block_nodes.empty()){
		PlaySound(sound_cleared_blocks->sound);
		new_blocks(BlockSpawnMode::MoveIn);
	}
}

void Breakout::spawn_powerup(
	BreakoutPowerup powerup,
	Vector2 position,
	Color color
) {
	std::unique_ptr<BreakoutPowerupNode> powerup_node = std::make_unique<BreakoutPowerupNode>(
		world,
		position.x - powerup_radius,
		position.y - powerup_radius,
		powerup_radius,
		color,
		powerup
	);

	b2Body_SetLinearVelocity(
		powerup_node->body_id,
		b2Vec2{ 0, world.px2m(powerup_speed) }
	);

	powerup_nodes.push_back(std::move(powerup_node));
}

void Breakout::draw_game_over() {
	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	const char* game_over_text = "GAME OVER";
	const char* restart_text = "Press R to restart";
	int total_score = calculate_total_score();
	std::string score_text = "Score: " + std::to_string(total_score);

	int offset_top = (screen_height - game_over_gap) / 2 - game_over_font_size;
	int game_over_width = MeasureText(game_over_text, game_over_font_size);
	DrawText(
		game_over_text,
		(screen_width - game_over_width) / 2,
		offset_top,
		game_over_font_size,
		THEME_COLOR_TEXT
	);

	offset_top += game_over_font_size + game_over_gap;

	int score_width = MeasureText(score_text.c_str(), game_over_score_font_size);
	DrawText(
		score_text.c_str(),
		(screen_width - score_width) / 2,
		offset_top,
		game_over_score_font_size,
		THEME_COLOR_SUBTEXT0
	);

	offset_top += game_over_score_font_size + game_over_score_gap;

	int restart_width = MeasureText(restart_text, game_over_restart_font_size);
	DrawText(
		restart_text,
		(screen_width - restart_width) / 2,
		offset_top,
		game_over_restart_font_size,
		THEME_COLOR_SUBTEXT0
	);
}
