add_executable(
	twenty_games
	main.cpp
	palette.hpp
	scene.hpp scene.cpp
	physics.hpp physics.cpp
	physics_world.cpp
	menu.hpp menu.cpp
	reflect.hpp reflect.cpp
	object.hpp
)

set_target_properties(
	twenty_games
	PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON
	EXPORT_COMPILE_COMMANDS ON
)

if (CMAKE_COMPILER_IS_GNUCC OR CMAKE_COMPILER_ID MATCHES "Clang|AppleClang")
    target_compile_options(twenty_games PRIVATE -Wall -Wextra -Wpedantic)
elseif (CMAKE_COMPILER_ID MATCHES "MSVC")
    target_compile_options(twenty_games PRIVATE /W4)
endif()

if (CMAKE_GENERATOR MATCHES "Visual Studio")
	set_target_properties(
		twenty_games PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
	)
endif()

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
add_subdirectory(node)
add_subdirectory(asset)

find_package(Python3 COMPONENTS Interpreter REQUIRED)

get_target_property(twenty_games_sources twenty_games SOURCES)
# exclude generated files and .cpp files
list(FILTER twenty_games_sources EXCLUDE REGEX ".*\\.cpp$")
list(FILTER twenty_games_sources EXCLUDE REGEX "__generated__.*")

set(generated_reflect_source
	"${CMAKE_CURRENT_BINARY_DIR}/__generated__reflect.cpp"
)
add_custom_command(
	OUTPUT "${generated_reflect_source}"
	COMMAND ${Python3_EXECUTABLE}
		"${CMAKE_CURRENT_SOURCE_DIR}/generate_reflect.py"
		"${CMAKE_CURRENT_SOURCE_DIR}"
		"${generated_reflect_source}"
		${twenty_games_sources}
)

add_custom_target(
	reflect
	DEPENDS "${generated_reflect_source}"
)

add_dependencies(
	twenty_games
	reflect
)

target_sources(
	twenty_games
	PRIVATE
		"${generated_reflect_source}"
)
