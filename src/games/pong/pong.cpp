#include <menu.hpp>
#include <palette.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <games/pong/pong.hpp>

static std::shared_ptr<Scene> create_pong(){
	return std::make_shared<Pong>();
}

GameEntry pong_game_entry {
	.create_game = create_pong,
	.name = "Pong",
	.idx = 0,
};

Pong::Pong()
	: player_paddle { 0, 0, 10, 50, THEME_COLOR_TEXT }
	, bot_paddle { 0, 0, 10, 50, THEME_COLOR_TEXT }
	, ball { 0, 0, 5, 5, THEME_COLOR_RED }
{
	int screen_width = GetScreenWidth();
	bot_paddle.position.x = screen_width - bot_paddle.get_width();

	new_game();
}

SceneCommand Pong::update() {
	update_player();
	update_bot();
	clamp_paddles();
	update_ball();

	draw();

	if (IsKeyPressed(KEY_Q)) {
		return SceneCommandPop{};
	}
	return {};
}

void Pong::draw() {
	constexpr int score_font_size = 20;
	constexpr int score_margin = 4;

	// draw scores
	std::string player_score_str = std::to_string(player_score);
	std::string bot_score_str = std::to_string(bot_score);
	int player_score_width = MeasureText(player_score_str.c_str(), score_font_size);

	int screen_width = GetScreenWidth();
	int screen_height = GetScreenHeight();

	DrawText(
		player_score_str.c_str(),
		screen_width / 2 - player_score_width - score_margin,
		score_margin,
		score_font_size,
		THEME_COLOR_TEXT
	);
	DrawText(
		bot_score_str.c_str(),
		screen_width / 2 + score_margin,
		score_margin,
		score_font_size,
		THEME_COLOR_TEXT
	);
	DrawLine(
		screen_width / 2,
		0,
		screen_width / 2,
		screen_height,
		THEME_COLOR_OVERLAY0
	);

	player_paddle.draw();
	bot_paddle.draw();
	ball.draw();
}

void Pong::new_game() {
	int screen_height = GetScreenHeight();
	int screen_width = GetScreenWidth();

	player_paddle.position.y = (screen_height - player_paddle.get_height()) / 2;
	bot_paddle.position.y = (screen_height - bot_paddle.get_height()) / 2;
	ball.position.x = (screen_width - ball.get_width()) / 2;
	ball.position.y = (screen_height - ball.get_height()) / 2;

	int dir_x = 2 * GetRandomValue(0, 1) - 1;
	int dir_y = 2 * GetRandomValue(0, 1) - 1;
	ball_velocity = Vector2 {
		static_cast<float>(dir_x),
		static_cast<float>(dir_y)
	} / static_cast<float>(std::sqrt(2)) * ball_start_speed;

	game_started = false;
}

void Pong::clamp_paddles() {
	int screen_height = GetScreenHeight();

	player_paddle.position.y = std::clamp(player_paddle.position.y, 0.0f, screen_height - player_paddle.get_height());
	bot_paddle.position.y = std::clamp(bot_paddle.position.y, 0.0f, screen_height - bot_paddle.get_height());
}

void Pong::update_player() {
	int input = 0;
	if(IsKeyDown(KEY_DOWN)) {
		input = 1;
	}
	else if (IsKeyDown(KEY_UP)) {
		input = -1;
	}

	if (input == 0) {
		input_released_since_game_end = true;
		return;
	}

	if (!game_started && !input_released_since_game_end) {
		return;
	}

	input_released_since_game_end = false;

	float velocity = static_cast<float>(input * paddle_speed);
	float delta = velocity * GetFrameTime();

	player_paddle.position.y += delta;

	game_started = true;
}

void Pong::update_bot() {
	if(!game_started) return;
	int input = 0;
	if(IsKeyDown(KEY_S) || IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN)) {
		input = 1;
	}
	else if (IsKeyDown(KEY_W) || IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP)) {
		input = -1;
	}

	if (input != 0 && !two_player) {
		two_player = true;
	}

	if (!two_player) {
		float paddle_center_y = bot_paddle.position.y + bot_paddle.get_height() / 2;
		float ball_center_y = ball.position.y + ball.get_height() / 2;
		input = paddle_center_y < ball_center_y ? 1 : -1;
	}

	if (input == 0) {
		return;
	}

	float velocity = static_cast<float>(input * paddle_speed);
	float delta = velocity * GetFrameTime();

	bot_paddle.position.y += delta;
}

void Pong::update_ball() {
	if (!game_started) return;

	int screen_height = GetScreenHeight();
	int screen_width = GetScreenWidth();

	float player_right = player_paddle.position.x + player_paddle.get_width();
	float player_top = player_paddle.position.y;
	float player_bottom = player_paddle.position.y + player_paddle.get_height();

	float bot_left = bot_paddle.position.x;
	float bot_top = bot_paddle.position.y;
	float bot_bottom = bot_paddle.position.y + bot_paddle.get_height();

	float ball_old_left = ball.position.x;
	float ball_old_right = ball.position.x + ball.get_width();

	ball.position += ball_velocity * GetFrameTime();

	float ball_left = ball.position.x;
	float ball_top = ball.position.y;
	float ball_right = ball.position.x + ball.get_width();
	float ball_bottom = ball.position.y + ball.get_height();

	if (ball_top < 0) {
		ball.position.y *= -1;
		ball_velocity.y *= -1;
	}

	if (ball_bottom > screen_height) {
		ball.position.y -= screen_height - ball.get_height();
		ball.position.y *= -1;
		ball.position.y += screen_height - ball.get_height();
		ball_velocity.y *= -1;
	}

	float impulse_percent = 0.0f;
	int impulse_direction = 0;

	// if just hit the player paddle
	if (ball_velocity.x < 0 && ball_left < player_right && ball_old_left >= player_right) {
		if (ball_top < player_bottom && ball_bottom > player_top) {
			float offset = (ball_top + ball_bottom) / 2.0f - (player_top + bot_bottom) / 2.0f;
			impulse_percent = 2 * offset / (player_bottom - bot_top);
			impulse_direction = 1;

			ball.position.x -= player_right;
			ball.position.x *= -1;
			ball.position.x += player_right;
		}
	}

	// if just hit the bot paddle
	if (ball_velocity.x > 0 && ball_right > bot_left && ball_old_right <= bot_left) {
		if (ball_top < bot_bottom && ball_bottom > bot_top) {
			float offset = (ball_top + ball_bottom) / 2.0f - (bot_top + bot_bottom) / 2.0f;
			impulse_percent = offset / (bot_bottom - bot_top);
			impulse_direction = -1;

			ball.position.x -= bot_left - ball.get_width();
			ball.position.x *= -1;
			ball.position.x += bot_left - ball.get_width();
		}
	}

	if (impulse_direction != 0){
		ball_velocity.x *= -1;

		ball_velocity.y += impulse_percent * max_impulse_mult * std::abs(ball_velocity.x);
		ball_velocity.x *= (1 + std::abs(impulse_percent));
	}

	// if hit the left wall
	if (ball_left < 0) {
		bot_score++;
		new_game();
		return;
	}

	// if hit the right wall
	if (ball_right > screen_width) {
		player_score++;
		new_game();
		return;
	}
}
