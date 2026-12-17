#ifndef GAME_H
#define GAME_H

#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "Stats.h"

class Game {
private:
    Player *p1;
    Player *p2;

    Stats &stats1;
    Stats &stats2;

    int mode;
    int turns;
    bool finished;

    void menu();
    void setup();
    void play();
    void results();
    void rules();
    void cleanup();

    void saveStats();
    void viewStats();
    bool validName(string) const;

public:
    Game(Stats &, Stats &);
    ~Game();

    void run();
};

#endif