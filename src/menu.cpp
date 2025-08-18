#include <algorithm>
#include <cmath>
#include <raylib.h>

#include "menu.hpp"
#include "breakout/breakout.hpp"
#include "palette.hpp"
#include "pong/pong.hpp"

MenuCursor::MenuCursor()
	: NodeRect2D{ 0, 0, 50, 50 }
{}

void MenuCursor::draw(){
	constexpr int max_outlines = 2;
	for (int i = 0; i < max_outlines; ++i) {
		float time = GetTime() - time_started;
		time += i * period / max_outlines / 2;
		float percent = std::abs(std::sin(PI * time / (period)));
		float offset = amplitude * percent;
		
		Rectangle rect = get_rect();
		rect.x -= offset;
		rect.y -= offset;
		rect.width += offset * 2;
		rect.height += offset * 2;
		DrawRectangleLinesEx(
			rect,
			thickness,
			color
		);
	}
}


static std::shared_ptr<Scene> create_pong(){
	return std::make_shared<Pong>();
}

GameEntry pong_game_entry {
	create_pong
};

static std::shared_ptr<Scene> create_breakout(){
	return std::make_shared<Breakout>();
}

GameEntry breakout_game_entry {
	create_breakout
};

Menu::Menu()
	: game_entries {
		pong_game_entry,
		breakout_game_entry,
	}, cursor{}
{
	update_cursor();
}

SceneCommand Menu::update() {
	DrawText("Ketexon's Twenty Games", 10, 10, 20, THEME_COLOR_TEXT);

	int offset_x = 10;
	int offset_y = 40;
	int width = 50;
	int gap = 10;
	int stride = width + gap;
	for (int i = 0; i < game_entries.size(); ++i) {
		const auto& entry = game_entries[i];
		int x = i % game_entries_per_row;
		int y = i / game_entries_per_row;

		Color color = (i == selected) ? THEME_COLOR_SURFACE1 : THEME_COLOR_SURFACE0;
		DrawRectangle(
			x * stride + offset_x,
			y * stride + offset_y,
			width, width,
			color
		);
	}

	cursor.draw();

	if (IsKeyPressed(KEY_RIGHT)) {
		set_selected(selected + 1);
	} else if (IsKeyPressed(KEY_LEFT)) {
		set_selected(selected - 1);
	} else if (IsKeyPressed(KEY_DOWN)) {
		set_selected(selected + game_entries_per_row);
	} else if (IsKeyPressed(KEY_UP)) {
		set_selected(selected - game_entries_per_row);
	} else if (IsKeyPressed(KEY_ENTER)) {
		return create_game();
	}

	if (IsKeyPressed(KEY_Q)) {
		return SceneCommandPop{};
	}
	return {};
}

void Menu::set_selected(int new_selected) {
	new_selected = std::clamp(new_selected, 0, static_cast<int>(game_entries.size()) - 1);
	if (selected == new_selected) {
		return;
	}
	selected = new_selected;
	update_cursor();
}

void Menu::update_cursor() {
	cursor.time_started = GetTime();
	Rectangle rect = calculate_game_entry_rect(selected);
	cursor.set_rect(rect);
}

Rectangle Menu::calculate_game_entry_rect(int i) const {
	int x = i % game_entries_per_row;
	int y = i / game_entries_per_row;

	// update layout later
	return Rectangle {
		static_cast<float>(x * (50 + 10) + 10),
		static_cast<float>(y * (50 + 10) + 40),
		50, 50
	};
}

SceneCommand Menu::create_game() {
	const auto& game_entry = game_entries[selected];

	auto game_scene = game_entry.create_game();
	return SceneCommandPush {
		game_scene,
	};
}
