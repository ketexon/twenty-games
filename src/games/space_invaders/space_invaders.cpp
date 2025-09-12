#include <games/space_invaders/space_invaders.hpp>

SpaceInvaders::SpaceInvaders()
{}

static std::shared_ptr<Scene> create_space_invaders(){
	return std::make_shared<SpaceInvaders>();
}

GameEntry space_invaders_game_entry {
	.create_game = create_space_invaders,
	.name = "Space Invaders",
	.idx = 2,
};
