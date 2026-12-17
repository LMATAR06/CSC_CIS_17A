#include "Stats.h"
#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
    try {
        Stats s("TestPlayer");

        s.addGame(true, 17, 8);
        s.addGame(false, 10, 15);

        s.display();
        s.save();

        cout << "\nLoading saved statistics..." << endl;

        Stats loaded("TestPlayer");
        loaded.load();
        loaded.display();

        cout << "\nTesting exception handling..." << endl;

        loaded.addGame(true, -5, 10);
    }
    catch (const exception &e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}