#include "Coordinate.h"

Coordinate::Coordinate() {
    row = 0;
    col = 0;
}

Coordinate::Coordinate(int r, int c) {
    row = r;
    col = c;
}

void Coordinate::setRow(int r) {
    row = r;
}

void Coordinate::setCol(int c) {
    col = c;
}

bool Coordinate::operator==(const Coordinate &obj) const {
    return row == obj.row && col == obj.col;
}

bool Coordinate::operator!=(const Coordinate &obj) const {
    return !(*this == obj);
}

ostream &operator<<(ostream &out, const Coordinate &obj) {
    out << static_cast<char>('A' + obj.row)
        << obj.col + 1;
    return out;
}