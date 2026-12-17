#ifndef STATS_H
#define STATS_H

#include <string>
using namespace std;

class Stats {
private:
    string name;
    int wins;
    int losses;
    int hits;
    int misses;

public:
    Stats();
    Stats(string);
    ~Stats();

    void addGame(bool, int, int);
    void display() const;

    void save() const;
    void load();

    string getName() const { return name; }
    int getWins() const { return wins; }
    int getLosses() const { return losses; }
    int getHits() const { return hits; }
    int getMisses() const { return misses; }
    int getGames() const { return wins + losses; }

    float getAccuracy() const;
    float getWinRate() const;
};

#endif