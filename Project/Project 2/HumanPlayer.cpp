#include "HumanPlayer.h"
#include <cctype>
#include <limits>
#include <stdexcept>

HumanPlayer::HumanPlayer() : Player() {
}

HumanPlayer::HumanPlayer(string n) : Player(n) {
}

HumanPlayer::~HumanPlayer() {
}

void HumanPlayer::placeShips() {
    int choice;

    do {
        cout << "\n1. Manual ship placement" << endl;
        cout << "2. Random ship placement" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            if (cin.eof())
                throw runtime_error("Ship placement cancelled.");

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        if (choice != 1 && choice != 2)
            cout << "Invalid choice." << endl;

    } while (choice != 1 && choice != 2);

    if (choice == 1)
        manualPlace();
    else
        board.randomPlace();
}

void HumanPlayer::manualPlace() {
    string names[5] = {
        "Carrier", "Battleship", "Cruiser",
        "Submarine", "Destroyer"
    };

    int sizes[5] = {5, 4, 3, 3, 2};

    board.reset();

    for (int i = 0; i < 5; i++) {
        bool placed = false;

        while (!placed) {
            char row, dir;
            int col;

            board.display(false);

            cout << "\nPlacing " << names[i];
            cout << " (" << sizes[i] << " spaces)" << endl;
            cout << "Ships placed: " << i << "/5" << endl;

            cout << "Enter row (A-J): ";
            if (!(cin >> row))
                throw runtime_error("Ship placement cancelled.");

            row = toupper(row);

            if (row < 'A' || row > 'J') {
                cout << "Invalid row." << endl;
                continue;
            }

            cout << "Enter column (1-10): ";
            if (!(cin >> col)) {
                if (cin.eof())
                    throw runtime_error("Ship placement cancelled.");

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid column." << endl;
                continue;
            }

            if (col < 1 || col > 10) {
                cout << "Invalid column." << endl;
                continue;
            }

            cout << "Horizontal or vertical (H/V): ";
            if (!(cin >> dir))
                throw runtime_error("Ship placement cancelled.");

            dir = toupper(dir);

            if (dir != 'H' && dir != 'V') {
                cout << "Invalid direction." << endl;
                continue;
            }

            placed = board.placeShip(row - 'A', col - 1,
                                     i, dir == 'H');

            if (!placed)
                cout << "Invalid placement. Try again." << endl;
            else
                cout << names[i] << " successfully placed." << endl;
        }
    }

    board.display(false);
    cout << "\nAll ships successfully placed." << endl;
}

bool HumanPlayer::takeTurn(Board &enemy) {
    char row;
    int col;
    bool valid = false;

    cout << "\n" << getName() << "'s turn" << endl;

    cout << "\nYour Board" << endl;
    board.display(false);
    board.showShips();

    cout << "\nEnemy Board" << endl;
    enemy.display(true);

    cout << "\nYour Battle Statistics" << endl;
    enemy.showSummary();

    cout << "\nYour ships remaining: "
         << board.getShipsRemaining() << "/5" << endl;

    cout << "Your remaining ship health: "
         << board.getRemainingHealth() << "/17" << endl;

    while (!valid) {
        cout << "\nEnter row (A-J) to attack." << endl;
        cout << "Enter L to view attack history." << endl;
        cout << "Enter S to view battle summary." << endl;
        cout << "Enter Q to quit." << endl;
        cout << "Choice: ";

        if (!(cin >> row))
            return false;

        row = toupper(row);

        if (row == 'Q')
            return false;

        if (row == 'L') {
            enemy.showHistory();
            continue;
        }

        if (row == 'S') {
            enemy.showSummary();
            continue;
        }

        if (row < 'A' || row > 'J') {
            cout << "Invalid row." << endl;
            continue;
        }

        cout << "Enter column (1-10): ";
        if (!(cin >> col)) {
            if (cin.eof())
                return false;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid column." << endl;
            continue;
        }

        int r = row - 'A';
        int c = col - 1;

        if (!enemy.inBounds(r, c)) {
            cout << "Invalid coordinates." << endl;
        }
        else if (enemy.alreadyAttacked(r, c)) {
            cout << "Position already attacked." << endl;
        }
        else {
            enemy.attack(r, c);
            valid = true;
        }
    }

    return true;
}