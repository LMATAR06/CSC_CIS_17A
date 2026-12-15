#include <iostream>
#include <cstdlib>
#include <ctime>
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
using namespace std;

int main() {
    srand(time(0));

    HumanPlayer human("Luke");
    ComputerPlayer cpu("Computer", 2);

    Player *p1 = &human;
    Player *p2 = &cpu;

    cout << "Player: " << p1->getName() << endl;
    cout << "Opponent: " << p2->getName() << endl;
    cout << "Difficulty: " << cpu.getDifficulty() << endl;

    p1->placeShips();
    p2->placeShips();

    cout << "\nPlayer board:" << endl;
    p1->getBoard().display(false);

    p1->takeTurn(p2->getBoard());
    p2->takeTurn(p1->getBoard());

    cout << "\nPlayer board after attack:" << endl;
    p1->getBoard().display(false);

    return 0;
}