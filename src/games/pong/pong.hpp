#pragma once

#include <scene.hpp>
#include <menu.hpp>

class Pong : public Scene {
public:
	Pong();
	SceneCommand update() override;

private:
	static constexpr int paddle_speed = 200;
	static constexpr int ball_start_speed = 150;
	static constexpr float max_impulse_mult = 0.5f;

	NodeRect2D player_paddle;
	NodeRect2D bot_paddle;
	NodeRect2D ball;

	Vector2 ball_velocity;

	int player_score = 0;
	int bot_score = 0;

	bool two_player = false;

	bool input_released_since_game_end = true;
	bool game_started = false;

	void new_game();

	void draw();

	void update_ball();
	void update_player();
	void update_bot();

	void clamp_paddles();
};

extern GameEntry pong_game_entry;
