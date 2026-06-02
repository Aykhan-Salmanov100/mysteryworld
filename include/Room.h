#pragma once

#include <memory>
#include <vector>

#include "Entity.h"

namespace mw {

/// A rectangular grid that owns the entities placed on it.
class Room {
public:
    Room(int rows, int cols);

    /// Places `entity` at (row, col) if the cell is valid and empty.
    /// Returns true on success; on failure the entity is destroyed.
    bool addEntityAt(std::unique_ptr<Entity> entity, int row, int col);

    /// Returns a non-owning pointer to the entity at (row, col), or nullptr.
    Entity* getEntityAt(int row, int col) const;

    /// Prints the grid, using '.' for empty cells.
    void displayGrid() const;

    /// Advances the simulation by one step: every animate entity attempts to
    /// move once, losing health and possibly dying.
    void moveEntities();

    /// Removes every entity from the room.
    void reset();

    int getRows() const;
    int getCols() const;

private:
    int rows_;
    int cols_;
    std::vector<std::vector<std::unique_ptr<Entity>>> grid_;

    bool isPositionValid(int row, int col) const;
};

} // namespace mw
