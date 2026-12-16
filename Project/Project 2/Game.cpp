#include "Game.h"
#include <limits>

void nextPlayer(string name) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < 50; i++)
        cout << endl;

    cout << "Pass the computer to " << name << "." << endl;
    cout << "Press Enter when ready.";
    cin.get();
}

Game::Game() {
    p1 = nullptr;
    p2 = nullptr;
    mode = 0;
    turns = 0;
    finished = false;
}

Game::~Game() {
    cleanup();
}

void Game::run() {
    int choice = 0;

    do {
        menu();

        if (!(cin >> choice)) {
            if (cin.eof())
                return;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                mode = 1;
                setup();
                play();

                if (finished)
                    results();

                cleanup();
                break;

            case 2:
                mode = 2;
                setup();
                play();

                if (finished)
                    results();

                cleanup();
                break;

            case 3:
                rules();
                break;

            case 4:
                cout << "Thanks for playing!" << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while (choice != 4);
}

void Game::menu() {
    cout << "\n========================" << endl;
    cout << "       BATTLESHIP" << endl;
    cout << "========================" << endl;
    cout << "1. Single Player" << endl;
    cout << "2. Two Players" << endl;
    cout << "3. Rules" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter choice: ";
}

void Game::setup() {
    string name;
    int diff;

    turns = 0;
    finished = false;

    cout << "Enter player 1 name: ";
    cin >> name;

    p1 = new HumanPlayer(name);

    if (mode == 1) {
        do {
            cout << "\n1. Easy" << endl;
            cout << "2. Hard" << endl;
            cout << "Select difficulty: ";

            if (!(cin >> diff)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                diff = 0;
            }

            if (diff != 1 && diff != 2)
                cout << "Invalid difficulty." << endl;

        } while (diff != 1 && diff != 2);

        p2 = new ComputerPlayer("Computer", diff);
    }
    else {
        cout << "Enter player 2 name: ";
        cin >> name;

        p2 = new HumanPlayer(name);
    }

    if (mode == 2)
        nextPlayer(p1->getName());

    cout << "\n" << p1->getName()
         << ", place your ships." << endl;

    p1->placeShips();

    if (mode == 2) {
        nextPlayer(p2->getName());

        cout << p2->getName()
             << ", place your ships." << endl;
    }

    p2->placeShips();
}

void Game::play() {
    while (!finished) {
        turns++;

        if (mode == 2)
            nextPlayer(p1->getName());

        cout << "\nRound " << turns << endl;

        if (!p1->takeTurn(p2->getBoard())) {
            cout << "\nGame ended. Returning to menu." << endl;
            return;
        }

        if (p2->getBoard().allSunk()) {
            finished = true;
            break;
        }

        if (mode == 2)
            nextPlayer(p2->getName());

        if (!p2->takeTurn(p1->getBoard())) {
            cout << "\nGame ended. Returning to menu." << endl;
            return;
        }

        if (p1->getBoard().allSunk()) {
            finished = true;
            break;
        }
    }
}

void Game::results() {
    Player *winner;
    Player *loser;

    if (p2->getBoard().allSunk()) {
        winner = p1;
        loser = p2;
    }
    else {
        winner = p2;
        loser = p1;
    }

    winner->addWin();
    loser->addLoss();

    cout << "\n========================" << endl;
    cout << "        GAME OVER" << endl;
    cout << "========================" << endl;

    cout << "Winner: " << winner->getName() << endl;
    cout << "Rounds played: " << turns << endl;

    cout << "\n" << p1->getName()
         << " Statistics" << endl;

    cout << "Hits: " << p2->getBoard().getHits() << endl;
    cout << "Misses: " << p2->getBoard().getMisses() << endl;
    cout << "Accuracy: "
         << p2->getBoard().getAccuracy() << "%" << endl;

    cout << "\n" << p2->getName()
         << " Statistics" << endl;

    cout << "Hits: " << p1->getBoard().getHits() << endl;
    cout << "Misses: " << p1->getBoard().getMisses() << endl;
    cout << "Accuracy: "
         << p1->getBoard().getAccuracy() << "%" << endl;
}

void Game::rules() {
    cout << "\nBATTLESHIP RULES" << endl;
    cout << "Each player has five ships." << endl;
    cout << "Ships are placed on a 10x10 board." << endl;
    cout << "Players take turns attacking positions." << endl;
    cout << "Sink all enemy ships to win." << endl;
    cout << "Enter Q during your turn to quit." << endl;

    cout << "\nBoard Symbols:" << endl;
    cout << "~ = Water" << endl;
    cout << "S = Ship" << endl;
    cout << "X = Hit" << endl;
    cout << "O = Miss" << endl;
}

void Game::cleanup() {
    delete p1;
    delete p2;

    p1 = nullptr;
    p2 = nullptr;
}