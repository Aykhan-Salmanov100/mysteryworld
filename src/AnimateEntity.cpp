#include "AnimateEntity.h"

#include <algorithm>
#include <iostream>
#include <utility>

#include "Random.h"

namespace mw {

// --- AnimateEntity ---

AnimateEntity::AnimateEntity(int health) : health_(health) {}

void AnimateEntity::display() const {
    Entity::display();
    std::cout << "Health: " << health_ << "\n";
}

bool AnimateEntity::isAlive() const {
    return health_ > 0;
}

std::vector<Cell> AnimateEntity::getMoves(int row, int col) const {
    std::vector<Cell> moves = getSpecialMoves(row, col);
    std::shuffle(moves.begin(), moves.end(), Random::engine());

    std::vector<Cell> defaults = getDefaultMoves(row, col, 1);
    std::shuffle(defaults.begin(), defaults.end(), Random::engine());

    moves.insert(moves.end(), defaults.begin(), defaults.end());
    return moves;
}

std::vector<Cell> AnimateEntity::getDefaultMoves(int row, int col, int delta) const {
    return {
        {row - delta, col},
        {row, col - delta},
        {row, col + delta},
        {row + delta, col},
    };
}

std::vector<Cell> AnimateEntity::getSpecialMoves(int /*row*/, int /*col*/) const {
    return {};
}

// --- Human ---

Human::Human(int health, std::string name)
    : AnimateEntity(health), name_(std::move(name)) {}

char Human::getSymbol() const {
    return '@';
}

void Human::display() const {
    AnimateEntity::display();
    std::cout << "Name: " << name_ << "\n";
}

void Human::updateHealth() {
    health_--;
}

std::string Human::getType() const {
    return "human";
}

std::vector<Cell> Human::getSpecialMoves(int row, int col) const {
    return {{row, col + 1}};
}

// --- Monster ---

Monster::Monster(int health, int strength)
    : AnimateEntity(health), strength_(strength) {}

char Monster::getSymbol() const {
    return '*';
}

void Monster::display() const {
    AnimateEntity::display();
    std::cout << "Strength: " << strength_ << "\n";
}

void Monster::updateHealth() {
    health_ -= strength_;
}

std::string Monster::getType() const {
    return "monster";
}

std::vector<Cell> Monster::getSpecialMoves(int row, int col) const {
    return getDefaultMoves(row, col, strength_);
}

// --- Dragon ---

Dragon::Dragon(int health) : AnimateEntity(health) {}

char Dragon::getSymbol() const {
    return '#';
}

void Dragon::updateHealth() {
    health_ -= Random::inRange(0, 5);
}

std::string Dragon::getType() const {
    return "dragon";
}

} // namespace mw
