#include "Game.h"
#include "Stats.h"
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));

    Stats s1;
    Stats s2;

    Game game(s1, s2);
    game.run();

    return 0;
}