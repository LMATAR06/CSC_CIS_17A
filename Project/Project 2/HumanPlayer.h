#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

class HumanPlayer : public Player {
private:
    void manualPlace();

public:
    HumanPlayer();
    HumanPlayer(string);
    ~HumanPlayer();

    void placeShips() override;
    bool takeTurn(Board &) override;
};

#endif