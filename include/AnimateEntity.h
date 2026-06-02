#pragma once

#include <string>
#include <vector>

#include "Cell.h"
#include "Entity.h"

namespace mw {

/// Abstract base class for entities that have health and can move.
class AnimateEntity : public Entity {
public:
    explicit AnimateEntity(int health);

    void display() const override;

    bool isAlive() const;

    /// Applies the health cost of taking a move. Each species pays differently.
    virtual void updateHealth() = 0;

    /// Candidate moves ordered by preference: species-specific moves first,
    /// then the four orthogonally adjacent cells. Both groups are shuffled so
    /// that equally-preferred options are chosen at random.
    virtual std::vector<Cell> getMoves(int row, int col) const;

protected:
    int health_; // Health in percent (0-100).

    /// The four orthogonally adjacent cells at the given distance.
    std::vector<Cell> getDefaultMoves(int row, int col, int delta) const;

    /// Species-specific preferred moves. Empty by default.
    virtual std::vector<Cell> getSpecialMoves(int row, int col) const;
};

/// A named human. Loses one health point per move.
class Human : public AnimateEntity {
public:
    Human(int health, std::string name);

    char getSymbol() const override;
    void display() const override;
    void updateHealth() override;

private:
    std::string name_;

    std::string getType() const override;
    std::vector<Cell> getSpecialMoves(int row, int col) const override;
};

/// A monster. Reaches further the stronger it is and loses health equal to its
/// strength per move.
class Monster : public AnimateEntity {
public:
    Monster(int health, int strength);

    char getSymbol() const override;
    void display() const override;
    void updateHealth() override;

private:
    int strength_; // Strength of the monster (0-5).

    std::string getType() const override;
    std::vector<Cell> getSpecialMoves(int row, int col) const override;
};

/// A dragon. Loses a random amount of health per move.
class Dragon : public AnimateEntity {
public:
    explicit Dragon(int health);

    char getSymbol() const override;
    void updateHealth() override;

private:
    std::string getType() const override;
};

} // namespace mw
