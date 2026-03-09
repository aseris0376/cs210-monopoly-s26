# CS210 — Monopoly Board Simulator (Spring 2026)

## Overview
This project implements a small Monopoly-style board simulator using a **circular singly linked list**.  
The focus is on pointer-based traversal (node-by-node movement), correct pointer management, and enforcing a hard board size limit (40 spaces). This is **not** a full Monopoly implementation — it is a traversal proof-of-concept.

---

## Repo contents
- `main.cpp` — Full implementation (board, player cursor, playable simulation, advanced Option A)
- `README.md` — This file
- `DEVLOG.md` — Developer log (6 entries)
- `CMakeLists.txt` — CMake configuration (if using CLion)
- `.gitignore` — Recommended to ignore IDE/build files

---

## Build & Run

### Using CLion
1. Open the project in CLion.
2. Make sure the project uses **C++17** (CMakeLists sets this).
3. Build and Run the `monopoly_board` target.

### Using the command line (g++)
```bash
g++ -std=c++17 main.cpp -o monopoly_board
./monopoly_board