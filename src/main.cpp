#include <algorithm>
#include <raylib.h>
#include <memory>
#include <stack>
#include <format>
#include <concepts>

#include "scene.hpp"
#include "menu.hpp"
#include "palette.hpp"
#include "reflect.hpp"

int main(){
	ClassDB::get_instance().register_all_classes();

	InitWindow(500, 500, "Twenty Games");
	InitAudioDevice();

	std::stack<std::shared_ptr<Scene>> scenes;

	scenes.push(std::make_shared<Menu>());

	float master_volume = GetMasterVolume();
	bool muted = false;

	double last_time = GetTime();
	bool draw_fps = false;

	while(!WindowShouldClose() && !scenes.empty()) {
		BeginDrawing();
		ClearBackground(THEME_COLOR_BASE);

		auto scene_command = scenes.top()->update();
		std::visit([&scenes](auto&& command) {
			using T = std::decay_t<decltype(command)>;
			if constexpr (std::same_as<T, SceneCommandPush>) {
				scenes.push(command.scene);
			} else if constexpr (std::same_as<T, SceneCommandPop>) {
				scenes.pop();
			} else if constexpr (std::same_as<T, SceneCommandReplace>) {
				scenes.pop();
				scenes.push(command.scene);
			}
		}, scene_command);

		double time = GetTime();
		float delta = static_cast<float>(time - last_time);
		last_time = time;

		if (draw_fps) {
			int screen_width = GetScreenWidth();
			int screen_height = GetScreenHeight();

			float fps = 1.0f / delta;
			std::string fps_text = std::format("{:.1f}", fps);

			int text_height = 20;
			int text_width = MeasureText(fps_text.c_str(), text_height);

			DrawText(
				fps_text.c_str(),
				screen_width - text_width - 10,
				10,
				text_height,
				THEME_COLOR_TEXT
			);
		}

		EndDrawing();



		if (IsKeyPressed(KEY_M)) {
			muted = !muted;
			if (muted) {
				SetMasterVolume(0);
			} else {
				SetMasterVolume(master_volume);
			}
		}

		int sound_delta = 0;
		if (IsKeyPressed(KEY_MINUS)) {
			sound_delta = -1;
		}
		if (IsKeyPressed(KEY_EQUAL)) {
			sound_delta = 1;
		}

		if (sound_delta != 0){
			master_volume = std::clamp(
				master_volume + 0.1f * sound_delta,
				0.0f,
				1.0f
			);
			if (!muted) {
				SetMasterVolume(master_volume);
			}
		}

		if (IsKeyPressed(KEY_F6)) {
			draw_fps = !draw_fps;
		}
	}

	CloseAudioDevice();
	CloseWindow();
	return 0;
}
