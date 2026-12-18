#include "ComputerPlayer.h"
#include "Coordinate.h"
#include <cstdlib>

ComputerPlayer::ComputerPlayer() : Player("Computer") {
    difficulty = 1;
    resetTarget();
}

ComputerPlayer::ComputerPlayer(string n, int d) : Player(n) {
    setDifficulty(d);
    resetTarget();
}

ComputerPlayer::~ComputerPlayer() {
}

void ComputerPlayer::resetTarget() {
    firstRow = -1;
    firstCol = -1;
    lastRow = -1;
    lastCol = -1;
    direction = 0;
    lastHit = false;
}

void ComputerPlayer::setDifficulty(int d) {
    if (d == 2)
        difficulty = 2;
    else
        difficulty = 1;
}

void ComputerPlayer::placeShips() {
    board.randomPlace();
    resetTarget();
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

bool ComputerPlayer::canAttack(Board &enemy, int r,
                               int c) const {
    if (!enemy.inBounds(r, c))
        return false;

    if (enemy.alreadyAttacked(r, c))
        return false;

    return true;
}

bool ComputerPlayer::fire(Board &enemy, int r, int c) {
    Coordinate pos(r, c);

    cout << "Computer attacks " << pos << endl;

    return enemy.attack(r, c);
}

void ComputerPlayer::randomAttack(Board &enemy) {
    int size = enemy.getSize();
    int r, c;

    resetTarget();

    do {
        r = rand() % size;
        c = rand() % size;
    } while (!canAttack(enemy, r, c));

    if (fire(enemy, r, c)) {
        firstRow = r;
        firstCol = c;
        lastRow = r;
        lastCol = c;
        lastHit = true;
    }
}

void ComputerPlayer::targetAttack(Board &enemy) {
    if (direction == 0)
        searchAdjacent(enemy);
    else
        searchLine(enemy);
}

void ComputerPlayer::searchAdjacent(Board &enemy) {
    int rows[4] = {-1, 1, 0, 0};
    int cols[4] = {0, 0, -1, 1};
    int start = rand() % 4;

    for (int i = 0; i < 4; i++) {
        int dir = (start + i) % 4;

        int r = firstRow + rows[dir];
        int c = firstCol + cols[dir];

        if (!canAttack(enemy, r, c))
            continue;

        if (fire(enemy, r, c)) {
            lastRow = r;
            lastCol = c;

            if (r == firstRow)
                direction = 1;
            else
                direction = 2;
        }

        return;
    }

    resetTarget();
    randomAttack(enemy);
}

void ComputerPlayer::searchLine(Board &enemy) {
    int dr = 0;
    int dc = 0;

    if (direction == 1) {
        if (lastCol > firstCol)
            dc = 1;
        else
            dc = -1;
    }
    else {
        if (lastRow > firstRow)
            dr = 1;
        else
            dr = -1;
    }

    int r = lastRow + dr;
    int c = lastCol + dc;

    if (canAttack(enemy, r, c)) {
        if (fire(enemy, r, c)) {
            lastRow = r;
            lastCol = c;
        }

        return;
    }

    r = firstRow - dr;
    c = firstCol - dc;

    if (canAttack(enemy, r, c)) {
        if (fire(enemy, r, c)) {
            firstRow = r;
            firstCol = c;
        }

        return;
    }

    direction = 0;
    searchAdjacent(enemy);
}