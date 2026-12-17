#include "Stats.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>

Stats::Stats() {
    name = "Player";
    wins = 0;
    losses = 0;
    hits = 0;
    misses = 0;
}

Stats::Stats(string n) {
    name = n;
    wins = 0;
    losses = 0;
    hits = 0;
    misses = 0;
}

Stats::~Stats() {
}

void Stats::addGame(bool won, int h, int m) {
    if (h < 0 || m < 0)
        throw invalid_argument("Invalid game statistics.");

    if (won)
        wins++;
    else
        losses++;

    hits += h;
    misses += m;
}

float Stats::getAccuracy() const {
    int total = hits + misses;

    if (total == 0)
        return 0.0f;

    return static_cast<float>(hits) / total * 100;
}

float Stats::getWinRate() const {
    int games = getGames();

    if (games == 0)
        return 0.0f;

    return static_cast<float>(wins) / games * 100;
}

void Stats::display() const {
    cout << "\nStatistics for " << name << endl;
    cout << "Games Played: " << getGames() << endl;
    cout << "Wins: " << wins << endl;
    cout << "Losses: " << losses << endl;
    cout << "Total Hits: " << hits << endl;
    cout << "Total Misses: " << misses << endl;

    cout << fixed << setprecision(2);
    cout << "Accuracy: " << getAccuracy() << "%" << endl;
    cout << "Win Rate: " << getWinRate() << "%" << endl;
    cout << defaultfloat << setprecision(6);
}

void Stats::save() const {
    string file = name + "_stats.txt";

    ofstream out(file.c_str());

    if (!out)
        throw runtime_error("Unable to save statistics.");

    out << wins << endl;
    out << losses << endl;
    out << hits << endl;
    out << misses << endl;

    out.close();

    if (!out)
        throw runtime_error("Error writing statistics.");
}

void Stats::load() {
    string file = name + "_stats.txt";

    ifstream in(file.c_str());

    if (!in)
        return;

    int w, l, h, m;

    if (!(in >> w >> l >> h >> m))
        throw runtime_error("Invalid statistics file.");

    if (w < 0 || l < 0 || h < 0 || m < 0)
        throw runtime_error("Invalid statistics values.");

    wins = w;
    losses = l;
    hits = h;
    misses = m;

    in.close();
}