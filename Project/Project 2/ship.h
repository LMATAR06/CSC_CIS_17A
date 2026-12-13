#ifndef SHIP_H
#define SHIP_H

#include <string>
using namespace std;

class Ship {
private:
    string name;
    int size;
    int hits;

public:
    Ship();
    Ship(string, int);
    Ship(const Ship &);
    ~Ship();

    void setName(string);
    void setSize(int);
    void addHit();
    void reset();

    string getName() const { return name; }
    int getSize() const { return size; }
    int getHits() const { return hits; }

    bool isSunk() const;
};

#endif