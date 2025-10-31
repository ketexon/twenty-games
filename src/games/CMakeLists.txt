set_property(GLOBAL PROPERTY game_list "")

function(register_game game_name)
	get_property(GAME_LIST GLOBAL PROPERTY game_list)
	list(APPEND GAME_LIST ${game_name})
	set_property(GLOBAL PROPERTY game_list "${GAME_LIST}")
endfunction()

add_subdirectory(breakout)
add_subdirectory(pong)
add_subdirectory(space_invaders)
add_subdirectory(asteroids)


find_package(Python3 COMPONENTS Interpreter REQUIRED)

get_property(GAME_LIST GLOBAL PROPERTY game_list)
message("Generating game entries for: ${GAME_LIST}")

set(generated_game_entries
	"${CMAKE_CURRENT_BINARY_DIR}/__generated__game_entries.cpp"
)
add_custom_command(
	OUTPUT "${generated_game_entries}"
	COMMAND ${Python3_EXECUTABLE}
		"${CMAKE_CURRENT_SOURCE_DIR}/generate_game_entries.py"
		"${generated_game_entries}" ${GAME_LIST}
)

add_custom_target(
	game_entries
	DEPENDS "${generated_game_entries}"
)

add_dependencies(
	twenty_games
	game_entries
)

target_sources(
	twenty_games
	PRIVATE
		"${generated_game_entries}"
)
