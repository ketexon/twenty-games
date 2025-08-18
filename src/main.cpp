#include <raylib.h>
#include <memory>
#include <stack>
#include <concepts>

#include "scene.hpp"
#include "menu.hpp"
#include "palette.hpp"

int main(){
	InitWindow(500, 500, "Twenty Games");

	std::stack<std::shared_ptr<Scene>> scenes;

	scenes.push(std::make_shared<Menu>());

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

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
