cmake_minimum_required(VERSION 4.0)

include(FetchContent)

FetchContent_Declare(
	raylib
	GIT_REPOSITORY https://github.com/raysan5/raylib
	GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
	box2d
	GIT_REPOSITORY https://github.com/erincatto/box2d
	GIT_TAG v3.1.1
)
FetchContent_MakeAvailable(box2d)

project(twenty_games)

add_executable(
	twenty_games
	src/main.cpp
	src/palette.hpp
	src/scene.hpp src/scene.cpp
	src/menu.hpp src/menu.cpp

	src/pong/pong.hpp src/pong/pong.cpp
	src/breakout/breakout.hpp src/breakout/breakout.cpp
)

set_target_properties(
	twenty_games
	PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON
	EXPORT_COMPILE_COMMANDS ON
)

target_link_libraries(
	twenty_games
	raylib
	box2d
)

target_include_directories(
	twenty_games
	PUBLIC
	src
)
