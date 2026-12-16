#ifndef COORDINATE_H
#define COORDINATE_H

#include <iostream>
using namespace std;

class Coordinate {
private:
    int row;
    int col;

public:
    Coordinate();
    Coordinate(int, int);

    int getRow() const { return row; }
    int getCol() const { return col; }

    void setRow(int);
    void setCol(int);

    bool operator==(const Coordinate &) const;
    bool operator!=(const Coordinate &) const;

    friend ostream &operator<<(ostream &,
                               const Coordinate &);
};

#endif