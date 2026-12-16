#include "HumanPlayer.h"
#include <cctype>
#include <limits>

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

            cout << "Enter row (A-J): ";
            cin >> row;

            cout << "Enter column (1-10): ";
            if (!(cin >> col)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid column." << endl;
                continue;
            }

            cout << "Horizontal or vertical (H/V): ";
            cin >> dir;

            row = toupper(row);
            dir = toupper(dir);

            if (dir != 'H' && dir != 'V') {
                cout << "Invalid direction." << endl;
                continue;
            }

            placed = board.placeShip(row - 'A', col - 1,
                                     i, dir == 'H');

            if (!placed)
                cout << "Invalid placement. Try again." << endl;
        }
    }

    board.display(false);
}

bool HumanPlayer::takeTurn(Board &enemy) {
    char row;
    int col;
    bool valid = false;

    cout << "\n" << getName() << "'s turn" << endl;

    cout << "\nYour Board" << endl;
    board.display(false);

    cout << "\nEnemy Board" << endl;
    enemy.display(true);

    while (!valid) {
        cout << "\nEnter row (A-J) or Q to quit: ";

        if (!(cin >> row))
            return false;

        row = toupper(row);

        if (row == 'Q')
            return false;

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