#include "game.h"

int main() {

    Game game;

    if (game.init(800, 800, "Window"))
    {
        game.postInit();
        game.run();
    }

    return 0;
}

 