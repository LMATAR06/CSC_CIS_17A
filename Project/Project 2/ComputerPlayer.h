#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"

class ComputerPlayer : public Player {
private:
    int difficulty;
    int firstRow;
    int firstCol;
    int lastRow;
    int lastCol;
    int direction;
    bool lastHit;

    void resetTarget();
    void randomAttack(Board &);
    void targetAttack(Board &);
    void searchAdjacent(Board &);
    void searchLine(Board &);
    bool canAttack(Board &, int, int) const;
    bool fire(Board &, int, int);

public:
    ComputerPlayer();
    ComputerPlayer(string, int);
    ~ComputerPlayer();

    void setDifficulty(int);
    int getDifficulty() const { return difficulty; }

    void placeShips() override;
    bool takeTurn(Board &) override;
};

#endif