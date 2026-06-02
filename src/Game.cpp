#include "Game.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "AnimateEntity.h"
#include "Cell.h"
#include "Entity.h"
#include "Random.h"

namespace mw {

Game::Game() : room_(kRows, kCols) {
    populate();
}

bool Game::play() {
    std::cout << "\n";
    std::cout << "MysteryWorld Game Menu:\n";
    std::cout << "1. Display room\n";
    std::cout << "2. Move all the animate entities\n";
    std::cout << "3. Display the entity state by coordinates\n";
    std::cout << "4. Reset the room\n";
    std::cout << "5. Finish\n\n";
    std::cout << "Enter your choice: ";

    int choice;
    if (!(std::cin >> choice)) {
        // Recover gracefully from invalid (non-numeric) or end-of-stream input
        // instead of spinning forever, which the original code did.
        if (std::cin.eof()) {
            std::cout << "\nGoodbye!\n";
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Please enter a number from 1 to 5.\n";
        return true;
    }

    switch (choice) {
        case 1:
            room_.displayGrid();
            break;
        case 2:
            room_.moveEntities();
            break;
        case 3: {
            int row, col;
            std::cout << "Enter row and column (separated by a space): ";
            if (!(std::cin >> row >> col)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid coordinates.\n";
                break;
            }
            if (Entity* entity = room_.getEntityAt(row, col)) {
                entity->display();
            } else {
                std::cout << "Empty cell or invalid coordinates.\n";
            }
            break;
        }
        case 4:
            populate();
            std::cout << "Room reset successfully.\n";
            break;
        case 5:
            std::cout << "Goodbye!\n";
            return false;
        default:
            std::cout << "Invalid choice. Please try again.\n";
            break;
    }

    return true;
}

void Game::populate() {
    room_.reset();

    // Build a shuffled list of every cell so each entity gets a unique, random
    // starting position.
    std::vector<Cell> cells;
    cells.reserve(static_cast<std::size_t>(room_.getRows()) * room_.getCols());
    for (int i = 0; i < room_.getRows(); ++i) {
        for (int j = 0; j < room_.getCols(); ++j) {
            cells.push_back({i, j});
        }
    }
    std::shuffle(cells.begin(), cells.end(), Random::engine());

    std::size_t next = 0;
    const auto placeAt = [&](std::unique_ptr<Entity> entity) {
        const Cell& spot = cells[next++];
        room_.addEntityAt(std::move(entity), spot.row, spot.col);
    };

    // Two holes of random depth in [0, 20].
    for (int i = 0; i < 2; ++i) {
        placeAt(std::make_unique<Hole>(Random::inRange(0, 20)));
    }

    // Two stones.
    for (int i = 0; i < 2; ++i) {
        placeAt(std::make_unique<Stone>());
    }

    // Three monsters of random strength in [0, 5].
    for (int i = 0; i < 3; ++i) {
        placeAt(std::make_unique<Monster>(100, Random::inRange(0, 5)));
    }

    // Three named humans.
    const std::array<std::string, 3> names = {"Harold", "David", "Clare"};
    for (const std::string& name : names) {
        placeAt(std::make_unique<Human>(100, name));
    }

    // Two dragons.
    for (int i = 0; i < 2; ++i) {
        placeAt(std::make_unique<Dragon>(100));
    }
}

} // namespace mw
