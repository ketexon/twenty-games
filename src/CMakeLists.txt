add_executable(
	twenty_games
	main.cpp
	palette.hpp
	scene.hpp scene.cpp
	node.hpp node.cpp
	physics.hpp physics.cpp
	physics_world.cpp
	menu.hpp menu.cpp
	assets.hpp assets.cpp
	node_scene.hpp node_scene.cpp

	rigidbody.hpp rigidbody.cpp

	camera.hpp camera.cpp
	canvas.hpp canvas.cpp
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
	.
)

add_custom_command(
	TARGET twenty_games
	POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		${CMAKE_SOURCE_DIR}/assets
		$<TARGET_FILE_DIR:twenty_games>/assets
)

add_subdirectory(games)
