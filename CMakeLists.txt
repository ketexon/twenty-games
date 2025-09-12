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

add_subdirectory(src)
