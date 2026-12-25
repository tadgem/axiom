#include "Game.hpp"

AXM_OVERRIDE_GLOBAL_NEW()

using namespace axm;
using namespace SpaceInvaders;

int main()
{
	Game game = CreateGame();
	if (!game.InitializeScene())
	{
		return 1;
	}
	game.Run();
	return 0;
}
