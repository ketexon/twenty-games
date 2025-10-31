target_sources(
  twenty_games
  PRIVATE
    asteroid.cpp asteroid.hpp
    asteroids.cpp asteroids.hpp
    bullet.cpp bullet.hpp
    player.cpp player.hpp
    warper.cpp warper.hpp
    asteroid_spawner.cpp asteroid_spawner.hpp
)

register_game(asteroids)
