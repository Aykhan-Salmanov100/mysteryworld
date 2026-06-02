#pragma once

#include <string>

namespace mw {

/// Abstract base class for anything that can occupy a cell in the room.
class Entity {
public:
    // A virtual destructor is essential: entities are owned and destroyed
    // through Entity pointers, so the correct derived destructor must run.
    virtual ~Entity() = default;

    /// Character used to draw the entity on the grid.
    virtual char getSymbol() const = 0;

    /// Prints the entity's properties to standard output.
    virtual void display() const;

protected:
    /// Human-readable type name, used by display().
    virtual std::string getType() const = 0;
};

/// An immovable hole of a given depth.
class Hole : public Entity {
public:
    explicit Hole(int depth);

    char getSymbol() const override;
    void display() const override;

private:
    int depth_; // Depth of the hole (0-20).

    std::string getType() const override;
};

/// An immovable stone.
class Stone : public Entity {
public:
    char getSymbol() const override;

private:
    std::string getType() const override;
};

} // namespace mw
