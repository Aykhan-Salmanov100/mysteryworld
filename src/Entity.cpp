#include "Entity.h"

#include <iostream>

namespace mw {

void Entity::display() const {
    std::cout << "Entity properties:\n";
    std::cout << "Type: " << getType() << "\n";
    std::cout << "Symbol: " << getSymbol() << "\n";
}

// --- Hole ---

Hole::Hole(int depth) : depth_(depth) {}

char Hole::getSymbol() const {
    return 'O';
}

void Hole::display() const {
    Entity::display();
    std::cout << "Depth: " << depth_ << "\n";
}

std::string Hole::getType() const {
    return "hole";
}

// --- Stone ---

char Stone::getSymbol() const {
    return 'S';
}

std::string Stone::getType() const {
    return "stone";
}

} // namespace mw
