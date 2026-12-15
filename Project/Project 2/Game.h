#ifndef GAME_H
#define GAME_H

#include "HumanPlayer.h"
#include "ComputerPlayer.h"

class Game {
private:
    Player *p1;
    Player *p2;

    int mode;
    int turns;
    bool finished;

    void menu();
    void setup();
    void play();
    void results();
    void rules();
    void cleanup();

public:
    Game();
    ~Game();

    void run();
};

#endif