#include "ComputerPlayer.h"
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

void ComputerPlayer::takeTurn(Board &enemy) {
    cout << "\n" << getName() << "'s turn" << endl;

    if (enemy.allSunk())
        return;

    if (difficulty == 2 && lastHit)
        targetAttack(enemy);
    else
        randomAttack(enemy);
}

void ComputerPlayer::randomAttack(Board &enemy) {
    int r, c;
    int size = enemy.getSize();

    do {
        r = rand() % size;
        c = rand() % size;
    } while (enemy.alreadyAttacked(r, c));

    cout << "Computer attacks "
         << char('A' + r) << c + 1 << endl;

    lastHit = enemy.attack(r, c);
    lastRow = r;
    lastCol = c;
}

void ComputerPlayer::targetAttack(Board &enemy) {
    int rows[4] = {-1, 1, 0, 0};
    int cols[4] = {0, 0, -1, 1};

    int start = rand() % 4;

    for (int i = 0; i < 4; i++) {
        int dir = (start + i) % 4;

        int r = lastRow + rows[dir];
        int c = lastCol + cols[dir];

        if (enemy.inBounds(r, c) &&
            !enemy.alreadyAttacked(r, c)) {

            cout << "Computer attacks "
                 << char('A' + r) << c + 1 << endl;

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