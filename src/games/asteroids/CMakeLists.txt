target_sources(
  twenty_games
  PRIVATE
    asteroids.cpp asteroids.hpp
    player.cpp player.hpp
    bullet.cpp bullet.hpp
)

register_game(asteroids)
