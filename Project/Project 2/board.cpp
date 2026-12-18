#include "Board.h"
#include <cstdlib>
#include <iomanip>

Board::Board() {
    reset();
}

Board::~Board() {
}

void Board::reset() {
    hits = 0;
    misses = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = '~';
            shipMap[i][j] = -1;
        }
    }

    initShips();
}

void Board::initShips() {
    ships[0] = Ship("Carrier", 5);
    ships[1] = Ship("Battleship", 4);
    ships[2] = Ship("Cruiser", 3);
    ships[3] = Ship("Submarine", 3);
    ships[4] = Ship("Destroyer", 2);
}

void Board::display(bool hide) const {
    cout << "\n   ";

    for (int i = 0; i < SIZE; i++) {
        cout << setw(3) << i + 1;
    }

    cout << endl;

    for (int i = 0; i < SIZE; i++) {
        cout << setw(3) << char('A' + i);

        for (int j = 0; j < SIZE; j++) {
            char ch = grid[i][j];

            if (hide && ch == 'S')
                ch = '~';

            cout << setw(3) << ch;
        }

        cout << endl;
    }
}

bool Board::inBounds(int r, int c) const {
    return r >= 0 && r < SIZE &&
           c >= 0 && c < SIZE;
}

bool Board::canPlace(int r, int c, int len,
                     bool hor) const {
    if (len <= 0 || len > SIZE)
        return false;

    for (int i = 0; i < len; i++) {
        int row = r;
        int col = c;

        if (hor)
            col += i;
        else
            row += i;

        if (!inBounds(row, col))
            return false;

        if (grid[row][col] != '~')
            return false;
    }

    return true;
}

bool Board::placeShip(int r, int c, int id,
                      bool hor) {
    if (id < 0 || id >= NUM_SHIPS)
        return false;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (shipMap[i][j] == id)
                return false;
        }
    }

    int len = ships[id].getSize();

    if (!canPlace(r, c, len, hor))
        return false;

    for (int i = 0; i < len; i++) {
        int row = r;
        int col = c;

        if (hor)
            col += i;
        else
            row += i;

        grid[row][col] = 'S';
        shipMap[row][col] = id;
    }

    return true;
}

void Board::randomPlace() {
    reset();

    for (int i = 0; i < NUM_SHIPS; i++) {
        bool placed = false;

        while (!placed) {
            int r = rand() % SIZE;
            int c = rand() % SIZE;
            bool hor = rand() % 2;

            placed = placeShip(r, c, i, hor);
        }
    }
}

bool Board::alreadyAttacked(int r, int c) const {
    if (!inBounds(r, c))
        return false;

    return attacks.contains(Coordinate(r, c));
}

bool Board::attack(int r, int c) {
    if (!inBounds(r, c))
        return false;

    if (alreadyAttacked(r, c))
        return false;

    attacks.add(Coordinate(r, c));

    int id = shipMap[r][c];

    if (id != -1) {
        grid[r][c] = 'X';
        ships[id].addHit();
        hits++;

        cout << "Hit!" << endl;

        if (ships[id].isSunk()) {
            cout << ships[id].getName()
                 << " has been sunk!" << endl;
        }

        return true;
    }

    grid[r][c] = 'O';
    misses++;

    cout << "Miss!" << endl;

    return false;
}

bool Board::allSunk() const {
    for (int i = 0; i < NUM_SHIPS; i++) {
        if (!ships[i].isSunk())
            return false;
    }

    return true;
}

float Board::getAccuracy() const {
    int total = hits + misses;

    if (total == 0)
        return 0.0f;

    return static_cast<float>(hits) / total * 100;
}

void Board::showShips() const {
    cout << "\nShip Status" << endl;

    for (int i = 0; i < NUM_SHIPS; i++) {
        cout << ships[i].getName() << ": ";

        if (ships[i].isSunk())
            cout << "Sunk";
        else
            cout << "Active";

        cout << endl;
    }
}

int Board::getTotalShots() const {
    return hits + misses;
}

int Board::getShipsRemaining() const {
    int count = 0;

    for (int i = 0; i < NUM_SHIPS; i++) {
        if (!ships[i].isSunk())
            count++;
    }
    return count;
}

int Board::getShipsSunk() const {
    return NUM_SHIPS - getShipsRemaining();
}

int Board::getRemainingHealth() const {
    int health = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 'S')
                health++;
        }
    }
    return health;
}

void Board::showHistory() const {
    cout << "\nAttack History" << endl;

    if (attacks.isEmpty()) {
        cout << "No attacks recorded." << endl;
        return;
    }

    cout << left << setw(8) << "Shot"
         << setw(12) << "Coordinate"
         << "Result" << endl;

    for (int i = 0; i < attacks.getSize(); i++) {
        Coordinate pos = attacks.getItem(i);
        int r = pos.getRow();
        int c = pos.getCol();

        cout << setw(8) << i + 1;
        cout << pos << "\t    ";

        if (grid[r][c] == 'X')
            cout << "Hit";
        else
            cout << "Miss";

        cout << endl;
    }

    cout << right;
    cout << "Total shots: " << getTotalShots() << endl;
}

void Board::showSummary() const {
    cout << "\nBattle Summary" << endl;
    cout << "Total shots: " << getTotalShots() << endl;
    cout << "Hits: " << hits << endl;
    cout << "Misses: " << misses << endl;

    cout << fixed << setprecision(2);
    cout << "Accuracy: " << getAccuracy() << "%" << endl;
    cout << defaultfloat << setprecision(6);

    cout << "Ships sunk: " << getShipsSunk() << endl;
    cout << "Ships remaining: " << getShipsRemaining() << endl;
    cout << "Remaining ship health: "
         << getRemainingHealth() << "/17" << endl;
}