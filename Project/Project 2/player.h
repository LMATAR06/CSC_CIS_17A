#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Board.h"
using namespace std;

class Player {
private:
    string name;

protected:
    Board board;
    int wins;
    int losses;

public:
    Player();
    Player(string);
    virtual ~Player();

    void setName(string);
    string getName() const { return name; }

    int getWins() const { return wins; }
    int getLosses() const { return losses; }

    void addWin();
    void addLoss();

    Board &getBoard();
    void resetBoard();

    virtual void placeShips() = 0;
    virtual bool takeTurn(Board &) = 0;
};

#endif