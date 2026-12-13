#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 10;
const int SHIPS = 5;
const char SCORE[] = "scores.dat";

struct Ship {
    char name[20];
    int size;
    int hits;
};

struct Player {
    char name[30];
    char **board;
    char **shots;
    Ship *fleet;
};

struct Game {
    Player human;
    Player comp;
};

struct Stats {
    char name[30];
    int wins;
    int losses;
};

// Function declarations
int getNum(int low, int high);
void getName(char name[]);
void makeGrid(char **&grid);
void freeGrid(char **&grid);
void initFleet(Ship *fleet);
void initPlay(Player &p, const char name[]);
void freePlay(Player &p);
void initGame(Game &g, const char name[]);
void freeGame(Game &g);
void showGrid(char **grid, bool hidden);
void showGame(const Game &g);
bool fits(const Player &p, int row, int col, int len, bool vert);
void putShip(Player &p, int row, int col, int len, bool vert, int id);
void placeAll(Player &p);
int shipAt(const Player &p, int row, int col);
void addHit(Ship *ship);
bool sunkShip(Ship ship);
bool allSunk(const Player &p);
void attack(Player &def, Player &atk, int row, int col);
void turnComp(Game &g);
bool turnHuman(Game &g);
Stats loadStats(const char name[]);
bool saveStats(const Stats &s);
void showStats(const Stats &s);
void playGame(Game &g, Stats &s);

// Reads a whole line so bad input does not break cin.
int getNum(int low, int high) {
    string line;
    int num;
    char extra;
    while (true) {
        if (!getline(cin, line)) return -1;
        stringstream ss(line);
        if ((ss >> num) && !(ss >> extra) && num >= low && num <= high)
            return num;
        cout << "Enter a number from " << low << " to " << high << ": ";
    }
}

// Use a string for input, then copy it into a C-string.
void getName(char name[]) {
    string text;
    cout << "Your name: ";
    if (!getline(cin, text) || text.empty()) text = "Player";
    strncpy(name, text.c_str(), 29);
    name[29] = '\0';
}

// Each row is separately allocated on the heap.
void makeGrid(char **&grid) {
    grid = new char*[SIZE];
    for (int r = 0; r < SIZE; r++) {
        *(grid + r) = new char[SIZE];
        for (int c = 0; c < SIZE; c++)
            *(*(grid + r) + c) = '.';
    }
}

void freeGrid(char **&grid) {
    if (grid == nullptr) return;
    for (int r = 0; r < SIZE; r++)
        delete[] *(grid + r);
    delete[] grid;
    grid = nullptr;
}

void initFleet(Ship *fleet) {
    const char *names[SHIPS] = {"Carrier", "Battleship", "Destroyer",
                                "Submarine", "Patrol Boat"};
    const int lens[SHIPS] = {5, 4, 3, 3, 2};
    for (int i = 0; i < SHIPS; i++) {
        strcpy((fleet + i)->name, names[i]);
        (fleet + i)->size = lens[i];
        (fleet + i)->hits = 0;
    }
}

void initPlay(Player &p, const char name[]) {
    strncpy(p.name, name, 29);
    p.name[29] = '\0';
    makeGrid(p.board);
    makeGrid(p.shots);
    p.fleet = new Ship[SHIPS];
    initFleet(p.fleet);
}

void freePlay(Player &p) {
    freeGrid(p.board);
    freeGrid(p.shots);
    delete[] p.fleet;
    p.fleet = nullptr;
}

void initGame(Game &g, const char name[]) {
    initPlay(g.human, name);
    initPlay(g.comp, "Computer");
    placeAll(g.human);
    placeAll(g.comp);
}

void freeGame(Game &g) {
    freePlay(g.human);
    freePlay(g.comp);
}

void showGrid(char **grid, bool hidden) {
    cout << "     1  2  3  4  5  6  7  8  9 10\n";
    for (int r = 0; r < SIZE; r++) {
        cout << " " << char('A' + r) << "  ";
        for (int c = 0; c < SIZE; c++) {
            char cell = grid[r][c];
            if (cell >= '0' && cell < '0' + SHIPS)
                cell = hidden ? '.' : 'S';
            cout << " " << cell << " ";
        }
        cout << '\n';
    }
}

void showGame(const Game &g) {
    cout << "\nYOUR BOARD (S = ship, X = hit, O = miss)\n";
    showGrid(g.human.board, false);
    cout << "\nYOUR ATTACKS (. = unknown, X = hit, O = miss)\n";
    showGrid(g.human.shots, true);
}

bool fits(const Player &p, int row, int col, int len, bool vert) {
    if (vert && row + len > SIZE) return false;
    if (!vert && col + len > SIZE) return false;
    for (int i = 0; i < len; i++) {
        int r = row + (vert ? i : 0);
        int c = col + (vert ? 0 : i);
        if (p.board[r][c] != '.') return false;
    }
    return true;
}

void putShip(Player &p, int row, int col, int len, bool vert, int id) {
    for (int i = 0; i < len; i++) {
        int r = row + (vert ? i : 0);
        int c = col + (vert ? 0 : i);
        p.board[r][c] = char('0' + id);
    }
}

void placeAll(Player &p) {
    for (int i = 0; i < SHIPS; i++) {
        int row, col;
        bool vert;
        do {
            row = rand() % SIZE;
            col = rand() % SIZE;
            vert = rand() % 2;
        } while (!fits(p, row, col, (p.fleet + i)->size, vert));
        putShip(p, row, col, (p.fleet + i)->size, vert, i);
    }
}

int shipAt(const Player &p, int row, int col) {
    char cell = p.board[row][col];
    if (cell >= '0' && cell < '0' + SHIPS)
        return cell - '0';
    return -1;
}

// This function receives a pointer to a structure.
void addHit(Ship *ship) {
    ship->hits++;
}

// This function receives a structure by value.
bool sunkShip(Ship ship) {
    return ship.hits == ship.size;
}

bool allSunk(const Player &p) {
    for (int i = 0; i < SHIPS; i++) {
        if (!sunkShip(*(p.fleet + i))) return false;
    }
    return true;
}

void attack(Player &def, Player &atk, int row, int col) {
    int id = shipAt(def, row, col);
    if (id >= 0) {
        atk.shots[row][col] = 'X';
        def.board[row][col] = 'X';
        addHit(def.fleet + id);
        cout << "HIT!\n";
        if (sunkShip(*(def.fleet + id)))
            cout << def.name << "'s " << (def.fleet + id)->name
                 << " has sunk!\n";
    } else {
        atk.shots[row][col] = 'O';
        def.board[row][col] = 'O';
        cout << "MISS!\n";
    }
}

void turnComp(Game &g) {
    int row, col;
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (g.comp.shots[row][col] != '.');
    cout << "Computer attacks " << char('A' + row) << col + 1 << ": ";
    attack(g.human, g.comp, row, col);
}

// Returns false when input ends
bool turnHuman(Game &g) {
    int row, col;
    while (true) {
        cout << "Choose row (1=A, ..., 10=J): ";
        row = getNum(1, 10);
        if (row == -1) return false;
        cout << "Choose column (1-10): ";
        col = getNum(1, 10);
        if (col == -1) return false;
        row--;
        col--;
        if (g.human.shots[row][col] == '.') break;
        cout << "You already attacked that square. Try again.\n";
    }
    cout << "You attack " << char('A' + row) << col + 1 << ": ";
    attack(g.comp, g.human, row, col);
    return true;
}

// Reads a binary record and returns a structure by value.
Stats loadStats(const char name[]) {
    Stats s = {};
    strncpy(s.name, name, 29);
    s.name[29] = '\0';
    fstream file(SCORE, ios::in | ios::binary);
    if (!file) return s;
    Stats temp;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(temp))) {
        temp.name[29] = '\0';
        if (strcmp(temp.name, s.name) == 0 &&
            temp.wins >= 0 && temp.losses >= 0) {
            s.wins = temp.wins;
            s.losses = temp.losses;
            break;
        }
    }
    file.close();
    return s;
}

// Updates an existing record, or adds a new one.
bool saveStats(const Stats &s) {
    fstream file(SCORE, ios::in | ios::out | ios::binary);
    if (file) {
        Stats temp;
        while (true) {
            streampos pos = file.tellg();
            if (!file.read(reinterpret_cast<char*>(&temp), sizeof(temp))) break;
            temp.name[29] = '\0';
            if (strcmp(temp.name, s.name) == 0) {
                file.clear();
                file.seekp(pos);
                file.write(reinterpret_cast<const char*>(&s), sizeof(s));
                bool ok = bool(file);
                file.close();
                return ok;
            }
        }
        file.close();
    }
    fstream out(SCORE, ios::out | ios::app | ios::binary);
    if (!out) return false;
    out.write(reinterpret_cast<const char*>(&s), sizeof(s));
    bool ok = bool(out);
    out.close();
    return ok;
}

void showStats(const Stats &s) {
    cout << "\nStatistics for " << s.name << '\n';
    cout << "Wins: " << s.wins << "  Losses: " << s.losses << '\n';
    cout << "Games played: " << s.wins + s.losses << '\n';
}

void playGame(Game &g, Stats &s) {
    while (true) {
        showGame(g);
        cout << "\n1. Attack\n2. Return to menu (end game)\nChoice: ";
        int choice = getNum(1, 2);
        if (choice != 1) return;
        if (!turnHuman(g)) return;
        if (allSunk(g.comp)) {
            cout << "\nYOU WIN!\n";
            s.wins++;
            if (!saveStats(s)) cout << "Could not save statistics.\n";
            return;
        }
        cout << "\nComputer's turn\n";
        turnComp(g);
        if (allSunk(g.human)) {
            cout << "\nCOMPUTER WINS!\n";
            s.losses++;
            if (!saveStats(s)) cout << "Could not save statistics.\n";
            return;
        }
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    char name[30];
    cout << "========= BATTLESHIP =========\n";
    getName(name);
    Stats stats = loadStats(name);

    while (true) {
        cout << "\n1. New game\n2. View statistics\n3. Exit\nChoice: ";
        int choice = getNum(1, 3);
        if (choice == 3 || choice == -1) break;
        if (choice == 2) {
            showStats(stats);
        } else {
            // Dynamic allocation of one structure.
            Game *game = new Game{};
            initGame(*game, name);
            playGame(*game, stats);
            freeGame(*game);
            delete game;
        }
    }
    cout << "Thanks for playing.\n";
    return 0;
}