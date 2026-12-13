#include "Ship.h"

Ship::Ship() {
    name = "";
    size = 0;
    hits = 0;
}

Ship::Ship(string n, int s) {
    name = n;
    size = s;
    hits = 0;
}

Ship::Ship(const Ship &obj) {
    name = obj.name;
    size = obj.size;
    hits = obj.hits;
}

Ship::~Ship() {
}

void Ship::setName(string n) {
    name = n;
}

void Ship::setSize(int s) {
    if (s > 0)
        size = s;
}

void Ship::addHit() {
    if (hits < size)
        hits++;
}

void Ship::reset() {
    hits = 0;
}

bool Ship::isSunk() const {
    return size > 0 && hits >= size;
}