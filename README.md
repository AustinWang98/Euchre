# Euchre (C++)

Command-line [Euchre](https://en.wikipedia.org/wiki/Euchre) in C++11: a full game loop with a 24-card pack, trump ordering, tricks, scoring (including march and euchre), and **Simple** vs **Human** player strategies.

This repository is shared as **portfolio work** only. Please do not copy or submit it as your own coursework.

## What is in this repo

| Area | Role |
|------|------|
| `Card.*` | Card type, operators, trump / bower logic |
| `Pack.*` | Deck from `pack.in`, deal, reset, in-shuffle |
| `Player.*` | `Simple` and `Human` players, `Player_factory` |
| `euchre.cpp` | `Game` simulation and `main` (CLI) |
| `*_tests.cpp`, `*_public_test.cpp` | Unit tests |
| `unit_test_framework.h` | Lightweight test harness (course-provided) |
| `pack.in`, `euchre_test50.in` | Pack definition and sample stdin for human test |
| `euchre_test*.out.correct` | Expected outputs for regression checks |
| `Makefile` | Build and test targets |
| `p3-euchre.xcodeproj/` | Optional Xcode project (shared files only in git) |

## Build and test

Requires a C++11 compiler (`g++` or `clang++`).

```bash
make        # builds test binaries and the game, runs all tests + diffs
make clean  # removes *.exe, *.out, *.dSYM
```

On macOS, if the compiler reports an Xcode license error, accept the license or point `CXX` at another installed compiler.

## Run the game

After `make`, the executable is `euchre.exe` (name comes from the course Makefile):

```text
./euchre.exe PACK_FILENAME [shuffle|noshuffle] POINTS_TO_WIN \
  NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 NAME4 TYPE4
```

Types are `Simple` or `Human`. See the project spec or `main` usage string in `euchre.cpp` for full details.

## Credits

Starter interfaces, public tests, `unit_test_framework.h`, and `pack.in` follow the **University of Michigan EECS 280** Project 3 structure. Implementation is the author’s own work for that assignment.
