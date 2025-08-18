#pragma once

#include <vector>
#include <memory>
#include <raylib.h>

#include "palette.hpp"
#include "scene.hpp"

struct MenuCursor : public NodeRect2D {
	MenuCursor();

	float amplitude = 5.0f;
	float period = 1.0f;

	float time_started = 0.0f;

	Color color = THEME_COLOR_RED;
	float thickness = 1.0f;

	void draw() override;
};

struct GameEntry {
		using CreateGame = std::shared_ptr<Scene>(*)();

		CreateGame create_game;
};

class Menu : public Scene {
public:
	Menu();
	SceneCommand update() override;

private:
	int selected = 0;
	std::vector<GameEntry> game_entries;
	int game_entries_per_row = 5;

	MenuCursor cursor;

	Rectangle calculate_game_entry_rect(int index) const;
	void set_selected(int new_selected);
	void update_cursor();

	SceneCommand create_game();
};
