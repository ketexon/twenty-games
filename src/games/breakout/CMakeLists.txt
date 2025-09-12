target_sources(
	twenty_games
	PRIVATE
		block.cpp breakout.cpp breakout.hpp powerup.cpp
)

register_game(breakout)
