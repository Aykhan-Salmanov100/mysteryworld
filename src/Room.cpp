#include "Room.h"

#include <iostream>
#include <queue>
#include <utility>

#include "AnimateEntity.h"
#include "Cell.h"

namespace mw {

Room::Room(int rows, int cols) : rows_(rows), cols_(cols) {
    grid_.resize(rows_);
    for (auto& rowVec : grid_) {
        rowVec.resize(cols_);
    }
}

bool Room::addEntityAt(std::unique_ptr<Entity> entity, int row, int col) {
    if (!isPositionValid(row, col) || grid_[row][col]) {
        return false;
    }
    grid_[row][col] = std::move(entity);
    return true;
}

Entity* Room::getEntityAt(int row, int col) const {
    if (!isPositionValid(row, col)) {
        return nullptr;
    }
    return grid_[row][col].get();
}

void Room::displayGrid() const {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            std::cout << (grid_[i][j] ? grid_[i][j]->getSymbol() : '.');
        }
        std::cout << "\n";
    }
}

void Room::moveEntities() {
    // Snapshot the currently occupied cells so each entity is considered
    // exactly once per step. An entity only ever moves into a cell that is
    // empty at the moment it moves, and such cells are never in this queue, so
    // no entity is processed twice.
    std::queue<Cell> positions;
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            if (grid_[i][j]) {
                positions.push({i, j});
            }
        }
    }

    while (!positions.empty()) {
        const Cell cell = positions.front();
        positions.pop();
        const int row = cell.row;
        const int col = cell.col;

        auto* animate = dynamic_cast<AnimateEntity*>(grid_[row][col].get());
        if (!animate) {
            continue; // Inanimate entities (and empty cells) never move.
        }

        for (const Cell& move : animate->getMoves(row, col)) {
            if (!isPositionValid(move.row, move.col) || grid_[move.row][move.col]) {
                continue;
            }

            animate->updateHealth();
            if (!animate->isAlive()) {
                grid_[row][col].reset(); // The entity dies and is destroyed.
            } else {
                grid_[move.row][move.col] = std::move(grid_[row][col]);
            }
            break; // An entity acts at most once per step.
        }
    }
}

void Room::reset() {
    for (auto& rowVec : grid_) {
        for (auto& cellPtr : rowVec) {
            cellPtr.reset();
        }
    }
}

int Room::getRows() const {
    return rows_;
}

int Room::getCols() const {
    return cols_;
}

bool Room::isPositionValid(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

} // namespace mw
