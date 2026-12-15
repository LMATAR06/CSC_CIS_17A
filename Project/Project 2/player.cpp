#include "Player.h"

Player::Player() {
    name = "";
    wins = 0;
    losses = 0;
}

Player::Player(string n) {
    name = n;
    wins = 0;
    losses = 0;
}

Player::~Player() {
}

void Player::setName(string n) {
    name = n;
}

void Player::addWin() {
    wins++;
}

void Player::addLoss() {
    losses++;
}

Board &Player::getBoard() {
    return board;
}

void Player::resetBoard() {
    board.reset();
}