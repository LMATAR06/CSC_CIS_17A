#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"

class ComputerPlayer : public Player {
private:
    int difficulty;
    int lastRow;
    int lastCol;
    bool lastHit;

    void randomAttack(Board &);
    void targetAttack(Board &);

public:
    ComputerPlayer();
    ComputerPlayer(string, int);
    ~ComputerPlayer();

    void setDifficulty(int);
    int getDifficulty() const { return difficulty; }

    void placeShips() override;
    void takeTurn(Board &) override;
};

#endif