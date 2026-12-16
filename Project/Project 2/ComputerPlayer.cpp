#include "ComputerPlayer.h"
#include "Coordinate.h"
#include <cstdlib>

ComputerPlayer::ComputerPlayer() : Player("Computer") {
    difficulty = 1;
    lastRow = -1;
    lastCol = -1;
    lastHit = false;
}

ComputerPlayer::ComputerPlayer(string n, int d) : Player(n) {
    setDifficulty(d);
    lastRow = -1;
    lastCol = -1;
    lastHit = false;
}

ComputerPlayer::~ComputerPlayer() {
}

void ComputerPlayer::setDifficulty(int d) {
    if (d == 2)
        difficulty = 2;
    else
        difficulty = 1;
}

void ComputerPlayer::placeShips() {
    board.randomPlace();
    lastRow = -1;
    lastCol = -1;
    lastHit = false;
}

bool ComputerPlayer::takeTurn(Board &enemy) {
    cout << "\n" << getName() << "'s turn" << endl;

    if (enemy.allSunk())
        return true;

    if (difficulty == 2 && lastHit)
        targetAttack(enemy);
    else
        randomAttack(enemy);

    return true;
}

void ComputerPlayer::randomAttack(Board &enemy) {
    int size = enemy.getSize();
    Coordinate pos;

    do {
        pos.setRow(rand() % size);
        pos.setCol(rand() % size);
    } while (enemy.alreadyAttacked(pos.getRow(),
                                  pos.getCol()));

    cout << "Computer attacks " << pos << endl;

    lastHit = enemy.attack(pos.getRow(), pos.getCol());
    lastRow = pos.getRow();
    lastCol = pos.getCol();
}

void ComputerPlayer::targetAttack(Board &enemy) {
    int rows[4] = {-1, 1, 0, 0};
    int cols[4] = {0, 0, -1, 1};

    int start = rand() % 4;

    for (int i = 0; i < 4; i++) {
        int dir = (start + i) % 4;

        Coordinate pos(lastRow + rows[dir],
                       lastCol + cols[dir]);

        int r = pos.getRow();
        int c = pos.getCol();

        if (enemy.inBounds(r, c) &&
            !enemy.alreadyAttacked(r, c)) {

            cout << "Computer attacks " << pos << endl;

            if (enemy.attack(r, c)) {
                lastHit = true;
                lastRow = r;
                lastCol = c;
            }

            return;
        }
    }

    lastHit = false;
    randomAttack(enemy);
}