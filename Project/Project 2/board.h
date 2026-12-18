#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include "Ship.h"
#include "Coordinate.h"
#include "History.h"
using namespace std;

class Board {
private:
    static const int SIZE = 10;
    static const int NUM_SHIPS = 5;

    char grid[SIZE][SIZE];
    int shipMap[SIZE][SIZE];
    Ship ships[NUM_SHIPS];
    History<Coordinate> attacks;

    int hits;
    int misses;

public:
    Board();
    ~Board();

    void reset();
    void initShips();
    void display(bool) const;

    bool inBounds(int, int) const;
    bool canPlace(int, int, int, bool) const;
    bool placeShip(int, int, int, bool);
    void randomPlace();

    bool alreadyAttacked(int, int) const;
    bool attack(int, int);
    bool allSunk() const;

    int getHits() const { return hits; }
    int getMisses() const { return misses; }
    int getSize() const { return SIZE; }

    int getTotalShots() const;
    int getShipsRemaining() const;
    int getShipsSunk() const;
    int getRemainingHealth() const;

    float getAccuracy() const;
    void showShips() const;
    void showHistory() const;
    void showSummary() const;
};

#endif