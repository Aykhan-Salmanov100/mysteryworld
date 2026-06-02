#pragma once

#include "Room.h"

namespace mw {

/// Drives the interactive menu loop for the MysteryWorld simulation.
class Game {
public:
    Game();

    /// Runs one iteration of the menu. Returns false when the player chooses to
    /// quit, true otherwise.
    bool play();

private:
    static constexpr int kRows = 10;
    static constexpr int kCols = 10;

    Room room_;

    /// Clears the room and repopulates it with a fresh, randomly placed cast of
    /// entities.
    void populate();
};

} // namespace mw
