# MysteryWorld

A small object-oriented console simulation written in modern C++ (C++17). A
10×10 room is populated with a cast of entities — humans, monsters, dragons,
stones and holes — and you drive the simulation through a simple text menu:
display the room, advance everything by one step, inspect any cell, or reset.

The project is intentionally compact, but it is built to demonstrate clean
object-oriented design: an abstract class hierarchy, runtime polymorphism,
ownership with smart pointers (RAII), and a clear separation between the data
model (`Room`), the entities, and the user-facing loop (`Game`).

## Table of contents

- [Demo](#demo)
- [The entities](#the-entities)
- [How the simulation works](#how-the-simulation-works)
- [Project structure](#project-structure)
- [Building and running](#building-and-running)
- [Design notes](#design-notes)
- [Possible extensions](#possible-extensions)
- [License](#license)

## Demo

Each cell is drawn with a single character; a dot marks an empty cell.

```
MysteryWorld Game Menu:
1. Display room
2. Move all the animate entities
3. Display the entity state by coordinates
4. Reset the room
5. Finish

Enter your choice: 1
.....@....
..........
.@........
S.........
.O.......#
..O....S..
..........
....@...*.
*.........
..*.#.....
```

Selecting option 3 and entering coordinates prints the full state of whatever
occupies that cell, for example:

```
Entity properties:
Type: monster
Symbol: *
Health: 100
Strength: 4
```

## The entities

| Symbol | Entity  | Animate | Behaviour                                                                    |
| :----: | ------- | :-----: | ---------------------------------------------------------------------------- |
|  `@`   | Human   |   Yes   | Prefers moving right; loses **1** health point per move.                     |
|  `*`   | Monster |   Yes   | Reach scales with its strength (0–5); loses health equal to its **strength** per move. |
|  `#`   | Dragon  |   Yes   | Moves to an adjacent cell; loses a **random** 0–5 health per move.           |
|  `S`   | Stone   |   No    | Immovable obstacle.                                                          |
|  `O`   | Hole    |   No    | Immovable; has a depth in the range 0–20.                                    |

A fresh room contains two holes, two stones, three monsters, three named humans
(Harold, David and Clare) and two dragons, each dropped onto a random free cell.

## How the simulation works

When you choose **"Move all the animate entities"**, the room takes a snapshot of
every occupied cell and processes each one once:

1. Inanimate entities (stones, holes) are skipped — only animate entities move.
2. The entity produces a list of candidate moves, ordered by preference, with
   ties broken randomly.
3. It moves into the first candidate cell that is on the grid **and** empty.
4. Moving costs health (the amount depends on the species). If the move drops
   health to zero or below, the entity dies and is removed instead of moving.

Because an entity can only ever move into a cell that is empty at that instant,
and such cells are never part of the snapshot, no entity is processed twice in a
single step.

## Project structure

```
mysteryworld/
├── CMakeLists.txt        # Primary build (CMake)
├── Makefile              # Lightweight alternative build
├── LICENSE
├── README.md
├── include/
│   ├── Cell.h            # (row, col) coordinate
│   ├── Random.h          # Shared, well-seeded RNG
│   ├── Entity.h          # Entity base + Hole, Stone
│   ├── AnimateEntity.h   # AnimateEntity base + Human, Monster, Dragon
│   ├── Room.h            # The grid that owns the entities
│   └── Game.h            # Menu loop / application driver
└── src/
    ├── Entity.cpp
    ├── AnimateEntity.cpp
    ├── Room.cpp
    ├── Game.cpp
    └── main.cpp          # Entry point
```

## Building and running

You need a C++17 compiler (g++ 8+, clang 7+, or MSVC 2019+).

### Option 1 — CMake (recommended)

```bash
cmake -S . -B build
cmake --build build
./build/mysteryworld          # on Windows: build\Debug\mysteryworld.exe
```

### Option 2 — Makefile

```bash
make        # build
make run    # build and run
make clean  # remove build artifacts
```

### Option 3 — compile directly

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o mysteryworld
./mysteryworld
```

## Design notes

- **Abstract base classes and polymorphism.** `Entity` defines a pure-virtual
  interface (`getSymbol`, `getType`); `AnimateEntity` extends it with health and
  movement. The `Room` stores everything as `Entity*` and relies on virtual
  dispatch, so adding a new creature means adding one class, not editing the
  room.
- **RAII / smart pointers.** The grid owns its entities through
  `std::unique_ptr<Entity>`, so memory is released automatically when an entity
  dies, when the room is reset, or when the program ends — there is no manual
  `new`/`delete` and no leak.
- **A single shared RNG.** `Random` wraps one lazily-initialised Mersenne
  Twister rather than constructing and re-seeding a generator on every call.
- **Robust input handling.** The menu loop recovers from non-numeric input and
  end-of-stream instead of spinning forever.
- **Warnings as a quality gate.** The project compiles cleanly under
  `-Wall -Wextra -Wpedantic`.

## Possible extensions

- Add interaction between entities (combat when two would collide, holes that
  trap creatures that step on them).
- Track and report statistics over many steps (population over time).
- Add unit tests (e.g. GoogleTest or Catch2) around `Room` and the move logic.
- Make the room size and entity counts configurable from the command line.

## License

Released under the [MIT License](LICENSE).
